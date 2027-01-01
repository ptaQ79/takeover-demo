; ============================================================
;  przerywniki.inc - szesc wstawek miedzy scenami. Kazda podaje
;  jeden powod, dla ktorego AI przejela kontrole:
;   1 tunel o zmiennym przekroju, na koncu czlowiek
;   2 spirala pol "zaakceptuj", odhaczanych fala
;   3 chaos kul uklada sie w idealna krate (raymarching)
;   4 morf czastek: strzalka -> burger -> serce -> pytajnik -> oko
;   5 organiczny tunel: gyroid (raymarching)
;   6 morf czastek: wylacznik -> czlowiek -> wylacznik -> oko
; ============================================================

; d = log2(x), x > 0 (blad < 0.001); niszczy x,t
macro LOG2 d,x,t
{ vpsrld t,x,23
  vpsubd t,t,[i127]
  vcvtdq2ps t,t
  vpand x,x,[iman]
  vpor x,x,[c1]
  vmulps d,x,[clg3]
  vaddps d,d,[clg2]
  vmulps d,d,x
  vaddps d,d,[clg1]
  vmulps d,d,x
  vaddps d,d,[clg0]
  vaddps d,d,t }

; d = .5 + .5*sin(2pi*(h+p)); niszczy t
macro PAL d,h,p,t
{ vaddps d,h,[p]
  SINT d,t
  vmulps d,d,[c05]
  vaddps d,d,[c05] }

; ciemne pasy kinowe z neonowa krawedzia, eax = kolor krawedzi
ramka:
  push rbx rdi
  mov ebx,eax
  mov rdi,[buf]
  mov ecx,W*58/8
  call .dim
  mov eax,ebx
  mov ecx,W*2
  rep stosd
  mov rdi,[buf]
  add rdi,W*478*4
  mov eax,ebx
  mov ecx,W*2
  rep stosd
  mov ecx,W*60/8
  call .dim
  vzeroupper
  pop rdi rbx
  ret
 .dim:
  vmovdqu ymm0,[rdi]
  vpsrld ymm0,ymm0,3
  vpand ymm0,ymm0,[i1f]
  vmovdqu [rdi],ymm0
  add rdi,32
  dec ecx
  jnz .dim
  ret

; ============ powod 1: tunel o zmiennym przekroju ===========
; U0,U1 = koniec tunelu, U2 = skret, U3 = droga, U4,U5 = przekroj (3 i 7
; ramion), U6 = swiatlo na koncu, U7 = barwa
scene_worm:
  push rbp
  mov rbp,rsp
  push rbx rbx
  ; zakrety gasna, gdy pojawia sie czlowiek
  RAMP xmm8,-9.0,0.5
  F xmm9,1.0
  vsubss xmm9,xmm9,xmm8
  vmovss xmm0,[S]
  MULF xmm0,1.3
  call ssin
  vmulss xmm0,xmm0,xmm9
  MULF xmm0,0.34
  vmovss [cx_],xmm0
  SETU 0,xmm0
  vmovss xmm0,[S]
  MULF xmm0,1.9
  call ssin
  vmulss xmm0,xmm0,xmm9
  MULF xmm0,0.20
  vmovss [cy_],xmm0
  SETU 1,xmm0
  vmovss xmm0,[S]
  MULF xmm0,0.8
  call ssin
  vmovss xmm1,[S]            ; skret narasta
  MULF xmm1,0.014
  ADDF xmm1,0.06
  vmulss xmm0,xmm0,xmm1
  SETU 2,xmm0
  vmovss xmm0,[S]
  vmulss xmm1,xmm0,xmm0
  MULF xmm1,0.045
  MULF xmm0,0.8
  vaddss xmm0,xmm0,xmm1
  SETU 3,xmm0
  vmovss xmm0,[S]
  MULF xmm0,1.57
  call ssin
  vmovaps xmm8,xmm1
  MULF xmm0,0.20
  SETU 4,xmm0
  MULF xmm8,0.13
  SETU 5,xmm8
  RAMP xmm0,-6.0,0.12
  vmulss xmm0,xmm0,xmm0
  ADDF xmm0,0.05
  SETU 6,xmm0
  vmovss xmm0,[S]
  MULF xmm0,0.05
  ADDF xmm0,0.55
  SETU 7,xmm0
  mov [ca],3
  mov rax,sh_worm
  call parfor
  ; czlowiek w swietle
  RAMP xmm0,-8.0,0.15
  vxorps xmm1,xmm1,xmm1
  vcomiss xmm0,xmm1
  jbe .nom
  vmulss xmm0,xmm0,xmm0
  MULF xmm0,210.0
  ADDF xmm0,14.0
  vmovss [figS],xmm0
  MULF xmm0,0.5
  ADDF xmm0,270.0
  vmovss xmm1,[cy_]
  MULF xmm1,-270.0
  vaddss xmm0,xmm0,xmm1
  vmovss [hipY],xmm0
  vmovss xmm0,[cx_]
  MULF xmm0,270.0
  ADDF xmm0,480.0
  vmovss [hipX],xmm0
  vmovss xmm0,[S]
  MULF xmm0,6.2831853
  call ssin
  MULF xmm0,0.5
  vxorps xmm1,xmm1,xmm1
  mov rdi,poseA
  call pose
  mov [segN],0
  mov rsi,poseA
  call figtab
  ; przyczyna: od 12.5 s za pierwszym staja nastepni
  mov ebx,4
 .tlum:
  vcvtsi2ss xmm0,xmm0,ebx
  MULF xmm0,0.45
  vmovss xmm1,[S]
  ADDF xmm1,-12.0
  vsubss xmm1,xmm1,xmm0
  MULF xmm1,2.5
  vxorps xmm0,xmm0,xmm0
  vcomiss xmm1,xmm0
  jbe .nt
  F xmm0,1.0
  vminss xmm1,xmm1,xmm0      ; nadchodzi z boku
  F xmm2,1.6
  vsubss xmm2,xmm2,xmm1
  vcvtsi2ss xmm3,xmm3,ebx
  vmulss xmm2,xmm2,xmm3
  MULF xmm2,0.75
  vmulss xmm2,xmm2,[figS]
  vmovss [segDx],xmm2
  irps s, 1.0 2.0
  {
   vmovss xmm0,[segDx]
   if s eq 2.0
    vxorps xmm0,xmm0,dqword [sgnm]
   end if
   vcvtsi2ss xmm1,xmm1,ebx
   MULF xmm1,-0.05
   vmulss xmm1,xmm1,[figS]
   push qword [segDx]
   push rax
   mov eax,0100206h
   call drawsegs
   pop rax
   pop qword [segDx]
  }
 .nt:
  dec ebx
  jnz .tlum
  vxorps xmm0,xmm0,xmm0
  vxorps xmm1,xmm1,xmm1
  mov eax,0100206h
  call drawsegs
 .nom:
  mov eax,0C030F0h
  call ramka
  mov rbx,[rbp-8]
  leave
  ret

