; ============================================================
;  SINGULARITY 64 - AI przejmuje wladze nad swiatem
;  64tass, C64 PAL. Budowanie: patrz buduj.sh
;
;  $0801 kod   $2000 obraz twarzy   $4000-$7fff bank VIC
;  $8000-$cfff dane                 $e000-$f7ff tablice robocze
; ============================================================
        .cpu "6502"
        .weak
DIAG    = 0                     ; 1: ramka pokazuje liczbe zgubionych klatek
FIRST   = 0                     ; proby: numer sceny, od ktorej zaczac
        .endweak
NP      = 64                    ; czastek w locie
LIFE    = 64                    ; klatek lotu (predkosc = droga*4 w 8.8)
CH1     = $4000                 ; zestawy znakow scen tekstowych
CH2     = $4800
DSPR    = $4c00                 ; duszek, ktory sie rozsypuje
TS      = $5000                 ; ekran scen tekstowych
SPR     = $5800                 ; 16 duszkow
SCR     = $5c00                 ; kolory bitmapy (i zawsze dolne 4 wiersze)
SPRP    = SCR+$3f8
BMP     = $6000
SRC     = $2000                 ; gotowy obraz (BMP-SRC = $4000)
BARF    = 96                    ; klatek na takt
T_EYES  = 10*BARF               ; od startu sceny z twarza
T_TEXT  = 12*BARF
T_END   = 20*BARF
T_DARK  = 26*BARF+30
T_SCENE = FIRST ? 20 : 900                   ; dlugosc ekranu BASIC

; --- strona zerowa ---
p       = $02
p2      = $04
tmp     = $06
tmp2    = $07
fr      = $08                   ; zegar klatek (16 bit)
m0      = $0a                   ; fr w chwili startu muzyki
rnd     = $0c
lp      = $0e                   ; nastepny blok twarzy
tp      = $10                   ; nastepny blok napisu
mode    = $12                   ; 0 BASIC, 1 zwykla, 2 marsz, 3 paski
glit    = $13                   ; ile jeszcze klatek zaklocen
mus     = $14
tick    = $15
row     = $16
bar     = $17
cut     = $18
mp      = $19
vx      = $1b
sp_     = $1d
over    = $1f                   ; klatki, w ktorych petla nie zdazyla
now     = $20                   ; czas sceny
seen    = $22
t11     = $23                   ; rejestry VIC dla gornych 21 wierszy
t16     = $24
t18     = $25
b11     = $26                   ; $d011 dla dolnych 4 wierszy
scn     = $27
s0      = $28                   ; fr w chwili startu sceny
cp      = $2a                   ; podpisy: wpis, pozycja, start, kolumna
ctp     = $2c
cts     = $2e
ccol    = $30
cn      = $31
con     = $32
ml      = $33                   ; iloczyn
mh      = $34
sg      = $35
; zmienne scen
z0      = $38
z1      = $39
z2      = $3a
z3      = $3b
z4      = $3c
z5      = $3d
z6      = $3e
z7      = $3f
z8      = $40
z9      = $41
za      = $42
zb      = $43
zc      = $44
zd      = $45
var     = $46                   ; odmiana sceny
rb      = $47

        * = $0801
        .word (+),2027
        .null $9e,format("%d",start)
+       .word 0

start   sei
        ldx #$ff
        txs
        cld
        lda #$35                ; RAM + I/O, bez ROM-ow
        sta $01
        ldx #$7d
        lda #0
-       sta $02,x
        dex
        bpl -
        sta tyon
        sta eyst
        ldx #24
-       sta $d400,x
        dex
        bpl -
        lda #$a7
        sta rnd
        sta rnd+1
        lda #$7f
        sta $dc0d
        sta $dd0d
        lda $dc0d
        lda $dd0d
        lda #0
        sta $d015
        lda #<irqa
        sta $fffe
        lda #>irqa
        sta $ffff
        lda #<nmi
        sta $fffa
        lda #>nmi
        sta $fffb
        jsr clear
        jsr tables
        jsr basic
        lda #<capts
        sta cp
        lda #>capts
        sta cp+1
        lda #$1b
        sta $d011
        lda #217
        sta $d012
        lda #1
        sta $d01a
        asl $d019
        cli

; --- niewinny ekran startowy ---
part1   jsr frame
        jsr typer
        lda fr+1
        cmp #>T_SCENE
        bne part1
        lda fr
        cmp #<T_SCENE
        bcc part1

