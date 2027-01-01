; twarz.inc - czastki, skladanie twarzy, oczy i napis
; --- ruch czastek; rysowanie XOR-em, wiec kolejnosc jest obojetna ---
parts   ldy #0
        ldx #NP-1
pl      lda omsk,x
        beq pm
        sta tmp
        lda oal,x
        sta p
        lda oah,x
        sta p+1
        lda (p),y
        eor tmp
        sta (p),y
pm      lda age,x
        beq pn
        dec age,x
        bne pmove
        lda #0
        sta omsk,x
        lda bcol,x
        bmi pn                  ; kurz: nic nie zostawia
        jsr land
        ldy #0
pn      dex
        bpl pl
        rts
pmove   clc
        lda xl,x
        adc vxl,x
        sta xl,x
        lda xh,x
        adc vxh,x
        sta xh,x
        clc
        lda yl,x
        adc vyl,x
        sta yl,x
        lda yh,x
        adc vyh,x
        sta yh,x
        tay
        lda xh,x
        and #$fc
        asl a
        sta tmp
        lda yth,y
        adc #0
        sta p+1
        lda ytl,y
        clc
        adc tmp
        sta p
        sta oal,x
        bcc +
        inc p+1
+       lda p+1
        sta oah,x
        lda xh,x
        and #3
        ora clr,x
        tay
        lda msk,y
        sta omsk,x
        ldy #0
        eor (p),y
        sta (p),y
        dex
        bmi +
        jmp pl
+       rts
msk     .byte $40,$10,$04,$01, $80,$20,$08,$02, $c0,$30,$0c,$03, $40,$10,$04,$01

; doleciala: dolicz blok twarzy (X zachowane)
land    sta tmp                 ; kolumna
        ldy brow,x
        lda bmsk,x
        sta tmp2
; blok 1 bajt x 4 linie: tmp=kolumna, Y=wiersz bloku, tmp2=maska
block   tya
        asl a
        asl a
        tay
        lda tmp
        asl a
        asl a
        asl a                   ; kolumna*8, C = bit 8
        sta tmp
        lda yth,y
        adc #0
        sta p+1
        lda ytl,y
        clc
        adc tmp
        sta p
        sta p2
        bcc +
        inc p+1
+       sec
        lda p+1
        sbc #$40
        sta p2+1
        ldy #3
-       lda (p2),y
        and tmp2
        eor (p),y
        sta (p),y
        dey
        bpl -
        rts

random  lda rnd+1
        lsr a
        lda rnd
        ror a
        eor rnd+1
        sta rnd+1
        ror a
        eor rnd
        sta rnd
        eor rnd+1
        sta rnd+1
        rts

; --- nowe czastki: najpierw kurz, potem kawalki twarzy ---
spawn   ldx #NP-1
-       lda age,x
        beq +
        dex
        bpl -
        rts
+       lda now+1
        bne sface
        lda now
        cmp #80
        bcs sface
        jmp sdust
sface   lda lp+1
        cmp #>NFACE
        bcc sf2
        lda lp
        cmp #<NFACE
        bcc sf2
        cpx #12                 ; po wszystkim zostaje troche kurzu
        bcc sdust
        txa                     ; wyzsze numery wygasaja, szukaj nizszych
        ldx #11
-       lda age,x
        beq sdust
        dex
        bpl -
        rts
sf2     clc
        lda #<fcol
        adc lp
        sta p
        lda #>fcol
        adc lp+1
        sta p+1
        ldy #0
        lda (p),y
        sta bcol,x
        asl a
        asl a
        sta tmp                 ; cel x
        clc
        lda #<fmsk
        adc lp
        sta p
        lda #>fmsk
        adc lp+1
        sta p+1
        lda (p),y
        sta bmsk,x
        and #1                  ; prawa polowa bajtu: +2 piksele
        asl a
        ora tmp
        sta tmp
        clc
        lda #<frow
        adc lp
        sta p
        lda #>frow
        adc lp+1
        sta p+1
        lda (p),y
        sta brow,x
        asl a
        asl a
        adc #2
        sta tmp2                ; cel y
        inc lp
        bne sgo
        inc lp+1
        bne sgo
sdust   lda #$ff
        sta bcol,x
        jsr rx
        sta tmp
        jsr ry
        sta tmp2
sgo     jsr rx
        sta xh,x
        jsr ry
        sta yh,x
        lda #0
        sta xl,x
        sta yl,x
        ; predkosc = (cel-start)*4 w 8.8
        sec
        lda tmp
        sbc xh,x
        sta vxl,x
        lda #0
        sbc #0
        asl vxl,x
        rol a
        asl vxl,x
        rol a
        sta vxh,x
        sec
        lda tmp2
        sbc yh,x
        sta vyl,x
        lda #0
        sbc #0
        asl vyl,x
        rol a
        asl vyl,x
        rol a
        sta vyh,x
        lda rnd
        and #12
        sta clr,x
        lda #LIFE
        sta age,x
        rts
rx      jsr random
        cmp #160
        bcs rx
        rts
ry      jsr random
        cmp #168
        bcs ry
        rts

; --- oczy zapalaja sie powoli i juz nie gasna ---
eyes    lda now+1
        cmp #>T_EYES
        bcc eyx
        bne eyon
        lda now
        cmp #<T_EYES
        bcc eyx
        bne eyon
        lda #10
        sta glit
eyon    lda eyst
        cmp #eyc1-eyc0
        bcs eyg
        lda now
        and #7
        bne eyg
        ldx eyst
        lda eyc1,x
        sta $d027
        sta $d028
        lda eyc0,x
        sta $d029
        sta $d02a
        lda #15
        sta $d015
        inc eyst
eyg     lda now                 ; co kilka taktow krotkie zaklocenie
        and #$7f
        bne eyx
        jsr random
        and #3
        bne eyx
        lda #5
        sta glit
eyx     rts
eyst    .byte 0
eyc0    .byte 0,0,0,9,9,9,2,2,2
eyc1    .byte 0,9,9,9,2,2,2,10,10

; --- napis wylania sie z blokow ---
text    lda now+1
        cmp #>T_TEXT
        bcc eyx
        bne +
        lda now
        cmp #<T_TEXT
        bcc eyx
+       ldx #3
tl      stx vx
        lda tp+1
        cmp #>NTEXT
        bcc +
        lda tp
        cmp #<NTEXT
        bcs eyx
+       ldy #0
        clc
        lda #<tmsk
        adc tp
        sta p
        lda #>tmsk
        adc tp+1
        sta p+1
        lda (p),y
        sta tmp2
        clc
        lda #<tcol
        adc tp
        sta p
        lda #>tcol
        adc tp+1
        sta p+1
        lda (p),y
        sta tmp
        clc
        lda #<trow
        adc tp
        sta p
        lda #>trow
        adc tp+1
        sta p+1
        lda (p),y
        tay
        jsr block
        inc tp
        bne +
        inc tp+1
+       ldx vx
        dex
        bne tl
        rts
