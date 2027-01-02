# bsh

Minimal interactive shell in Blood, built as a fast replacement for fish on this desktop.

## Implemented

- Raw-mode line editor: UTF-8 cursor movement, Backspace/Delete, Ctrl-A/E/B/F/K/U/W/L, history Up/Down, Ctrl-R incremental reverse search, fish-style inline suggestions from history and completion candidates with Ctrl-Y accept, lone-Escape timeout, horizontal scrolling for long lines, and idle resize redraw.
- Bracketed paste mode enabled/restored around foreground programs, with safe single-line paste insertion.
- Basic input highlighting: first command word in the theme accent, flags/quotes/comments muted.
- Prompt with abbreviated cwd and git branch, colored from `~/.config/hypr/accent-text-hex`.
- Ghostty/terminal integration: OSC 7 cwd reporting, OSC 2 title with branch, OSC 133 A/B/C/D prompt and command marks.
- Config at `~/.config/bsh/config` (`alias NAME ...`, `export NAME=VALUE`).
- Script/agent modes: `bsh [-l] -c COMMAND`, `bsh FILE`, and stdin scripts; multiline scripts, deferred env/status expansion, heredocs and bash control flow/constructs are supported natively or delegated to `bash -c` for compatibility. `$SHELL` can be pointed at `bsh`.
- Imports existing fish history on first run and migrates it to `~/.local/share/bsh/history`; new entries append under a file lock, and shells refresh history when other shells add entries.
- Parser and executor for words, quotes, escapes, `~`, `$VAR`, `$?`/`$status`, comments, globs (`*`, `?`, `[...]`), command substitution (`(...)`, `$(...)`, backticks), `|` pipelines, `<`, `>`, `>>`, `2>`, `2>>`, `&>`, `2>&1`, `;`, `&&`, `||`, `&`, aliases, leading `NAME=VALUE` assignments, and standalone assignments.
- Builtins: `cd`, `pwd`, `echo`, `export`, `unset`, `alias`, `exit`, `clear`, `history`, `source`, `z`/`tf`/`bcd` directory jumping, `jobs`, `wait`, `fg`, `bg`, `disown`, `genpw`.
- Interactive job control with process groups, Ctrl-C, Ctrl-Z, `fg`, `bg`, background pipelines, `wait`, and job completion notices.
- Tab completion for commands/aliases (PATH cached on first use), filesystem paths (escaped spaces/metacharacters; directories only for `cd`/`z`/`tf`/`bcd`), empty-token argument listing, and basic per-tool completion for `git` subcommands/branches, `bun`, `blood`, `bcd`, `bdirenv`, `yay`/`pacman` flags, and `just` recipes.
- Detached `bcd add` after directory changes.
- `bdirenv` integration by invoking its bash-format hook only when the nearest `.envrc` changes, including stderr warnings.
- `bsound` post-exec cues for commands over 4 seconds, matching the old fish hook and skip list.
- `genpw` builtin matching the old fish function, including 30-second conditional clipboard clear.

## Measured on this machine

- Interactive startup to first prompt: median 2.2 ms (fish 44.4 ms, bash --norc 3.0 ms).
- `-c true`: median 1.1 ms from non-project directories.
- Binary: ~850 KB; RSS at idle prompt: ~2.9 MB.

## Testing

- 17 deterministic tests, including four tape-driven fuzz properties over the lexer/parser/plan encoder, completion escaping/token spans, glob matcher, and history/status helpers.
- `blood test --fuzz 3s` exercises thousands of generated cases per property.
- Additional interactive PTY fuzzing (40 sessions of random bytes/control sequences) and 150 command-mode fuzz cases pass without crashes or hangs.
- Real-program checks in the shell: `git`, `eza`, `keepassxc-cli`, `ssh`, `pacman`, `nvim`, `less`, `btop`, `yazi`, `fzf`, `bfm`, `opencode`, real `bcd z` jumping, and real `bdirenv` allow/load/unload; plus real command substitution (`(git ...)`, `$(pwd)`) and job/wait behavior.
- Historical agent-command verification from 318 OpenCode sessions: 4,792 bash tool invocations, 3,909 unique; all 3,906 bash-valid commands pass `bsh -n` syntax checking, and a 400-command read-only historical sample matches bash output/exit status (apart from nondeterministic `find` traversal order, confirmed identical when sorted).

## Remaining limits

- Completion is intentionally lightweight: no full per-option database and no complete fish-style completion pager.
- Long lines scroll horizontally instead of wrapping across rows.
- Interactive fish/bash control flow is not interpreted by `bsh` itself; non-interactive scripts using control flow, heredocs, `set`, `source`, etc. are delegated to `bash -c`.
- Globs support `*`, `?`, `[...]`; no brace expansion or `**`.

## Build and test

```sh
blood check
blood test
blood lint
blood build bsh.main -o bsh
```