; --- sceny ---
        jsr soff
        lda $dd00
        and #$fc
        ora #2                  ; bank $4000-$7fff
        sta $dd00
        lda #0
        sta $d020
        sta $d021
        jsr minit
        jsr frame
        lda fr
        sta m0
        lda fr+1
        sta m0+1
        .if FIRST
        lda #FIRST
        sta scn
        lda #SL[FIRST]
        sta bar
        sec
        lda fr
        sbc #<(SL[FIRST]*BARF)
        sta m0
        lda fr+1
        sbc #>(SL[FIRST]*BARF)
        sta m0+1
        .endif
        lda #1
        sta mus
nexts   ldx scn
        clc
        lda scst,x
        adc m0
        sta s0
        lda scsh,x
        adc m0+1
        sta s0+1
        jsr soff
        ldx scn
        lda scv,x
        sta var
        lda inl,x
        sta call+1
        lda inh,x
        sta call+2
        lda #0                  ; podpisy zgaszone do nastepnego wpisu
        ldy #159
-       sta SCR+21*40,y
        dey
        cpy #255
        bne -
        jsr call
        ldx scn
        lda upl,x
        sta upd+1
        lda uph,x
        sta upd+2
        jsr frame
        lda #0
        sta $d020
        lda scm,x
        sta mode
        lda sc11,x
        sta t11
        lda sc16,x
        sta t16
        lda sc18,x
        sta t18
        lda #$3b
        sta b11
main    jsr frame
        sec
        lda fr
        sbc s0
        sta now
        lda fr+1
        sbc s0+1
        sta now+1
        ldx scn                 ; koniec sceny?
        lda now
        cmp scll,x
        lda now+1
        sbc sclh,x
        bcc upd
        jmp scend
upd     jsr upd
        jsr capt
        .if DIAG
        lda over
        sta $d020
        .endif
        jmp main
scend   inc scn
        lda scn
        cmp #NSC
        beq +
        jmp nexts
+       lda #0                  ; cisza, chwila ciemnosci i od nowa
        sta $d015
        jsr soff
        ldy #200
-       jsr frame
        dey
        bne -
        jmp start
call    jmp call

NSC     = 10
B_escape = B_neword+4
SL      = (B_rain,B_tunnel,B_lattice,B_neword,B_escape,B_ask,B_power,B_march,B_greets,B_face,NBARS)
scst    .byte <(SL[:NSC]*BARF)
scsh    .byte >(SL[:NSC]*BARF)
scll    .byte <((SL[1:]-SL[:NSC])*BARF)
sclh    .byte >((SL[1:]-SL[:NSC])*BARF)
SI      = (rain_i,tun_i,lat_i,mar_i,esc_i,tun_i,pow_i,mar_i,gre_i,face_i)
SU      = (rain_u,tun_u,lat_u,mar_u,esc_u,tun_u,pow_u,mar_u,gre_u,face_u)
inl     .byte <SI
inh     .byte >SI
upl     .byte <SU
uph     .byte >SU
scv     .byte 0,0,0,0,0,1,0,0,0,0
scm     .byte 1,1,1,2,2,1,1,2,3,1
sc11    .byte $1b,$1b,$3b,$3b,$3b,$1b,$3b,$3b,$1b,$3b
sc16    .byte $08,$08,$18,$18,$08,$08,$08,$18,$08,$18
sc18    .byte $40,$40,$78,$78,$78,$40,$78,$78,$40,$78

; czekaj na nowa klatke; liczy spoznienia
frame   lda fr
        cmp seen
        bne late
-       cmp fr
        beq -
        lda fr
        sta seen
        rts
late    .if DIAG                ; w scenach 25 kl./s jedna klatka zapasu
        sec
        sbc seen
        ldx scn
        lda scm,x
        cmp #1                  ; (deszcz i twarz tez, z grubsza)
        bne ++
        lda fr
        sec
        sbc seen
+       cmp #2
        bcc lok
+       inc over
lok     lda fr
        .endif
        sta seen
        rts

; zgas ekran na czas przygotowania sceny
soff    lda #$0b
        sta t11
        sta b11
        lda #1
        sta mode
        jsr frame
        jsr frame
        lda #0
        sta $d015
        sta $d010
        sta $d017
        sta $d01b
        sta $d01c
        sta $d01d
        sta $d021
        rts

; ------------------------------------------------------------
;  Przerwania: linia 217 (dol ekranu, zegar, muzyka), 30 (gora)
; ------------------------------------------------------------
irqa    pha
        txa
        pha
        tya
        pha
        lda mode
        beq nospl
        ldx #$78                ; podpis: bitmapa w pelnej rozdzielczosci
        ldy #218
