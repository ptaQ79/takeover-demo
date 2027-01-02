; ============================================================
;  sceny.inc - deszcz, tunel, krata, marsz, pozdrowienia
; ============================================================

; ---------- 1. cyfrowy deszcz; zostawia po sobie oko ----------
rain_i  #kopiuj deszcz,CH1,2
        lda #0
        tax
-       sta TS,x
        sta TS+$100,x
        sta TS+$200,x
        sta TS+$300,x
        inx
        bne -
        tax
        jsr fillc
        lda #$10
        ldx #79
-       sta SCR+21*40,x
        dex
        bpl -
        ldx #39
-       jsr rnew
        dex
        bpl -
        rts
rnew    jsr random
        and #31
        eor #$ff
        sta rhy,x
        jsr random
        and #3
        tay
        lda rsp,y
        sta rspd,x
        sta rcnt,x
        rts
rsp     .byte 2,2,3,4
rhy     = xl
rspd    = xh
rcnt    = yl

rain_u  lda #0                  ; od 3. taktu deszcz odslania oko
        sta z1
        lda now
        cmp #$f0
        lda now+1
        sbc #0
        bcc +
        inc z1
+       ldx #39
rl      dec rcnt,x
        bne rn
        lda rspd,x
        sta rcnt,x
        inc rhy,x
        lda rhy,x
        bmi rn
        cmp #34
        bcc +
        jmp rre
+
        cmp #21
        bcs +
        jsr rowp                ; glowa: nowy znak, biala
        jsr rchar
        sta (p2),y
        lda #1
        sta (p),y
+       lda #13
        ldy #1
        jsr rcol
        lda #5
        ldy #3
        jsr rcol
        lda #11
        ldy #8
        jsr rcol
        lda rhy,x               ; koniec ogona: czern albo kawalek oka
        sec
        sbc #12
        bcc rn
        cmp #21
        bcs rn
        jsr rowp
        lda z1
        beq +
        lda p
        clc
        adc #<maska
        sta p2
        lda p+1
        adc #>(maska-$d800)
        sta p2+1
        lda now+1               ; od slowa "you" oko robi sie czerwone
        cmp #4
        lda (p2),y
        bcc +
        beq +
        and #7
        tay
        lda rred,y
        pha
        txa
        tay
        pla
+       sta (p),y
rn      dex
        bpl rl
        ldx #6                  ; kilka znakow miga
-       jsr random
        sta p
        jsr random
        and #3
        cmp #3
        beq +
        ora #>TS
        sta p+1
        jsr rchar
        ldy #0
        sta (p),y
+       dex
        bne -
        rts
; progi faz kraty: parzyste dla odmiany 0, nieparzyste dla 1
LPH     = (4*BARF,0, 10*BARF,4*BARF, 12*BARF,6*BARF)
lphl    .byte <LPH
lphh    .byte >LPH
rred    .byte 10,0,2,0,0,0,0,10
rre     lda now+1               ; pod koniec nowe krople juz nie spadaja
        cmp #6
        bcs +
        jsr rnew
        jmp rn
+       lda #33
        sta rhy,x
        bne rn
; kolor A w wierszu glowa-Y
rcol    sta tmp2
        sty tmp
        lda rhy,x
        sec
        sbc tmp
        bcc +
        cmp #21
        bcs +
        jsr rowp
        lda tmp2
        sta (p),y
+       rts
; A = wiersz, X = kolumna -> p = kolory, p2 = znaki, Y = X
rowp    asl a
        asl a
        asl a                   ; *8
        sta p
        ldy #0
        sty p+1
        asl a
        rol p+1
        asl a
        rol p+1                 ; *32
        adc p
        sta p
        sta p2
        lda p+1
        adc #0
        pha
        ora #>TS
        sta p2+1
        pla
        ora #$d8
        sta p+1
        txa
        tay
        rts
rchar   jsr random
        and #63
        bne +
        lda #7
+       rts

