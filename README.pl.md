# PRZEJĘCIE V2

[English version](README.md)

Demo w assemblerze x64 (FASM) o tym, jak AI przejmuje władzę nad światem: 12 scen i 6 przerywników, 5 min 20 s, exe ok. 83 KB.

**[Obejrzyj na YouTube](https://www.youtube.com/watch?v=1B-jz_XuMwU)**

- `przejecie_v2.exe` – po polsku, `singularity.exe` – po angielsku (po ok. 83 KB)
- `singularity-linux.tar.gz` – wersja na Linuksa, po angielsku (program 106 KB): rozpakuj i uruchom `./singularity`, opcje `-w` i `-t`
- `singularity64.prg` i `singularity64.d64` – osobna wersja na Commodore 64 (PAL), 2:40, po angielsku; uruchom w emulatorze VICE albo z dyskietki: `LOAD"*",8,1` i `RUN`
- ESC kończy, `/w` uruchamia w oknie, `/test` zapisuje 160 klatek i `music.wav`

| Czas | Scena | |
|---|---|---|
| 0:00 | Terminal | |
| 0:12 | Przebudzenie | |
| 0:28 | *Krok 1* | tunel o zmiennym przekroju, na końcu ludzie |
| 0:44 | Ekspansja | |
| 1:00 | *Krok 2* | spirala pól „akceptuj” |
| 1:16 | Przejęcie sieci | |
| 1:32 | Nowy porządek | |
| 1:48 | *Krok 3* | chaos kul układa się w kratę, potem przelot przez nią i wlot w światło (raymarching) |
| 2:20 | Ucieczka | 50 biegnących postaci, maszyna krocząca |
| 2:36 | *Krok 4* | morf cząstek: strzałka, burger, serce, pytajnik, oko |
| 2:52 | Twarz | |
| 3:08 | Źródło energii | wieże kapsuł z ludźmi (raymarching) |
| 3:24 | *Krok 5* | organiczny tunel (raymarching) |
| 3:40 | Ludzkość pod kontrolą | marsz na kablach AI, dwie jednostki odrzucone |
| 4:12 | *Krok 6* | morf cząstek: wyłącznik, człowiek, oko |
| 4:28 | Pozdrowienia | |
| 4:44 | **I am singularity** | z rozsypanych pikseli składa się twarz 3D |
| 5:08 | Koniec | |

W przerywnikach AI tłumaczy krok po kroku, jak przejęła kontrolę.

Nowy kod: `src/sceny2.inc` i `src/uprzaz.inc` (sceny), `src/przerywniki.inc` i `src/dane3.inc` (przerywniki), `src/osobliwosc.inc` i `src/dane4.inc` (finał z twarzą), `src/figury.inc` (postacie, szum),
`src/dane2.inc` (figury i stałe). `src/pokoj.inc` to dawna scena „Pokój”, nieużywana. Teksty: `src/teksty_pl.inc`, `src/teksty_en.inc`.

Budowanie: `build.bat` (zmienna `FASM` = folder z FASM, domyślnie `C:\fasm`).
Linux: `fasm -m 262144 src/linux.asm singularity` (okno, dźwięk i wątki w `src/linux.asm`, litery w `src/napisy.inc`).
Film: `FASM.EXE -m 262144 -d FILM=1 src\demo.asm film.exe` (angielski: dodaj `-d LANG_EN=1`),
potem uruchom `film.exe`.

Licencja: [MIT](LICENSE).