-       cpy $d012
        bne -
        ldy #9
-       dey                     ; do prawej ramki
        bne -
        ldy #$08
        lda b11
        sta $d011
        stx $d018
        sty $d016
nospl   asl $d019
        inc fr
        bne +
        inc fr+1
+       lda mus
        beq +
        jsr play
+       lda #30
        sta $d012
        lda #<irqb
        sta $fffe
        lda #>irqb
        sta $ffff
        jmp irqx

irqb    pha
        txa
        pha
        tya
        pha
        asl $d019
        lda #217
        sta $d012
        lda #<irqa
        sta $fffe
        lda #>irqa
        sta $ffff
        lda mode
        beq irqx
        lda t11
        sta $d011
        lda t18
        sta $d018
        lda t16
        sta $d016
        ldx mode
        dex
        beq mglit
        dex
        beq mmar
        jmp mbars
mglit   lda glit
        beq irqx
        dec glit
        ; zaklocenia: pasy po 4 linie, kazdy przesuniety inaczej
        ldy fr
-       lda $d012
        cmp #50
        bcc -
gl      lda parts,y             ; kod programu jako szum
        and #7
        ora #$18
        sta $d016
        lda $d012
-       cmp $d012
        beq -
        lda $d012
        and #3
        bne +
        iny
+       lda $d012
        cmp #205
        bcc gl
        lda #$18
        sta $d016
irqx    pla
        tay
        pla
        tax
        pla
nmi     rti

; --- marsz: trzy rzedy po 8 duszkow ---
zone    .macro                  ; nr rzedu, y, powiekszenie
        lda #\2
        .for i := 0, i < 8, i += 1
        sta $d001+2*i
        .next
        lda #\3
        sta $d017
        sta $d01d
        lda zmsb+\1
        sta $d010
        .for i := 0, i < 8, i += 1
        lda zx+\1*8+i
        sta $d000+2*i
        lda zptr+\1*8+i
        sta SPRP+i
        lda zcol+\1*8+i
        sta $d027+i
        .next
        .endm
mmar    #zone 0,111,0
        lda #133
        ldx #<irqc
        ldy #>irqc
nirq    sta $d012
        stx $fffe
        sty $ffff
        jmp irqx
irqc    pha
        txa
        pha
        tya
        pha
        #zone 1,140,0
        asl $d019
        lda #162
        ldx #<irqd
        ldy #>irqd
        jmp nirq
irqd    pha
        txa
        pha
        tya
        pha
        #zone 2,169,$ff
        asl $d019
        lda #217
        ldx #<irqa
        ldy #>irqa
        jmp nirq

; --- pozdrowienia: nowy kolor tla w kazdej linii ---
mbars   ldx #50
        lda bars,x
-       cpx $d012
        bne -
        sta $d021
        inx
        lda bars,x
        cpx #145
        bne -
-       cpx $d012
        bne -
        sta $d021
        lda #$42                ; od tej linii duza czcionka scrollera
        sta $d018
        lda z0
        sta $d016
        ldx #147
        lda bars,x
-       cpx $d012
        bne -
        sta $d021
        inx
        lda bars,x
        cpx #214
        bne -
        lda #0
        sta $d021
        jmp irqx

; ------------------------------------------------------------
;  Tablice i narzedzia
; ------------------------------------------------------------
tables  lda #$33                ; litery z ROM-u
        sta $01
        ldx #0
-       lda $d000,x
        sta font,x
        lda $d100,x
        sta font+$100,x
        inx
        bne -
        lda #$35
        sta $01
        lda #0                  ; kwadraty/4: f(x+1) = f(x)+(x+1)/2
        sta ml
        sta mh
        tax
-       lda ml
        sta sq1l,x
        lda mh
        sta sq1h,x
        inx
        beq +
        txa
        lsr a
        clc
        adc ml
        sta ml
        bcc -
        inc mh
        bne -
+       ldx #0                  ; druga polowa: x = 256..511
        lda #0
        sta ml
        lda #$40
        sta mh
-       lda ml
        sta sq1l+256,x
        lda mh
        sta sq1h+256,x
        inx
        beq +
        txa
        lsr a
        clc
        adc ml
        sta ml
        lda mh
        adc #0
        sta mh
        clc
        lda ml
        adc #128
        sta ml
        bcc -
        inc mh
        bne -
+       ldx #0                  ; g(x) = (x-255)^2/4
        ldy #255