; ---------- 2. tunel "accept all" ----------
tun_i   ldx #71
-       lda odcien,x
        sta CH1,x
        dex
        bpl -
        ldx #0
-       lda tekst,x
        sta tex,x
        sta tex+$100,x
        inx
        bne -
        ldy var
        jsr tpaint
        sei                     ; znaki zapytania spod I/O
        lda #$34
        sta $01
        ldx #0
-       lda pytania,x
        sta DSPR,x
        inx
        bne -
        lda #$35
        sta $01
        cli
        ldx #7
-       txa
        asl a
        asl a
        asl a
        asl a
        sta tz,x
        jsr tnew
        dex
        bpl -
        lda #0
        sta z2
        sta z3
        sta z4
        sta zb
        rts
tz      = xl
tang    = xh
tnew    jsr random
        sta tang,x
        rts

tun_u   lda z2                  ; co druga klatka: 25 obrazow na sekunde
        eor #1
        sta z2
        bne +
        jmp tspr
+       ldy var                 ; ruch w glab albo na zewnatrz
        lda z3
        clc
        adc tdir,y
        sta z3
        sta t1+1
        sta t2+1
        sta t3+1
        sta t4+1
        ldx #210
tl_     ldy toff-1,x
t1      lda tex,y
        sta TS-1,x
        ldy toff+209,x
t2      lda tex,y
        sta TS+209,x
        ldy toff+419,x
t3      lda tex,y
        sta TS+419,x
        ldy toff+629,x
t4      lda tex,y
        sta TS+629,x
        dex
        bne tl_
        rts
tspr    ldx #2                  ; obrot: po 2 wiersze tekstury, stad skret
trot    lda z4
        asl a
        asl a
        asl a
        asl a
        tay
        inc z4
        lda z4
        and #15
        sta z4
        lda tex,y
        pha
        lda #15
        sta tmp
-       lda tex+1,y
        sta tex,y
        sta tex+$100,y
        iny
        dec tmp
        bne -
        pla
        sta tex,y
        sta tex+$100,y
        dex
        bne trot
        lda var                 ; "clause 7": wszystko czerwienieje
        ora zb
        bne tsp
        lda now
        cmp #<600
        lda now+1
        sbc #>600
        bcc tsp
        inc zb
        ldy #2
        jsr tpaint
tsp     lda #0
        sta z5
        ldx #7
tsl     lda tz,x
        clc
        adc #2
        bpl +
        jsr tnew
        lda #0
+       sta tz,x
        lsr a
        lsr a
        lsr a
        lsr a
        lsr a
        clc
        ldy var
        adc tspr0,y
        sta TS+$3f8,x
        ldy tz,x
        lda rtab,y
        sta z6                  ; promien
        lda tang,x
        clc
        adc #1
        sta tang,x
        tay
        stx z7
        lda sinus+64,y
        jsr trad
        sta z8                  ; przesuniecie x
        lda sg
        sta z9
        ldx z7
        ldy tang,x
        lda sinus,y
        jsr trad
        ldx z7
        bit sg
        bmi +
        cmp #66
        bcs tout
        adc #123
        bne ++
+       cmp #80
        bcs tout
        sta tmp
        lda #123
        sec
        sbc tmp
+       sta tmp2                ; y
        bit z9
        bmi +
        lda z8
        cmp #150
        bcs tout
        clc
        adc #172
        jmp ++
+       lda z8
        cmp #150
        bcs tout
        lda #172
        sec
        sbc z8
        clc
+       php
        pha
        txa
        asl a
        tay
        pla
        sta $d000,y
        lda tmp2
        sta $d001,y
        plp
        bcc +
        lda z5
        ora bits,x
        sta z5
+       lda var
        asl a
        ora zb
        tay
        lda tscol,y
        ldy tz,x
        cpy #80
        bcc +
        lda #1
+       sta $d027,x
tnx     dex
        bmi +
        jmp tsl
+
        lda z5
        sta $d010
        lda #$ff
        sta $d015
        rts
