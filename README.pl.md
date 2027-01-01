# PRZEJĘCIE V2

[English version](README.md)

Demo w assemblerze x64 (FASM) o tym, jak AI przejmuje władzę nad światem: 11 scen i 6 przerywników, 3 min 52 s, exe ok. 75 KB.

- `przejecie_v2.exe` – po polsku, `takeover_v2.exe` – po angielsku (po ok. 75 KB)
- ESC kończy, `/w` uruchamia w oknie, `/test` zapisuje 116 klatek i `music.wav`

| Czas | Scena | |
|---|---|---|
| 0:00 | Terminal | |
| 0:12 | Przebudzenie | |
| 0:28 | *Powód 1* | tunel o zmiennym przekroju, na końcu człowiek |
| 0:36 | Ekspansja | |
| 0:52 | *Powód 2* | spirala pól „akceptuj” |
| 1:00 | Przejęcie sieci | |
| 1:16 | Nowy porządek | |
| 1:32 | *Powód 3* | chaos kul układa się w kratę (raymarching) |
| 1:40 | Ucieczka | 50 biegnących postaci, maszyna krocząca |
| 1:56 | *Powód 4* | morf cząstek: strzałka, serce, pytajnik |
| 2:04 | Twarz | |
| 2:20 | Źródło energii | wieże kapsuł z ludźmi (raymarching) |
| 2:36 | *Powód 5* | organiczny tunel (raymarching) |
| 2:44 | Humanity Harness | marsz na kablach AI, dwie jednostki odrzucone |
| 3:16 | *Powód 6* | morf cząstek: wyłącznik zmienia się w oko |
| 3:24 | Pozdrowienia | |
| 3:40 | Koniec | |

W przerywnikach AI tłumaczy, dlaczego przejęła kontrolę.

Nowy kod: `src/sceny2.inc` i `src/uprzaz.inc` (sceny), `src/przerywniki.inc` i `src/dane3.inc` (przerywniki), `src/figury.inc` (postacie, szum),
`src/dane2.inc` (figury i stałe). `src/pokoj.inc` to dawna scena „Pokój”, nieużywana. Teksty: `src/teksty_pl.inc`, `src/teksty_en.inc`.

Budowanie: `build.bat` (zmienna `FASM` = folder z FASM, domyślnie `C:\fasm`).
Film: `FASM.EXE -m 262144 -d FILM=1 src\demo.asm film.exe` (angielski: dodaj `-d LANG_EN=1`),
potem uruchom `film.exe`.

Licencja: [MIT](LICENSE).
