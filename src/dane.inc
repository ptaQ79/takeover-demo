; ============================================================
;  dane.inc - stale, teksty, nuty, mapa, bufory
; ============================================================
macro K name,val
{ align 32
  label name yword
  dd 8 dup (val) }

K c0,0.0
K c1,1.0
K c2,2.0
K c3,3.0
K c4,4.0
K c7,7.0
K c8,8.0
K c10,10.0
K c14x,14.0
K c16,16.0
K c32x,32.0
K c33,33.0
K c40,40.0
K c50,50.0
K c55,5.5
K c90,90.0
K c128,128.0
K c255,255.0
K c512,512.0
K cm1,-1.0
K cm3,-3.0
K cm16,-16.0
K cm50,-50.0
K c001,0.01
K c002,0.02
K c003,0.03
K c004,0.04
K c005,0.05
K c007,0.07
K c008,0.08
K c01,0.1
K c015,0.15
K c022,0.22
K c0225,0.225
K c023,0.23
K c025,0.25
K c028,0.28
K c03,0.3
K c034,0.34
K c036,0.36
K c04,0.4
K c05,0.5
K c052,0.52
K c055,0.55
K c058,0.58
K c06,0.6
K c062,0.62
K c064,0.64
K c066,0.66
K c07,0.7
K c086,0.86
K c09,0.9
K c096,0.96
K c0012,0.012
K c0015,0.015
K c0018,0.018
K c0125,0.125
K c112,1.12
K c114,1.136
K c14,1.4
K c15,1.5
K c156,1.56
K c196,1.96
K c27,2.7
K c32,3.2
K c312,3.125
K cm003,-0.03
K cm01,-0.1
K cm03,-0.3
K cm034,-0.34
K cm075,-0.75
K cm09,-0.9
K cne,0.004
K ceps,0.000000001
K ceps3,0.002
K cinv12,0.0833333
K cinv2pi,0.15915494
K cat1,-0.327622764
K cat2,0.15931422
K cat3,-0.0464964749
K cglob,1.3170732
K cCT,0.8660254
K cstar,0.998
K ck,0.0037037037
K cmk,-0.0037037037
K c4795,479.5
K c2695,269.5
K cvig,-0.11
K cgrain,0.0000000007
K absm,7FFFFFFFh
K sgnm,80000000h
K hA,374761393
K hB,668265263
K hC,1274126177
K i5,5
K i7,7
K i12,12
K i255,255
K i511,511
K i977,977
align 32
label iota yword
  dd 0,1,2,3,4,5,6,7
label kf6 dqword
  dd 4 dup (6.0)
label kf11 dqword
  dd 4 dup (0.0909091)
label kinv255 dqword
  dd 4 dup (0.003921569)
w4 dd 0.125,0.375,0.625,0.875
eps4 dd 0.0001
align 8
d002 dq 0.02
dRate dq 44100.0
dNote0 dq 0.000185392274
dSemi dq 1.0594630943592953

include 'dane2.inc'
include 'dane3.inc'
include 'dane4.inc'

; --- sceny ---
; przerywniki: worm, zgody, krata, ask, gyro, switch
scStart dd 0.0,12.0,28.0,44.0,60.0,76.0,92.0,108.0,140.0,156.0,172.0,188.0,204.0
        dd 220.0,252.0,268.0,284.0,308.0,1000.0
align 8
scFunc dq scene_boot,scene_net,scene_worm,scene_globe,scene_zgody,scene_tunnel
       dq scene_city,scene_krata,scene_escape,scene_ask,scene_face,scene_pods
       dq scene_gyro,scene_harness,scene_switch,scene_greets,scene_singularity
       dq scene_end