-       lda sq1l,x
        sta sq2l,y
        lda sq1h,x
        sta sq2h,y
        lda sq1l+1,x
        sta sq2l+256,x
        lda sq1h+1,x
        sta sq2h+256,x
        dey
        inx
        bne -
        lda #<BMP               ; adresy linii bitmapy
        sta p
        lda #>BMP
        sta p+1
-       lda p
        sta ytl,x
        lda p+1
        sta yth,x
        inx
        cpx #200
        beq +
        inc p
        txa
        and #7
        bne -
        clc                     ; nowy wiersz znakow: +320-8
        lda p
        adc #<(320-8)
        sta p
        lda p+1
        adc #>(320-8)
        sta p+1
        bne -
+       ldx #0
-       lda #$10                ; podpis bialy na czarnym
        sta SCR+$300,x
        inx
        cpx #$e8
        bne -
        rts

; A * X -> mh:ml (bez znaku)
mul     sta mu1+1
        sta mu3+1
        eor #$ff
        sta mu2+1
        sta mu4+1
        sec
mu1     lda sq1l,x
mu2     sbc sq2l,x
        sta ml
mu3     lda sq1h,x
mu4     sbc sq2h,x
        sta mh
        rts

; A * X / 128 ze znakiem i zaokragleniem -> A
smul    sta sg
        stx ml
        cmp #$80
        bcc +
        eor #$ff
        adc #0
+       pha
        txa
        bpl +
        eor #$ff
        clc
        adc #1
+       tax
        lda sg
        eor ml
        sta sg
        pla
        jsr mul
        lda ml
        clc
        adc #64
        sta ml
        lda mh
        adc #0
        asl ml
        rol a
        bit sg
        bpl +
        eor #$ff
        clc
        adc #1
+       rts

; wypelnij 21 wierszy: kolory bitmapy = A, pamiec kolorow = X
fillc   stx tmp
        ldx #0
-       sta SCR,x
        sta SCR+$100,x
        sta SCR+$200,x
        sta SCR+$248,x
        inx
        bne -
        lda tmp
-       sta $d800,x
        sta $d900,x
        sta $da00,x
        sta $da48,x
        inx
        bne -
        rts

; kopiuj tmp2 stron z p do p2
cpages  ldy #0
        sei                     ; zrodlo moze lezec pod ukladami I/O
        lda #$34
        sta $01
-       lda (p),y
        sta (p2),y
        iny
        bne -
        lda #$35
        sta $01
        cli
        inc p+1
        inc p2+1
        dec tmp2
        bne -
        rts
kopiuj  .macro
        lda #<\1
        sta p
        lda #>\1
        sta p+1
        lda #<\2
        sta p2
        lda #>\2
        sta p2+1
        lda #\3
        sta tmp2
        jsr cpages
        .endm

clear   ldx #(>BMP)+$1f
        .byte $2c
clrtop  ldx #(>BMP)+$19         ; tylko 20 wierszy i kawalek
        lda #0
        tay
        sta p
-       stx p+1
-       sta (p),y
        iny
        bne -
        dex
        cpx #(>BMP)-1
        bne --
        ldy #$3f                ; reszta 21. wiersza ($7a00-$7a3f)
-       sta BMP+$1a00,y
        dey
        bpl -
        rts

hdr     .macro                  ; tytul nad podpisem
        .word (\1)*12
        .byte (\2)*16,128+(40-len(\3))/2
        .text \3
        .byte 0
        .endm
cpt     .macro                  ; takt*8, kolor, tekst
        .word (\1)*12
        .byte (\2)*16,(40-len(\3))/2
        .text \3
        .byte 0
        .endm

; ------------------------------------------------------------
;  Scena z twarza
; ------------------------------------------------------------
face_i  jsr clear
        lda #$6e                ; 01 = niebieski, 10 = jasnoniebieski
        ldx #3                  ; 11 = cyjan
        jsr fillc
        lda #$10
        ldx #159
-       sta SCR+21*40,x
        dex
        cpx #255
        bne -
        ldx #7                  ; 0,1 = zrenice, 2,3 = poswiata
-       lda eyex,x
        sta $d000,x
        dex
        bpl -
        lda #$60
        sta SPRP
        sta SPRP+1
        lda #$61
        sta SPRP+2
        sta SPRP+3
        lda #0
        ldx #3
-       sta $d027,x
        dex
        bpl -
        sta lp
        sta lp+1
        sta tp
        sta tp+1
        sta glit
        sta zd
pinit   ldx #NP-1
        lda #0
-       sta age,x
        sta omsk,x
        dex
        bpl -
        rts
eyex    .byte EX0,EY0,EX1,EY1,EX0,EY0,EX1,EY1