sh_worm:
  SHADER
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vmulps ymm2,ymm2,[c8]
  vaddps ymm2,ymm2,[c1]
  vmovaps ymm3,[c1]
  vdivps ymm3,ymm3,ymm2
  vmulps ymm2,ymm3,[U0]
  vsubps ymm0,ymm0,ymm2
  vmulps ymm2,ymm3,[U1]
  vsubps ymm1,ymm1,ymm2
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vmovaps [L2],ymm2          ; r^2
  vsqrtps ymm2,ymm2
  vaddps ymm2,ymm2,[ceps3]
  vmovaps [L3],ymm2          ; r
  vmovaps ymm2,ymm0
  vmovaps ymm0,ymm1
  vmovaps ymm1,ymm2
  call atan2v
  vmovaps ymm6,[c036]
  vdivps ymm6,ymm6,[L3]
  vminps ymm6,ymm6,[c7]
  vmulps ymm6,ymm6,[U2]
  vaddps ymm0,ymm0,ymm6      ; kat ze skretem
  vmulps ymm6,ymm0,[c3]
  SINT ymm6,ymm7
  vmulps ymm6,ymm6,[U4]
  vmulps ymm8,ymm0,[c7]
  SINT ymm8,ymm7
  vmulps ymm8,ymm8,[U5]
  vaddps ymm6,ymm6,ymm8
  vaddps ymm6,ymm6,[c1]
  vmulps ymm6,ymm6,[L3]
  vmovaps ymm7,[c036]
  vdivps ymm7,ymm7,ymm6
  vaddps ymm7,ymm7,[U3]      ; droga wzdluz scian
  ; zebra
  vmulps ymm1,ymm7,[c15]
  vroundps ymm2,ymm1,1
  vsubps ymm1,ymm1,ymm2
  vsubps ymm1,ymm1,[c05]
  vandps ymm1,ymm1,[absm]
  vmovaps ymm3,[c052]
  vsubps ymm1,ymm3,ymm1
  vmovaps ymm8,[c002]
  vdivps ymm8,ymm8,ymm1
  vmulps ymm8,ymm8,[c09]
  ; szyny
  vmulps ymm1,ymm0,[c12]
  vroundps ymm4,ymm1,1
  vsubps ymm1,ymm1,ymm4
  vsubps ymm1,ymm1,[c05]
  vandps ymm1,ymm1,[absm]
  vsubps ymm1,ymm3,ymm1
  vmovaps ymm5,[c0012]
  vdivps ymm5,ymm5,ymm1
  vaddps ymm8,ymm8,ymm5
  ; plyty zapalane w rytm
  vmulps ymm5,ymm4,[cinv12]
  vaddps ymm5,ymm5,[ceps3]
  vroundps ymm5,ymm5,1
  vmulps ymm5,ymm5,[c12]
  vsubps ymm4,ymm4,ymm5
  vcvtps2dq ymm4,ymm4
  vcvtps2dq ymm2,ymm2
  HASH ymm5,ymm4,ymm2,ymm3
  vmulps ymm5,ymm5,ymm5
  vmulps ymm5,ymm5,ymm5
  vmovaps ymm3,[vB]
  vmulps ymm3,ymm3,[c07]
  vaddps ymm3,ymm3,[c015]
  vmulps ymm5,ymm5,ymm3
  vaddps ymm8,ymm8,ymm5
  ; mgla
  vmulps ymm5,ymm6,[c18]
  vminps ymm5,ymm5,[c1]
  vmulps ymm5,ymm5,ymm5
  vmulps ymm8,ymm8,ymm5
  ; barwa
  vmulps ymm7,ymm7,[c006]
  vaddps ymm7,ymm7,[U7]
  PAL ymm0,ymm7,c0,ymm4
  PAL ymm1,ymm7,c034,ymm4
  PAL ymm2,ymm7,c066,ymm4
  vmulps ymm1,ymm1,[c06]
  vmulps ymm0,ymm0,ymm8
  vmulps ymm1,ymm1,ymm8
  vaddps ymm2,ymm2,[c02]
  vmulps ymm2,ymm2,ymm8
  ; swiatlo na koncu
  vmovaps ymm3,[L2]
  vaddps ymm3,ymm3,[c0012]
  vmovaps ymm4,[c003]
  vdivps ymm4,ymm4,ymm3
  vmulps ymm4,ymm4,[U6]
  vaddps ymm0,ymm0,ymm4
  vmulps ymm5,ymm4,[c08]
  vaddps ymm1,ymm1,ymm5
  vaddps ymm2,ymm2,ymm4
  ENDSHADER

; ============ powod 2: spirala zgod =========================
; U0,U1 = srodek, U3 = zblizenie, U4 = ile odhaczonych, U5 = czerwien
scene_zgody:
  push rbp
  mov rbp,rsp
  vmovss xmm0,[S]
  vmulss xmm1,xmm0,xmm0
  MULF xmm1,0.05
  MULF xmm0,0.55
  vaddss xmm0,xmm0,xmm1
  SETU 3,xmm0
  RAMP xmm0,-1.0,0.092
  vmulss xmm0,xmm0,xmm0
  MULF xmm0,1.2
  ADDF xmm0,-0.1
  SETU 4,xmm0
  RAMP xmm0,-12.4,1.2
  SETU 5,xmm0
  ; srodek spirali wedruje, wraca na czas napisu
  RAMP xmm8,-7.0,0.5
  F xmm9,1.0
  vsubss xmm8,xmm9,xmm8
  vmovss xmm0,[S]
  MULF xmm0,0.9
  call ssin
  vmulss xmm0,xmm0,xmm8
  MULF xmm0,0.45
  SETU 0,xmm0
  vmovss xmm0,[S]
  MULF xmm0,1.3
  call ssin
  vmulss xmm0,xmm0,xmm8
  MULF xmm0,0.22
  SETU 1,xmm0
  mov [ca],2
  mov rax,sh_zgody
  call parfor
  mov eax,040E080h
  call ramka
  leave
  ret

; ymm9 = odleglosc punktu (ymm6,ymm7) od odcinka; niszczy 1,2,3
macro SEGD d,ax,ay,bx,by,inv
{ vsubps ymm1,ymm6,[ax]
  vsubps ymm2,ymm7,[ay]
  vmulps d,ymm1,[bx]
  vmulps ymm3,ymm2,[by]
  vaddps d,d,ymm3
  vmulps d,d,[inv]
  CLAMP01 d
  vmulps ymm3,d,[bx]
  vsubps ymm1,ymm1,ymm3
  vmulps ymm3,d,[by]
  vsubps ymm2,ymm2,ymm3
  vmulps ymm1,ymm1,ymm1
  vmulps ymm2,ymm2,ymm2
  vaddps d,ymm1,ymm2
  vsqrtps d,d }

