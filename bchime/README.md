# bchime

Ink & Ember desktop cues: a small resident daemon and CLI that synthesizes procedural
foley and modal strikes with `pkg/audio/sfx` and plays them natively through ALSA.

## Commands

```sh
bchime play CUE [--gain F] [--dry-run] [--force] [--no-mood]
bchime render CUE OUT.wav
bchime list
bchime status
bchime daemon
bchime demo
```

Cues: `ws1`..`ws5`, `open`, `close`, `flip`, `brush`, `tick`, `whoosh`, `notify`,
`notify_urgent`, `done`, `fail`, `success`, `commit`, `lock`, `unlock`,
`screenshot`, `startup`, `gong`. Aliases include `verify`, `proof`, `error`,
`window_open`, `window_close`, `notification`.

The daemon connects to the Hyprland event socket (`$XDG_RUNTIME_DIR/hypr/$HYPRLAND_INSTANCE_SIGNATURE/.socket2.sock`)
and maps workspace changes (pentatonic ladder), window open/close, and urgent windows to cues with rate limiting.
Empty-title tooltip/popup windows and `steamwebhelper` transients are ignored by address, so hovering Steam
tabs cannot flood the daemon with noise cues; open/close cues also require a 350 ms gap between repeats.
It reads `~/.config/theme/attunement.json` for `sound_gain`, `sound_transpose`, and `sound_muted` so the
audio follows the current Attunement state. While gaming or in quiet contexts the gain is zero or muted.

UI and window cues are mastered quieter than hero cues and are tonal modal strikes rather than broadband
noise: `open`/`close`/`flip`/`screenshot`/`tick` sit around -31 LUFS (hero cues around -23 LUFS), and
`close`/`flip` no longer use page-flip friction noise.

## Setup

The installer copies `bchime` to `~/.local/bin` and enables `bchime.service` from
`~/.config/systemd/user/bchime.service`. `~/.config/fish/conf.d/bchime.fish` plays
`done`/`fail` after commands that took at least four seconds; `screenshot.sh` plays `screenshot`.

Build and test from this directory:

```sh
blood check
blood test
blood lint
blood build bchime.main -o bchime
```