tout    lda #0
        sta tz,x
        txa
        asl a
        tay
        lda #0
        sta $d001,y
        jsr tnew
        jmp tnx
; A = sinus, z6 = promien -> A = |A|*z6/128, znak w sg
trad    sta sg
        cmp #$80
        bcc +
        eor #$ff
        adc #0
+       ldx z6
        jsr mul
        asl ml
        lda mh
        rol a
        rts
bits    .byte 1,2,4,8,16,32,64,128
tdir    .byte $10,$f0
tspr0   .byte $6c,(DSPR-$4000)/64
tscol   .byte 13,10,14,14
; kolory wedlug odleglosci: Y = 0 zielony, 1 fioletowy, 2 czerwony
tpaint  tya
        asl a
        asl a
        tay
        lda tpal,y
        sta tcur
        lda tpal+1,y
        sta tcur+11
        lda tpal+2,y
        sta tcur+5
        lda tpal+3,y
        sta tcur+13
        ldx #0
-       ldy tcol_,x
        lda tcur,y
        sta $d800,x
        ldy tcol_+210,x
        lda tcur,y
        sta $d800+210,x
        ldy tcol_+420,x
        lda tcur,y
        sta $d800+420,x
        ldy tcol_+630,x
        lda tcur,y
        sta $d800+630,x
        inx
        cpx #210
        bne -
        rts
tpal    .byte 0,11,5,13, 0,6,4,14, 0,9,2,10
tcur    .fill 16

; ---------- 3. chaos uklada sie w krate, wlatujemy w srodek ----------
lat_i   jsr clrtop
        jsr ltab
        lda #$2a                ; chaos jest czerwony
        ldy var
        beq +
        lda #$28                ; druga krata: zar
+       ldx #7
        jsr fillc
        lda #0
        ldx #39
-       sta SCR+20*40,x
        dex
        bpl -
        ldx #NP-1
        lda #0
-       sta omsk,x
        jsr random
        and #127
        sec
        sbc #64
        sta xh,x
        jsr random
        and #127
        sec
        sbc #64
        sta yh,x
        jsr random
        sta vxl,x
        jsr random
        sta vyl,x
        asl vxl,x               ; liczone co drugi obraz, wiec dwa razy szybciej
        asl vyl,x
        jsr random
        ldy #0
        lsr a
        bcc +
        dey
+       pha
        tya
        sta vxh,x
        pla
        ldy #0
        lsr a
        bcc +
        dey
+       tya
        sta vyh,x
        lda #0
        dex
        bpl -
        sta z0                  ; kat a
        sta zd
        ldx var
        beq +
        ldx #NP-1               ; od razu ulozona
-       sta xh,x
        sta yh,x
        dex
        bpl -
        lda #100
        sta zd
+
        lda #20
        sta z1                  ; kat b
        lda #150
        sta z2                  ; odleglosc
        lda #0
        sta z3                  ; parzystosc klatek
        rts

lat_u   lda fr                  ; obraz co najmniej co 2 klatki
        sec
        sbc z3
        cmp #2
        bcs +
        rts
+       lda fr
        sta z3
        ldx var                 ; faza: 0 chaos, 1 porzadek, 2 ustawianie, 3 lot
        lda #0
        sta z4
        ldy #3
-       lda now
        cmp lphl,x
        lda now+1
        sbc lphh,x
        bcc +
        inc z4
        inx
        inx
        dey
        bne -
+       lda z4
        beq lrot
        inc zd                  ; liczy obrazy od chwili porzadku
        lda zd
        cmp #1
        beq +
        cmp #200
        bcc lrot
        dec zd
        bne lrot
+        lda #$6e
        ldx #1
        jsr fillc
lrot    lda z4
        cmp #2                  ; w obu odmianach
        bcs +
        inc z0
        lda z4
        bne lr2
        inc z0                  ; w chaosie szybciej
        jmp lr2
+       lda z0                  ; dokrec do pelnej cwiartki
        and #63
        beq +
        inc z0