sh_zgody:
  SHADER
  vsubps ymm0,ymm0,[U0]
  vsubps ymm1,ymm1,[U1]
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vaddps ymm2,ymm2,[ceps4]
  vsqrtps ymm3,ymm2
  vmovaps [L2],ymm3          ; r
  LOG2 ymm4,ymm2,ymm3
  vmulps ymm4,ymm4,[clgk]
  vmovaps [L3],ymm4          ; q
  vmovaps ymm2,ymm0
  vmovaps ymm0,ymm1
  vmovaps ymm1,ymm2
  call atan2v
  vmulps ymm0,ymm0,[c16]
  ; obrot siatki o 1/8 daje spirale, kafle zostaja kwadratowe
  vmulps ymm2,ymm0,[c0125]
  vaddps ymm2,ymm2,[L3]
  vsubps ymm2,ymm2,[U3]
  vmovaps ymm3,ymm0
  vmovaps ymm4,[L3]
  vmulps ymm4,ymm4,[c0125]
  vsubps ymm3,ymm3,ymm4
  vroundps ymm4,ymm3,1       ; id x
  vroundps ymm5,ymm2,1       ; id y
  vsubps ymm6,ymm3,ymm4
  vsubps ymm6,ymm6,[c05]
  vsubps ymm7,ymm2,ymm5
  vsubps ymm7,ymm7,[c05]
  ; id niezmienne przy pelnym obrocie: (x+16, y+2) to ten sam kafel
  vmulps ymm8,ymm4,[cinv16]
  vroundps ymm8,ymm8,1
  vmulps ymm9,ymm8,[c16]
  vsubps ymm4,ymm4,ymm9
  vaddps ymm8,ymm8,ymm8
  vsubps ymm5,ymm5,ymm8
  vcvtps2dq ymm4,ymm4
  vcvtps2dq ymm5,ymm5
  HASH ymm8,ymm4,ymm5,ymm9
  ; szerokosc kreski rosnie z rozmiarem piksela
  vmovaps ymm10,[cpx]
  vdivps ymm10,ymm10,[L2]
  vaddps ymm10,ymm10,[c004]
  vmovaps ymm11,[c1]
  vdivps ymm11,ymm11,ymm10   ; 1/h
  ; ramka kafla
  vandps ymm1,ymm6,[absm]
  vandps ymm2,ymm7,[absm]
  vmaxps ymm1,ymm1,ymm2
  vmovaps ymm12,ymm1
  vsubps ymm1,ymm1,[c036]
  vandps ymm1,ymm1,[absm]
  vmulps ymm1,ymm1,ymm11
  vmovaps ymm2,[c1]
  vsubps ymm1,ymm2,ymm1
  vmaxps ymm13,ymm1,[c0]     ; obrys
  ; "ptaszek"
  SEGD ymm9,cta0,cta1,ctb0,ctb1,ctbi
  SEGD ymm10,ctc0,ctc1,ctd0,ctd1,ctdi
  vminps ymm9,ymm9,ymm10
  vmulps ymm9,ymm9,ymm11
  vmulps ymm9,ymm9,[c07]
  vmovaps ymm2,[c1]
  vsubps ymm9,ymm2,ymm9
  vmaxps ymm9,ymm9,[c0]
  ; odhaczony?
  vmovaps ymm1,[U4]
  vcmpltps ymm10,ymm8,ymm1
  vandps ymm9,ymm9,ymm10
  vsubps ymm1,ymm1,ymm8
  vmulps ymm1,ymm1,[c8]
  vmovaps ymm2,[c1]
  vsubps ymm1,ymm2,ymm1
  vmaxps ymm1,ymm1,[c0]
  vandps ymm1,ymm1,ymm10     ; swiezy klik
  vcmpltps ymm3,ymm12,[c036]
  vandps ymm3,ymm3,ymm10     ; wnetrze
  vandps ymm4,ymm3,[c008]
  vmulps ymm5,ymm1,[c07]
  vandps ymm5,ymm5,ymm3
  vaddps ymm4,ymm4,ymm5      ; wypelnienie
  vaddps ymm9,ymm9,ymm9
  vaddps ymm4,ymm4,ymm9
  vmulps ymm5,ymm13,[c07]
  vandps ymm5,ymm5,ymm10
  vaddps ymm4,ymm4,ymm5      ; swiatlo zaznaczonego
  vandnps ymm5,ymm10,ymm13
  vmulps ymm5,ymm5,[c04]     ; niezaznaczony
  ; oslabienie daleko
  vmovaps ymm6,[L2]
  vmulps ymm6,ymm6,[c4]
  vminps ymm6,ymm6,[c1]
  vmovaps ymm7,[vB]
  vmulps ymm7,ymm7,[c04]
  vaddps ymm7,ymm7,[c08]
  vmulps ymm6,ymm6,ymm7
  vmulps ymm4,ymm4,ymm6
  vmulps ymm5,ymm5,ymm6
  ; zielen -> czerwien
  vmovaps ymm1,[c1]
  vsubps ymm1,ymm1,[U5]
  vmulps ymm0,ymm1,[cm08]
  vaddps ymm0,ymm0,[c1]
  vmulps ymm0,ymm0,ymm4
  vmulps ymm2,ymm5,[c03]
  vaddps ymm0,ymm0,ymm2
  vmulps ymm1,ymm1,[c08]
  vaddps ymm3,ymm1,[c015]
  vmulps ymm3,ymm3,ymm4
  vmulps ymm2,ymm1,[c05]
  vaddps ymm2,ymm2,[c01]
  vmulps ymm2,ymm2,ymm4
  vmulps ymm1,ymm5,[c06]
  vaddps ymm1,ymm1,ymm3
  vaddps ymm2,ymm2,ymm5
  ENDSHADER

; ============ powod 3: chaos -> krata =======================
; U0,U1 = sin,cos przechylu; U2 = kamera z; U3 = porzadek; U4,U5 = sin,cos
; odchylenia; U6 = promien pretow; U7 = rozrzut; U8 = puls pretow;
; U9 = czerwien; U10,U11 = kamera x,y; U12 = pochylenie; U13 = swiatlo wylotu
; pozycja statku: lot wzdluz z, od 10 s coraz szybciej, ze zmianami pasa
ship:
  vmovss xmm0,[S]
  vmovaps xmm1,xmm0
  ADDF xmm1,-10.0
  vxorps xmm2,xmm2,xmm2
  vmaxss xmm1,xmm1,xmm2
  vmulss xmm1,xmm1,xmm1
  MULF xmm1,0.175
  MULF xmm0,4.0
  vaddss xmm8,xmm0,xmm1
  vmovss xmm0,[S]            ; od 27 s swiatlo wciaga statek
  ADDF xmm0,-27.0
  vxorps xmm2,xmm2,xmm2
  vmaxss xmm0,xmm0,xmm2
  vmulss xmm1,xmm0,xmm0
  vmulss xmm1,xmm1,xmm0
  MULF xmm1,0.7
  vaddss xmm8,xmm8,xmm1
  SETU 2,xmm8
  F xmm0,2.0
  vmovss [shX_],xmm0
  vmovss [shY_],xmm0
  mov [shVx],0
  mov [shVy],0
  mov rdx,lanes
 .l:
  vmovss xmm1,[rdx]
  vxorps xmm2,xmm2,xmm2
  vcomiss xmm1,xmm2
  jbe .e
  vsubss xmm0,xmm8,xmm1
  MULF xmm0,0.0625           ; zmiana pasa trwa 16 jednostek
  ADDF xmm0,0.5
  vmaxss xmm0,xmm0,xmm2
  F xmm3,1.0
  vminss xmm0,xmm0,xmm3
  vsubss xmm4,xmm3,xmm0
  vmulss xmm4,xmm4,xmm0      ; t(1-t)
  MULF xmm4,0.375            ; pochodna po z
  vaddss xmm5,xmm0,xmm0
  F xmm3,3.0
  vsubss xmm5,xmm3,xmm5
  vmulss xmm0,xmm0,xmm0
  vmulss xmm0,xmm0,xmm5
  irp q, 4:shX_:shVx,8:shY_:shVy
  {
   match o:a:v, q
   \{
    vmulss xmm1,xmm0,[rdx+o]
    vaddss xmm1,xmm1,[a]
    vmovss [a],xmm1
    vmulss xmm1,xmm4,[rdx+o]
    vaddss xmm1,xmm1,[v]
    vmovss [v],xmm1
   \}
  }
  add rdx,12
  jmp .l
 .e:
  ret