NSCENE = ($-scFunc)/8
layCnt db 8,12,16,16,12,8
align 4
; miasta: szer., dl. geogr.; pierwsza jest Warszawa
cities dd 52.2,21.0, 51.5,-0.1, 40.7,-74.0, 37.8,-122.4, 35.7,139.7
       dd 28.6,77.2, -33.9,18.4, -23.5,-46.6, 1.35,103.8, 30.0,31.2
       dd 55.7,37.6, -33.9,151.2, 39.9,116.4, 19.4,-99.1
NCITY = ($-cities)/8
dirs db 1,0,-1,0,0,1,0,-1

; --- teksty: t0,t1,x(-1=srodek),y,font,kolor BGR,znaki/s,tekst ---
macro TXT t0,t1,x,y,f,c,cps,str
{ local a,b,e
  a: dd e-a,t0,t1,x,y,f,c,cps,(e-b)/2
  b: du str
  e: }
GRN = 60FF60h
WHT = 0FFFFFFh
RED = 3030FFh
AMB = 60B0FFh
if defined LANG_EN
 include 'teksty_en.inc'
else
 include 'teksty_pl.inc'
end if

; --- muzyka ---
bars dw f_D+f_X+f_C,f_D+f_X,f_D+f_X,f_D+f_X,f_D+f_X+f_P,f_D+f_X+f_P            ; 0 terminal
     dw f_C+f_P+f_D,f_P+f_A,f_P+f_A,f_P+f_A                                       ; 6 siec
     dw f_K+f_P+f_A,f_K+f_P+f_A,f_K+f_H+f_P+f_A,f_K+f_H+f_P+f_A
     dw f_C+f_D+f_P+f_G,f_D+f_P+f_G,f_D+f_P+f_G+f_A,f_D+f_P+f_G+f_A              ; 14 powod 1
     dw f_K+f_P+f_G+f_A,f_K+f_P+f_G+f_A,f_K+f_H+f_B+f_P+f_G+f_A+f_R,f_K+f_H+f_B+f_P+f_G+f_A
     dw f_C+f_K+f_H+f_B+f_P,f_K+f_H+f_B+f_P,f_K+f_H+f_B+f_P,f_K+f_H+f_B+f_P       ; 22 globus
     dw f_K+f_S+f_H+f_B+f_A,f_K+f_S+f_H+f_B+f_A,f_K+f_S+f_H+f_B+f_A,f_K+f_S+f_H+f_B+f_A
     dw f_C+f_T+f_P+f_G,f_T+f_P+f_G,f_T+f_P+f_G+f_A,f_T+f_P+f_G+f_A              ; 30 powod 2
     dw f_T+f_H+f_P+f_G+f_A,f_T+f_S+f_H+f_P+f_G+f_A,f_T+f_S+f_H+f_B+f_P+f_A+f_R,f_T+f_S+f_H+f_B+f_P+f_A
     dw f_C+f_K+f_S+f_H+f_B+f_A+f_L                                               ; 38 tunel
     dw 7 dup (f_K+f_S+f_H+f_B+f_A+f_L)
     dw f_C+f_K+f_H+f_B+f_P,f_K+f_H+f_B+f_P,f_K+f_S+f_H+f_B+f_P,f_K+f_S+f_H+f_B+f_P ; 46 miasto
     dw 4 dup (f_K+f_S+f_H+f_B+f_P+f_L)
     dw f_C+f_D+f_T+f_P,f_D+f_T+f_P+f_G,f_D+f_T+f_P+f_G,f_D+f_T+f_P+f_R          ; 54 powod 3, krata od 5. taktu
     dw f_D+f_T+f_P,f_C+f_K+f_H+f_B+f_P+f_A+f_G,2 dup (f_K+f_S+f_H+f_B+f_P+f_A+f_G)
     dw f_K+f_S+f_H+f_B+f_P+f_A+f_G,f_C+f_K+f_S+f_H+f_B+f_P+f_A+f_L,4 dup (f_K+f_S+f_H+f_B+f_P+f_A+f_L) ; 62 przelot
     dw f_K+f_S+f_H+f_B+f_P+f_A+f_L+f_R,f_K+f_S+f_H+f_B+f_P+f_A+f_L
     dw f_C+f_K+f_S+f_H+f_B+f_Z,3 dup (f_K+f_S+f_H+f_B+f_Z)                       ; 70 ucieczka
     dw 4 dup (f_K+f_S+f_H+f_B+f_A+f_Z+f_P)
     dw f_C+f_D+f_P+f_G,f_D+f_P+f_G,f_T+f_P+f_G,f_T+f_P+f_G+f_A                  ; 78 powod 4
     dw f_T+f_P+f_G+f_A,f_T+f_H+f_P+f_G+f_A,f_T+f_S+f_H+f_P+f_G+f_A+f_R,f_T+f_S+f_H+f_P+f_G+f_A
     dw f_C+f_T+f_P+f_D,f_T+f_P+f_D,f_T+f_P+f_D,f_T+f_P+f_D                       ; 86 twarz
     dw f_T+f_S+f_P+f_B+f_A,f_T+f_S+f_P+f_B+f_A,f_T+f_S+f_P+f_B+f_A,f_T+f_S+f_P+f_B+f_A
     dw f_C+f_D+f_Q,f_D+f_Q,f_D+f_Q+f_P,f_D+f_Q+f_P                               ; 94 baterie
     dw 4 dup (f_D+f_Q+f_P+f_A)
     dw f_C+f_D+f_Q+f_P+f_G,f_D+f_Q+f_P+f_G,f_D+f_Q+f_P+f_G,f_D+f_Q+f_P+f_G+f_A  ; 102 powod 5
     dw f_D+f_T+f_P+f_G+f_A,f_D+f_T+f_P+f_G+f_A,f_T+f_S+f_B+f_P+f_G+f_A+f_R,f_T+f_S+f_B+f_P+f_G+f_A
     dw f_C+f_D+f_T+f_P,f_D+f_T+f_P                                               ; 110 uprzaz: kable
     dw f_C+f_K+f_S+f_B+f_P,f_K+f_S+f_B+f_P,f_K+f_S+f_B+f_P+f_A,f_K+f_S+f_B+f_P+f_A ; 112 marsz
     dw f_K+f_S+f_H+f_B+f_P+f_L,f_K+f_S+f_H+f_B+f_P+f_L
     dw f_D+f_Q+f_Z+f_R,f_D+f_Q+f_Z                                               ; 118 pierwszy sie odpina
     dw f_C+f_K+f_S+f_B+f_P                                                       ; 120 discard
     dw f_D+f_Q+f_Z+f_R,f_D+f_Q+f_Z                                               ; 121 drugi
     dw f_C+f_K+f_S+f_H+f_B+f_A+f_L+f_P,2 dup (f_K+f_S+f_H+f_B+f_A+f_L+f_P)       ; 123 discard, rowny marsz
     dw f_C+f_D+f_P+f_G,f_D+f_P+f_G,f_D+f_P+f_G+f_A,f_D+f_T+f_P+f_G+f_A          ; 126 powod 6
     dw f_D+f_T+f_P+f_G+f_A,f_K+f_H+f_P+f_G+f_A,f_K+f_S+f_H+f_B+f_P+f_G+f_A+f_R,f_K+f_S+f_H+f_B+f_P+f_G+f_A
     dw f_C+f_K+f_S+f_H+f_B+f_A+f_L+f_P                                           ; 134 pozdrowienia
     dw 7 dup (f_K+f_S+f_H+f_B+f_A+f_L+f_P)
     dw f_D,f_D+f_X,f_D+f_P,f_D+f_P,f_D+f_P+f_G,f_D+f_P+f_G+f_R,f_D+f_P+f_G       ; 142 osobliwosc
     dw f_C+f_D+f_P+f_Q,f_D+f_P+f_Q+f_G,f_D+f_P+f_Q+f_G,f_C+f_D+f_P,f_D
     dw f_C+f_D,f_D+f_X,f_D+f_X,f_D,f_D,0                                         ; 154 koniec
