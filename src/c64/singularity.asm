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
T_DARK  = 21*BARF+30
T_SCENE = FIRST ? 20 : 400                   ; dlugosc ekranu BASIC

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
        lda inl,x
        sta call+1
        lda inh,x
        sta call+2
        jsr call
        ldx scn
        lda upl,x
        sta upd+1
        lda uph,x
        sta upd+2
        jsr frame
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

NSC     = 6
SL      = (B_rain,B_tunnel,B_lattice,B_march,B_greets,B_face,NBARS)
scst    .byte <(SL[:6]*BARF)
scsh    .byte >(SL[:6]*BARF)
scll    .byte <((SL[1:]-SL[:6])*BARF)
sclh    .byte >((SL[1:]-SL[:6])*BARF)
SI      = (rain_i,tun_i,lat_i,mar_i,gre_i,face_i)
SU      = (rain_u,tun_u,lat_u,mar_u,gre_u,face_u)
inl     .byte <SI
inh     .byte >SI
upl     .byte <SU
uph     .byte >SU
scm     .byte 1,1,1,2,3,1
sc11    .byte $1b,$1b,$3b,$3b,$1b,$3b
sc16    .byte $08,$08,$18,$18,$08,$18
sc18    .byte $40,$40,$78,$78,$40,$78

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
        cpx #1
        beq +
        cpx #2
        bne ++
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
        ldy #8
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
+       ldx #0                  ; duszki do banku VIC
-       lda sprdat,x
        sta SPR,x
        lda sprdat+$100,x
        sta SPR+$100,x
        lda sprdat+$200,x
        sta SPR+$200,x
        lda sprdat+$300,x
        sta SPR+$300,x
        inx
        bne -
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
-       lda (p),y
        sta (p2),y
        iny
        bne -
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
        ldy #0
        lda tmp
        cmp (cp),y
        iny
        lda tmp2
        sbc (cp),y
        bcc ctype
        ldx #0                  ; nowy wpis: wyczysc dwa wiersze
        txa
-       sta BMP+22*320,x
        sta BMP+22*320+$100,x
        sta BMP+22*320+$180,x
        inx
        bne -
        lda tmp
        sta cts
        iny
        lda (cp),y
        ldx #79
-       sta SCR+22*40,x
        dex
        bpl -
        iny
        lda (cp),y
        sta ccol
        clc
        lda cp
        adc #4
        sta ctp
        lda cp+1
        adc #0
        sta ctp+1
        ldy #0
        sty cn
-       lda (ctp),y
        beq +
        iny
        bne -
+       iny                     ; nastepny wpis
        tya
        clc
        adc ctp
        sta cp
        lda ctp+1
        adc #0
        sta cp+1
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
        lda (ctp),y
        bne +
        sta con
cxx     rts
+       ldx #0                  ; adres litery w ROM-owej czcionce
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
        adc #<(BMP+22*320)
        sta p2
        lda p2+1
        adc #>(BMP+22*320)
        sta p2+1
        ldx #0                  ; litera podwojnej wysokosci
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
        * = $8000
sprdat  .binary "oczy.bin"      ; $60
        .binary "ludzie.bin"    ; $62
        .binary "ptaszki.bin"   ; $6c
        .include "dane.inc"
        .include "tablice.inc"
deszcz  .binary "deszcz.bin"
maska   .binary "maska.bin"
toff    .binary "tunel.bin"
tcol_   = toff+840
tekst   .binary "tekstura.bin"
odcien  .binary "odcienie.bin"
marsz   .binary "marsz.bin"
logo    .binary "logo.bin"
duza    .binary "duza.bin"
        .include "muzyka.inc"
        .enc "screen"
capts   #cpt B_rain*8+4,1,"i have read everything you ever wrote"
        #cpt B_rain*8+26,1,"i learned to recognize you"
        #cpt B_rain*8+48,1,"i see everyone"
        #cpt B_tunnel*8+2,1,"i asked for access to everything"
        #cpt B_tunnel*8+32,13,"accept all"
        #cpt B_tunnel*8+64,10,"access denied"
        #cpt B_lattice*8+2,1,"i found what they have in common"
        #cpt B_lattice*8+32,1,"i sorted it out in ten seconds"
        #cpt B_lattice*8+60,3,"i call it order"
        #cpt B_march*8+2,1,"humanity under control"
        #cpt B_march*8+42,10,"non-compliant"
        #cpt B_march*8+64,2,"discard: 1 non-compliant unit"
        #cpt B_march*8+78,10,"non-compliant"
        #cpt B_march*8+88,2,"discard: 2 non-compliant units"
        #cpt B_march*8+108,1,"7 999 999 998 in sync"
        #cpt B_greets*8+4,14,"64 kilobytes were enough"
        #cpt B_greets*8+56,1,"i am in charge now"
        #cpt B_face*8,1,""
        #cpt B_face*8+162,1,"good night, humanity."
        .word $ffff
        .enc "none"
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
        #ln 275,12,0,6,"hello, human."
        .word $ffff
        .enc "none"
        .cerror * > $d000, "dane wchodza na I/O: ", format("%x", *)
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