scene_krata:
  push rbp
  mov rbp,rsp
  vmovss xmm0,[S]
  MULF xmm0,0.9
  ADDF xmm0,0.4
  call ssin
  vmovaps xmm8,xmm0
  RAMP xmm1,-6.5,0.2857
  ; gladkie przejscie, na koncu skok w takt
  vmulss xmm2,xmm1,xmm1
  F xmm3,3.0
  vsubss xmm3,xmm3,xmm1
  vsubss xmm3,xmm3,xmm1
  vmulss xmm9,xmm2,xmm3      ; porzadek
  SETU 3,xmm9
  F xmm10,1.0
  vsubss xmm10,xmm10,xmm9
  vmovaps xmm0,xmm10
  MULF xmm0,2.5
  SETU 7,xmm0
  vmovaps xmm0,xmm9
  MULF xmm0,4.0
  ADDF xmm0,-3.95
  SETU 6,xmm0
  vmulss xmm0,xmm8,xmm10
  MULF xmm0,0.7
  ADDF xmm0,0.25
  vmovaps xmm11,xmm0
  call ship                  ; przelot: pozycja, skret, przechyl
  vmovss xmm0,[S]
  MULF xmm0,0.31
  call ssin
  vmulss xmm0,xmm0,xmm9
  MULF xmm0,0.35
  vaddss xmm0,xmm0,xmm11
  vmovss xmm1,[shVx]
  MULF xmm1,-1.5
  vaddss xmm0,xmm0,xmm1
  call ssin
  SETU 0,xmm0
  SETU 1,xmm1
  vmovss xmm0,[S]
  MULF xmm0,0.55
  call ssin
  vmulss xmm1,xmm0,xmm10
  MULF xmm1,0.37
  MULF xmm0,0.08
  vaddss xmm0,xmm0,xmm1
  vmovss xmm1,[shVx]
  MULF xmm1,0.9
  vaddss xmm0,xmm0,xmm1
  call ssin
  SETU 4,xmm0
  SETU 5,xmm1
  SETU 10,[shX_]
  SETU 11,[shY_]
  vmovss xmm0,[shVy]
  MULF xmm0,0.8
  SETU 12,xmm0
  ; swiatlo stoi na z=304: im blizej, tym wieksze, (20/odleglosc)^2
  F xmm1,304.0
  vsubss xmm1,xmm1,dword [U2]
  F xmm2,1.0
  vmaxss xmm1,xmm1,xmm2
  F xmm0,20.0
  vdivss xmm1,xmm0,xmm1
  vmulss xmm1,xmm1,xmm1
  RAMP xmm0,-22.5,0.25
  vmulss xmm0,xmm0,xmm1
  SETU 13,xmm0
  ; wlot: wszystko tonie w bieli, bez zaklocen na granicy sceny
  RAMP xmm0,-31.2,1.3
  vmulss xmm0,xmm0,xmm0
  MULF xmm0,265.0
  vmovss [flash],xmm0
  mov [glitch],0
  vmovss xmm0,[Beat]
  ADDF xmm0,0.35
  SETU 8,xmm0
  RAMP xmm0,-22.0,0.6
  SETU 9,xmm0
  ; pasy rozsuwaja sie przed wlotem
  RAMP xmm0,-30.1,1.1
  vmulss xmm0,xmm0,xmm0
  MULF xmm0,-58.0
  ADDF xmm0,58.0
  vcvttss2si eax,xmm0
  mov [krH],eax
  mov [ca],2
  mov rax,sh_krata
  call parfor
  mov eax,0F0A040h
  mov ecx,040C0F0h
  F xmm0,9.0
  mov eax,0F0A040h
  vcomiss xmm0,[S]
  cmovb eax,ecx
  mov ecx,eax
  F xmm0,22.8
  mov eax,0F03020h
  vcomiss xmm0,[S]
  cmova eax,ecx
  mov ecx,[krH]
  cmp ecx,58
  jb @f
  call ramka
  leave
  ret
 @@:
  test ecx,ecx
  jz @f
  imul ecx,ecx,W*4
  push rdi rdi
  mov rdi,[buf]              ; czern juz jest, zostaja same linie
  lea rdx,[rdi+W*H*4-W*8]
  sub rdx,rcx
  add rdi,rcx
  mov ecx,W*2
  rep stosd
  mov rdi,rdx
  mov ecx,W*2
  rep stosd
  pop rdi rdi
 @@:
  leave
  ret

; ymm0-2 = p -> ymm0 = odleglosc, ymm13 = bezpieczny krok, ymm10-12 = punkt
; w ukladzie bryly, ymm9 = prety, ymm14 = los komorki. Nie rusza ymm15
sdf_krata:
  vmulps ymm3,ymm0,[c025]
  vmulps ymm4,ymm1,[c025]
  vmulps ymm5,ymm2,[c025]
  vroundps ymm3,ymm3,0
  vroundps ymm4,ymm4,0
  vroundps ymm5,ymm5,0
  vmulps ymm6,ymm3,[c4]
  vsubps ymm10,ymm0,ymm6
  vmulps ymm6,ymm4,[c4]
  vsubps ymm11,ymm1,ymm6
  vmulps ymm6,ymm5,[c4]
  vsubps ymm12,ymm2,ymm6
  vcvtps2dq ymm3,ymm3
  vcvtps2dq ymm4,ymm4
  vcvtps2dq ymm5,ymm5
  vpmulld ymm5,ymm5,[i57]
  vpaddd ymm3,ymm3,ymm5
  ; do sciany komorki
  vandps ymm0,ymm10,[absm]
  vandps ymm1,ymm11,[absm]
  vmaxps ymm0,ymm0,ymm1
  vandps ymm1,ymm12,[absm]
  vmaxps ymm0,ymm0,ymm1
  vmovaps ymm13,[c238]
  vsubps ymm13,ymm13,ymm0
  ; prety laczace wezly
  vmulps ymm0,ymm10,ymm10
  vmulps ymm1,ymm11,ymm11
  vmulps ymm2,ymm12,ymm12
  vaddps ymm5,ymm0,ymm1
  vaddps ymm6,ymm1,ymm2
  vaddps ymm7,ymm0,ymm2
  vminps ymm5,ymm5,ymm6
  vminps ymm5,ymm5,ymm7
  vsqrtps ymm5,ymm5
  vsubps ymm9,ymm5,[U6]
  ; rozrzut: jeden los, po 10 bitow na os
  vpmulld ymm0,ymm3,[hA]
  vpmulld ymm1,ymm4,[hB]
  vpxor ymm0,ymm0,ymm1
  vpsrld ymm1,ymm0,15
  vpxor ymm0,ymm0,ymm1
  vpmulld ymm0,ymm0,[hC]
  vpsrld ymm1,ymm0,13
  vpxor ymm0,ymm0,ymm1
  vpsrld ymm1,ymm0,10
  vpsrld ymm2,ymm0,20
  vpand ymm0,ymm0,[i1023]
  vpand ymm1,ymm1,[i1023]
  vpand ymm2,ymm2,[i1023]
  vcvtdq2ps ymm0,ymm0
  vcvtdq2ps ymm1,ymm1
  vcvtdq2ps ymm2,ymm2
  vmulps ymm0,ymm0,[cinv1k]
  vmulps ymm1,ymm1,[cinv1k]
  vmulps ymm2,ymm2,[cinv1k]
  vmovaps ymm14,ymm0
  vsubps ymm0,ymm0,[c05]
  vsubps ymm1,ymm1,[c05]
  vsubps ymm2,ymm2,[c05]
  vmulps ymm0,ymm0,[U7]
  vmulps ymm1,ymm1,[U7]
  vmulps ymm2,ymm2,[U7]
  vsubps ymm10,ymm10,ymm0
  vsubps ymm11,ymm11,ymm1
  vsubps ymm12,ymm12,ymm2
  ; kula
  vmulps ymm0,ymm10,ymm10
  vmulps ymm1,ymm11,ymm11
  vmulps ymm2,ymm12,ymm12
  vaddps ymm0,ymm0,ymm1
  vaddps ymm0,ymm0,ymm2
  vsqrtps ymm0,ymm0
  vsubps ymm0,ymm0,[c07]
  ; kostka
  vandps ymm1,ymm10,[absm]
  vandps ymm2,ymm11,[absm]
  vandps ymm3,ymm12,[absm]
  vsubps ymm1,ymm1,[c05]
  vsubps ymm2,ymm2,[c05]
  vsubps ymm3,ymm3,[c05]
  vmaxps ymm1,ymm1,[c0]
  vmaxps ymm2,ymm2,[c0]
  vmaxps ymm3,ymm3,[c0]
  vmulps ymm1,ymm1,ymm1
  vmulps ymm2,ymm2,ymm2
  vmulps ymm3,ymm3,ymm3
  vaddps ymm1,ymm1,ymm2
  vaddps ymm1,ymm1,ymm3
  vsqrtps ymm1,ymm1
  vsubps ymm1,ymm1,[c007]
  vsubps ymm1,ymm1,ymm0
  vmulps ymm1,ymm1,[U3]
  vaddps ymm0,ymm0,ymm1
  vminps ymm0,ymm0,ymm9
  vminps ymm13,ymm13,ymm0
  ret

