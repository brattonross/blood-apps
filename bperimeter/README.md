# bperimeter

Calm attention perimeter and notification holding pen: a Blood daemon that owns
`org.freedesktop.Notifications`, keeps popups off the screen, aggregates what is waiting,
and drives the edges of the desktop instead of its centre.

## What it does

- **Holds notifications instead of popping them.** `bperimeter daemon` serves the
  freedesktop notification bus. It reads `app_name`, `summary` and urgency. The body is
  discarded at the bus and never written to disk.
- **Classes apps.** Quiet apps (Slack, Discord, Telegram, Element, KTorrent, qBittorrent,
  Transmission, Steam, Spotify, Signal, …) only count. Everything else is ambient.
- **Interruption tokens.** Critical notifications knock while tokens remain:
  3 per hour, rolling over, never billed. Rate limiting keeps one burst from stacking
  ripples.
- **Short-lived details.** Titles are sanitized, truncated, and cleared after 15 minutes.
  Counts remain. State lives in `~/.cache/bperimeter/` and nowhere else.
- **Pull, don't push.** `bperimeter summon` opens a centred layer-shell digest. Seeing it
  acknowledges everything; the edge quiets down.
- **Explainable.** `bperimeter status`, `bperimeter map`, and `bperimeter map --show`
  say what every signal means and where it came from.

## Files (the wire to the desktop)

`~/.cache/bperimeter/`:

| File | Meaning |
|---|---|
| `digest` | `app<TAB>count<TAB>title<TAB>urgency` per line; the source for `summon` |
| `meta` | token budget, totals, sequence number, token window |
| `ambient` | `level=… pending=… critical=…` read by `bwall` for the edge glow |
| `pulse` | `seq=… strength=…` read by `bwall` for ambient ripples |
| `ack` | last acknowledged sequence; the daemon clears pending items when it catches up |

`level` grows with pending and critical counts and saturates at 0.62, so the wallpaper
edge breathes gently rather than flashing. Quiet notifications add to the level and count
but emit no ripple. Ambient events ripple once; knocks ripple hardest.

## Commands

```sh
bperimeter daemon [--replace] [--seconds N]
bperimeter status
bperimeter summon [--print] [--hold MS] [--no-ack]
bperimeter ack | dismiss
bperimeter map [--show]
bperimeter policy
bperimeter paths
```

## Run it

The demo machine already runs `hokum` as the notification daemon and `bwall` as the
Ink Field wallpaper. To try the prototype live:

```sh
systemctl --user stop hokum.service bwall.service
./bperimeter daemon &
./bwall &

notify-send -a Slack "Ada: review?" "message"
notify-send -a Backup -u critical "Nightly backup failed" "exit 1"

./bperimeter status
./bperimeter summon --hold 8000
# when finished
systemctl --user start bwall.service hokum.service
```

`--replace` takes the notification name from an already-running daemon instead of
stopping it first. `BPERIMETER_DIR` overrides the cache directory for demos and tests.

The overlay uses the active theme colours from `~/.config/theme/palette.json` and the
OpenMono family already used by `bshell`.

## Build and test

```sh
blood check
blood test
blood lint
blood build bperimeter.main -o bperimeter
```

`bwall` reads the two bridge files (`ambient`, `pulse`) in its main loop and passes
them to `bw_set_perimeter` / `bw_pulse` in its shim; see its README for the wallpaper side.
