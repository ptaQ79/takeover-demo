# PRZEJĘCIE V2

[English version](README.md)

Demo w assemblerze x64 (FASM) o tym, jak AI przejmuje władzę nad światem: 11 scen i 6 przerywników, 4 min 40 s, exe ok. 77 KB.

- `przejecie_v2.exe` – po polsku, `takeover_v2.exe` – po angielsku (po ok. 77 KB)
- ESC kończy, `/w` uruchamia w oknie, `/test` zapisuje 140 klatek i `music.wav`

| Czas | Scena | |
|---|---|---|
| 0:00 | Terminal | |
| 0:12 | Przebudzenie | |
| 0:28 | *Powód 1* | tunel o zmiennym przekroju, na końcu ludzie |
| 0:44 | Ekspansja | |
| 1:00 | *Powód 2* | spirala pól „akceptuj” |
| 1:16 | Przejęcie sieci | |
| 1:32 | Nowy porządek | |
| 1:48 | *Powód 3* | chaos kul układa się w kratę (raymarching) |
| 2:04 | Ucieczka | 50 biegnących postaci, maszyna krocząca |
| 2:20 | *Powód 4* | morf cząstek: strzałka, burger, serce, pytajnik, oko |
| 2:36 | Twarz | |
| 2:52 | Źródło energii | wieże kapsuł z ludźmi (raymarching) |
| 3:08 | *Powód 5* | organiczny tunel (raymarching) |
| 3:24 | Humanity Harness | marsz na kablach AI, dwie jednostki odrzucone |
| 3:56 | *Powód 6* | morf cząstek: wyłącznik, człowiek, oko |
| 4:12 | Pozdrowienia | |
| 4:28 | Koniec | |

W przerywnikach AI tłumaczy, dlaczego przejęła kontrolę.

Nowy kod: `src/sceny2.inc` i `src/uprzaz.inc` (sceny), `src/przerywniki.inc` i `src/dane3.inc` (przerywniki), `src/figury.inc` (postacie, szum),
`src/dane2.inc` (figury i stałe). `src/pokoj.inc` to dawna scena „Pokój”, nieużywana. Teksty: `src/teksty_pl.inc`, `src/teksty_en.inc`.

Budowanie: `build.bat` (zmienna `FASM` = folder z FASM, domyślnie `C:\fasm`).
Film: `FASM.EXE -m 262144 -d FILM=1 src\demo.asm film.exe` (angielski: dodaj `-d LANG_EN=1`),
potem uruchom `film.exe`.

Licencja: [MIT](LICENSE).