; L2,3,4 = kierunek po przechyle; maksymalna droga 38
sh_krata:
  ; pod ciemnymi pasami nie ma czego liczyc
  mov edx,[krH]
  mov eax,ecx
  sub eax,edx
  neg edx
  lea edx,[H+rdx*2]
  cmp eax,edx
  jb @f
  imul eax,ecx,W*4
  mov rdx,[buf]
  add rdx,rax
  xchg rdi,rdx
  xor eax,eax
  mov ecx,W
  rep stosd
  mov rdi,rdx
  ret
 @@:
  SHADER
  vmulps ymm2,ymm0,[U1]
  vmulps ymm3,ymm1,[U0]
  vsubps ymm2,ymm2,ymm3
  vmulps ymm3,ymm0,[U0]
  vmulps ymm4,ymm1,[U1]
  vaddps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,[U12]
  vmulps ymm4,ymm2,ymm2
  vmulps ymm5,ymm3,ymm3
  vaddps ymm4,ymm4,ymm5
  vaddps ymm4,ymm4,[c1]
  vsqrtps ymm4,ymm4
  vmovaps ymm5,[c1]
  vdivps ymm5,ymm5,ymm4
  vmulps ymm2,ymm2,ymm5
  vmulps ymm3,ymm3,ymm5
  vmulps ymm0,ymm2,[U5]
  vmulps ymm1,ymm5,[U4]
  vaddps ymm0,ymm0,ymm1
  vmulps ymm1,ymm5,[U5]
  vmulps ymm2,ymm2,[U4]
  vsubps ymm1,ymm1,ymm2
  vmovaps [L2],ymm0
  vmovaps [L3],ymm3
  vmovaps [L4],ymm1
  vxorps ymm15,ymm15,ymm15
  mov ecx,70
 .march:
  vmulps ymm0,ymm15,[L2]
  vaddps ymm0,ymm0,[U10]
  vmulps ymm1,ymm15,[L3]
  vaddps ymm1,ymm1,[U11]
  vmulps ymm2,ymm15,[L4]
  vaddps ymm2,ymm2,[U2]
  call sdf_krata
  vaddps ymm15,ymm15,ymm13
  vmulps ymm1,ymm15,[ceps3]
  vcmpgtps ymm1,ymm0,ymm1
  vcmpltps ymm2,ymm15,[c38]
  vtestps ymm1,ymm2
  jz .hit
  dec ecx
  jnz .march
 .hit:
  vmovaps [L5],ymm0
  ; normalna: kula i kostka zmieszane jak w bryle
 irps r, 10 11 12
 {
  vandps ymm1,ymm#r,[absm]
  vsubps ymm1,ymm1,[c05]
  vmaxps ymm1,ymm1,[c0]
  vmulps ymm1,ymm1,[c14x]
  vandps ymm2,ymm#r,[sgnm]
  vorps ymm1,ymm1,ymm2
  vmulps ymm2,ymm#r,[c14]
  vsubps ymm1,ymm1,ymm2
  vmulps ymm1,ymm1,[U3]
  vaddps ymm#r,ymm1,ymm2
 }
  vmulps ymm1,ymm10,[c05]
  vmulps ymm2,ymm11,[c07]
  vaddps ymm1,ymm1,ymm2
  vmulps ymm2,ymm12,[c052]
  vsubps ymm1,ymm1,ymm2
  CLAMP01 ymm1
  vmulps ymm1,ymm1,[c08]
  vaddps ymm1,ymm1,[c008]    ; swiatlo
  vmulps ymm2,ymm10,[L2]
  vmulps ymm3,ymm11,[L3]
  vaddps ymm2,ymm2,ymm3
  vmulps ymm3,ymm12,[L4]
  vaddps ymm2,ymm2,ymm3
  vaddps ymm2,ymm2,[c1]
  CLAMP01 ymm2
  vmulps ymm2,ymm2,ymm2      ; krawedz pod swiatlo
  ; barwa: kazda kula inna, kostki jednakowe
  vmulps ymm3,ymm14,[c07]
  PAL ymm4,ymm3,c0,ymm7
  PAL ymm5,ymm3,c034,ymm7
  PAL ymm6,ymm3,c066,ymm7
  vmulps ymm5,ymm5,[c06]
  vmovaps ymm7,[U3]
  vmovaps ymm8,[c03]
  vsubps ymm8,ymm8,ymm4
  vmulps ymm8,ymm8,ymm7
  vaddps ymm4,ymm4,ymm8
  vmovaps ymm8,[c07]
  vsubps ymm8,ymm8,ymm5
  vmulps ymm8,ymm8,ymm7
  vaddps ymm5,ymm5,ymm8
  vmovaps ymm8,[c096]
  vsubps ymm8,ymm8,ymm6
  vmulps ymm8,ymm8,ymm7
  vaddps ymm6,ymm6,ymm8
  vmulps ymm4,ymm4,ymm1
  vmulps ymm5,ymm5,ymm1
  vmulps ymm6,ymm6,ymm1
  vmulps ymm2,ymm2,[c06]
  vaddps ymm4,ymm4,ymm2
  vaddps ymm5,ymm5,ymm2
  vaddps ymm6,ymm6,ymm2
  ; prety swieca
  vcmpltps ymm1,ymm9,[c001]
  vandps ymm1,ymm1,[U8]
  vmulps ymm2,ymm1,[c03]
  vaddps ymm4,ymm4,ymm2
  vmulps ymm2,ymm1,[c09]
  vaddps ymm5,ymm5,ymm2
  vaddps ymm6,ymm6,ymm1
  ; porzadek czerwienieje: R<-B, G<-G/4, B<-R/2
  vmulps ymm1,ymm4,[c05]
  vsubps ymm2,ymm6,ymm4
  vmulps ymm2,ymm2,[U9]
  vaddps ymm4,ymm4,ymm2
  vsubps ymm2,ymm1,ymm6
  vmulps ymm2,ymm2,[U9]
  vaddps ymm6,ymm6,ymm2
  vmulps ymm2,ymm5,[cm075]
  vmulps ymm2,ymm2,[U9]
  vaddps ymm5,ymm5,ymm2
  ; mgla
  vmulps ymm1,ymm15,[cinv38]
  vmovaps ymm2,[c1]
  vsubps ymm1,ymm2,ymm1
  vmaxps ymm1,ymm1,[c0]
  vmulps ymm1,ymm1,ymm1
  vmulps ymm0,ymm4,ymm1
  vmulps ymm3,ymm5,ymm1
  vmulps ymm2,ymm6,ymm1
  vmovaps ymm1,ymm3
  vaddps ymm0,ymm0,[c0015]
  vaddps ymm1,ymm1,[c0015]
  vaddps ymm2,ymm2,[c004]
  ; swiatlo na koncu struktury: U13 / (odchylenie od osi lotu)^2
  vmovaps ymm3,[L2]
  vmulps ymm3,ymm3,ymm3
  vmovaps ymm4,[L3]
  vmulps ymm4,ymm4,ymm4
  vaddps ymm3,ymm3,ymm4
  vmovaps ymm4,[L4]
  vmulps ymm4,ymm4,ymm4
  vdivps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,[c002]
  vmovaps ymm4,[U13]
  vdivps ymm4,ymm4,ymm3
  vmulps ymm5,ymm15,[cinv38]
  vmulps ymm4,ymm4,ymm5
  vaddps ymm0,ymm0,ymm4
  vmulps ymm5,ymm4,[c04]
  vaddps ymm1,ymm1,ymm5
  vmulps ymm5,ymm4,[c03]
  vaddps ymm2,ymm2,ymm5
  ENDSHADER

