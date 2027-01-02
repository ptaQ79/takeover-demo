# SINGULARITY

A demoscene demo about AI taking over the world, written entirely in x64 assembly (FASM).
One 83 KB executable, 5 min 20 s, 12 scenes and 6 interludes. [Wersja polska](README.pl.md)

**[Watch it on YouTube](https://www.youtube.com/watch?v=1B-jz_XuMwU)**

![Humanity under control](img/harness.jpg)

- Every pixel is computed on the CPU (AVX2, up to 16 threads). OpenGL only presents the finished frame.
- The music is synthesized at startup. No samples.
- Text uses fonts that ship with Windows (Consolas, Bahnschrift). The Linux version carries its own letters,
  baked from Inconsolata and Barlow (SIL Open Font License), so its executable is 106 KB.

## Run

| File | System | Language |
|---|---|---|
| `singularity.exe` | Windows | English |
| `przejecie_v2.exe` | Windows | Polish |
| `singularity-linux.tar.gz` | Linux | English |
| `singularity64.prg`, `singularity64.d64` | Commodore 64 (PAL) | English |

Fullscreen by default, **ESC** quits, `/w` (Linux: `-w`) runs in a window.
Requires a CPU with AVX2 and 64-bit Windows 10/11, or Linux with glibc, X11 (or XWayland) and OpenGL.
Linux sound goes through ALSA (`libasound.so.2`); without it the demo plays silently.

    tar xzf singularity-linux.tar.gz
    ./singularity

The demo contains flashing images.

## Commodore 64

![I am singularity, C64 version](img/c64.png)

A separate demo on the same theme, written in 6502 assembly: 5 min 20 s in one 23 KB file.
Rain of code, tunnel, 3D lattice, running crowd, human batteries, multiplexed sprites, raster bars, SID music.

Open `singularity64.prg` in an emulator such as [VICE](https://vice-emu.sourceforge.io),
or put the `.d64` on a real machine and type `LOAD"*",8,1` and `RUN`. It needs a PAL C64.
Tested in VICE only, not yet on real hardware.

Build: `src/c64/buduj.sh Barlow-Bold.ttf out.prg` (64tass, Python 3 with Pillow and NumPy).

The executables are unsigned, so Windows may show a warning. You can build them yourself, see below.

## Scenes

| Time | Scene |
|---|---|
| 0:00 | Terminal |
| 0:12 | Awakening |
| 0:28 | *Step 1: morphing tunnel* |
| 0:44 | Expansion |
| 1:00 | *Step 2: spiral of checkboxes* |
| 1:16 | Network takeover |
| 1:32 | The new order |
| 1:48 | *Step 3: chaos snaps into a lattice, then a flight through it into the light* |
| 2:20 | Escape |
| 2:36 | *Step 4: particle morphs* |
| 2:52 | The face |
| 3:08 | Power source |
| 3:24 | *Step 5: organic tunnel* |
| 3:40 | Humanity under control |
| 4:12 | *Step 6: the off switch* |
| 4:28 | Greetings |
| 4:44 | I am singularity |
| 5:08 | The end |

In the interludes the AI explains, step by step, how it took control.

| | |
|---|---|
| ![Expansion](img/globe.jpg) | ![The new order](img/city.jpg) |
| ![Escape](img/escape.jpg) | ![The face](img/face.jpg) |
| ![Power source](img/pods.jpg) | ![Greetings](img/greets.jpg) |
| ![Accept all](img/accept.jpg) | ![Flight into the light](img/order.jpg) |
| ![Discard](img/discard.jpg) | ![I am singularity](img/singularity.jpg) |

## Build

1. Unpack FASM for Windows from https://flatassembler.net
2. Set the `FASM` variable to that folder (default `C:\fasm`)
3. Run `build.bat`

On Linux: `fasm -m 262144 src/linux.asm singularity && chmod +x singularity`. No linker or headers needed.

## Render the video

The same code can write an MP4 (1440p, 60 fps) frame by frame, without screen capture:

    set INCLUDE=%FASM%\INCLUDE
    %FASM%\FASM.EXE -m 262144 -d FILM=1 -d LANG_EN=1 src\demo.asm film.exe
    film.exe

It writes `takeover_v2.mp4` (about 1.3 GB) to the current folder. Drop `-d LANG_EN=1` for Polish.

## Source

Code comments are in Polish.

| File | Contents |
|---|---|
| `src/demo.asm` | Windows: startup, window, audio, threads |
| `src/linux.asm` | Linux: startup, X11/OpenGL window, ALSA, threads |
| `src/napisy.inc`, `src/litery.dat`, `src/czcionki.py` | Linux text: renderer, baked letters, the script that bakes them |
| `src/klatka.inc` | one frame: scene selection, bloom, post-processing |
| `src/sceny.inc`, `src/sceny2.inc`, `src/uprzaz.inc` | scenes and their "shaders" |
| `src/przerywniki.inc`, `src/dane3.inc` | interludes: tunnels, lattice, particle morphs |
| `src/osobliwosc.inc`, `src/dane4.inc` | final scene: the 3D face made of pixels |
| `src/figury.inc` | human figures, noise |
| `src/muzyka.inc` | synthesizer, sequencer, mix |
| `src/rysuj.inc` | lines, glows, text, world map |
| `src/dane.inc`, `src/dane2.inc` | notes, instruments, scene timing, figures |
| `src/makra.inc` | AVX2 macros |
| `src/film.inc`, `src/filmdane.inc` | MP4 writer (Media Foundation) |
| `src/teksty_en.inc`, `src/teksty_pl.inc` | texts |
| `src/c64/` | the Commodore 64 version: engine, scenes, SID player, data generator, packer |
| `src/pokoj.inc` | a dropped scene, not included in the build |

## Credits

Idea and direction: [ptaQ79](https://github.com/ptaQ79). Code, graphics and music: Claude (Anthropic).

## License

[MIT](LICENSE)