+       lda z1
        and #63
        beq +
        inc z1
+       jmp lr3
lr2     lda now
        and #2
        bne lr3
        inc z1
lr3     lda z4
        cmp #3
        bne lmat
        sec                     ; lot: krata bez konca
        lda z2
        sbc #3
        cmp #79
        bcs +
        adc #36
+       sta z2

; --- macierz obrotu: 9 skladowych, kazda *(-54,-18,18,54) ---
lmat    ldy z0
        lda sinus,y
        sta z5                  ; sa
        lda sinus+64,y
        sta z6                  ; ca
        ldy z1
        lda sinus,y
        sta z7                  ; sb
        lda sinus+64,y
        sta z8                  ; cb
        ldy #0
        lda z6                  ; A = (ca, sa*sb, -sa*cb)
        jsr lax
        lda z5
        ldx z7
        jsr smu1
        jsr lax
        lda z5
        ldx z8
        jsr smu1
        jsr neg
        jsr lax
        lda #0                  ; B = (0, cb, sb)
        jsr lax
        lda z8
        jsr lax
        lda z7
        jsr lax
        lda z5                  ; C = (sa, -ca*sb, ca*cb)
        jsr lax
        lda z6
        ldx z7
        jsr smu1
        jsr neg
        jsr lax
        lda z6
        ldx z8
        jsr smu1
        jsr lax
        ldx #15                 ; sumy A+B dla 16 par
-       txa
        and #3
        tay
        lda ax,y
        sta tmp
        lda ax+4,y
        sta tmp2
        lda ax+8,y
        sta z9
        txa
        lsr a
        lsr a
        tay
        clc
        lda ax+12,y
        adc tmp
        sta abx,x
        clc
        lda ax+16,y
        adc tmp2
        sta aby,x
        clc
        lda ax+20,y
        adc z9
        sta abz,x
        dex
        bpl -

; --- 64 punkty ---
        lda z4                  ; bladzenie liczymy co drugi raz dla kazdego
        cmp #2
        bcs lsettl
        lda zd
        cmp #100                ; po powrocie wszystkich szkoda czasu
        bcc +
lsettl  lda #1
        .byte $2c
+       lda #0
        sta z6
        inc z7_
        ldx #63
lpt     stx za
        txa
        and #15
        sta zc
        cmp #15                 ; nowa warstwa: dodajniki wprost do kodu
        bne +
        txa
        lsr a
        lsr a
        lsr a
        lsr a
        tay
        lda ax+24,y
        sta ladx+1
        lda ax+28,y
        sta lady+1
        lda ax+32,y
        sta ladz+1
+       lda omsk,x              ; zmaz stary
        beq lclr
        sta tmp
        ldy #0
        lda oal,x
        sta p
        lda oah,x
        sta p+1
        lda (p),y
        eor tmp
        sta (p),y
        iny
        lda (p),y
        eor tmp
        sta (p),y
        lda o2h,x
        beq lnb
        sta p+1
        lda o2l,x
        sta p
        lda (p),y
        eor tmp
        sta (p),y
        dey
        lda (p),y
        eor tmp
        sta (p),y
lnb     lda #0
        sta omsk,x
lclr    lda z6
        bne +
        txa
        eor z7_
        lsr a
        bcs +
        jsr lmove
+       ldy zc
        clc
        lda abz,y
ladz    adc #0
        bmi +
        clc
        adc z2
        bcs loff
        bcc ++
+       clc
        adc z2
        bcc loff
+       tax
        lda persp,x
        cmp #255
        bne +
loff    ldx za
        jmp lnx
+       sta z9                  ; skala: od razu do obu mnozen
        sta lx1+1
        sta lx3+1
        sta ly1+1
        sta ly3+1
        eor #$ff
        sta lx2+1
        sta lx4+1
        sta ly2+1
        sta ly4+1
        clc                     ; x
        lda abx,y
ladx    adc #0
        sta sg
        bpl +
        clc
        eor #$ff
        adc #1
