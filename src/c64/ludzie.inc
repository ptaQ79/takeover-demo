; ============================================================
;  ludzie.inc - swiatlo na koncu kraty, ucieczka, ludzie-baterie
; ============================================================

; ---------- krata: ze srodka rosnie swiatlo, na koncu pelna biel ----------
T_LIGHT = 13*BARF+12
T_WHITE = 14*BARF+56
lglow   sec                     ; C = 1: swiatlo juz rosnie, punkty stoja
        lda now
        sbc #<T_LIGHT
        sta z5
        lda now+1
        sbc #>T_LIGHT
        bcs +
        rts
+       lda z5
        bne +
        inc z5
+       lda zb                  ; pierwszy raz: wyczysc mape stanow
        bne +
        inc zb
        ldx #0
        txa
-       sta TS,x
        sta TS+$100,x
        sta TS+$200,x
        sta TS+$300-$18,x
        inx
        bne -
        lda #$e3
        ldx #1
        jsr fillc
+       lda z5                  ; prog = (3t)^2/1024
        asl a
        sta tmp
        lda #0
        rol a
        tay
        lda tmp
        clc
        adc z5
        tax
        tya
        adc #0
        bne +
        lda sq1h,x
        jmp ++
+       lda sq1h+256,x
+       sta z6
        sec
        sbc #9
        bcs +
        lda #0
+       sta z7
        sec
        sbc #9
        bcs +
        lda #0
+       sta z8
        lda #<TS
        sta p2
        lda #>TS
        sta p2+1
        ldx #20
lgr     lda ldy2,x
        sta lga+1
        ldy #39
lgc     clc
        lda ldx2,y
lga     adc #0
        cmp z6
        bcs lgn
        cmp z8
        bcc lg3
        cmp z7
        lda #1
        bcs +
        lda #2
        .byte $2c
lg3     lda #3
+       cmp (p2),y
        beq lgn
        bcc lgn
        sta (p2),y
        stx z9
        sty za
        asl a                   ; wzor: 8 bajtow na stan
        asl a
        asl a
        sta tmp
        lda za                  ; adres znaku
        asl a
        asl a
        tay
        txa
        asl a
        asl a
        asl a
        tax
        clc
        lda ytl,x
        adc xtl,y
        sta p
        lda yth,x
        adc xth,y
        sta p+1
        ldx tmp
        ldy #0
-       lda lgp-8,x
        sta (p),y
        inx
        iny
        cpy #8
        bne -
        ldx z9
        ldy za
lgn     dey
        bpl lgc
        clc
        lda p2
        adc #40
        sta p2
        bcc +
        inc p2+1
+       dex
        bpl lgr
        sec                     ; na koniec takze ramka i podpisy
        lda now
        sbc #<T_WHITE
        tay
        lda now+1
        sbc #>T_WHITE
        bcc lgx
        tya
        lsr a
        lsr a
        cmp #4
        bcc +
        lda #3
+       tax
        lda lgf,x
        sta $d020
        ldy #159
-       sta SCR+21*40,y
        dey
        cpy #255
        bne -
lgx     sec
        rts
lgf     .byte $66,$ee,$33,$11
lgp     .byte $11,$44,$11,$44,$11,$44,$11,$44
        .byte $bb,$ee,$bb,$ee,$bb,$ee,$bb,$ee
        .byte $ff,$ff,$ff,$ff,$ff,$ff,$ff,$ff
ldx2    .byte (((range(40)*2-39)**2)/16)
ldy2    .byte (((range(21)-10)**2)/4)

; ---------- ucieczka: miasto, trojnog z reflektorem, 24 biegnacych ----------
TGT     = 18                    ; tego zlapie swiatlo
eib     .word odcien,etil-72
ecl     .byte 6,14,3
esp     .byte 1,2,3
ean     .byte (RUNS-$4000)/64,(RUNB-$4000)/64,(RUNB-$4000)/64
rxl     = xl
rxh     = xh

esc_u   jsr erun
        lda fr
        and #1
        beq ebeam
        rts
ebeam   lda zb
        bne elock
        lda now                 ; swiatlo szuka: sinus*2 - 80
        asl a
        tax
        ldy #0
        lda sinus,x
        bpl +
        dey
+       sty z3
        asl a
        rol z3
        sec
        sbc #80
        sta z2
        bcs edraw
        dec z3
        jmp edraw
elock   lda fr                  ; zlapany: mruga, swiatlo do niego dojezdza
        lsr a
        lsr a
        lsr a
        and #1
        tax
        lda elc,x
        sta zcol+TGT
        lda z3
        cmp #$ff
        bne +
        sec
        lda z2
        sbc #8
        sta z2
        bcs edraw
        dec z3
        jmp edraw