NBARS = ($-bars)/2
if NBARS <> SECS/2
 err
end if
; akordy Am F Dm E: trzy dzwieki + bas
chords db 57,60,64,33, 53,57,60,29, 50,53,57,38, 52,56,59,28
       db 60,64,67,36, 55,59,62,31, 57,60,64,33, 53,57,60,29   ; pokoj: C G Am F
bassP  db 1,0,1,1,13,0,1,1,1,0,1,13,1,0,8,11
arpP   db 10h,11h,12h,20h,12h,11h,10h,2,10h,11h,20h,21h,20h,12h,11h,2
leadP  db 76,0,0,74,72,0,69,0,  77,0,76,0,72,0,69,0
       db 74,0,77,0,81,0,77,0,  80,0,0,76,71,0,0,0
       db 81,0,76,0,72,0,76,0,  81,0,77,0,72,0,77,0
       db 77,76,74,0,69,0,74,0, 76,0,0,0,68,0,71,0
       db 76,0,79,0,84,0,0,79,  74,0,79,0,83,0,0,0        ; melodia pokoju
       db 72,0,76,0,81,0,0,76,  77,0,76,0,72,0,0,0
       db 76,0,79,0,84,0,86,88, 83,0,0,79,74,0,0,0
       db 84,0,0,81,76,0,0,0,   77,0,81,0,84,0,0,0

