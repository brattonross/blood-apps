# battune

Attunement: a Blood daemon and CLI that reads what you are doing (active window, music,
time of day, manual mood wheel) and writes a small state that drives:

- **Ink Field wallpaper** — a still DreamPeace-style soft-focus scene rendered as an SVG/PNG
  at 3440x1440 with `rsvg-convert`: blurred gradient sky, one defocused sun with halo and
  streak, a wide horizon glow, seeded drifting-bokeh discs (a few hexagonal), a soft wash,
  vignette and grain. Each look (Tryptophan, Space Oyster, Snow Day, Sky Gods, Pond Skimmer,
  Dawn Shifter, Beautiful Day) follows context, mood and, while Dreampeace is playing, the
  album; the same look is animated by `bwall`.
- **Circadian sky drift** — solar elevation from `lat`/`lon` in `~/.config/theme/daylight.json`
  adds a slow, quantized offset: warm golden-hour shift near sunrise/sunset, cooler dimmer
  night, neutral crisp daylight. Sky buckets are coarse enough that theme re-renders only
  happen every ~10 minutes during transitions, and not at all at steady midday/night.
- **Mood-modulated theme** — `theme-engine.py` applies the same state to the active palette
  (warmth, saturation, lightness, accent shift) while preserving contrast floors and the
  light/dark mode you chose. The palette leans rich and vivid: general warm stone,
  deep-work emerald, build golden amber, listening orchid, browsing sage, gaming vermilion,
  night indigo and idle sea-glass. Manual moods steer the accent while keeping context
  influence: calm → sage green, focused → emerald green, restless → acid lime, low → muted
  clay, lit → golden amber; auto follows the active context hue. Ground
  and surface get a subtle tint from the accent, sky drift nudges warmth/coolness slightly
  through the day, and album-art tinting stays a light accent/surface kiss.
- **Steady context transitions** — focus changes do not immediately rewrite the theme. Deep
  work accumulates 45 seconds of cumulative code/terminal credit before it is entered, and
  once there it survives quick browser or desktop detours (35 seconds away from deep work,
  90 seconds to idle/night). Build activates after 4 seconds, gaming after 6 seconds, and
  the Steam client itself is treated as a normal app rather than a game. On daemon restart,
  the existing context from `attunement.json` seeds the state machine so the theme does not
  flicker back to general.
- **Ink & Ember sound** — `bsound` reads `sound_gain`, `sound_transpose`, and `sound_muted`
  from the same state; cues keep a steady gain across contexts and media instead of ducking.
- **Album-art accent tinting** — while an MPRIS player is playing, the daemon reads the
  track metadata, runs `~/.config/hypr/scripts/media-tint.py` to extract a usable dominant
  colour from the album art (local files, cached remote art, or a stable title-based
  fallback), and records `media_active`, `media_color`, `media_title`, `media_artist` and
  `media_album` in the Attunement state. The album lets the Ink Field switch to the matching
  DreamPeace look when Dreampeace plays. `theme-engine.py` blends that tint into the background, surface
  and accent while keeping every contrast floor intact; the tint fades back when playback
  stops or pauses. Colour results are cached in `~/.cache/attunement/art-colors.json`.

## Commands

```sh
battune daemon
battune apply
battune status
battune set auto|calm|focused|restless|low|lit
battune on | off
battune moods
```

State lives in `~/.config/theme/attunement.json` (including solar sky drift and media
tint fields); the manual mood in
`~/.config/theme/attunement-mood`; enable/disable in `~/.config/theme/attunement-enabled`.
The generated wallpaper is `~/Pictures/wallpapers/attunement/inkfield.png`.
When `bwall.service` is running, its animated DreamPeace layer reads the same
palette and Attunement state and renders over the static PNG (which remains as
a fallback if the animated layer is stopped).

`SUPER + SHIFT + O` opens the fuzzel mood wheel (`~/.config/hypr/scripts/attune-mood.sh`).
`SUPER + SHIFT + F` toggles reduced motion (`~/.config/hypr/scripts/reduced-motion.sh`):
it pauses Hyprland animations and freezes the Ink Field, while keeping layout and theme
reactive. The daemon debounces rapid context changes and re-renders on mood, context,
theme, mode and track-tint changes.

## Setup

Installed as `~/.local/bin/battune` with `battune.service` started from
`~/.config/hypr/hyprland.lua` after Hyprland imports its environment into systemd.
`theme-engine.py reapply --no-wallpaper` is the bridge; normal theme switches keep the
Attunement overlay while `battune off` restores the base theme and wallpaper.

Build and test from this directory:

```sh
blood check
blood test
blood lint
blood build battune.main -o battune
```
