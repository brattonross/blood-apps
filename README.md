# bamp

A small, retro terminal music player for local files, written in Blood. It is
modelled on [cliamp](https://github.com/bjarneo/cliamp)'s player screen, without
the streaming services, radio or plugin machinery: point it at folders or
audio files and it plays them through `mpv`.

```sh
blood build -o bamp
./bamp "/mnt/nvme/music/Jeremy Soule/Oblivion/"
./bamp --auto-play DreamPeace/
./bamp                       # scans the current folder
./bamp --list DreamPeace/    # print the scanned queue and exit
```

## Requirements

- [Blood](https://github.com/anomalyco/blood) with Clang 16+ to build
- `mpv` on `PATH` for audio playback (`libmpv` is not linked; bamp drives the
  `mpv` binary over its JSON IPC socket with `--no-config`)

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
| `q` or `Ctrl+C` | quit and stop `mpv` |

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
- Shows a cliamp-style now-playing header with album/format/time, an animated
  bar visualizer, a progress bar, a scrollable playlist with filter, and a
  sidebar with source, volume, shuffle, repeat and the upcoming queue.
- Controls one persistent `mpv` process over a Unix socket in
  `$XDG_RUNTIME_DIR` (or `/tmp`): `loadfile`, pause/resume, stop, seek, volume,
  and observed `time-pos` / `duration` / metadata / end-of-file events.
- When a track ends it advances according to shuffle and repeat. With repeat
  off it stops after the last track.
- Cleans terminal hazards out of tag text before drawing it.

## Layout

- `track.blood` — scanning, natural sort, FLAC/OGG/ID3 tag and duration parsing
- `player.blood` — pure playback state machine (queue order, shuffle, repeat,
  seek, volume, metadata updates) returning `Effect` values
- `mpv.blood` — mpv process lifecycle, JSON IPC commands and event parsing
- `ui.blood` — key handling, palettes, and painting into a `terminal.Grid`
- `main.blood` — CLI parsing, the `pkg/tui` + `terminal` event loop, wiring
- `*_tests.blood` — headless tests for all of the above

## Test

```sh
blood test
blood check
blood lint
```