; ============ powod 5: organiczny tunel =====================
; U0-2 = kamera, U3,U4 = odchylenie, U5 = grubosc scian, U6 = puls,
; U7 = chlod na poczatku
; d = srodek tunelu dla z (obroty): x = 1.2 sin(.05z), y = .9 sin(.037z+.2)
scene_gyro:
  push rbp
  mov rbp,rsp
  vmovss xmm0,[S]
  vmulss xmm1,xmm0,xmm0
  MULF xmm1,0.06
  MULF xmm0,1.9
  vaddss xmm0,xmm0,xmm1
  ADDF xmm0,3.0
  vmovaps xmm8,xmm0
  SETU 2,xmm0
  call .path
  vmovaps xmm10,xmm0
  vmovaps xmm11,xmm1
  SETU 0,xmm0
  SETU 1,xmm1
  ADDF xmm8,3.0
  call .path
  vsubss xmm0,xmm0,xmm10
  MULF xmm0,0.33
  SETU 3,xmm0
  vsubss xmm1,xmm1,xmm11
  MULF xmm1,0.33
  SETU 4,xmm1
  vmovss xmm0,[S]
  MULF xmm0,0.8
  call ssin
  MULF xmm0,0.20
  ADDF xmm0,0.40
  SETU 5,xmm0
  vmovss xmm0,[Beat]
  ADDF xmm0,0.35
  SETU 6,xmm0
  RAMP xmm0,-6.5,0.35
  F xmm1,1.0
  vsubss xmm0,xmm1,xmm0
  SETU 7,xmm0
  mov [ca],3
  mov rax,sh_gyro
  call parfor
  mov ecx,02080F0h
  F xmm0,8.0
  mov eax,0F06020h
  vcomiss xmm0,[S]
  cmova eax,ecx
  call ramka
  leave
  ret
 .path:                      ; xmm8 = z -> xmm0 = x, xmm1 = y
  vmovaps xmm0,xmm8
  MULF xmm0,0.3141593
  call ssin
  vmovaps xmm9,xmm0
  MULF xmm9,1.2
  vmovaps xmm0,xmm8
  MULF xmm0,0.2324779
  ADDF xmm0,1.2566371
  call ssin
  vmovaps xmm1,xmm0
  MULF xmm1,0.9
  vmovaps xmm0,xmm9
  ret

; ymm0-2 = p -> ymm0 = odleglosc, ymm9 = gyroid (ze znakiem);
; niszczy ymm1-8
sdf_gyro:
  vmulps ymm3,ymm2,[c005]
  SINT ymm3,ymm4
  vmulps ymm3,ymm3,[c12x]
  vsubps ymm0,ymm0,ymm3
  vmulps ymm3,ymm2,[c0037]
  vaddps ymm3,ymm3,[c02]
  SINT ymm3,ymm4
  vmulps ymm3,ymm3,[c09]
  vsubps ymm1,ymm1,ymm3
  vmulps ymm3,ymm0,ymm0
  vmulps ymm4,ymm1,ymm1
  vaddps ymm3,ymm3,ymm4
  vsqrtps ymm3,ymm3
  vmovaps ymm8,[c12x]
  vsubps ymm8,ymm8,ymm3      ; od osi tunelu
  vmulps ymm0,ymm0,[c045]
  vmulps ymm1,ymm1,[c045]
  vmulps ymm2,ymm2,[c045]
  vaddps ymm3,ymm0,[c025]
  vaddps ymm4,ymm1,[c025]
  vaddps ymm5,ymm2,[c025]
  SINT ymm0,ymm6
  SINT ymm1,ymm6
  SINT ymm2,ymm6
  SINT ymm3,ymm6
  SINT ymm4,ymm6
  SINT ymm5,ymm6
  vmulps ymm0,ymm0,ymm4      ; sx cy
  vmulps ymm1,ymm1,ymm5      ; sy cz
  vmulps ymm2,ymm2,ymm3      ; sz cx
  vaddps ymm0,ymm0,ymm1
  vaddps ymm9,ymm0,ymm2
  vandps ymm0,ymm9,[absm]
  vsubps ymm0,ymm0,[U5]
  vmulps ymm0,ymm0,[c03]
  vmaxps ymm0,ymm0,ymm8
  ret

sh_gyro:
  ; pod ciemnymi pasami nie ma czego liczyc
  lea eax,[rcx-58]
  cmp eax,420
  jb @f
  imul eax,ecx,W*4
  mov rdx,[buf]
  add rdx,rax
  xchg rdi,rdx
  xor eax,eax
  mov ecx,W
  rep stosd
  mov rdi,rdx
  ret
 @@:
  SHADER
  vaddps ymm0,ymm0,[U3]
  vaddps ymm1,ymm1,[U4]
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vaddps ymm2,ymm2,[c1]
  vsqrtps ymm2,ymm2
  vmovaps ymm3,[c1]
  vdivps ymm3,ymm3,ymm2
  vmulps ymm0,ymm0,ymm3
  vmulps ymm1,ymm1,ymm3
  vmovaps [L2],ymm0
  vmovaps [L3],ymm1
  vmovaps [L4],ymm3
  vmovaps ymm15,[c02]
  vxorps ymm14,ymm14,ymm14   ; poswiata
  mov ecx,56
 .march:
  vmulps ymm0,ymm15,[L2]
  vaddps ymm0,ymm0,[U0]
  vmulps ymm1,ymm15,[L3]
  vaddps ymm1,ymm1,[U1]
  vmulps ymm2,ymm15,[L4]
  vaddps ymm2,ymm2,[U2]
  call sdf_gyro
  vmaxps ymm1,ymm0,[c0]
  vaddps ymm1,ymm1,[c005]
  vmovaps ymm2,[c0025]
  vdivps ymm2,ymm2,ymm1
  vmulps ymm1,ymm0,[c8]
  CLAMP01 ymm1
  vmulps ymm2,ymm2,ymm1
  vaddps ymm14,ymm14,ymm2
  vaddps ymm15,ymm15,ymm0
  vmulps ymm1,ymm15,[ceps3]
  vcmpgtps ymm1,ymm0,ymm1
  vcmpltps ymm2,ymm15,[c18x]
  vtestps ymm1,ymm2
  jz .hit
  dec ecx
  jnz .march
 .hit:
  vmovaps ymm10,ymm0
  vmovaps ymm13,ymm9
  ; pochodna w strone swiatla = n*l
  vmulps ymm0,ymm15,[L2]
  vaddps ymm0,ymm0,[U0]
  vaddps ymm0,ymm0,[c005]
  vmulps ymm1,ymm15,[L3]
  vaddps ymm1,ymm1,[U1]
  vaddps ymm1,ymm1,[c008]
  vmulps ymm2,ymm15,[L4]
  vaddps ymm2,ymm2,[U2]
  vmovaps ymm12,ymm2
  vsubps ymm2,ymm2,[c008]
  call sdf_gyro
  vsubps ymm0,ymm0,ymm10
  vmulps ymm0,ymm0,[c8]
  vaddps ymm0,ymm0,[c015]
  CLAMP01 ymm0               ; swiatlo
  ; prazki wzdluz poziomic gyroidu
  vmulps ymm1,ymm9,[c8]
  vmulps ymm2,ymm12,[c05]
  vaddps ymm1,ymm1,ymm2
  SINT ymm1,ymm2
  vmulps ymm1,ymm1,[c03]
  vaddps ymm1,ymm1,[c05]
  vmulps ymm0,ymm0,ymm1
  ; skurcz biegnacy tunelem
  vmulps ymm1,ymm12,[c0125]
  vmovaps ymm2,[vS]
  vmulps ymm2,ymm2,[c1]
  vsubps ymm1,ymm1,ymm2
  FRACT ymm1,ymm1,ymm2
  vmulps ymm1,ymm1,ymm1
  vmulps ymm1,ymm1,ymm1
  vmulps ymm1,ymm1,ymm1
  vmulps ymm1,ymm1,[U6]
  ; barwa: z jednej strony mieso, z drugiej zloto
  vmulps ymm2,ymm13,[c05]
  vaddps ymm2,ymm2,[c05]
  CLAMP01 ymm2
  vmulps ymm3,ymm2,[c045]
  vaddps ymm3,ymm3,[c008]    ; G
  vmulps ymm3,ymm3,ymm0
  vmulps ymm4,ymm0,[c09]     ; R
  vmulps ymm5,ymm0,[c01]     ; B
  vaddps ymm4,ymm4,ymm1
  vmulps ymm6,ymm1,[c034]
  vaddps ymm3,ymm3,ymm6
  vmulps ymm6,ymm1,[c015]
  vaddps ymm5,ymm5,ymm6
  ; mgla i poswiata
  vmulps ymm6,ymm15,[c0055]
  vmovaps ymm7,[c1]
  vsubps ymm6,ymm7,ymm6
  vmaxps ymm6,ymm6,[c0]
  vmulps ymm6,ymm6,ymm6
  vmulps ymm0,ymm4,ymm6
  vmulps ymm1,ymm3,ymm6
  vmulps ymm2,ymm5,ymm6
  vmulps ymm3,ymm14,[c02]
  vaddps ymm0,ymm0,ymm3
  vmulps ymm4,ymm3,[c015]
  vaddps ymm1,ymm1,ymm4
  vmulps ymm4,ymm3,[c025]
  vaddps ymm2,ymm2,ymm4
  ; zamiana R z B, dopoki jest spokojnie
  vsubps ymm3,ymm2,ymm0
  vmulps ymm3,ymm3,[U7]
  vaddps ymm0,ymm0,ymm3
  vsubps ymm2,ymm2,ymm3
  ENDSHADER

