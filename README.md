# pamuso

pamuso is a C library meant to read and write osu! maps in the [`.osu` file format](https://osu.ppy.sh/wiki/en/Client/File_formats/osu_(file_format)).

**Status:** in development, not ready yet.

## Features

| Feature | Status | Notes |
|---|---|---|
| Reading `.osu` files | Missing | |
| Writing `.osu` files | Missing | |
| Format version line | Missing | |
| `[General]`: audio file, game mode and other map-wide options | Missing | |
| `[Editor]`: saved editor settings | Missing | |
| `[Metadata]`: title, artist, creator and so on | Missing | |
| `[Difficulty]`: gameplay difficulty settings | Missing | |
| `[Events]`: backgrounds, videos, breaks, storyboards | Missing | |
| `[TimingPoints]`: tempo, slider speed, default sounds | Missing | |
| `[Colours]`: combo and slider colours | Missing | |
| `[HitObjects]`: circles, sliders, spinners, holds | Present | Data types and flag helpers |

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