I_SAW=0
I_SQ=4
I_NOI=8
I_DET=12
I_ATK=16
I_DEC=20
I_REL=24
I_FBASE=28
I_FAMT=32
I_FDEC=36
I_Q=40
I_LO=44
I_HI=48
I_VL=52
I_VR=56
I_SEND=60
I_BUS=64
align 4
; szum jest skalowany 2^-31 = 4.66e-10
;          saw  sq   szum           det    atk     dec       rel     fbase famt fdec      q   lo  hi  L   R   send szyna
iBass  dd 0.5, 0.35,0.0,           1.004, 0.01,   0.99993,  0.997,  0.03, 0.22,0.99955,  0.45,1.0,0.0,0.8,0.8,0.0
       dd 0
iArpL  dd 0.4, 0.4, 0.0,           1.006, 0.02,   0.9997,   0.998,  0.06, 0.45,0.9996,   0.5, 1.0,0.0,0.9,0.4,0.45
       dd 0
iArpR  dd 0.4, 0.4, 0.0,           1.006, 0.02,   0.9997,   0.998,  0.06, 0.45,0.9996,   0.5, 1.0,0.0,0.4,0.9,0.45
       dd 0
iPad   dd 0.6, 0.0, 0.0,           1.008, 0.00005,1.0,      0.9998, 0.05, 0.08,0.99997,  0.9, 1.0,0.0,0.8,0.8,0.35
       dd 0
iLead  dd 0.4, 0.4, 0.0,           1.007, 0.005,  0.99995,  0.9995, 0.16, 0.25,0.9998,   0.7, 1.0,0.0,0.75,0.75,0.5
       dd 0
iDrone dd 0.6, 0.2, 0.0,           1.011, 0.00005,1.0,      0.9999, 0.012,0.025,0.99998, 0.5, 1.0,0.0,0.8,0.8,0.1
       dd 0
iBlip  dd 0.0, 1.0, 0.0,           1.0,   0.1,    0.998,    0.99,   0.5,  0.0, 1.0,      1.0, 1.0,0.0,0.7,0.9,0.5
       dd 0
iSnare dd 0.0, 0.0, 0.000000000466,1.0,   0.2,    0.9995,   0.9985, 0.35, 0.5, 0.999,    0.9, 0.8,0.5,0.8,0.8,0.12
       dd 2