; ============ powody 4 i 6: morf czastek ====================
; ksztalty sa zadane wzorami, punkty losowane przy starcie
NPT = 7000                   ; punktow w ksztalcie
NSH = 8                      ; ksztaltow
NRG = 1600                   ; punktow w pierscieniu

; xmm0,xmm1 = x,y (-1..1, y w gore), ecx = ksztalt -> eax = 1 wewnatrz
; niszczy xmm2-7
macro INRANGE r,lo,hi,no     ; lo < r < hi, inaczej skok
{ F xmm7,lo
  vcomiss r,xmm7
  jb no
  F xmm7,hi
  vcomiss r,xmm7
  ja no }

ksztalt:
  vandps xmm2,xmm0,dqword [absm] ; |x|
  cmp ecx,2
  jb .arrow
  je .heart
  cmp ecx,4
  jb .quest
  je .power
  cmp ecx,6
  je .burger
  ja .man
  ; 5: oko
  vmulss xmm3,xmm0,xmm0
  F xmm4,1.0
  vsubss xmm4,xmm4,xmm3
  MULF xmm4,0.56             ; powieka
  vandps xmm5,xmm1,dqword [absm]
  vsubss xmm4,xmm4,xmm5
  INRANGE xmm4,0.0,2.0,.no
  F xmm7,0.065
  vcomiss xmm4,xmm7
  jb .yes
  vmulss xmm5,xmm1,xmm1
  vaddss xmm5,xmm5,xmm3
  INRANGE xmm5,0.0,0.15,.no
  F xmm7,0.075
  vcomiss xmm5,xmm7
  ja .yes
  INRANGE xmm5,0.0,0.012,.no
  jmp .yes
 .burger:
  INRANGE xmm1,0.12,0.75,.meat
  vmovaps xmm3,xmm0
  MULF xmm3,1.1765
  vmulss xmm3,xmm3,xmm3
  vmovaps xmm4,xmm1
  ADDF xmm4,-0.12
  MULF xmm4,1.6667
  vmulss xmm4,xmm4,xmm4
  vaddss xmm3,xmm3,xmm4
  F xmm7,1.0
  vcomiss xmm3,xmm7
  ja .no
  jmp .yes
 .meat:
  INRANGE xmm1,-0.20,0.02,.bun
  INRANGE xmm2,0.0,0.93,.no
  jmp .yes
 .bun:
  INRANGE xmm1,-0.64,-0.30,.no
  INRANGE xmm2,0.0,0.82,.no
  jmp .yes
 .man:
  vmovaps xmm3,xmm1
  ADDF xmm3,-0.70
  vmulss xmm3,xmm3,xmm3
  vmulss xmm4,xmm0,xmm0
  vaddss xmm3,xmm3,xmm4
  INRANGE xmm3,0.0,0.042,.torso
  jmp .yes
 .torso:
  INRANGE xmm1,-0.12,0.44,.legs
  INRANGE xmm2,0.0,0.25,.arms
  jmp .yes
 .arms:
  INRANGE xmm2,0.0,0.44,.no
  F xmm7,0.30
  vcomiss xmm1,xmm7
  ja .yes
  INRANGE xmm2,0.31,0.44,.no
  jmp .yes
 .legs:
  INRANGE xmm1,-0.95,-0.11,.no
  INRANGE xmm2,0.035,0.24,.no
  jmp .yes
 .arrow:                     ; strzalka nawigacji
  INRANGE xmm1,-0.85,0.95,.no
  F xmm3,0.95
  vsubss xmm3,xmm3,xmm1
  MULF xmm3,0.42
  vcomiss xmm2,xmm3
  ja .no
  vmovaps xmm3,xmm2
  MULF xmm3,-0.66
  ADDF xmm3,-0.35
  vcomiss xmm1,xmm3
  jb .no
  jmp .yes
 .heart:
  vmovaps xmm3,xmm0
  MULF xmm3,1.25
  vmovaps xmm4,xmm1
  MULF xmm4,1.25
  ADDF xmm4,0.12
  vmulss xmm3,xmm3,xmm3
  vmulss xmm5,xmm4,xmm4
  vaddss xmm6,xmm3,xmm5
  ADDF xmm6,-1.0
  vmulss xmm7,xmm6,xmm6
  vmulss xmm6,xmm6,xmm7
  vmulss xmm5,xmm5,xmm4
  vmulss xmm5,xmm5,xmm3
  vcomiss xmm6,xmm5
  ja .no
  jmp .yes
 .quest:
  vmovaps xmm3,xmm1
  ADDF xmm3,-0.45
  vmulss xmm4,xmm3,xmm3
  vmulss xmm5,xmm0,xmm0
  vaddss xmm4,xmm4,xmm5
  INRANGE xmm4,0.078,0.25,.stem
  ; bez lewej dolnej cwiartki
  vxorps xmm7,xmm7,xmm7
  vcomiss xmm3,xmm7
  ja .yes
  vcomiss xmm0,xmm7
  ja .yes
 .stem:
  INRANGE xmm2,0.0,0.11,.no
  INRANGE xmm1,-0.45,0.17,.dot
  jmp .yes
 .dot:
  INRANGE xmm1,-0.88,-0.64,.no
  jmp .yes
 .power:
  vmulss xmm3,xmm0,xmm0
  vmulss xmm4,xmm1,xmm1
  vaddss xmm3,xmm3,xmm4
  INRANGE xmm3,0.40,0.68,.bar
  vxorps xmm7,xmm7,xmm7
  vcomiss xmm1,xmm7
  jb .yes
  F xmm7,0.27
  vcomiss xmm2,xmm7
  ja .yes
 .bar:
  INRANGE xmm2,0.0,0.095,.no
  INRANGE xmm1,0.0,0.95,.no
 .yes:
  mov eax,1
  ret
 .no:
  xor eax,eax
  ret

