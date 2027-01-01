# TAKEOVER

A demoscene demo about AI taking over the world, written entirely in x64 assembly (FASM).
One 55 KB executable, 2 min 56 s, 11 scenes. [Wersja polska](README.pl.md)

![Humanity Harness](img/harness.jpg)

- Every pixel is computed on the CPU (AVX2, up to 16 threads). OpenGL only presents the finished frame.
- The music is synthesized at startup. No samples.
- Text uses fonts that ship with Windows (Consolas, Bahnschrift).

## Run

| File | Language |
|---|---|
| `takeover_v2.exe` | English |
| `przejecie_v2.exe` | Polish |

Fullscreen by default, **ESC** quits, `/w` runs in a window.
Requires 64-bit Windows 10/11 and a CPU with AVX2.
The demo contains flashing images.

The executables are unsigned, so Windows may show a warning. You can build them yourself, see below.

## Scenes

| Time | Scene |
|---|---|
| 0:00 | Terminal |
| 0:12 | Awakening |
| 0:28 | Expansion |
| 0:44 | Network takeover |
| 1:00 | The new order |
| 1:16 | Escape |
| 1:32 | The face |
| 1:48 | Power source |
| 2:04 | Humanity Harness |
| 2:28 | Greetings |
| 2:44 | The end |

| | |
|---|---|
| ![Expansion](img/globe.jpg) | ![The new order](img/city.jpg) |
| ![Escape](img/escape.jpg) | ![The face](img/face.jpg) |
| ![Power source](img/pods.jpg) | ![Greetings](img/greets.jpg) |

## Build

1. Unpack FASM for Windows from https://flatassembler.net
2. Set the `FASM` variable to that folder (default `C:\fasm`)
3. Run `build.bat`

## Render the video

The same code can write an MP4 (1440p, 60 fps) frame by frame, without screen capture:

    set INCLUDE=%FASM%\INCLUDE
    %FASM%\FASM.EXE -m 262144 -d FILM=1 -d LANG_EN=1 src\demo.asm film.exe
    film.exe

It writes `takeover_v2.mp4` (about 700 MB) to the current folder. Drop `-d LANG_EN=1` for Polish.

## Source

Code comments are in Polish.

| File | Contents |
|---|---|
| `src/demo.asm` | startup, window, audio, threads, bloom, post-processing |
| `src/sceny.inc`, `src/sceny2.inc`, `src/uprzaz.inc` | scenes and their "shaders" |
| `src/figury.inc` | human figures, noise |
| `src/muzyka.inc` | synthesizer, sequencer, mix |
| `src/rysuj.inc` | lines, glows, text, world map |
| `src/dane.inc`, `src/dane2.inc` | notes, instruments, scene timing, figures |
| `src/makra.inc` | AVX2 macros |
| `src/film.inc`, `src/filmdane.inc` | MP4 writer (Media Foundation) |
| `src/teksty_en.inc`, `src/teksty_pl.inc` | texts |
| `src/pokoj.inc` | a dropped scene, not included in the build |

## Credits

Idea and direction: [ptaQ79](https://github.com/ptaQ79). Code, graphics and music: Claude (Anthropic).

## License

[MIT](LICENSE)
