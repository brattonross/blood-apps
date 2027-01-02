# bwall

Reactive layer-shell wallpaper for DreamPeace Ink Field and the Dungeon Cathedral:
a Blood process driving a direct Wayland background surface with a GLES 3
fragment shader through EGL.

The field is a soft-focus photograph of light: one defocused sun with a slow
breathing halo, a wide blurred horizon, a low-contrast fBm colour wash, drifting
bokeh discs (a few hexagonal), film grain and a gentle vignette. There are no
hard contours, rings or caustic line fields. Each of the seven DreamPeace albums
is a look with its own palette and composition, and the look follows what you
are doing:

| Look | Palette / scene | Chosen by |
|---|---|---|
| `tryptophan` | warm light purple, low amber sun | listening, DreamPeace default, low mood |
| `space-oyster` | lavender / pale blue, dense bokeh | calm mood |
| `snow-day` | blue-white grey, white horizon, high sun | deep work |
| `sky-gods` | amber / coral with faint light veins | build |
| `pond-skimmer` | teal with soft hexagonal bokeh | browsing / general |
| `dawn-shifter` | indigo-dark top, ember horizon | night / idle |
| `beautiful-day` | aqua-to-coral, bright low sun | gaming, lit mood |

When MPRIS reports the artist as Dreampeace, the look switches to that album
(`tryptophan`, `space-oyster`, `snow-day`, `sky-gods`, `pond-skimmer`,
`dawn-shifter`, `beautiful-day`); `harmonic-dharma` maps to `space-oyster`.
With Attunement disabled the field falls back to the `theme` look derived from
`palette.json`. Looks cross-ease slowly (about 15–20 s), and selected mode,
context, mood and track changes flow through without restarting the surface.

## Reactive details

- **Audio is slow light** — a background thread listens to the default
  PipeWire/PulseAudio sink monitor. Audio no longer mainly speeds the pattern:
  low frequencies widen the sun halo, high frequencies lift bokeh brightness,
  and overall level nudges flow speed by at most 4 %, all eased over seconds.
  Set `BWALL_AUDIO=0` to disable it or `BWALL_AUDIO_SOURCE=name` to
  capture a different source or microphone.
- **Calm pointer** — mouse movement is deliberately ignored: the Ink Field has
  no cursor glow, trail, or ripple, so the zen field stays quiet under the
  pointer.
- **Breath pulses** — `bsound` cues do not touch the field; `bwall` ignores
  `~/.cache/bsound/last`. Event pulses from `~/.cache/bperimeter/pulse`
  (notification perimeter) and `~/.cache/bscene/pulse` (task completion) no
  longer draw rings: each fades in a soft bokeh disc and a wide bloom breath at
  a fresh random point (14–86 % of the surface) and lets it drift upward for
  about 16 s, so repeated events never stack on the same spot.
- **Reduced motion** — when `~/.config/theme/reduced-motion` is `on` (toggled by
  `SUPER + SHIFT + F`), the surface stops its clock, drops pulses and bokeh
  drift, and only redraws when palette or Attunement state changes. The frozen
  frame is a still DreamPeace cover: soft gradient, sun, horizon, grain. CPU
  drops to essentially zero while frozen.
- **Steady seed** — the noise seed is locked for the surface session (and
  Battune seeds the field by day rather than by context), so context, mood and
  theme changes only ease colour, light and bokeh; they do not reshuffle the
  simulation.

## Reactive scene layer

In addition to palette, Attunement and audio, `bwall` reads
`~/.cache/bscene/state` and `~/.cache/bscene/pulse`:

- `tempo` scales the Ink Field flow speed (context, mood, task heat, idle).
- `heat` adds a warm amber kiln wash low in the field while tasks run.
- `horizon` lifts the sun halo and horizon glow as the next agenda event approaches.
- `pressure` adds subtle amber tension from thermal, disk, memory, battery or load thresholds.
- `idle` slows and dims the field when you have been away from pointer/focus activity.
- `pulse` blooms one soft bokeh breath when a task finishes (success 0.72, failure 0.95).

Weather layers are softened too: overcast and drizzle become slow haze veils,
snow drifts as layered soft-focus flakes with depth, wind sway and gentle
bokeh, and storms are a dense veil with a slow shimmer instead of streaks or
flashes.

All values ease slowly at different rates and are clamped inside the shim; see
[`../bscene`](../bscene) for the producer and its state files.

## Performance

- Direct Wayland + `wl_egl_window` + EGL; no GTK, no toolkit swap path.
- Animation is rendered into a 1024-pixel-wide FBO and upscaled by the GPU.
- Frames are paced by Wayland frame callbacks, following the output's refresh
  rate; steady-state cost measured at about 4 % of one CPU core and ~100 MB PSS
  (NVIDIA GL driver allocations included), with a small GPU fragment workload.
- The static `inkfield.png` from `battune` stays underneath as a fallback and
  renders the same look as a still SVG scene.

## Commands

```sh
bwall            run the background surface (systemd service starts it)
bwall --print    print the current colours, energy, pulse, seed and look
bwall --version
```

`bwall.service` is `~/.config/systemd/user/bwall.service` and is started
from `~/.config/hypr/hyprland.lua` alongside `bsound` and `battune`.

Build and test from this directory:

```sh
blood check
blood test
blood lint
blood build bwall.main -o bwall
```

## Cathedral reactive layer

When the palette is `dungeon`, the blit shader draws the cathedral texture with
`bscene` reactions: localized per-cell candle/brazier flicker, cold deep-work
and warm gaming/listening grades, pressure/low-battery crimson heartbeat edge,
idle upper-corner dimming and thickened floor mist, active-window darkening and
warm rim light, ember bursts on pulse events, a crimson rose blood moon when
`~/.cache/bscene/bloodmoon` is on, and sleep dim/wake pulse from
`~/.cache/ritual/suspended`. `~/.config/ritual/profile` scales effect intensity
(`calm` 0.35, `dungeon` 1.0, `full-ritual` 1.25), and reduced-motion freezes the
shader and drops pulses.