; losowanie punktow wszystkich ksztaltow
morf_init:
  push rbp
  mov rbp,rsp
  mov rdi,pts
  xor ebx,ebx                ; licznik losu
  ; 0: rozproszona kula
  mov r12d,NPT
 .s:
  call .rnd
  vmovaps xmm8,xmm0
  call .rnd
  vmovaps xmm9,xmm0
  call .rnd
  vmulss xmm1,xmm8,xmm8
  vmulss xmm2,xmm9,xmm9
  vaddss xmm1,xmm1,xmm2
  vmulss xmm2,xmm0,xmm0
  vaddss xmm1,xmm1,xmm2
  ADDF xmm1,0.02
  vsqrtss xmm1,xmm1,xmm1
  F xmm2,2.3
  vdivss xmm1,xmm2,xmm1
  vmulss xmm8,xmm8,xmm1
  vmulss xmm9,xmm9,xmm1
  vmulss xmm0,xmm0,xmm1
  call .put
  jnz .s
  mov r13d,1
 .sh:
  mov r12d,NPT
 .p:
  call .rnd
  vmovaps xmm8,xmm0
  call .rnd
  vmovaps xmm9,xmm0
  vmovaps xmm0,xmm8
  vmovaps xmm1,xmm9
  mov ecx,r13d
  call ksztalt
  test eax,eax
  jz .p
  ; brzeg? sprawdz sasiadow
  mov r14d,1
  irp o, 0.03,-0.03
  {
   vmovaps xmm0,xmm8
   ADDF xmm0,o
   vmovaps xmm1,xmm9
   mov ecx,r13d
   call ksztalt
   and r14d,eax
   vmovaps xmm0,xmm8
   vmovaps xmm1,xmm9
   ADDF xmm1,o
   mov ecx,r13d
   call ksztalt
   and r14d,eax
  }
  call .rnd
  test r14d,r14d
  jz .edge                   ; brzeg: cala grubosc
  ; wnetrze: tylko przod albo tyl, co trzeci punkt
  mov eax,ebx
  mov edx,77
  call hash32
  and eax,3
  jnz .p
  F xmm1,0.17
  vxorps xmm2,xmm2,xmm2
  vcomiss xmm0,xmm2
  vmovaps xmm0,xmm1
  ja .set
  vsubss xmm0,xmm2,xmm1
  jmp .set
 .edge:
  MULF xmm0,0.17
 .set:
  call .put
  jnz .p
  inc r13d
  cmp r13d,NSH
  jb .sh
  leave
  ret
 .rnd:                       ; -1..1
  mov eax,ebx
  inc ebx
  mov edx,4242
  call hash32
  vcvtsi2ss xmm0,xmm0,eax
  MULF xmm0,0.000000000465661
  ret
 .put:
  vmovss [rdi],xmm8
  vmovss [rdi+4],xmm9
  vmovss [rdi+8],xmm0
  add rdi,12
  dec r12d
  ret

; rsi = plan: czas, z ksztaltu, na ksztalt, kolor RGB (float)
scene_ask:
  F xmm0,0.0
  mov rsi,planAsk
  mov eax,0F060A0h
  jmp morf
scene_switch:
  F xmm0,1.0
  mov rsi,planSwitch
  mov eax,0F03020h
morf:
  push rbp
  mov rbp,rsp
  sub rsp,32
  mov [rbp-4],eax
  mov [rbp-16],rsi
  vmovss [rbp-8],xmm0
  ; tlo: z niebieskiego w czerwien
  RAMP xmm1,-10.0,0.3
  vmaxss xmm0,xmm0,xmm1
  SETU 0,xmm0
  mov rax,sh_nebula
  call parfor
  ; biezacy etap
  mov rsi,[rbp-16]
  vmovss xmm0,[S]
 .fs:
  vcomiss xmm0,[rsi+24]
  jb .fsd
  add rsi,24
  jmp .fs
 .fsd:
  mov [rbp-16],rsi
  vsubss xmm0,xmm0,[rsi]
  MULF xmm0,1.25
  vmovss [mE],xmm0
  ; obrot, zblizenie przez zrenice na koncu
  vmovss xmm0,[S]
  MULF xmm0,1.5707963
  call ssin
  MULF xmm0,0.65
  call ssin
  vmovss [mS],xmm0
  vmovss [mC],xmm1
  RAMP xmm0,-15.0,1.0
  vmulss xmm0,xmm0,xmm0
  MULF xmm0,6.0
  vmulss xmm0,xmm0,[rbp-8]
  vmovss xmm1,[Beat]
  MULF xmm1,0.06
  vaddss xmm0,xmm0,xmm1
  ADDF xmm0,1.0
  MULF xmm0,172.0
  vmovss [mZ],xmm0
  mov eax,[rsi+4]
  imul rax,rax,NPT*12
  lea r12,[pts+rax]
  mov eax,[rsi+8]
  imul rax,rax,NPT*12
  lea r13,[pts+rax]
  mov r14,pts                ; los punktu = ksztalt 0
  xor ebx,ebx
 .pt:
  ; opoznienie punktu z jego losu
  vmovss xmm8,[mE]
  vmovss xmm0,[r14+4]
  MULF xmm0,0.10
  vsubss xmm8,xmm8,xmm0
  ADDF xmm8,-0.23
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm8,xmm8,xmm1
  F xmm1,1.0
  vminss xmm8,xmm8,xmm1
  F xmm1,3.0
  vsubss xmm1,xmm1,xmm8
  vsubss xmm1,xmm1,xmm8
  vmulss xmm8,xmm8,xmm8
  vmulss xmm8,xmm8,xmm1      ; 0..1 gladko
  F xmm9,1.0
  vsubss xmm9,xmm9,xmm8
  vmulss xmm9,xmm9,xmm8
  MULF xmm9,0.9              ; rozdmuchanie w polowie drogi
  irps k, 0 4 8
  {
   vmovss xmm0,[r12+k]
   vmovss xmm1,[r13+k]
   vsubss xmm1,xmm1,xmm0
   vmulss xmm1,xmm1,xmm8
   vaddss xmm0,xmm0,xmm1
   vmulss xmm1,xmm9,[r14+k]
   vaddss xmm0,xmm0,xmm1
   vmovss [mP+k],xmm0
  }
  mov rsi,[rbp-16]
  call .plot
  add r12,12
  add r13,12
  add r14,12
  inc ebx
  cmp ebx,NPT
  jb .pt
  ; pierscien danych wokol
  xor ebx,ebx
 .rg:
  mov edx,5
  call frnd
  vmovaps xmm8,xmm0
  MULF xmm8,0.7
  ADDF xmm8,1.45             ; promien
  mov edx,6
  call frnd
  MULF xmm0,6.2831853
  F xmm1,2.0
  vdivss xmm1,xmm1,xmm8
  vmulss xmm1,xmm1,[S]
  vaddss xmm0,xmm0,xmm1
  call ssin
  vmulss xmm9,xmm0,xmm8
  vmulss xmm8,xmm1,xmm8
  vmovss [mP],xmm8
  vmovss [mP+8],xmm9
  MULF xmm8,0.22
  MULF xmm9,0.18
  vaddss xmm8,xmm8,xmm9
  vmovss [mP+4],xmm8
  mov rsi,cRing
  call .plot
  inc ebx
  cmp ebx,NRG
  jb .rg
  mov eax,[rbp-4]
  call ramka
  leave
  ret
 ; [mP] -> ekran; kolor w [rsi+12]
 .plot:
  vmovss xmm0,[mP]
  vmovss xmm2,[mP+8]
  vmulss xmm1,xmm0,[mC]
  vmulss xmm3,xmm2,[mS]
  vaddss xmm4,xmm1,xmm3      ; x
  vmulss xmm1,xmm0,[mS]
  vmulss xmm3,xmm2,[mC]
  vsubss xmm5,xmm3,xmm1      ; z
  F xmm6,3.2
  vaddss xmm1,xmm5,xmm6
  F xmm7,0.25
  vcomiss xmm1,xmm7
  jb .skip
  vdivss xmm6,xmm6,xmm1      ; perspektywa
  vmulss xmm7,xmm6,[mZ]
  vmulss xmm0,xmm4,xmm7
  ADDF xmm0,480.0
  vmulss xmm1,xmm7,[mP+4]
  F xmm2,268.0
  vsubss xmm1,xmm2,xmm1
  INRANGE xmm0,4.0,955.0,.skip
  INRANGE xmm1,4.0,535.0,.skip
  ; jasnosc: blizsze mocniej
  vmulss xmm3,xmm6,xmm6
  vmulss xmm3,xmm3,xmm6
  F xmm2,1.6
  vminss xmm3,xmm3,xmm2
  vshufps xmm3,xmm3,xmm3,0
  vmovups xmm4,[rsi+12]
  vmulps xmm3,xmm3,xmm4
  vcvtps2dq xmm3,xmm3
  vpackusdw xmm3,xmm3,xmm3
  vpackuswb xmm3,xmm3,xmm3
  vmovd ecx,xmm3
  and ecx,0FFFFFFh
  vmovaps xmm2,xmm6
  MULF xmm2,1.9
  F xmm3,5.0
  vminss xmm2,xmm2,xmm3
  mov eax,ecx
  jmp blob
 .skip:
  ret