+       tax
        sec
lx1     lda sq1l,x
lx2     sbc sq2l,x
        sta ml
lx3     lda sq1h,x
lx4     sbc sq2h,x
        asl ml
        rol a
        cmp #96
        bcs loff
        ldx za
        bit sg
        bpl +
        eor #$ff
        sec
        adc #80
        bcs ++                  ; C=1 tylko gdy wynik >= 0
        bcc loff
+       adc #80
+       clc
        adc xh,x
        cmp #160
        bcs loff
        sta z5
        clc                     ; y
        lda aby,y
lady    adc #0
        sta sg
        bpl +
        clc
        eor #$ff
        adc #1
+       tax
        sec
ly1     lda sq1l,x
ly2     sbc sq2l,x
        sta ml
ly3     lda sq1h,x
ly4     sbc sq2h,x
        cmp #26
        bcs loff2
        asl ml
        rol a
        asl ml
        rol a
        ldx za
        bit sg
        bpl +
        eor #$ff
        sec
+       adc #80
        clc
        adc yh,x
        cmp #158
        bcs loff2
        and #$fe                ; pary linii zawsze w jednym znaku
        tay
        ldx z5
        clc
        lda ytl,y
        adc xtl,x
        sta p
        lda yth,y
        adc xth,x
        sta p+1
        lda z9                  ; blisko = jasno i duzo
        cmp #62
        bcs lnear
        cmp #50
        lda mk0,x
        bcc +
        lda mk1,x
+       ldx za
        sta omsk,x
        sta tmp
        lda #0
        sta o2h,x
        beq lput
loff2   ldx za
        jmp lnx
lnear   cmp #84
        lda mk2,x
        bcc +
        lda mk3,x
+       sta tmp
        clc
        lda ytl+2,y
        adc xtl,x
        sta p2
        lda yth+2,y
        adc xth,x
        sta p2+1
        ldx za
        sta o2h,x
        lda p2
        sta o2l,x
        lda tmp
        sta omsk,x
        ldy #0
        eor (p2),y
        sta (p2),y
        iny
        lda (p2),y
        eor tmp
        sta (p2),y
lput    lda p
        sta oal,x
        lda p+1
        sta oah,x
        ldy #0
        lda (p),y
        eor tmp
        sta (p),y
        iny
        lda (p),y
        eor tmp
        sta (p),y
lnx     dex
        bmi +
        jmp lpt
+       rts
z7_     .byte 0
lmsk    .byte $40,$10,$04,$01, $80,$20,$08,$02, $a0,$28,$0a,$02, $f0,$3c,$0f,$03
; tablice dla x = 0..255: bajt w wierszu i cztery maski
ltab    ldx #0
-       txa
        and #$fc
        asl a
        sta xtl,x
        lda #0
        rol a
        sta xth,x
        txa
        and #3
        tay
        lda lmsk,y
        sta mk0,x
        lda lmsk+4,y
        sta mk1,x
        lda lmsk+8,y
        sta mk2,x
        lda lmsk+12,y
        sta mk3,x
        inx
        bne -
        rts

; odchylenie punktu X: bladzenie albo powrot na miejsce
lmove   lda z4
        bne lord
        clc
        lda xl,x
        adc vxl,x
        sta xl,x
        lda xh,x
        adc vxh,x
        cmp #64                 ; odbicie od +-64
        bcc +
        cmp #192
        bcs +
        lda vxh,x
        eor #$ff
        sta vxh,x
        lda vxl,x
        eor #$ff
        sta vxl,x
        jmp ++
+       sta xh,x
+       clc
        lda yl,x
        adc vyl,x
        sta yl,x
        lda yh,x
        adc vyh,x
        cmp #64
        bcc +
        cmp #192
        bcs +
        lda vyh,x
        eor #$ff
        sta vyh,x
        lda vyl,x
        eor #$ff
        sta vyl,x
        rts
+       sta yh,x
        rts
