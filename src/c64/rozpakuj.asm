; rozpakuj.asm - wlasciwy program C64: przenosi dane na koniec pamieci,
; rozpakowuje je pod $0801 i skacze do dema
        .cpu "6502"
s       = $02
d       = $04
o       = $06
c       = $08
        * = $0801
        .word (+),2027
        .null $9e,format("%d",go)
+       .word 0
go      sei
        lda #$34                ; sam RAM
        sta $01
        ldx #0
-       lda dek,x
        sta $0200,x
        inx
        cpx #dekend-dek
        bne -
        ldx #>(size+255)        ; od konca, calymi stronami
        ldy #0
mv      dey
m1      lda data+((size+255)/256-1)*256,y
m2      sta BASE+((size+255)/256-1)*256,y
        tya
        bne mv
        dec m1+2
        dec m2+2
        dex
        bne mv
        lda #<BASE
        sta s
        lda #>BASE
        sta s+1
        lda #$01
        sta d
        lda #$08
        sta d+1
        ldy #0
        jmp $0200
dek     .logical $0200
next    jsr get
        beq done
        bmi copy
        tax
-       jsr get
        jsr put
        dex
        bne -
        beq next
copy    sta c
        and #$3f
        clc
        adc #3
        tax
        jsr get
        sta o
        lda #0
        bit c
        bvc +
        jsr get
+       sta o+1
        clc                     ; zrodlo = cel - cofniecie - 1
        lda d
        sbc o
        sta o
        lda d+1
        sbc o+1
        sta o+1
-       lda (o),y
        jsr put
        inc o
        bne +
        inc o+1
+       dex
        bne -
        beq next
done    lda #$37
        sta $01
        jmp START
get     lda (s),y
        inc s
        bne +
        inc s+1
+       cmp #0
        rts
put     sta (d),y
        inc d
        bne +
        inc d+1
        pha                     ; klasyczne migotanie ramki
        lda #$35
        sta $01
        lda d+1
        sta $d020
        lda #$34
        sta $01
        pla
+       rts
        .endlogical
dekend
data    .binary PLIK
size    = *-data
START   = 2061                  ; "start" zaraz za linia BASIC