+       bpl +
        clc
        lda z2
        adc #8
        sta z2
        bcc edraw
        inc z3
        jmp edraw
+       dec z3
edraw   lda #$80                ; srodek swiatla: kolumna 24,5
        sta z5
        lda #24
        sta z6
        ldx #1
ed1     txa                     ; adres wiersza kolorow
        asl a
        asl a
        asl a
        tay
        lda yth,y               ; bitmapa $6000+320r -> ekran $5c00+40r
        sta tmp
        lda ytl,y
        lsr tmp
        ror a
        lsr tmp
        ror a
        lsr tmp
        ror a
        sta p
        lda tmp
        clc
        adc #(>SCR)-(>BMP)/8
        sta p+1
        txa                     ; polowa szerokosci
        lsr a
        lsr a
        sta tmp
        clc
        adc z6
        cmp #40
        bcc +
        lda #39
+       sta z7                  ; prawy brzeg
        sec
        lda z6
        sbc tmp
        bcs +
        lda #0
+       sta z8                  ; lewy
        ldy #39
        lda ecb,x
-       cpy z7
        beq +
        sta (p),y
        dey
        bpl -
+       lda ecw,x
-       sta (p),y
        cpy z8
        beq +
        dey
        bpl -
+       lda ecb,x
        dey
        bmi +
-       sta (p),y
        dey
        bpl -
+       cpx #3                  ; dopiero pod glowa zaczyna sie nachylac
        bcc +
        clc
        lda z5
        adc z2
        sta z5
        lda z6
        adc z3
        bmi ed2
        sta z6
+       inx
        cpx #21
        bne ed1
ed2     rts
elc     .byte 10,1

erun    lda fr
        lsr a
        lsr a
        sta z4                  ; faza biegu
        ldx #23
er1     txa
        lsr a
        lsr a
        lsr a
        tay
        cpx #TGT
        bne +
        lda zb
        bne er3
+       clc
        lda rxl,x
        adc esp,y
        sta rxl,x
        bcc +
        inc rxh,x
+       lda rxh,x
        beq +
        lda rxl,x
        cmp #$80                ; 384 -> 0
        bcc +
        sbc #$80
        sta rxl,x
        lda #0
        sta rxh,x
+       cpx #TGT
        bne +
        lda now+1
        beq +
        lda rxh,x
        bne +
        lda rxl,x
        cmp #113
        bcc +
        cmp #119
        bcs +
        inc zb
+       lda ephs,x
        clc
        adc z4
        and #3
        adc ean,y
        bne +
er3     lda #$64                ; staje z rekami w gorze
+       sta zptr,x
        sec
        lda rxl,x
        sbc #24
        sta zx,x
        lda rxh,x
        sbc #0
        bcs +
        lda zx,x                ; za lewa krawedzia
        adc #248
        sta zx,x
        sec
        bcs ++
+       lsr a
+       rol tmp
        txa
        and #7
        bne +
        lda tmp
        sta zmsb,y
+       dex
        bmi +
        jmp er1
+       rts

; ---------- zrodlo energii: 24 kapsuly, kable, wyladowania ----------
PDIM    = $99                   ; szklo: brzeg i srodek
PLIT    = $87
PRED    = $2a
PFLASH  = $71
pow_i   lda #<BMP
        sta p2
        lda #>BMP
        sta p2+1
        ldx #0
        stx z0
pi1     lda z0                  ; wzor 5x7 znakow powtorzony na caly ekran
        asl a
        asl a
        asl a
        sta tmp
        asl a
        asl a
        clc
        adc tmp                 ; *40, najwyzej 240
        clc
        adc #<kaps
        sta p
        lda #>kaps
        adc #0
        sta p+1
        lda #8
        sta tmp
-       ldy #39
-       lda (p),y
        sta (p2),y
        dey
        bpl -
        clc
        lda p2
        adc #40
        sta p2
        bcc +
        inc p2+1
+       dec tmp
        bne --
        inc z0
        lda z0
        cmp #7
        bne +
        lda #0
        sta z0
+       inx
        cpx #21
        bne pi1
        lda #$60                ; kable
        jsr fillc
        ldx #23
-       lda #PDIM
        sta pst,x
        jsr podc
        dex
        bpl -
        lda #0
        sta z4                  ; ile juz swieci
        sta z5                  ; ile czerwonych
        sta z7                  ; wyladowanie: ile klatek zostalo
        sta z8
        sta z0
        lda #$ff
        sta $d01d
        ldx #7
        ldy #14
-       lda bolx,x
        sta $d000,y
        dey
        dey
        dex
        bpl -
        lda #$c0
        sta $d010
        lda #11
        sta z6
        tax
        lda #PLIT
        sta pst,x
        jmp podc
bolx    .byte 0,48,96,144,192,240,<288,<336
pst     = xl