lord    cmp #2
        bcs lzero
        lda now                 ; punkty wracaja jeden po drugim
        sec
        sbc #<(4*BARF)
        sta tmp
        lda now+1
        sbc #>(4*BARF)
        bne +
        txa
        cmp tmp
        bcs lmx
+       lda xh,x                ; x -= x/4
        jsr sh8
        sec
        lda xl,x
        sbc tmp
        sta xl,x
        lda xh,x
        sbc tmp2
        sta xh,x
        lda yh,x
        jsr sh8
        sec
        lda yl,x
        sbc tmp
        sta yl,x
        lda yh,x
        sbc tmp2
        sta yh,x
        lda xh,x                ; -1 to juz zero
        cmp #255
        bne +
        lda #0
        sta xh,x
        sta xl,x
+       lda yh,x
        cmp #255
        bne lmx
        lda #0
        sta yh,x
        sta yl,x
lmx     rts
lzero   lda #0
        sta xh,x
        sta yh,x
        rts
; A (starszy bajt, ze znakiem) /4 -> tmp2:tmp
sh8     ldy #0
        sty tmp
        ldy #2
-       cmp #$80
        ror a
        ror tmp
        dey
        bne -
        sta tmp2
        rts
neg     eor #$ff
        clc
        adc #1
        rts
smu1    sty z9                  ; iloczyn sinusow, 126 -> 127
        jsr smul
        cmp #126
        bne +
        lda #127
+       ldy z9
        rts
; A = skladowa: zapisz 4 polozenia pod ax+Y, Y += 4
lax     sty z9
        pha
        ldx #54
        jsr smul
        ldy z9
        sta ax+3,y
        jsr neg
        sta ax,y
        pla
        ldx #18
        jsr smul
        ldy z9
        sta ax+2,y
        jsr neg
        sta ax+1,y
        iny
        iny
        iny
        iny
        rts

; ---------- 4. marsz pod okiem, dwa razy DISCARD ----------
mar_i   lda #<marsz             ; rozpakuj obraz
        sta p
        lda #>marsz
        sta p+1
        lda #<BMP
        sta p2
        lda #>BMP
        sta p2+1
mrl     ldy #0
        lda (p),y
        cmp #127
        beq mre
        bcs mrep
        tax                     ; X+1 bajtow wprost
-       jsr incp
        lda (p),y
        jsr putp
        dex
        bpl -
        jsr incp
        jmp mrl
mrep    sbc #126
        tax
        jsr incp
        lda (p),y
-       jsr putp
        dex
        bne -
        jsr incp
        jmp mrl
mre     lda #$92
        ldx #8
        jsr fillc
        ldx #23
-       lda zx0,x
        sta zx,x
        lda zc0,x
        sta zcol,x
        dex
        bpl -
        lda #0
        sta z0                  ; ilu buntownikow juz bylo
        sta z1                  ; blysk
        sta z2                  ; rozsypywanie: ile krokow zostalo
        tax                     ; po tunelu leza tu znaki zapytania
-       sta DSPR,x
        inx
        bne -
        lda #$88
        sta zmsb+2
        jsr mptr
        lda #$ff
        sta $d015
        rts
incp    inc p
        bne +
        inc p+1
+       rts
putp    sta (p2),y
        inc p2
        bne +
        inc p2+1
+       rts

; nowy porzadek: uciekinier biegnie przed szeregiem na wolne miejsce
esc_u   jsr mptr
        lda #0
        sta $d021
        sec
        lda now
        sbc #<(4*BARF+24)
        sta z4
        lda now+1
        sbc #>(4*BARF+24)
        bcc escno               ; jeszcze go nie ma
        bne escok
        lda z4
        cmp #216
        bcs escst
        lsr a                   ; x = 10 + t*5/4
        lsr a
        clc
        adc z4
        ldy #$08
        bcc +
        ldy #$88
+       adc #9
        bcc +
        ldy #$88
