# binkfield

Animated liquid Ink Field wallpaper: a Blood process driving a direct Wayland
layer-shell background surface with a GLES 3 fragment shader through EGL.

The shader domain-warps a small fBm field into slow liquid contours, caustic
veins, a soft pool, and a flowing sheen. Palette and Attunement state come from
`~/.config/theme/palette.json` and `~/.config/theme/attunement.json`; colour
changes ease over about a second, and mode/context/mood changes from `battune`
flow through without restarting the surface.

## Reactive details

- **Pointer ripples** — the surface samples Hyprland's cursor position every
  frame over the command socket; mouse movement injects a short burst of ripple
  energy that locally warps the ink and adds a faint expanding ring, then decays
  quickly. A still cursor leaves the field completely calm, and reduced motion
  drops pointer effects entirely.
- **Sound ripples** — `bchime` writes the last cue to `~/.cache/bchime/last`;
  `binkfield` reads new events and expands a ring from the field, weighted by
  cue importance (`success`/`commit` strongest, workspace/window cues smallest).
  Each pulse picks a fresh random point in the field (14–86% of the surface),
  so repeated cues never stack on the same spot.
- **Reduced motion** — when `~/.config/theme/reduced-motion` is `on` (toggled by
  `SUPER + SHIFT + F`), the surface stops its clock, drops pointer caustics and
  ripples, and only redraws when palette or Attunement state changes. CPU drops
  to essentially zero while frozen.
- **Zen drift and steady states** — the field runs slow, broad, low-contrast
  ink flows with a soft caustic veil instead of bright racing contours. Its
  noise seed is locked for the surface session (and Battune seeds the field by
  day rather than by context), so context/mood/theme changes only ease colour,
  energy and pulse; they do not reshuffle the simulation.

## Performance

- Direct Wayland + `wl_egl_window` + EGL; no GTK, no toolkit swap path.
- Animation is rendered into a 1024-pixel-wide FBO and upscaled by the GPU.
- 24 fps via `poll` timing in the C shim; steady-state cost measured at
  0.5% of one CPU core and ~30 MB PSS, with a tiny GPU fragment workload.
- The static `inkfield.png` from `battune` stays underneath as a fallback.

## Commands

```sh
binkfield            run the background surface (systemd service starts it)
binkfield --print    print the current colours, energy, pulse and seed
binkfield --version
```

`binkfield.service` is `~/.config/systemd/user/binkfield.service` and is started
from `~/.config/hypr/hyprland.lua` alongside `bchime` and `battune`.

Build and test from this directory:

```sh
blood check
blood test
blood lint
blood build binkfield.main -o binkfield
```