pow_u   lda now
        lsr a
        bcc +
        jmp pbolt
+       inc z0                  ; impulsy w kablach
        ldx #7
pk1     clc
        lda z0
        adc pko,x
        and #31
        sta z1
        ldy #0
        sty z2
pk2     ldy z1
        cpy #21
        bcs +
        tya
        asl a
        asl a
        asl a
        tay
        lda yth,y               ; $6000+320r -> $5c00+40r
        sta tmp
        lda ytl,y
        lsr tmp
        ror a
        lsr tmp
        ror a
        lsr tmp
        ror a
        sta p
        lda tmp
        clc
        adc #(>SCR)-(>BMP)/8
        sta p+1
        ldy z2
        lda pkc,y
        ldy pkx,x
        sta (p),y
+       dec z1
        inc z2
        lda z2
        cmp #5
        bne pk2
        dex
        bpl pk1

        lda #<(18*12)           ; "eight billion": kapsuly zapalaja sie
        ldx #>(18*12)
        jsr prog
        cmp z4
        beq pw2
        bcc pw2
        inc z4
        clc
        lda z6
        adc #11
        cmp #24
        bcc +
        sbc #24
+       sta z6
        tax
        lda #PLIT
        sta pst,x
        jsr podc
pw2     lda #<(105*12)          ; ostatnie zdanie: wszystko czerwienieje
        ldx #>(105*12)
        jsr prog
        cmp z5
        beq pbolt
        bcc pbolt
        ldx z5
        inc z5
        lda #PRED
        sta pst,x
        jsr podc

pbolt   lda row                 ; piorun na kazdy werbel
        and #7
        cmp #4
        beq +
        lda #0
        sta z8
        beq pb2
+       lda z8
        bne pb2
        inc z8
        lda now+1
        cmp #1
        bcc pb2
        lda #14
        sta z7
        jsr random
        and #3
        tax
        lda pbr,x
        sta z9                  ; rzad kapsul (pierwsza)
        lda pby,x
        ldx #14
-       sta $d001,x
        dex
        dex
        bpl -
        lda #PFLASH
        sta zc
        jsr prowc
pb2     lda z7
        bne +
        rts
+       dec z7
        beq pboff
        lda z7
        cmp #7
        bne +
        lda #0                  ; kapsuly wracaja do swojego koloru
        sta zc
        jsr prowc
+       lda z7
        and #1
        beq +
        rts
+       lda z7
        lsr a
        tax
        lda pbc,x
        ldx #7
-       sta $d027,x
        dex
        bpl -
        ldx #7
-       jsr random
        and #3
        ora #(BOLT-$4000)/64
        sta SPRP,x
        dex
        bpl -
        lda #$ff
        sta $d015
        rts
pboff   lda #0
        sta $d015
        rts
pbc     .byte 6,14,14,3,1,3,1
pbr     .byte 0,8,16,8
pby     .byte 50+52-10,50+108-10,196,50+108-10
pko     .byte 0,19,7,26,13,3,22,10
pkc     .byte $10,$30,$e0,$e0,$60
pkx     .byte 4,9,14,19,24,29,34,39

; rzad kapsul od z9: kolor zc albo (0) wlasny
prowc   ldx z9
        ldy #8
-       sty za
        lda zc
        bne +
        lda pst,x
+       jsr podc
        inx
        ldy za
        dey
        bne -
        rts
; kapsula X: kolory A (X zostaje)
podc    sta sg
        asl a
        asl a
        asl a
        asl a
        sta ml                  ; srodek jasniejszy
        lda sg
        and #$f0
        sta sg
        txa
        lsr a
        lsr a
        lsr a
        tay
        lda pdl,y
        sta p
        lda pdh,y
        sta p+1
        txa
        and #7
        sta tmp2
        asl a
        asl a
        adc tmp2
        adc p
        sta p
        bcc +
        inc p+1
+       lda #6
        sta tmp2
-       ldy #3
        lda sg
        sta (p),y
        dey
        lda ml
        sta (p),y
        dey
        sta (p),y
        dey
        lda sg
        sta (p),y
        clc
        lda p
        adc #40
        sta p
        bcc +
        inc p+1
+       dec tmp2
        bne -
        rts
pdl     .byte <(SCR,SCR+280,SCR+560)
pdh     .byte >(SCR,SCR+280,SCR+560)
; ile z 24 kapsul od chwili X:A, jedna na 4 klatki
prog    sta tmp
        stx tmp2
        sec
        lda now
        sbc tmp
        tay
        lda now+1
        sbc tmp2
        bcc pr0
        bne pr24
        tya
        lsr a
        lsr a
        cmp #24
        bcc +
pr24    lda #24
+       rts
pr0     lda #0
        rts
