# blood-apps

Personal Blood applications for the desktop, audio and Discord workflows.

| App | Description |
|---|---|
| [`bamp`](bamp/) | Retro terminal music player with native ALSA output and streaming FLAC decoding |
| [`battune`](battune/) | Mood-aware theme, generative Ink Field wallpaper and Attunement state daemon |
| [`bchime`](bchime/) | Ink & Ember procedural desktop sound cues daemon and CLI |
| [`binkfield`](binkfield/) | Animated liquid Ink Field layer-shell wallpaper |
| [`bbot`](bbot/) | Discord gateway v10 bot with worker-pool command dispatch |
| [`bcava`](bcava/) | PipeWire/PulseAudio monitor spectrum visualizer |
| [`bplay`](bplay/) | Native ALSA FLAC playback and decode-to-WAV CLI |
| [`bscarlett`](bscarlett/) | Rootless Focusrite Scarlett mixer control through ALSA |
| [`bsh`](bsh/) | Fast interactive shell with raw-mode line editing, job control and fish history import |
| [`bshell`](bshell/) | Wayland layer-shell desktop bar and panels built on GTK4 |

## Build and test

Each app is a standalone Blood package. From an app directory:

```sh
blood check
blood test
blood build -o <binary>
```

The current toolchain is Blood 0.0.25 with Clang 16+. Desktop builds need the
system libraries named in each app's `package.blood` (ALSA, PulseAudio,
Wayland/EGL for `binkfield`, and GTK4 layer shell and Vulkan for `bshell`).

`bbot` takes its Discord token from the `DISCORD_TOKEN` environment variable.
Local `.envrc` files are ignored and are never committed.
