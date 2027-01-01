; ============================================================
;  muzyka.inc - odtwarzacz SID: 3 glosy, 6 klatek na szesnastke
; ============================================================
minit   ldx #2
        lda #0
-       sta vwt,x
        sta vnote,x
        sta vgate,x
        dex
        bpl -
        sta row
        sta bar
        sta tick
        lda #4
        sta cut
        lda #$1f                ; filtr dolnoprzepustowy, glosnosc 15
        sta $d418
        lda #$a3                ; rezonans, glosy 1 i 2 przez filtr
        sta $d417
        rts

play    lda tick
        bne pnorow
        ldx #2                  ; --- nowa szesnastka ---
prow    jsr getrow
        beq pnext               ; nic nowego
        cmp #1
        bne pnote
        lda #$fe
        sta vgate,x
        bne pnext
pnote   sta vnote,x
        iny
        lda (mp),y
        tay
        lda inspw,y
        sta vpwh,x
        lda inspd,y
        sta vpd,x
        lda inswt,y
        sta vwt,x
        lda insad,y
        pha
        lda inssr,y
        ldy sido,x
        sta $d406,y
        pla
        sta $d405,y
        lda #0
        sta vpwl,x
        lda #$ff
        sta vgate,x
pnext   dex
        bpl prow
        inc row
        lda row
        cmp #16
        bne +
        lda #0
        sta row
        inc bar
        lda bar
        cmp #NBARS
        bne +
        lda #0                  ; koniec utworu
        sta mus
        sta $d418
        dec bar
+       lda #6
        sta tick
pnorow  dec tick
        lda tick
        cmp #2
        bne pfx
        ldx #2                  ; przed nowa nuta wycisz obwiednie
-       jsr getrow
        cmp #2
        bcc +
        lda #$fe
        sta vgate,x
        ldy sido,x
        lda #0
        sta $d405,y
        sta $d406,y
+       dex
        bpl -
pfx     ldx #2                  ; --- fala, ton, puls co klatke ---
pfl     ldy vwt,x
        lda wtw,y
        cmp #$ff
        bne +
        lda wtn,y
        tay
        lda wtw,y
+       and vgate,x
        sta vctl
        lda wtn,y
        bmi pabs
        clc
        adc vnote,x
        bne +
pabs    and #$7f
+       sta vn
        iny
        tya
        sta vwt,x
        ldy vn
        lda frqlo,y
        sta vfl
        lda frqhi,y
        ldy sido,x
        sta $d401,y
        lda vfl
        sta $d400,y
        clc
        lda vpwl,x
        adc vpd,x
        sta vpwl,x
        sta $d402,y
        bcc +
        inc vpwh,x
+       lda vpwh,x
        and #$0f
        sta $d403,y
        lda vctl
        sta $d404,y
        dex
        bpl pfl
        lda fr                  ; filtr powoli dazy do wartosci taktu
        and #3
        bne pcx
        ldx bar
        lda cut
        cmp cuts,x
        beq pcx
        bcc +
        dec cut
        dec cut
+       inc cut
pcx     lda cut
        sta $d416
        rts

; A = nuta biezacej szesnastki glosu X, mp/Y wskazuja na nia
getrow  ldy bar
        cpx #1
        bcc gr0
        beq gr1
        lda trk2,y
        jmp gr
gr0     lda trk0,y
        jmp gr
gr1     lda trk1,y
gr      tay
        clc
        lda patlo,y
        adc #<patdat
        sta mp
        lda pathi,y
        adc #>patdat
        sta mp+1
        lda row
        asl a
        tay
        lda (mp),y
        rts

sido    .byte 0,7,14
vwt     .byte 0,0,0
vnote   .byte 0,0,0
vgate   .byte 0,0,0
vpwl    .byte 0,0,0
vpwh    .byte 0,0,0
vpd     .byte 0,0,0
vctl    .byte 0
vn      .byte 0
vfl     .byte 0
