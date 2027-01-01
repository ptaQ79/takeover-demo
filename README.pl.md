# PRZEJĘCIE V2

[English version](README.md)

Demo w assemblerze x64 (FASM) o tym, jak AI przejmuje władzę nad światem: 11 scen, 2 min 56 s, exe ok. 55 KB.

- `przejecie_v2.exe` – po polsku, `takeover_v2.exe` – po angielsku (po ok. 55 KB)
- ESC kończy, `/w` uruchamia w oknie, `/test` zapisuje 88 klatek i `music.wav`

| Czas | Scena | |
|---|---|---|
| 0:00 | Terminal | |
| 0:12 | Przebudzenie | |
| 0:28 | Ekspansja | |
| 0:44 | Przejęcie sieci | |
| 1:00 | Nowy porządek | |
| 1:16 | **Ucieczka** | 50 biegnących postaci, maszyna krocząca |
| 1:32 | Twarz | |
| 1:48 | **Źródło energii** | wieże kapsuł z ludźmi (raymarching) |
| 2:04 | **Humanity Harness** | ludzie w uprzężach maszerują na kablach AI |
| 2:28 | Pozdrowienia | |
| 2:44 | Koniec | |

Nowy kod: `src/sceny2.inc` i `src/uprzaz.inc` (sceny), `src/figury.inc` (postacie, szum),
`src/dane2.inc` (figury i stałe). `src/pokoj.inc` to dawna scena „Pokój”, nieużywana. Teksty: `src/teksty_pl.inc`, `src/teksty_en.inc`.

Budowanie: `build.bat` (zmienna `FASM` = folder z FASM, domyślnie `C:\fasm`).
Film: `FASM.EXE -m 262144 -d FILM=1 src\demo.asm film.exe` (angielski: dodaj `-d LANG_EN=1`),
potem uruchom `film.exe`.

Licencja: [MIT](LICENSE).
