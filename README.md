# pamuso

pamuso is a C library meant to read and write osu! maps in the [`.osu` file format](https://osu.ppy.sh/wiki/en/Client/File_formats/osu_(file_format)).

**Status:** v1.1 out!!!!! I'm pround to announce that lib feature complite, and yes reader and writer are slopped because i'm lazy, i will de-sloppify it at some point.

## Features

- [x] Reading `.osu` files
- [x] Writing `.osu` files
- [x] Format version line
- [x] `[General]`: audio file, game mode and other map-wide options
- [x] `[Editor]`: saved editor settings
- [x] `[Metadata]`: song title, artist, beatmap creator, difficulty name, source, search tags, beatmap IDs
- [x] `[Difficulty]`: gameplay difficulty settings
- [x] *`[Events]`: backgrounds, videos, breaks, storyboards
- [x] `[TimingPoints]`: tempo, slider velocity, default sounds
- [x] `[Colours]`: combo and slider colours
- [x] `[HitObjects]`: circles, sliders, spinners, holds

\*Partial, no storyboard

## Requirements

- CMake 3.31 or later
- A C compiler with C23 support
- A Big Brain to understands the name i wrote

## Build and test

```sh
git clone https://github.com/nisico3/pamuso.git
cd pamuso
chmod +x pamuso_build_test.sh
./pamuso_build_test.sh
```

Tests are built by default when pamuso is the top-level project.

## Public headers

All the public headers are in the folder `include/pamuso`, only `include/` is meant to be added as include folder.

## License

[MIT](LICENSE). Copyright (c) 2026 Nicolo' Sireti.
