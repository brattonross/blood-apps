# bsound

Desktop sound cues and ambience: a small resident daemon and CLI that synthesizes
procedural foley, modal strikes and ambient beds with `pkg/audio/sfx` and
Blood-sound, and plays cues natively through ALSA.

## Commands

```sh
bsound play CUE [--gain F] [--dry-run] [--force] [--no-mood]
bsound render CUE OUT.wav
bsound list
bsound status
bsound daemon
bsound demo
```

Cues: `ws1`..`ws5`, `open`, `close`, `flip`, `brush`, `tick`, `whoosh`,
`screenshot` are the fast dark-foley family (low wood/felt/iron/stone cues in
D minor for responsive workspace and window feedback).

Blood-sound studio cues: `focus_in`, `focus_out`, `horizon`, `idle_in`,
`idle_out`, `dusk`, `dawn`, `notify`, `notify_urgent`, `done`, `fail`,
`success`, `commit`, `lock`, `unlock`, `startup`, `gong`. These use layered
Blood-sound instruments and stone/iron foley with a low, spacious, dungeon-grown
palette (no water textures). Aliases include `verify`, `proof`, `error`,
`window_open`, `window_close`, `notification`.

The daemon connects to the Hyprland event socket (`$XDG_RUNTIME_DIR/hypr/$HYPRLAND_INSTANCE_SIGNATURE/.socket2.sock`)
and maps workspace changes (pentatonic ladder), window open/close, and urgent windows to cues with rate limiting.
Empty-title tooltip/popup windows and `steamwebhelper` transients are ignored by address, so hovering Steam
tabs cannot flood the daemon with noise cues; open/close cues also require a 350 ms gap between repeats.
It reads `~/.config/theme/attunement.json` for `sound_gain`, `sound_transpose`, and `sound_muted` so the
audio follows the current Attunement state. While gaming or in quiet contexts the gain is zero or muted.

Workspace and UI cues are mastered quieter than hero cues and use
low-register modal strikes rather than bright chimes: workspace steps sit around
-30 LUFS, UI feedback around -32 LUFS, and hero/studio cues are peak-normalized
below transition beds. The palette leans on low wood, felt, iron, aged bell and
Blood-sound drone/choir/glass layers with dark echoes and long tail fades.

The lock screen wrapper (`~/.config/hypr/scripts/hyprlock-sound.sh`) plays
`lock` before hyprlock and `unlock` after authentication. Hyprland's lock
shortcut and the shell power button use the same wrapper. Login starts
`startup`; toggling light/dark plays `dawn` or `dusk`.

`bsound-notify.service` (`~/.config/hypr/scripts/bsound-notify-watch.py`)
watches `org.freedesktop.Notifications` calls and plays `notify`, or
`notify_urgent` for critical notifications, debounced and skipped while
Hokum's Do Not Disturb is on. It tracks DND through `hokum dnd --json --watch`
instead of spawning a check per notification, ignores notifications that
replace an existing card (`replaces_id`), and restarts `dbus-monitor` if it
exits. Fast cues get a slight timing/pan/pitch variation per event so repeated
interactions do not sound mechanically identical.

## Setup

The installer copies `bsound` to `~/.local/bin` and enables `bsound.service` from
`~/.config/systemd/user/bsound.service`. `~/.config/fish/conf.d/bsound.fish` plays
`done`/`fail` after commands that took at least four seconds; `screenshot.sh` plays `screenshot`.

Build and test from this directory:

```sh
blood check
blood test
blood lint
blood build bsound.main -o bsound
```

## Cathedral cues, ambience and ritual controls

New cues: `suspend`, `resume`, `low_battery`, `wifi_on`, `wifi_off`, `thermal`,
`plug`, `unplug`, `blood_moon`, `daybreak`, `build_done`, plus app-specific
notification variants `notify_chat`, `notify_cal`, `notify_sys`, `notify_media`.
All are built with the Blood-sound (`sounds`) instruments and get slow pitch,
pan and timing variation per event.

`bsound ambience [DIR]` renders a seamless 24-second dungeon-synth bed: a slow Dm–Bb–F–C modal progression on harmonium, analog sub bass, bowed-glass and choir pads, a sparse fm-pluck lead with glass-armonica answers, bowed-vibes blooms and a very quiet soft pulse
(`drone.wav`, with matching `gaming.wav` and `listen.wav` variants) from
Blood-sound layers into `~/.local/share/ritual/ambience` (default).
`~/.config/hypr/scripts/ritual-ambience.py` plays it quietly, following idle,
profile, and mute toggles.

`ritual` controls the immersion profile (`calm`, `dungeon`, `full-ritual`),
separate `mute-cues` / `mute-ambience` toggles, and `ambience on|off`.