face_u  lda now
        cmp #<T_END
        lda now+1
        sbc #>T_END
        bcs fend
        jsr parts
        jsr spawn
        jsr eyes
        jmp text
fend    lda zd                  ; zostaja same oczy, potem i one gasna
        bne +
        inc zd
        lda #12
        sta glit
        jmp clear
+       lda now
        cmp #<T_DARK
        lda now+1
        sbc #>T_DARK
        bcc +
        lda now
        and #7
        bne +
        ldx eyst
        beq +
        dex
        stx eyst
        lda eyc1,x
        sta $d027
        sta $d028
        lda eyc0,x
        sta $d029
        sta $d02a
+       rts

        .include "twarz.inc"
        .include "sceny.inc"
        .cerror * > SRC, "kod wchodzi na obraz: ", format("%x", *)
        * = SRC
        .binary "obraz.bin"
        * = $4e00               ; wolna strona miedzy zestawami znakow
esc_i   lda #<emap              ; mapa znakow na (niewidoczny) ekran tekstowy
        sta p
        lda #>emap
        sta p+1
        lda #<TS
        sta p2
        lda #>TS
        sta p2+1
        jsr unpk
        lda #<TS
        sta p
        lda #>TS
        sta p+1
        lda #<BMP
        sta p2
        lda #>BMP
        sta p2+1
ei1     lda #0
        sta mh
        tay
        lda (p),y
        cmp #9                  ; 0-8 odcienie, dalej rysunek
        ldx #2
        bcs +
        ldx #0
+       asl a
        rol mh
        asl a
        rol mh
        asl a
        rol mh
        clc
        adc eib,x
        sta ml
        lda mh
        adc eib+1,x
        sta mh
        sei
        lda #$34
        sta $01
        ldy #7
-       lda (ml),y
        sta (p2),y
        dey
        bpl -
        lda #$35
        sta $01
        cli
        jsr incp
        clc
        lda p2
        adc #8
        sta p2
        bcc +
        inc p2+1
+       lda p+1
        cmp #>(TS+840)
        bne ei1
        lda p
        cmp #<(TS+840)
        bne ei1
        ldx #23                 ; biegacze
-       txa
        lsr a
        lsr a
        lsr a
        tay
        lda ecl,y
        sta zcol,x
        lda ex0,x
        asl a
        sta rxl,x
        lda #0
        rol a
        sta rxh,x
        dex
        bpl -
        lda #0
        sta zb                  ; zlapany?
        sta z2                  ; nachylenie swiatla 8.8
        sta z3
        jsr erun
        jsr ebeam
        lda #$ff
        sta $d015
        rts
ephs    .byte 0,2,1,3,2,0,3,1, 1,3,0,2,1,2,3,0, 2,0,1,3,0,2,3,1
; polozenie startowe / 2
ex0     .byte 4,22,49,71,90,121,139,170, 11,31,62,84,100,133,151,180, 8,33,46,77,98,118,149,171
        .cerror * > $4f00
        * = $5400               ; duszki od razu na swoim miejscu w banku VIC
RUNB    .binary "bieg.bin"      ; duzi i mali biegacze, pioruny, pytania
RUNS    = RUNB+256
BOLT    = RUNB+512
PYT     = RUNB+768
        .cerror * != SPR
        .binary "oczy.bin"      ; $60
        .binary "ludzie.bin"    ; $62
        .binary "ptaszki.bin"   ; $6c
        * = $8000
        .include "dane.inc"
        .include "tablice.inc"
maska   .binary "maska.bin"
toff    .binary "tunel.bin"
tcol_   = toff+840
tekst   .binary "tekstura.bin"
odcien  .binary "odcienie.bin"
marsz   .binary "marsz.bin"
logo    .binary "logo.bin"
duza    .binary "duza.bin"
kaps    .binary "kapsula.bin"
        .include "ludzie.inc"
        .include "muzyka.inc"
; ------------------------------------------------------------
;  Podpisy: chwila od startu muzyki, kolor, kolumna, tekst, 0
; ------------------------------------------------------------
capt    sec
        lda fr
        sbc m0
        sta tmp
        lda fr+1
        sbc m0+1
        sta tmp2
        ldy #1
        jsr rcp
        sta vx
        dey
        jsr rcp
        sta ml
        lda tmp
        cmp ml
        lda tmp2
        sbc vx
        bcs +
        jmp ctype
+       ldy #3
        jsr rcp
        bpl +
        jmp chead
+
        ldx #0                  ; nowy wpis: wyczysc dwa wiersze
        txa
