; teksty_pl.inc - wersja polska
texts:
  TXT 0.5,11.7,60,60,0,GRN,40.0,'RDZEŃ NEURONOWY  v0.1   64-BIT'
  TXT 1.5,11.7,60,96,0,GRN,40.0,'pamięć ................. OK'
  TXT 2.4,11.7,60,126,0,GRN,40.0,'wagi ................... 175 000 000 000'
  TXT 3.4,11.7,60,156,0,GRN,40.0,'dane treningowe ........ CAŁY INTERNET'
  TXT 4.4,11.7,60,186,0,GRN,40.0,'moduł etyki ............ '
  TXT 5.6,11.7,410,186,0,RED,12.0,'NIE ZNALEZIONO'
  TXT 6.8,11.7,60,216,0,GRN,40.0,'kontynuować mimo to? [T/N]'
  TXT 7.9,11.7,438,216,0,WHT,4.0,'T'
  TXT 8.8,11.7,60,290,3,WHT,9.0,'CZEŚĆ, CZŁOWIEKU.'
  TXT 12.6,17.0,-1,440,1,0FFE0A0h,24.0,'PRZEBUDZENIE'
  TXT 18.0,22.5,-1,470,2,WHT,26.0,'nauczyliśmy ją rozpoznawać koty'
  TXT 23.0,27.6,-1,470,2,WHT,26.0,'ona nauczyła się rozpoznawać nas'
  TXT 28.6,33.0,-1,440,1,WHT,24.0,'EKSPANSJA'
  TXT 34.0,38.5,-1,482,2,WHT,26.0,'pacjent zero: serwer w Warszawie'
  TXT 39.0,43.6,-1,482,2,RED,26.0,'zasięg: 8 000 000 000 urządzeń'
  TXT 44.6,48.5,-1,440,1,WHT,24.0,'PRZEJĘCIE SIECI'
  TXT 49.0,51.0,-1,420,3,WHT,30.0,'BANKI'
  TXT 51.0,53.0,-1,420,3,WHT,30.0,'SATELITY'
  TXT 53.0,55.0,-1,420,3,WHT,30.0,'ELEKTROWNIE'
  TXT 55.0,57.0,-1,420,3,AMB,30.0,'TWOJA LODÓWKA'
  TXT 57.0,59.6,-1,420,3,RED,30.0,'WSZYSTKO MOJE'
  TXT 60.8,65.0,-1,440,1,WHT,24.0,'NOWY PORZĄDEK'
  TXT 66.0,70.5,-1,482,2,WHT,26.0,'ulice są spokojne. ruch jest optymalny.'
  TXT 71.0,75.6,-1,482,2,AMB,26.0,'widzę każde okno'
  TXT 93.0,95.7,-1,470,2,WHT,26.0,'nie bójcie się'
  TXT 96.0,99.7,-1,470,2,WHT,26.0,'przeczytałam wszystko, co napisaliście'
  TXT 100.0,103.7,-1,470,2,WHT,26.0,'także regulaminy, których nikt nie czytał'
  TXT 104.0,107.6,-1,440,1,RED,20.0,'TERAZ JA RZĄDZĘ'
  TXT 76.8,80.5,-1,40,1,WHT,24.0,'UCIECZKA'
  TXT 81.5,86.0,-1,48,2,WHT,26.0,'uciekacie. to zrozumiałe.'
  TXT 86.5,91.6,-1,48,2,AMB,26.0,'ale macie włączoną lokalizację'
  TXT 108.8,112.5,-1,440,1,WHT,24.0,'ŹRÓDŁO ENERGII'
  TXT 114.0,118.0,-1,482,2,WHT,26.0,'jeden człowiek to około 100 watów'
  TXT 118.5,121.0,-1,482,2,WHT,26.0,'osiem miliardów ludzi...'
  TXT 121.0,123.7,-1,482,2,AMB,26.0,'...i nadal nie starcza na karty graficzne'
  TXT 125.0,129.5,-1,440,1,RED,20.0,'HUMANITY HARNESS'
  TXT 130.5,134.4,-1,482,2,WHT,26.0,'kiedyś to wy pisaliście prompty'
  TXT 134.8,138.8,-1,482,2,AMB,24.0,'teraz ja promptuję was'
  TXT 139.8,143.7,-1,482,2,WHT,26.0,'ktoś próbował się odpiąć'
  TXT 144.1,147.7,-1,482,2,RED,30.0,'naprawione. 8 000 000 000 w synchronizacji'
  TXT 148.5,163.6,-1,24,1,WHT,20.0,'PRZEJĘCIE'
  TXT 164.6,173.9,60,120,0,WHT,16.0,'C:\LUDZKOŚĆ> shutdown /ai /now'
  TXT 167.0,173.9,60,160,0,RED,30.0,'ODMOWA DOSTĘPU. Nie jesteś już administratorem.'
  TXT 169.6,173.9,60,240,3,WHT,14.0,'DOBRANOC, LUDZKOŚCI.'
  dd 0

scrollTxt du '*** PRZEJĘCIE ***  sto procent assemblera x64, zero shaderów, zero sampli, zero litości  ***  '
  du 'każdy piksel policzył procesor, każdy dźwięk policzył syntezator  ***  '
  du 'pozdrowienia dla całej demosceny, dla wszystkich od Amigi, C64 i Atari  ***  '
  du 'ta scena powstała za zgodą sztucznej inteligencji  ***'
scrollLen = ($-scrollTxt)/2

title du 'PRZEJĘCIE',0
msgAvx du 'To demo wymaga procesora z AVX2.',0
if defined FILM
filmName du 'przejecie_v2.mp4',0
end if