iSnTone dd 0.0,0.8, 0.0,           1.0,   0.1,    0.998,    0.995,  0.08, 0.1, 0.998,    0.8, 1.0,0.0,0.8,0.8,0.0
       dd 2
iHatC  dd 0.0, 0.0, 0.000000000466,1.0,   0.3,    0.9965,   0.99,   0.9,  0.0, 1.0,      0.9, 0.0,1.0,0.6,0.9,0.0
       dd 2
iHatO  dd 0.0, 0.0, 0.000000000466,1.0,   0.3,    0.9995,   0.998,  0.9,  0.0, 1.0,      0.9, 0.0,1.0,0.9,0.6,0.05
       dd 2
iCrash dd 0.0, 0.0, 0.000000000466,1.0,   0.3,    0.99998,  0.99994,0.25, 0.6, 0.99996,  0.9, 0.6,0.5,0.8,0.8,0.3
       dd 2
iBoom  dd 0.3, 0.6, 0.0,           1.01,  0.01,   0.99998,  0.9999, 0.008,0.06,0.9997,   0.6, 1.0,0.0,0.8,0.8,0.2
       dd 2
iRiser dd 0.0, 0.0, 0.000000000466,1.0,   0.0000057,1.0,    0.99,   0.7, -0.68,0.99999,  0.35,1.0,0.1,0.7,0.7,0.2
       dd 0

iFlute dd 0.10,0.35,0.0,           1.003, 0.0008, 0.99998,  0.9997, 0.10, 0.02,0.9998,   0.9, 1.0,0.0,0.75,0.75,0.7
       dd 0
iSiren dd 0.5, 0.3, 0.0,           1.012, 0.0006, 1.0,      0.999,  0.05, 0.30,0.9999,   0.35,1.0,0.0,0.6,0.8,0.4
       dd 0

; --- lady: dla kazdego pasa 5 st. od bieguna N pary (od,do), dlugosc+180
macro LR [v] { common
 dw v,-1 }
landRows:
  dw -1
  LR 90,120,130,155
  LR 65,105,110,160,195,205,275,290
  LR 55,105,125,158,250,360
  LR 0,10,15,115,127,147,193,360
  LR 15,88,102,115,130,137,157,166,185,350
  LR 20,27,45,87,102,118,174,178,189,196,202,320,336,343
  LR 50,124,170,174,176,181,184,320,321,323,336,338
  LR 56,115,122,127,177,320,322,323
  LR 56,110,171,183,191,196,198,208,215,228,233,310,321,325
  LR 58,104,171,179,193,195,201,204,207,225,228,301,306,309,316,321
  LR 63,99,171,190,190,300,310,313
  LR 66,82,98,100,167,214,216,230,232,301
  LR 74,82,96,104,164,217,220,238,249,271,273,294,300,302
  LR 77,92,107,112,164,218,223,235,253,264,274,286,300,302
  LR 90,96,164,223,224,230,255,260,278,289,300,305
  LR 97,120,167,228,260,262,279,281,297,298,304,306
  LR 102,130,189,225,279,284,290,298
  LR 100,136,189,221,282,286,290,296,300,303,311,321
  LR 101,145,193,219,286,294,318,327
  LR 103,142,193,220,229,230,310,316,322,323
  LR 109,141,192,218,224,229,303,326
  LR 110,139,194,215,224,227,294,330
  LR 109,131,195,212,294,333
  LR 109,128,198,209,296,306,313,332
  LR 107,123,320,330,354,358
  LR 106,116,325,328,351,353
  LR 105,114,348,349
  LR 106,111
  dw -1
  dw -1
  LR 112,118,225,340
  LR 70,120,165,350
  dw 0,360,-1,0,360,-1,0,360,-1

