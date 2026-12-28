# bamp

A small, retro terminal music player for local files, written in Blood. It is
modelled on [cliamp](https://github.com/bjarneo/cliamp)'s player screen, without
the streaming services, radio or plugin machinery: point it at folders or
audio files and plays them natively through ALSA, streaming FLAC frames from
disk with the bundled flac package.

```sh
blood build -o bamp
./bamp "/mnt/nvme/music/Jeremy Soule/Oblivion/"
./bamp --auto-play DreamPeace/
./bamp                       # scans the current folder
./bamp --list DreamPeace/    # print the scanned queue and exit
```

## Requirements

- [Blood](https://github.com/anomalyco/blood) with Clang 16+ to build
- `libasound` (ALSA) at build and run time; set `BAMP_ALSA_DEVICE` to pick a
  non-default PCM device (for example `null` for a silent smoke test)

## Options

```
-a, --auto-play      start playing as soon as bamp opens
    --shuffle        start with shuffle on
    --repeat MODE    repeat mode: off, all, one (default: off)
    --volume N       starting volume, 0-100 (default: 80)
    --list           print the scanned tracks and exit
-h, --help           show help
-v, --version        show the version
```

## Keys

| Key | Action |
| --- | --- |
| `Space` | play / pause (starts the selected track when stopped) |
| `Enter` | play the selected track |
| `j` `k` / `Up` `Down` | move through the playlist |
| `g` `G` / `Home` `End` / `PgUp` `PgDn` | first / last, one page |
| `>` `.` / `<` `,` | next / previous track (previous restarts after 3 s) |
| `Left` `Right` | seek -/+ 5 s (`Shift` for 30 s) |
| `+` `-` | volume up / down by 5% |
| `m` or `\` | mute / unmute |
| `s` | stop |
| `z` | toggle shuffle |
| `r` | cycle repeat: off → all → one |
| `/` | filter the playlist (`Enter` applies, `Esc` clears) |
| `?` | help overlay |
| `q` or `Ctrl+C` | quit and stop playback |

## What it does

- Recursively scans the given folders (or files) for local audio: `.flac`,
  `.mp3`, `.m4a`, `.m4b`, `.aac`, `.ogg`, `.opus`, `.wav`, `.wma`, `.ape`,
  `.alac`. Hidden files and folders are skipped. Each folder's files are sorted
  naturally and case-insensitively (`Track 2` before `Track 10`), and arguments
  keep their order.
- Reads tags directly from file headers while scanning: FLAC streaminfo and
  Vorbis comments (title, artist, album, year, track number, duration, sample
  rate), Vorbis comments in OGG/Opus, and ID3v2.3/v2.4 text frames in MP3.
  Missing titles and track numbers fall back to the filename.
- Shows a cliamp-style now-playing header with album/format/time, a live
  spectrum bar visualizer driven by the playing audio, a progress bar, a
  scrollable playlist with filter, and a sidebar with source, volume, shuffle,
  repeat and the upcoming queue.
- Streams FLAC frames from disk through an incremental decoder and feeds a
  non-blocking ALSA PCM sink from the UI loop; only the current metadata, read
  window and decoded frame stay in memory, not the whole file or PCM buffer.
  Pause, seek (by rewinding and discarding until the target frame), stop and
  volume are applied in-process without a subprocess or IPC socket.
- When a track ends it advances according to shuffle and repeat. With repeat
  off it stops after the last track.
- Cleans terminal hazards out of tag text before drawing it.

## Layout

- `track.blood` — scanning, natural sort, FLAC/OGG/ID3 tag and duration parsing
- `player.blood` — pure playback state machine (queue order, shuffle, repeat,
  seek, volume, metadata updates) returning `Effect` values
- `engine.blood` — whole-buffer FLAC helpers, gain and WAV utilities
- `flac/` — bundled `pkg/flac` plus `filedecoder.blood` incremental streaming API
- `alsa.blood` / `alsa_shim.c` — ALSA PCM output (16/24-bit, non-blocking)
- `native.blood` — in-process player state, frame pump and event queue
- `ui.blood` — key handling, palettes, and painting into a `terminal.Grid`
- `main.blood` — CLI parsing, the `pkg/tui` + `terminal` event loop, wiring
- `*_tests.blood` — headless tests for all of the above

## Test

```sh
blood test
blood check
blood lint
```