+       sta zx+23
        sty zmsb+2
        lda z4                  ; szybki krok
        lsr a
        lsr a
        and #3
        ora #$64
        sta zptr+23
        lda #3
escp    sta zcol+23
        lda #SPACEP
        sta zptr+19
        rts
escno   lda #SPACEP
        sta zptr+23
        sta zptr+19
        rts
escst   lda #$88                ; oko go widzi
        sta zmsb+2
        lda #<NEAR3
        sta zx+23
        lda #$64
        sta zptr+23
        lda #10
        bne escp
escok   lda z4                  ; i juz ma uprzaz
        cmp #60
        lda now+1
        sbc #2
        bcc escst
        lda #11
        sta zcol+23
        rts

mar_u   lda z1                  ; blysk tla
        beq +
        dec z1
        ldy #2
        lda z1
        and #4
        bne ++
+       ldy #0
+       sty $d021
        jsr mptr
        lda now+1               ; takt*96: porownania w jednostkach 32 klatek
        sta tmp
        lda now
        ldy #5
-       lsr tmp
        ror a
        dey
        bne -
        sta z3                  ; now/32, 3 = takt
        cmp #20
        bcc mnone
        ldx #1                  ; buntownik 1: srodkowy lewy
        cmp #30
        bcc mreb
        beq mhit1
        cmp #36
        bcc mnone
        ldx #2
        cmp #45
        bcc mreb
        beq mhit2
        cmp #52
        bcc mnone
        lda zc0+20+1            ; na ich miejsca wchodza nastepni
        sta zcol+20+1
        sta zcol+20+2
        rts
mnone   lda #0                  ; puste miejsca po nich
        ldx z0
        beq ++
        dex
        beq +
        ldx z2
        bne mdis2
        jsr mgone2
+       ldx z2
        bne mdis1
        jmp mgone1
+       rts
mdis1   ldx #1
        jmp mdis
mdis2   jsr mgone1
        ldx #2
        jmp mdis
mgone1  lda #SPACEP
        sta zptr+20+1
        sta zptr+16+1
        rts
mgone2  lda #SPACEP
        sta zptr+20+2
        sta zptr+16+2
        rts

; buntownik X: staje, bez uprzezy, w ludzkim kolorze
mreb    lda #SPACEP
        sta zptr+16,x
        lda #$64
        sta zptr+20,x
        lda #3
        sta zcol+20,x
        cpx #2
        bne +
        jmp mgone1
+       rts
mhit1   lda z0
        bne mnone
        beq +
mhit2   lda z0
        cmp #2
        bcs mnone
+       inc z0
        lda #16
        sta z1
        lda #40
        sta z2
        ldy #63                 ; kopia postaci do rozsypania
-       lda SPR+4*64,y
        sta DSPR,y
        dey
        bpl -
        jmp mnone
mdis    lda #SPACEP
        sta zptr+16,x
        lda #(DSPR-$4000)/64
        sta zptr+20,x
        lda z2
        lsr a
        lsr a
        lsr a
        tay
        lda mdc,y
        sta zcol+20,x
        dec z2
        lda z2
        and #3
        bne +
        ldy #59                 ; piksele znikaja losowo i osypuja sie
-       jsr random
        ora rnd
        and DSPR,y
        sta DSPR+3,y
        dey
        bpl -
        lda #0
        sta DSPR
        sta DSPR+1
        sta DSPR+2
+       rts
mdc     .byte 9,2,10,7,1,1

mptr    lda now                 ; krok co szesnastke*2
        sta tmp
        lda now+1
        sta tmp2
        lda mph
        dec mcnt
        bne +
        lda #12
        sta mcnt
        inc mph
        lda mph
+       and #3
        sta tmp
        ldx #7
-       txa
        clc
        adc tmp
        and #1
        ora #$62
        sta zptr,x
        txa
        clc
        adc tmp
        and #3
        clc
        adc #$64
        sta zptr+8,x
        dex
        bpl -
        ldx #3