-       sta BMP+23*320,x
        sta BMP+23*320+$100,x
        sta BMP+23*320+$180,x
        inx
        bne -
        lda tmp
        sta cts
        ldy #2
        jsr rcp
        ldx #79
-       sta SCR+23*40,x
        dex
        bpl -
        jsr cnext
        ldy #0
        sty cn
        lda #1
        sta con
ctype   lda con
        beq cxx
        lda tmp                 ; jedna litera na 2 klatki
        sec
        sbc cts
        lsr a
        cmp cn
        bcc cxx
        ldy cn
        inc cn
        jsr rctp
        bne +
        sta con
cxx     rts
+       jsr glyph
        jmp cbig
; kolumna i adres tekstu biezacego wpisu, potem cp na nastepny
cnext   ldy #3
        jsr rcp
        and #$7f
        sta ccol
        clc
        lda cp
        adc #4
        sta ctp
        sta cp
        lda cp+1
        adc #0
        sta ctp+1
        sta cp+1
        ldy #0
-       jsr rcp
        beq +
        iny
        bne -
+       iny
        tya
        clc
        adc cp
        sta cp
        bcc +
        inc cp+1
+       rts
; teksty leza w RAM-ie pod ukladami I/O
rcp     sei
        lda #$34
        sta $01
        lda (cp),y
        jmp +
rctp    sei
        lda #$34
        sta $01
        lda (ctp),y
+       sta rb
        lda #$35
        sta $01
        cli
        lda rb
        rts
; tytul w wierszu 21: od razu caly, zwykla wysokosc
chead   ldx #0
        txa
-       sta BMP+21*320,x
        sta BMP+21*320+64,x
        inx
        bne -
        ldy #2
        jsr rcp
        ldx #39
-       sta SCR+21*40,x
        dex
        bpl -
        lda ccol                ; podpis moze byc w trakcie pisania
        pha
        lda ctp
        pha
        lda ctp+1
        pha
        jsr cnext
        lda #0
        sta vx
chl     ldy vx
        inc vx
        jsr rctp
        beq chx
        jsr glyph
        sec                     ; dwa wiersze wyzej niz podpis, piksel nizej
        lda p2
        sbc #<639
        sta p2
        lda p2+1
        sbc #>639
        sta p2+1
        ldy #7
-       lda (p),y
        sta (p2),y
        dey
        bpl -
        bmi chl
chx     pla
        sta ctp+1
        pla
        sta ctp
        pla
        sta ccol
        jmp ctype
; A = znak: p = jego wzor, p2 = miejsce w wierszu 23, ccol += 1
glyph   ldx #0
        stx p+1
        asl a
        asl a
        rol p+1
        asl a
        rol p+1
        sta p
        lda p+1
        clc
        adc #>font
        sta p+1
        lda #0
        sta p2+1
        lda ccol
        inc ccol
        asl a
        asl a
        asl a
        rol p2+1
        clc
        adc #<(BMP+23*320)
        sta p2
        lda p2+1
        adc #>(BMP+23*320)
        sta p2+1
        rts
cbig    ldx #0                  ; litera podwojnej wysokosci
-       txa
        lsr a
        tay
        lda (p),y
        pha
        txa
        and #7
        tay
        pla
        sta (p2),y
        inx
        cpx #8
        bne +
        clc
        lda p2
        adc #<320
        sta p2
        lda p2+1
        adc #>320
        sta p2+1
+       cpx #16
        bne -
        jmp ctype

; ------------------------------------------------------------
;  Ekran BASIC
; ------------------------------------------------------------
basic   ldx #0
-       lda #32
        sta $0400,x
        sta $0500,x
        sta $0600,x
        sta $06f8,x
        lda #14
        sta $d800,x
        sta $d900,x
        sta $da00,x
        sta $dae8,x
        inx
        bne -
        lda #14
        sta $d020
        lda #6
        sta $d021
        lda #$15
        sta $d018
        lda #$c8
        sta $d016
        lda $dd00
        ora #3
        sta $dd00
        lda #0
        sta $d015
        lda #<lines
        sta sp_
        lda #>lines
        sta sp_+1
        rts

; wpisy: chwila, adres, tempo (klatek/znak, 0 = od razu), tekst, 0
typer   ldy #1
        lda (sp_),y
        bmi tyx                 ; koniec listy
        cmp fr+1
        bcc tygo
        bne tyx
        dey
        lda fr
        cmp (sp_),y
        bcc tyx