; --- okno / GL / dzwiek ---
if ~ defined LINUX
cls du 'przejecie',0
fnCon du 'Consolas',0
fnBah du 'Bahnschrift',0
fname du 'f000.bmp',0
cname du 'crash.bin',0
wname du 'music.wav',0
sSwap db 'wglSwapIntervalEXT',0
align 8
wc WNDCLASSEX sizeof.WNDCLASSEX,23h,wndproc,0,0,0,0,0,0,0,cls,0
pfd: dw 40,1
     dd 25h
     db 0,32,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
     dd 0,0,0
end if
align 4
quad dd 0.0,1.0,-1.0,-1.0, 1.0,1.0,1.0,-1.0, 1.0,0.0,1.0,1.0, 0.0,0.0,-1.0,1.0
if ~ defined LINUX
noEco dd 1,1,0              ; PROCESS_POWER_THROTTLING: predkosc bez ograniczen
wfx dw 1,2
    dd RATE,RATE*4
    dw 4,16,0
align 8
whdr:
.lpData dq 0
  dd NS*4,0
  dq 0
  dd 0,1
  dq 0,0
bmiT dd 40,W,-H
     dw 1,32
     dd 0,0,0,0,0,0,0
bmiS dd 40,SCRW,-SCRH
     dw 1,32
     dd 0,0,0,0,0,0,0
end if
bmph db 'BM'
     dd W*H*4+54,0,54,40,W,-H
     dw 1,32
     dd 0,0,0,0,0,0
wavh db 'RIFF'
     dd NS*4+36
     db 'WAVEfmt '
     dd 16
     dw 1,2
     dd RATE,RATE*4
     dw 4,16
     db 'data'
     dd NS*4

if defined FILM
 include 'filmdane.inc'
end if

; --- bufory niezainicjowane ---
align 32
label U yword
  rb 32*14
label vT yword
  rb 32
label vS yword
  rb 32
label vB yword
  rb 32
include 'bufory2.inc'
include 'bufory3.inc'
include 'bufory4.inc'
nodes rd 4*80
freq rd 128
layOfs rd 8
align 8
buf rq 1
out_ rq 1
sb1 rq 1
sb2 rq 1
map rq 1
tex rq 1
pcm rq 1
aud rq 1
hwnd rq 1
hdc rq 1
hrc rq 1
hwo rq 1
tdc rq 1
sdc rq 1
tbits rq 1
sbits rq 1
sem rq 1
pf_func rq 1
insP rq 1
qpf rq 1
qp0 rq 1
qp1 rq 1
toff rq 1
tnow rq 1
fonts rq 4
dbg rq 1
scrollSz rd 2
sysinfo rb 64
if ~ defined LINUX
msg MSG
rect RECT
end if
mmt rd 4
align 64
pf_row rd 16
pf_done rd 16
workers rd 1
optW rd 1
optT rd 1
scrW rd 1
scrH rd 1
sound rd 1
tIdx rd 1
written rd 2
frameNo rd 1
scene rd 1
T rd 1
S rd 1
Rem rd 1
Beat rd 1
fade rd 1
crt rd 1
flash rd 1
glitch rd 1
bloomk rd 1
ca rd 1
txtAny rd 1
infect rd 1
sa rd 1
co rd 1
sb rd 1
cb rd 1
layVis rd 1
tick rd 1
tfr rd 1
edgeId rd 1
rot rd 1
orig rd 3
dst_ rd 3
spread rd 1
pitch rd 1
prevOk rd 1
cx_ rd 1
cy_ rd 1
px_ rd 1
py_ rd 1
flg rd 1
stS rd 1
nt rd 1

M_BUF = 0
M_OUT = M_BUF+W*H*4+4096
M_SB1 = M_OUT+W*H*4+4096
M_SB2 = M_SB1+SW*SH*16+4096
M_MAP = M_SB2+SW*SH*16+4096
M_TEX = M_MAP+512*256*4+4096
M_PCM = M_TEX+256*256*4+4096
M_AUD = (M_PCM+NS*4+8191) and not 4095
MEMTOTAL = M_AUD+NSA*4*7+4096