-       txa
        asl a
        clc
        adc tmp
        and #3
        clc
        adc #$64
        sta zptr+20,x
        adc #4
        sta zptr+16,x
        dex
        bpl -
        rts
mph     .byte 0
mcnt    .byte 12
SPACEP  = (DSPR-$4000)/64+1     ; pusty duszek
zx0     .byte 53,87,121,155,189,223,<257,<291
        .byte 32,72,112,152,192,232,<272,<312
        .byte NEAR0,NEAR1,NEAR2,<NEAR3,NEAR0,NEAR1,NEAR2,<NEAR3
zc0     .byte 2,2,2,2,2,2,2,2, 2,2,2,2,2,2,2,2, 8,8,8,8,11,11,11,11
zmsb    .byte $c0,$c0,$88
zx      .fill 24
zptr    .fill 24
zcol    .fill 24

; ---------- 5. pozdrowienia: logo z dziurami na paski, scroller ----------
gre_i   #kopiuj logo,CH1,8
        #kopiuj duza,CH2,6
        ldx #0                  ; 240-247 puste, 248-255 pelne w obu zestawach
-       lda CH1+$700,x
        sta CH2+$700,x
        inx
        bne -
        ldx #0
-       lda #248
        sta TS,x
        sta TS+$100,x
        sta TS+$200,x
        sta TS+$248,x
        lda #0
        sta $d800,x
        sta $d900,x
        sta $da00,x
        sta $da48,x
        sta bars,x
        inx
        bne -
-       txa                     ; logo: 240 kolejnych znakow
        sta TS+80,x
        inx
        cpx #240
        bne -
        ldx #39
-       lda #240
        sta TS+9*40,x
        lda #0                  ; spacja duzej czcionki
        sta TS+13*40,x
        sta TS+14*40,x
        dex
        bpl -
        lda #0
        sta z2
        sta z3
        lda #<scrtxt
        sta z4
        lda #>scrtxt
        sta z5
        lda #7
        sta z1                  ; przesuniecie drobne
        sta z0
        rts

gre_u   sec                     ; 3 piksele na klatke
        lda z1
        sbc #3
        bcs gs
        adc #8
        pha
        ldx #0
-       lda TS+13*40+1,x
        sta TS+13*40,x
        lda TS+14*40+1,x
        sta TS+14*40,x
        inx
        cpx #39
        bne -
        ldy #0
        lda (z4),y
        cmp #255
        bne +
        lda #0                  ; koniec tekstu: same spacje
        sta z3
        sta z2
        beq ++
+       ldx #1
        stx z2
+       clc
        adc z3
        sta TS+13*40+39
        adc #2
        sta TS+14*40+39
        lda z3
        eor #1
        sta z3
        bne +
        lda z2
        beq +
        inc z4
        bne +
        inc z5
+       pla
gs      sta z1
        sta z0                  ; 38 kolumn: bit 3 = 0
        ; --- paski ---
        ldx now
        lda sinus,x
        cmp #$80
        ror a
        cmp #$80
        ror a
        clc
        adc now
        sta tmp
        ldx #47                 ; logo: linie 67-114
-       txa
        clc
        adc tmp
        and #31
        tay
        lda copper,y
        sta bars+67,x
        dex
        bpl -
        ldx #7                  ; cienki pasek: linie 123-130
-       txa
        asl a
        asl a
        clc
        adc now
        lsr a
        and #15
        tay
        lda copper2,y
        sta bars+123,x
        dex
        bpl -
        ldx #15                 ; scroller: linie 155-170
-       lda copper3,x
        sta bars+155,x
        dex
        bpl -
        rts
copper  .byte 6,6,14,6,14,14,3,14,3,3,1,3,3,14,3,14,14,6,14,6,6,9,2,9,2,2,10,2,2,9,2,9
copper2 .byte 9,2,2,10,7,1,7,10,2,2,9,9,0,0,0,9
copper3 .byte 6,6,14,14,3,3,1,1,1,1,3,3,14,14,6,6