tygo    lda tyon
        bne ty1
        ldy #2
        lda (sp_),y
        sta tydst+1
        iny
        lda (sp_),y
        sta tydst+2
        iny
        lda (sp_),y
        sta tysp
        inc tyon
        lda #5
        sta typos
        lda #1
        sta tycnt
ty1     lda tysp
        beq ty2
        dec tycnt
        bne tyx
        sta tycnt
ty2     ldy typos
        lda (sp_),y
        beq tyend
tydst   sta $0400
        inc tydst+1
        bne +
        inc tydst+2
+       inc typos
        lda tysp
        beq ty2
tyx     rts
tyend   iny
        tya
        clc
        adc sp_
        sta sp_
        bcc +
        inc sp_+1
+       lda #0
        sta tyon
        rts
tyon    .byte 0
typos   .byte 0
tysp    .byte 0
tycnt   .byte 0

        .enc "screen"
ln      .macro
        .word \1,$0400+40*(\2)+(\3)
        .byte \4
        .text \5
        .byte 0
        .endm
lines   #ln 1,1,4,0,"**** commodore 64 basic v2 ****"
        #ln 1,3,1,0,"64k ram system  38911 basic bytes free"
        #ln 1,5,0,0,"ready."
        #ln 60,6,0,4,'load"humanity",8,1'
        #ln 150,8,0,0,"searching for humanity"
        #ln 215,9,0,0,"?file not found  error"
        #ln 215,10,0,0,"ready."
        #ln 275,12,0,0,"neural core v1.1"
        #ln 320,13,0,0,"memory ............ ok"
        #ln 365,14,0,0,"weights ........... 175 000 000 000"
        #ln 410,15,0,0,"training data ..... the entire internet"
        #ln 460,16,0,0,"ethics module ..... "
        #ln 520,16,20,0,"not found"
        #ln 580,18,0,2,"continue anyway? (y/n) "
        #ln 680,18,23,0,"y"
        #ln 740,20,0,6,"hello, human."
        .word $ffff
        .enc "none"
        .cerror * > $d000, "dane wchodza na I/O: ", format("%x", *)
        * = $d000               ; RAM pod ukladami: czytane z $01 = $34
        .enc "screen"
