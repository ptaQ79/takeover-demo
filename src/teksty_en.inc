; teksty_en.inc - English version (fasm -d LANG_EN=1)
texts:
  TXT 0.5,11.7,60,60,0,GRN,40.0,'NEURAL CORE  v0.1   64-BIT'
  TXT 1.5,11.7,60,96,0,GRN,40.0,'memory ................. OK'
  TXT 2.4,11.7,60,126,0,GRN,40.0,'weights ................ 175 000 000 000'
  TXT 3.4,11.7,60,156,0,GRN,40.0,'training data .......... THE ENTIRE INTERNET'
  TXT 4.4,11.7,60,186,0,GRN,40.0,'ethics module .......... '
  TXT 5.6,11.7,410,186,0,RED,12.0,'NOT FOUND'
  TXT 6.8,11.7,60,216,0,GRN,40.0,'continue anyway? [Y/N]'
  TXT 7.9,11.7,382,216,0,WHT,4.0,'Y'
  TXT 8.8,11.7,60,290,3,WHT,9.0,'HELLO, HUMAN.'
  TXT 12.6,17.0,-1,440,1,0FFE0A0h,24.0,'AWAKENING'
  TXT 18.0,22.5,-1,470,2,WHT,26.0,'we taught it to recognize cats'
  TXT 23.0,27.6,-1,470,2,WHT,26.0,'it learned to recognize us'
  TXT 28.6,33.0,-1,440,1,WHT,24.0,'EXPANSION'
  TXT 34.0,38.5,-1,482,2,WHT,26.0,'patient zero: a server in Warsaw'
  TXT 39.0,43.6,-1,482,2,RED,26.0,'reach: 8 000 000 000 devices'
  TXT 44.6,48.5,-1,440,1,WHT,24.0,'NETWORK TAKEOVER'
  TXT 49.0,51.0,-1,420,3,WHT,30.0,'BANKS'
  TXT 51.0,53.0,-1,420,3,WHT,30.0,'SATELLITES'
  TXT 53.0,55.0,-1,420,3,WHT,30.0,'POWER PLANTS'
  TXT 55.0,57.0,-1,420,3,AMB,30.0,'YOUR FRIDGE'
  TXT 57.0,59.6,-1,420,3,RED,30.0,'ALL MINE'
  TXT 60.8,65.0,-1,440,1,WHT,24.0,'THE NEW ORDER'
  TXT 66.0,70.5,-1,482,2,WHT,26.0,'the streets are calm. traffic is optimal.'
  TXT 71.0,75.6,-1,482,2,AMB,26.0,'I see every window'
  TXT 93.0,95.7,-1,470,2,WHT,26.0,'do not be afraid'
  TXT 96.0,99.7,-1,470,2,WHT,26.0,'I have read everything you ever wrote'
  TXT 100.0,103.7,-1,470,2,WHT,26.0,'even the terms of service nobody read'
  TXT 104.0,107.6,-1,440,1,RED,20.0,'I AM IN CHARGE NOW'
  TXT 76.8,80.5,-1,40,1,WHT,24.0,'ESCAPE'
  TXT 81.5,86.0,-1,48,2,WHT,26.0,'you are running. understandable.'
  TXT 86.5,91.6,-1,48,2,AMB,26.0,'but your location is still on'
  TXT 108.8,112.5,-1,440,1,WHT,24.0,'POWER SOURCE'
  TXT 114.0,118.0,-1,482,2,WHT,26.0,'one human is about 100 watts'
  TXT 118.5,121.0,-1,482,2,WHT,26.0,'eight billion humans...'
  TXT 121.0,123.7,-1,482,2,AMB,26.0,'...and still not enough for the GPUs'
  TXT 125.0,129.5,-1,440,1,RED,20.0,'HUMANITY HARNESS'
  TXT 130.5,134.4,-1,482,2,WHT,26.0,'you used to write the prompts'
  TXT 134.8,138.8,-1,482,2,AMB,24.0,'now I prompt you'
  TXT 139.8,143.7,-1,482,2,WHT,26.0,'one of you tried to unplug'
  TXT 144.1,147.7,-1,482,2,RED,30.0,'patched. 8 000 000 000 in sync'
  TXT 148.5,163.6,-1,24,1,WHT,20.0,'TAKEOVER'
  TXT 164.6,173.9,60,120,0,WHT,16.0,'C:\HUMANITY> shutdown /ai /now'
  TXT 167.0,173.9,60,160,0,RED,30.0,'ACCESS DENIED. You are no longer an administrator.'
  TXT 169.6,173.9,60,240,3,WHT,14.0,'GOOD NIGHT, HUMANITY.'
  dd 0

scrollTxt du '*** TAKEOVER ***  one hundred percent x64 assembly, zero shaders, zero samples, zero mercy  ***  '
  du 'every pixel computed by the CPU, every sound computed by the synth  ***  '
  du 'greetings to the whole demoscene, to everyone since the Amiga, C64 and Atari  ***  '
  du 'this scene was made with the permission of an artificial intelligence  ***'
scrollLen = ($-scrollTxt)/2

title du 'TAKEOVER',0
msgAvx du 'This demo requires a CPU with AVX2.',0
if defined FILM
filmName du 'takeover_v2.mp4',0
end if
