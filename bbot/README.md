# bbot

A small, fast Discord gateway bot written in [Blood](https://github.com/anomalyco/blood), built to be extended.

It speaks Discord Gateway v10 directly over a WebSocket: hello/identify/resume, heartbeats, sequence tracking, reconnect backoff, and graceful shutdown. Commands run on a worker pool and answer through Discord's REST API, so slow HTTP calls never stall heartbeats or event reads.

## Quick start

Requirements: Blood (tested with 0.0.24), Clang 16+, and a Discord bot token.

1. Create an application and bot in the [Discord Developer Portal](https://discord.com/developers/applications), then copy the bot token.
2. Invite it with the `bot` scope and permissions `68608` (View Channels, Send Messages, Read Message History):

   ```text
   https://discord.com/oauth2/authorize?client_id=YOUR_APP_ID&scope=bot&permissions=68608
   ```

3. Export the token and run:

   ```sh
   export DISCORD_TOKEN="your-bot-token"
   blood test
   blood build --release -o bbot
   ./bbot
   ```

4. Try `!help`, `!ping`, `!about`, or `!echo hello`.

### Reading message content in servers

The default intents are `4609` (`GUILDS | GUILD_MESSAGES | DIRECT_MESSAGES`). That is enough for direct messages, and it avoids privileged intents by default.

Prefix commands in **server channels** need Discord's privileged **Message Content Intent**:

1. In the Developer Portal, open your bot's settings and enable **Message Content Intent**.
2. Start the bot with the extra bit set:

   ```sh
   # 4609 + 32768 (MESSAGE_CONTENT) = 37377
   export DISCORD_INTENTS=37377
   ```

If the intent is not enabled in the portal, Discord closes the connection with code `4014` and `bbot` exits with a clear error.

## Commands

| Command | What it does |
| --- | --- |
| `!ping` | Replies with how long the message waited in the worker queue. |
| `!help` | Lists commands. |
| `!echo <text>` | Repeats text, truncated to fit a Discord message. Mentions are disabled on all replies. |
| `!about` | Shows bot information. |

Change the prefix with `BBOT_PREFIX` (default `!`).

## Configuration

All settings are read once at startup from the process environment.

| Variable | Default | Meaning |
| --- | --- | --- |
| `DISCORD_TOKEN` | required | Bot token. Never printed or logged. |
| `DISCORD_INTENTS` | `4609` | Gateway intents bitfield. |
| `BBOT_PREFIX` | `!` | Text command prefix, 1-16 bytes. |
| `BBOT_GATEWAY_URL` | `wss://gateway.discord.gg/?v=10&encoding=json` | Gateway endpoint. |
| `BBOT_API_BASE` | `https://discord.com/api/v10` | REST API base URL. |
| `BBOT_WORKERS` | `4` | Worker tasks that consume command jobs (1-64). |
| `BBOT_QUEUE_CAPACITY` | `1024` | Bounded dispatch queue size (1-4096). |
| `BBOT_POLL_MS` | `250` | Gateway read timeout slice and signal-check interval (25-5000). |
| `BBOT_SHARD` | unset | Optional `ID/TOTAL`, for example `0/2`. |

Intent bits used by the defaults:

| Intent | Bit | Value |
| --- | --- | --- |
| `GUILDS` | `1 << 0` | `1` |
| `GUILD_MESSAGES` | `1 << 9` | `512` |
| `DIRECT_MESSAGES` | `1 << 12` | `4096` |
| `MESSAGE_CONTENT` (privileged) | `1 << 15` | `32768` |

Example: `/etc/bbot.env` for a systemd unit or container environment:

```sh
DISCORD_TOKEN=...
DISCORD_INTENTS=37377
BBOT_PREFIX=!
BBOT_WORKERS=4
BBOT_QUEUE_CAPACITY=1024
```

## Architecture

```text
Discord Gateway (WSS)
        |
        v
gateway_loop.blood     one reader: handshake, heartbeats, resume, reconnect, signals
        |
        | bounded MPMC channel, non-blocking try_send
        v
worker.blood           N workers: parse command -> call REST -> reply
        |
        v
rest.blood             Discord REST over pkg/http's pooled, keep-alive client
```

Why it is built this way:

- **The gateway loop never blocks on REST.** It only reads frames, parses them, handles heartbeats, and tries to enqueue jobs. A slow response cannot cause a missed heartbeat.
- **Bounded queue with load shedding.** When the queue is full, new message events are dropped and a throttled warning is logged instead of building unbounded latency. Capacity up to 4096 uses the channel's fast ring path.
- **Pooled REST calls.** Workers share the `http.Client` connection pool from `http.Client.Host`; replies run concurrently across `BBOT_WORKERS` tasks.
- **Small hot path.** Gateway payloads decode straight into typed values with `std.json.Cursor`, without building a generic JSON tree. Payloads encode from typed structs with `@derive(std.Json)`.
- **Resumable sessions.** The loop retains `session_id`, the resume URL, sequence number, and last event. Transport drops and most close codes reconnect to the resume URL; fatal close codes exit instead of spinning.
- **Heartbeat safety.** The first heartbeat uses jitter; a missed ACK before the next heartbeat triggers a resume instead of waiting forever.
- **Graceful shutdown.** `SIGINT`/`SIGTERM` are checked on the gateway's poll slice. The bot sends WebSocket close `1000`, closes the job queue so workers drain and exit, then closes the signal watcher.
- **Sharding hook.** `BBOT_SHARD=id/total` adds the shard field to Identify. For sharded deployments run one process per shard (`0/N`, `1/N`, ...); see the roadmap below for automatic shard management.

### Files

| File | Responsibility |
| --- | --- |
| `main.blood` | Startup, signal watcher, job channel, worker pool, shutdown, exit status. |
| `gateway_loop.blood` | Live gateway connection: connect, heartbeat timer, dispatch, reconnect, resume. |
| `gateway.blood` | Gateway constants, payload encode/decode, close-code policy, backoff, session state. |
| `rest.blood` | `Api` and `send_message`, including mention suppression and error mapping. |
| `worker.blood` | Worker loop and command execution. |
| `commands.blood` | Command parsing, command table, help/about/echo rendering. |
| `config.blood` | Environment parsing and validation. |
| `*_tests.blood` | Unit tests for protocol, config, commands, REST, and worker behavior. |

## Adding a command

Say you want `!hello`:

1. **Declare and parse it** in `commands.blood`:
   - Add `Hello` to `pub enum Command`.
   - Recognize `"hello"` in `parse_command`.
   - Add a `CommandSpec` to `command_specs()` and bump the array length from `4` to `5`.
2. **Handle it** in `worker.blood` inside `process_job`:
   - For a fixed reply, call `reply(api, channel_id, "Hello!")`.
   - For dynamic text, add a pure helper in `commands.blood` (like `help_text`) and test it.
   - For a new Discord API call, add a function in `rest.blood` using `send_message` as the model.
3. **Test it** in `commands_tests.blood` and `worker_tests.blood`, then run:

   ```sh
   blood test
   blood check
   blood lint
   blood build --release -o bbot
   ```

Command replies already set `allowed_mentions.parse = []`, so user-controlled text (such as `!echo`) cannot ping `@everyone`, roles, or users.

## Extending further

- **Slash commands:** parse `application.id` from READY, register commands with `PUT /applications/{id}/commands`, decode `INTERACTION_CREATE` as a new `Event` variant, enqueue an interaction job, and respond through the interaction callback endpoint. The worker/job split is already the right place for the HTTP work.
- **More REST endpoints:** add typed request/response bodies and functions in `rest.blood`. Reuse `Api` so authorization and timeouts stay in one place.
- **Per-route rate limiting:** Discord REST buckets are per route/major parameter. Add a small scheduler keyed by bucket in `rest.blood`; keep it off the gateway reader thread.
- **Automatic sharding:** query `GET /gateway/bot` for `shards` and `session_start_limit`, then either run one process per shard under a supervisor or extend `main.blood` to launch several gateway loops, one per shard.
- **Replay deduplication:** after a resume Discord can replay dispatches. Keep a bounded recent-message set before the worker queue if duplicate replies matter for your commands.
- **Persistent session state:** store the session id, sequence, and resume URL if you want resumes to survive a process restart.
- **Metrics and tracing:** count queue depth, dropped jobs, reconnect reasons, and REST latency around `Sink.try_send` and `send_message`.

## Security and deployment notes

- Never commit or log `DISCORD_TOKEN`. `Config.summary` and startup logs deliberately exclude it.
- The gateway client is fail-closed: it requires `wss://` and rejects private addresses. Do not point `BBOT_GATEWAY_URL` at `ws://` or loopback for production.
- Blood's TLS and cryptography packages are currently **pre-alpha and unaudited**. This bot uses them for `wss://` and HTTPS; review that risk before deploying to production.
- In containers or under systemd, send `SIGTERM` and allow a short stop timeout (the bot tries to close the socket and drain workers cleanly). `BBOT_POLL_MS` bounds how quickly a signal is noticed while connected.
