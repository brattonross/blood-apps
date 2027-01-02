# bscene

Local scene state for a reactive, calm desktop. `bscene` turns what is happening
right now — your current focus context and mood, running shell/background tasks,
the next agenda event, system pressure, and idle time — into a few slow numbers
that the wallpaper and bar can express.

It is deliberately not a notification daemon and shows no windows. The pipeline:

```text
attunement.json context/mood ─┐
running tasks (task begin/end)─┤
agenda horizon (next 15 min)  ─┼─► bscene daemon ─► ~/.cache/bscene/state
cpu/disk/mem/load/battery     ─┤                      ~/.cache/bscene/pulse
pointer + focus idle timer    ─┘                             │
                                                             ▼
                         bwall (wallpaper: flow / kiln / horizon / pressure / dim)
                         bshell    (bar: tiny scene glyph)
```

## Signals

| Field | Source | Wallpaper / bar effect |
|---|---|---|
| `tempo` | Attunement context + mood, modulated by heat and idle | Scales Ink Field flow speed. Deep work 0.55, general 0.80, listening 0.82, browsing 0.88, build 0.72, gaming/night 0.35, idle 0.22; moods multiply (calm 0.8, focused 0.7, restless 1.15, low 0.7, lit 1.15). |
| `heat` | Active task files under `~/.cache/bscene/tasks` | Warm amber kiln glow low in the wallpaper. Each task starts at 0.28 and grows toward 0.92 over ~45 s; multiple tasks add a little; drops when tasks end. Bar shows a soft ember. |
| `horizon` | `~/.config/bscene/agenda` or `$BSCENE_AGENDA` | Warm gold horizon line at the bottom that rises as the next event gets within 15 minutes and stays lit while the event is active. Bar shows a small rising-sun arc. |
| `pressure` | hwmon CPU temp ≥ 75 °C, disk ≥ 88 %, available memory ≤ 12 %, battery ≤ 20 % discharging, load average ≥ 95 % of cores | Subtle amber tension and slight warmth; bar draws a thin ring. Worst source wins and is named in `pressure_reason`. |
| `idle` | Pointer position/focus changes (no input for 4 min starts, 10 min full) | Slows the field (up to 62 % lower tempo) and dims it slightly. Bar glyph hides when nothing else is active. |
| `pulse` | `bscene task end` writes a completion entry; daemon emits a pulse | One wallpaper ring: success strength 0.72, failure 0.95. `bsound` still plays the soft done/fail cue from its own fish hook. |

All values are local, slow, and easy to override: `battune set <mood>` and
`bscene task begin/end` are the normal levers. `bwall` eases each field at
its own rate, so context changes drift rather than snap.

## Files

`~/.cache/bscene/`:

| File | Contents |
|---|---|
| `state` | `context`, `mood`, `tempo`, `heat`, `tasks`, `task_title`, `horizon`, `horizon_title`, `meeting`, `pressure`, `pressure_reason`, `idle`, `win_present`, `win_x`, `win_y`, `win_w`, `win_h`, `win_fullscreen`, `win_class`, `win_title` |
| `tasks/*.task` | hashed task records `name=`, `started=`, `ended=` |
| `completion` | latest finished task (`seq`, `ok`, `name`) |
| `pulse` | latest completion ring (`seq`, `strength`, `kind`) |

## Commands

```sh
bscene daemon [--seconds N]
bscene status
bscene map
bscene task begin NAME...
bscene task end [--code N] [--fail] NAME...
bscene task list
bscene agenda
bscene paths
```

`bscene task begin/end` are just files, so anything can report work: shell
hooks, backup scripts, builds, renders, downloads. The included fish hook at
`fish/bscene.fish` tracks every non-interactive shell command (skipping editors,
pagers, shells, `bamp`, `yazi`, `bfm`, `bscene`) and reports success/failure
back on `fish_postexec`.

## Agenda

The calendar input is a plain local agenda file:

```text
# ~/.config/bscene/agenda
09:30-10:00 Standup
10:15-12:00 Deep work block
14:00 Design review
```

A single start time is a 60 minute event. Missing file means no horizon. See
`agenda.example`.

## Environment

- `BSCENE_DIR` — cache directory (default `~/.cache/bscene`)
- `BSCENE_AGENDA` — agenda file (default `~/.config/bscene/agenda`)
- `BSCENE_IDLE_SECS` — seconds before idle starts (default 240)
- `BSCENE_IDLE_FULL_SECS` — seconds to full idle (default 600)
- `BSCENE_SIM_PRESSURE` — force a pressure value 0..1 (demos/tests)

## Install

```sh
blood build bscene.main -o bscene
install -m755 bscene ~/.local/bin/bscene
install -m644 bscene.service ~/.config/systemd/user/bscene.service
mkdir -p ~/.config/bscene ~/.config/fish/conf.d
install -m644 fish/bscene.fish ~/.config/fish/conf.d/bscene.fish
# optional: copy agenda.example to ~/.config/bscene/agenda and edit
systemctl --user daemon-reload
systemctl --user enable --now bscene.service
```

`bwall` reads `~/.cache/bscene/state` and `pulse`. `bshell` reads the same
state for the bar glyph, workspace warmth, bar glow, clock horizon arc and
tooltip. `bscene` also adjusts the live theme: it eases the palette accent
toward amber/gold/orange for task heat, calendar horizon and pressure (and
briefly for task completion), dims it when idle, and applies the result to the
Hyprland active border, focus gradient and shadow via `hyprctl eval`. The base
theme is restored as scene state settles. `~/.cache/bscene/accent` holds the
current tinted accent; no network access and no external services are used.

## Build and test

```sh
blood check
blood test
blood lint
blood build bscene.main -o bscene
```