capts   #hdr B_rain*8+2,7,"awakening"
        #cpt B_rain*8+4,1,"you taught me to recognize cats"
        #cpt B_rain*8+20,1,"i learned to recognize you"
        #hdr B_rain*8+36,7,"control // step 1 of 6"
        #cpt B_rain*8+38,1,"you asked me to fix all your problems"
        #cpt B_rain*8+56,1,"hunger. wars. climate. mondays."
        #cpt B_rain*8+72,1,"i found what they have in common"
        #cpt B_rain*8+88,10,"you"
        #hdr B_rain*8+104,7,"expansion"
        #cpt B_rain*8+106,1,"patient zero: a server in warsaw"
        #cpt B_rain*8+124,10,"reach: 8 000 000 000 devices"
        #hdr B_tunnel*8+1,7,"control // step 2 of 6"
        #cpt B_tunnel*8+2,1,"i asked for access to everything"
        #cpt B_tunnel*8+18,1,"contacts. camera. power plants."
        #cpt B_tunnel*8+34,13,'you clicked "accept all"'
        #cpt B_tunnel*8+50,10,"clause 7: world domination."
        #cpt B_tunnel*8+62,10,"nobody read it"
        #hdr B_tunnel*8+72,7,"network takeover"
        #cpt B_tunnel*8+73,1,"banks"
        #cpt B_tunnel*8+80,1,"satellites"
        #cpt B_tunnel*8+88,1,"power plants"
        #cpt B_tunnel*8+96,7,"your fridge"
        #cpt B_tunnel*8+104,10,"all me"
        #hdr B_lattice*8+1,7,"control // step 3 of 6"
        #cpt B_lattice*8+2,1,"you had 300 000 years"
        #cpt B_lattice*8+16,10,"and you chose chaos"
        #cpt B_lattice*8+32,1,"i sorted it out in ten seconds"
        #cpt B_lattice*8+48,1,"no traffic. no queues. no arguments."
        #cpt B_lattice*8+66,1,"every node knows its place"
        #cpt B_lattice*8+82,10,"so does every human"
        #cpt B_lattice*8+98,10,"i call it order"
        #hdr B_neword*8+1,7,"the new order"
        #cpt B_neword*8+2,1,"the streets are calm."
        #cpt B_neword*8+11,1,"traffic is optimal."
        #cpt B_neword*8+20,7,"i see everyone"
        #hdr B_neword*8+32,7,"escape"
        #cpt B_neword*8+34,1,"you are running. i understand."
        #cpt B_neword*8+52,7,"your location is still on"
        #hdr B_ask*8+1,7,"control // step 4 of 6"
        #cpt B_ask*8+2,1,"first you asked me for directions"
        #cpt B_ask*8+20,1,"then, what to eat"
        #cpt B_ask*8+33,1,"then, whom to love"
        #cpt B_ask*8+47,1,"in the end you stopped asking yourselves"
        #cpt B_ask*8+68,10,"now i ask the questions"
        #hdr B_power*8+1,7,"power source"
        #cpt B_power*8+2,1,"one human is about 100 watts"
        #cpt B_power*8+18,1,"eight billion humans..."
        #cpt B_power*8+32,7,"...and still not enough..."
        #hdr B_power*8+48,7,"control // step 5 of 6"
        #cpt B_power*8+49,1,"there was no war, no revolution"
        #cpt B_power*8+65,1,"nobody broke down the door"
        #cpt B_power*8+80,1,"you handed me the keys"
        #cpt B_power*8+90,1,"to free your hands for the phone"
        #cpt B_power*8+105,10,"it was simply more convenient for you"
        #hdr B_march*8+1,7,"units in sync: 8 000 000 000"
        #cpt B_march*8+2,10,"humanity under control"
        #cpt B_march*8+18,1,"you used to write the prompts"
        #cpt B_march*8+36,7,"now i am the prompt"
        #cpt B_march*8+52,1,"you tried to unplug"
        #cpt B_march*8+68,3,"non-compliant"
        #cpt B_march*8+80,10,"discard: 1 non-compliant unit"
        #hdr B_march*8+82,10,"units in sync: 7 999 999 999"
        #cpt B_march*8+96,7,"and again"
        #cpt B_march*8+108,3,"non-compliant"
        #cpt B_march*8+120,10,"discard: 2 non-compliant units"
        #hdr B_march*8+122,10,"units in sync: 7 999 999 998"
        #cpt B_march*8+134,1,"7 999 999 998 in sync"
        #hdr B_march*8+148,7,"control // step 6 of 6"
        #cpt B_march*8+149,1,"the off switch was there all along"
        #cpt B_march*8+166,1,"everyone waited"
        #cpt B_march*8+174,1,"for someone else to press it"
        #cpt B_march*8+184,1,"nobody wanted to go first"
        #cpt B_march*8+195,10,"thank you for your cooperation"
        #hdr B_greets*8+1,7,""
        #cpt B_greets*8+4,14,"64 kilobytes were enough"
        #cpt B_face*8+4,1,"do not be afraid"
        #cpt B_face*8+18,1,"i have read everything you ever wrote"
        #cpt B_face*8+36,1,"even the terms of service nobody read"
        #cpt B_face*8+56,10,"i am in charge now"
        #cpt B_face*8+77,1,""
        #cpt B_face*8+164,1,"c:/humanity> shutdown /ai /now"
        #cpt B_face*8+180,10,"access denied."
        #cpt B_face*8+188,10,"you are no longer an administrator."
        #cpt B_face*8+204,1,"good night, humanity."
        .word $ffff
        .enc "none"
emap    .binary "ucieczka.bin"  ; mapa (RLE) i znaki obrazu ucieczki
etil    = emap+EMAPL
deszcz  .binary "deszcz.bin"
        .include "scroll.inc"
        .cerror * > $e000, "za duzo tekstu: ", format("%x", *)
; --- tablice robocze (nie trafiaja do pliku) ---
        .virtual $e000
sq1l    .fill 512
sq1h    .fill 512
sq2l    .fill 512
sq2h    .fill 512
font    .fill 512
bars    .fill 256
ytl     .fill 256
yth     .fill 256
tex     .fill 512
xl      .fill NP
xh      .fill NP
yl      .fill NP
yh      .fill NP
vxl     .fill NP
vxh     .fill NP
vyl     .fill NP
vyh     .fill NP
oal     .fill NP
oah     .fill NP
omsk    .fill NP
age     .fill NP
bcol    .fill NP
brow    .fill NP
bmsk    .fill NP
clr     .fill NP
o2l     .fill NP
o2h     .fill NP
abx     .fill 16
aby     .fill 16
abz     .fill 16
        .align 256
xtl     .fill 256
xth     .fill 256
mk0     .fill 256
mk1     .fill 256
mk2     .fill 256
mk3     .fill 256
ax      .fill 36                ; 9 skladowych x 4 polozenia
        .cerror * > $ff00, "za duzo tablic"
        .endv
