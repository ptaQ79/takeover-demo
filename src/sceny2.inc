; ============================================================
;  sceny2.inc - sceny dodane w V2: ucieczka, baterie
; ============================================================

; ============ UCIECZKA ======================================
; U0 = przesuw swiata, U1,U2 = oko maszyny (u,v), U3,U4 = kierunek wiazki
scene_escape:
  push rbp
  mov rbp,rsp
  ; wylot ze swiatla poprzedniej sceny
  vmovss xmm0,[S]
  MULF xmm0,-0.7
  ADDF xmm0,1.0
  vxorps xmm1,xmm1,xmm1
  vcomiss xmm0,xmm1
  jbe @f
  vmulss xmm0,xmm0,xmm0
  MULF xmm0,265.0
  vmovss [flash],xmm0
  mov [glitch],0
  mov [ca],1
 @@:
  vmovss xmm0,[S]
  MULF xmm0,0.42
  SETU 0,xmm0
  ; --- maszyna krocząca: polozenie ---
  mov [figD],1.0
  vmovss xmm3,[S]
  MULF xmm3,2.4
  vmovss xmm0,[S]
  MULF xmm0,-14.0
  ADDF xmm0,830.0
  F xmm1,408.0
  F xmm2,345.0
  call walker
  vmovss xmm0,[eyeX]
  ADDF xmm0,-479.5
  MULF xmm0,0.0037037
  SETU 1,xmm0
  vmovss xmm0,[eyeY]
  ADDF xmm0,-269.5
  MULF xmm0,-0.0037037
  SETU 2,xmm0
  vmovss xmm0,[S]
  MULF xmm0,0.9
  call ssin
  MULF xmm0,0.30
  ADDF xmm0,-2.25            ; w lewo i w dol
  call ssin
  SETU 3,xmm1
  SETU 4,xmm0
  mov rax,sh_escape
  call parfor
  ; sylwetka maszyny: rozswietlona krawedz, potem czern
  F xmm0,-1.5
  F xmm1,-1.5
  mov eax,0A03818h
  call drawsegs
  vxorps xmm0,xmm0,xmm0
  vxorps xmm1,xmm1,xmm1
  mov eax,0100608h
  call drawsegs
  vmovss xmm0,[eyeX]
  vmovss xmm1,[eyeY]
  vmovss xmm2,[Beat]
  MULF xmm2,14.0
  ADDF xmm2,26.0
  mov eax,0FF3010h
  call blob
  vmovss xmm0,[eyeX]
  vmovss xmm1,[eyeY]
  F xmm2,12.0
  mov eax,0FFE0A0h
  call blob
  ; --- tlum: trzy plany ---
  xor ebx,ebx
 .man:
  ; parametry planu: liczba, wysokosc, grunt, predkosc
  xor esi,esi
  cmp ebx,30
  jb @f
  mov esi,16
 @@:
  cmp ebx,46
  jb @f
  mov esi,32
 @@:
  mov edx,1
  call frnd
  vmovaps xmm8,xmm0          ; wzrost
  MULF xmm8,0.35
  ADDF xmm8,0.75
  vmulss xmm8,xmm8,[crowd+rsi]
  mov edx,2
  call frnd
  vmulss xmm0,xmm0,[crowd+rsi+4]
  vaddss xmm9,xmm0,[crowd+rsi+8]  ; grunt
  mov edx,3
  call frnd
  vmovaps xmm10,xmm0         ; predkosc wlasna
  mov edx,4
  call frnd
  vmovaps xmm1,xmm10
  ADDF xmm1,-0.35
  vmulss xmm1,xmm1,[crowd+rsi+12]
  vmulss xmm1,xmm1,[S]
  vsubss xmm0,xmm0,xmm1
  ADDF xmm0,8.0
  vroundss xmm1,xmm0,xmm0,1
  vsubss xmm0,xmm0,xmm1
  MULF xmm0,1260.0
  ADDF xmm0,-150.0
  vmovaps xmm11,xmm0         ; x
  mov edx,5
  call frnd
  MULF xmm0,6.28
  vmovaps xmm3,xmm10
  MULF xmm3,3.0
  ADDF xmm3,10.5
  vmulss xmm3,xmm3,[S]
  vaddss xmm3,xmm3,xmm0
  vmovaps xmm0,xmm11
  vmovaps xmm1,xmm9
  vmovaps xmm2,xmm8
  call runner
  ; krawedz od ognia i maszyny (z prawej, z gory)
  vmovaps xmm0,xmm8
  MULF xmm0,0.009
  ADDF xmm0,0.5
  vmovaps xmm1,xmm0
  MULF xmm1,-0.8
  mov eax,0FF6A28h
  call drawsegs
  vxorps xmm0,xmm0,xmm0
  vxorps xmm1,xmm1,xmm1
  mov eax,0140708h
  call drawsegs
  ; co piaty biegnie z telefonem w rece
  mov eax,ebx
  xor edx,edx
  mov ecx,5
  div ecx
  cmp edx,2
  jne @f
  vmovss xmm0,[penX]
  vmovss xmm1,[penY]
  vmovaps xmm2,xmm8
  MULF xmm2,0.11
  mov eax,080C8FFh
  call blob
 @@:
  inc ebx
  cmp ebx,50
  jb .man
  ; --- iskry ---
  xor ebx,ebx
 .emb:
  mov edx,11
  call frnd
  vmovaps xmm8,xmm0
  mov edx,12
  call frnd
  vmovaps xmm1,xmm8
  ADDF xmm1,0.5
  MULF xmm1,0.13
  vmulss xmm1,xmm1,[S]
  vaddss xmm9,xmm0,xmm1
  vroundss xmm1,xmm9,xmm9,1
  vsubss xmm9,xmm9,xmm1      ; 0..1 w gore
  mov edx,13
  call frnd
  vmovss xmm1,[S]
  MULF xmm1,0.07
  vaddss xmm0,xmm0,xmm1
  vroundss xmm1,xmm0,xmm0,1
  vsubss xmm0,xmm0,xmm1
  MULF xmm0,990.0
  vmovaps xmm10,xmm0
  vmovaps xmm0,xmm8
  MULF xmm0,9.0
  vmovss xmm1,[S]
  vaddss xmm1,xmm1,xmm1
  vaddss xmm0,xmm0,xmm1
  call ssin
  MULF xmm0,14.0
  vaddss xmm0,xmm0,xmm10
  F xmm1,520.0
  MULF xmm9,520.0
  vsubss xmm1,xmm1,xmm9
  vmovaps xmm2,xmm8
  MULF xmm2,3.0
  ADDF xmm2,1.6
  mov eax,0FF8030h
  call blob
  inc ebx
  cmp ebx,110
  jb .emb
  leave
  ret

sh_escape:
  SHADER
  ; dym
  vmulps ymm0,ymm0,[c15]
  vmovaps ymm2,[U0]
  vmulps ymm2,ymm2,[c04]
  vsubps ymm0,ymm0,ymm2
  vmulps ymm1,ymm1,[c2]
  vsubps ymm1,ymm1,ymm2
  call fbm
  vmovaps [L2],ymm0          ; n
  ; niebo: t = (v+.48)/1.48
  vmovaps ymm3,[L1]
  vaddps ymm3,ymm3,[c048]
  vmulps ymm3,ymm3,[c07]
  CLAMP01 ymm3
  vsqrtps ymm3,ymm3
  vmovaps ymm4,[c1]
  vsubps ymm4,ymm4,ymm3
  vmulps ymm4,ymm4,ymm4      ; (1-sqrt t)^2
  vmulps ymm5,ymm0,ymm0
  vmulps ymm5,ymm5,[c3]
  vaddps ymm5,ymm5,[c015]    ; modulacja dymem
  vaddps ymm0,ymm4,[c015]
  vmulps ymm0,ymm0,ymm5
  vmulps ymm1,ymm4,[c04]
  vaddps ymm1,ymm1,[c002]
  vmulps ymm1,ymm1,ymm5
  vmulps ymm2,ymm4,[c008]
  vaddps ymm2,ymm2,[c004]
  vmulps ymm2,ymm2,ymm5
  ; dwa plany ruin
 irps w, 1 2
 {
  if w = 1
   vmovaps ymm6,[U0]
   vmulps ymm6,ymm6,[c025]
   vmovaps ymm7,[L0]
   vsubps ymm7,ymm7,ymm6
   vmulps ymm7,ymm7,[c7]
  else
   vmovaps ymm7,[L0]
   vsubps ymm7,ymm7,[U0]
   vmulps ymm7,ymm7,[c3]
  end if
  vroundps ymm8,ymm7,1
  vsubps ymm9,ymm7,ymm8      ; ulamek
  vcvtps2dq ymm8,ymm8
  vmovdqa ymm11,[i5]
  vpslld ymm11,ymm11,w
  HASH ymm10,ymm8,ymm11,ymm11
  ; poszarpany szczyt: skos zalezny od hasha
  vsubps ymm11,ymm9,[c05]
  vsubps ymm12,ymm10,[c05]
  vmulps ymm11,ymm11,ymm12
  vmulps ymm11,ymm11,[c04]
  vmulps ymm12,ymm10,ymm10
  if w = 1
   vmulps ymm12,ymm12,[c07]
   vsubps ymm12,ymm12,[c025]
  else
   vmulps ymm12,ymm12,[c05]
   vsubps ymm12,ymm12,[c04]
  end if
  vaddps ymm12,ymm12,ymm11   ; szczyt
  vcmpgtps ymm12,ymm12,[L1]
  if w = 2
   vcmpltps ymm13,ymm9,[c07]
   vandps ymm12,ymm12,ymm13
  end if
  ; kolor: ciemny + ogien u podstawy
  vmovaps ymm13,[L1]
  vaddps ymm13,ymm13,[c048]
  if w = 1
   vmulps ymm13,ymm13,[cm3]
   vaddps ymm13,ymm13,[c1]
  else
   vmulps ymm13,ymm13,[cm7]
   vaddps ymm13,ymm13,[c1]
  end if
  vmaxps ymm13,ymm13,[c0]
  vmulps ymm13,ymm13,[L2]
  ; plonace okna
  vmulps ymm14,ymm9,[c8]
  vcvttps2dq ymm14,ymm14
  vpslld ymm15,ymm8,4
  vpaddd ymm14,ymm14,ymm15
  mov eax,r14d
  shr eax,3+w
  vmovd xmm15,eax
  vpbroadcastd ymm15,xmm15
  HASH ymm11,ymm14,ymm15,ymm10
  vcmpgtps ymm11,ymm11,[c09]
  vandps ymm11,ymm11,[c05]
  vmulps ymm11,ymm11,[L2]
  vaddps ymm13,ymm13,ymm11
  vmulps ymm14,ymm13,[c09]
  vaddps ymm14,ymm14,[c005]
  vblendvps ymm0,ymm0,ymm14,ymm12
  vmulps ymm14,ymm13,[c03]
  vaddps ymm14,ymm14,[c001]
  vblendvps ymm1,ymm1,ymm14,ymm12
  vmulps ymm14,ymm13,[c004]
  vaddps ymm14,ymm14,[c002]
  vblendvps ymm2,ymm2,ymm14,ymm12
 }
  vmovaps [L3],ymm0
  vmovaps [L4],ymm1
  vmovaps [L5],ymm2
  ; --- grunt ---
  vmovaps ymm3,[cm048]
  vsubps ymm3,ymm3,[L1]      ; g = glebokosc pod horyzontem
  vmovaps [L6],ymm3
  vmaxps ymm4,ymm3,[c0]
  vaddps ymm4,ymm4,[c004]
  vmovaps ymm5,[c025]
  vdivps ymm5,ymm5,ymm4      ; z
  vmulps ymm0,ymm5,[L0]
  vmovaps ymm6,[U0]
  vmulps ymm6,ymm6,[c2]
  vsubps ymm0,ymm0,ymm6
  vmulps ymm0,ymm0,[c4]
  vmulps ymm1,ymm5,[c8]
  call fbm
  vmovaps ymm3,[L6]
  vmulps ymm4,ymm3,[cm3]
  vaddps ymm4,ymm4,[c1]
  vmaxps ymm4,ymm4,[c0]
  vmulps ymm4,ymm4,ymm4
  vmulps ymm4,ymm4,[c06]
  vaddps ymm4,ymm4,[c005]
  vmulps ymm4,ymm4,ymm0
  vcmpgtps ymm5,ymm3,[c0]
  vmovaps ymm0,[L3]
  vmovaps ymm1,[L4]
  vmovaps ymm2,[L5]
  vblendvps ymm0,ymm0,ymm4,ymm5
  vmulps ymm6,ymm4,[c036]
  vblendvps ymm1,ymm1,ymm6,ymm5
  vmulps ymm6,ymm4,[c015]
  vblendvps ymm2,ymm2,ymm6,ymm5
  ; --- wiazka swiatla maszyny ---
  vmovaps ymm3,[L0]
  vsubps ymm3,ymm3,[U1]
  vmovaps ymm4,[L1]
  vsubps ymm4,ymm4,[U2]
  vmulps ymm5,ymm3,[U3]
  vmulps ymm6,ymm4,[U4]
  vaddps ymm5,ymm5,ymm6      ; wzdluz
  vmulps ymm6,ymm3,[U4]
  vmulps ymm7,ymm4,[U3]
  vsubps ymm6,ymm6,ymm7
  vandps ymm6,ymm6,[absm]    ; w poprzek
  vmaxps ymm7,ymm5,[c0]
  vmulps ymm8,ymm7,[c022]
  vaddps ymm8,ymm8,[c001]
  vdivps ymm6,ymm6,ymm8
  vmovaps ymm9,[c1]
  vsubps ymm6,ymm9,ymm6
  CLAMP01 ymm6
  vcmpgtps ymm8,ymm5,[c0]
  vandps ymm6,ymm6,ymm8
  vmulps ymm7,ymm7,[c05]
  vaddps ymm7,ymm7,[c05]
  vdivps ymm6,ymm6,ymm7
  vmovaps ymm7,[L2]
  vaddps ymm7,ymm7,[c03]
  vmulps ymm6,ymm6,ymm7
  vmulps ymm6,ymm6,[c04]
  vaddps ymm0,ymm0,ymm6
  vmulps ymm7,ymm6,[c05]
  vaddps ymm1,ymm1,ymm7
  vmulps ymm7,ymm6,[c04]
  vaddps ymm2,ymm2,ymm7
  ENDSHADER

; ============ BATERIE - wieze kapsul z ludzmi ===============
; U0..2 = kamera, U3 = pochylenie, U4 = blysk wyladowania, U5 = puls serca
scene_pods:
  push rbp
  mov rbp,rsp
  ; odjazd: gladko od 3 do 10 s
  vmovss xmm0,[S]
  ADDF xmm0,-3.0
  MULF xmm0,0.14
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  F xmm1,1.0
  vminss xmm0,xmm0,xmm1
  F xmm1,3.0
  vaddss xmm2,xmm0,xmm0
  vsubss xmm1,xmm1,xmm2
  vmulss xmm2,xmm0,xmm0
  vmulss xmm8,xmm2,xmm1
  vmovaps xmm0,xmm8
  MULF xmm0,5.5
  SETU 0,xmm0
  vmovaps xmm0,xmm8
  MULF xmm0,7.0
  vmovss xmm1,[S]
  MULF xmm1,0.10
  vaddss xmm0,xmm0,xmm1
  ADDF xmm0,-0.25
  SETU 1,xmm0
  vmovaps xmm0,xmm8
  MULF xmm0,-6.3
  ADDF xmm0,-5.1
  vmovss xmm1,[S]
  ADDF xmm1,-7.0
  vxorps xmm2,xmm2,xmm2
  vmaxss xmm1,xmm1,xmm2
  vmulss xmm1,xmm1,xmm1
  MULF xmm1,0.10
  vaddss xmm0,xmm0,xmm1
  SETU 2,xmm0
  vmovaps xmm0,xmm8
  MULF xmm0,-0.16
  SETU 3,xmm0
  ; wyladowania: losowe w oknach 1/4 s
  vmovss xmm0,[S]
  MULF xmm0,4.0
  vcvttss2si ebx,xmm0
  vroundss xmm1,xmm0,xmm0,1
  vsubss xmm9,xmm0,xmm1
  mov edx,77
  call frnd
  F xmm1,0.80
  vxorps xmm10,xmm10,xmm10
  vcomiss xmm0,xmm1
  jb @f
  F xmm10,1.0
  vsubss xmm10,xmm10,xmm9
  vmulss xmm10,xmm10,xmm10
 @@:
  vmovss [bolt],xmm10
  SETU 4,xmm10
  ; serce: dwa uderzenia na sekunde-dwie (zgrane z muzyka)
  vmovss xmm0,[S]
  vroundss xmm1,xmm0,xmm0,1
  vsubss xmm0,xmm0,xmm1
  F xmm1,0.375
  vcomiss xmm0,xmm1
  jb @f
  vsubss xmm0,xmm0,xmm1
 @@:
  MULF xmm0,-3.5
  ADDF xmm0,1.0
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  vmulss xmm0,xmm0,xmm0
  SETU 5,xmm0
  mov rax,sh_pods
  call parfor
  ; --- luk elektryczny ---
  vxorps xmm1,xmm1,xmm1
  vmovss xmm0,[bolt]
  vcomiss xmm0,xmm1
  jbe .e
  vmovss xmm0,[S]
  F xmm1,8.0
  vcomiss xmm0,xmm1
  jb .e
  vmovss xmm0,[S]
  MULF xmm0,4.0
  vcvttss2si r14d,xmm0
  imul r14d,r14d,100
  F xmm8,250.0
  F xmm9,215.0
  xor r15d,r15d
 .b:
  lea ebx,[r14+r15]
  mov edx,5
  call frnd
  ADDF xmm0,-0.5
  MULF xmm0,70.0
  vmovss xmm3,xmm3,xmm0
  vcvtsi2ss xmm2,xmm2,r15d
  ADDF xmm2,1.0
  MULF xmm2,33.0
  ADDF xmm2,250.0
  ADDF xmm3,215.0
  cmp r15d,13
  jne @f
  F xmm3,215.0
 @@:
  vmovaps xmm10,xmm2
  vmovaps xmm11,xmm3
  vmovaps xmm0,xmm8
  vmovaps xmm1,xmm9
  mov eax,090C0FFh
  call line
  vmovaps xmm0,xmm8
  vmovaps xmm1,xmm9
  ADDF xmm1,1.0
  vmovaps xmm2,xmm10
  vmovaps xmm3,xmm11
  ADDF xmm3,1.0
  mov eax,090C0FFh
  call line
  vmovaps xmm0,xmm10
  vmovaps xmm1,xmm11
  F xmm2,16.0
  mov eax,03868B0h
  call blob
  vmovaps xmm8,xmm10
  vmovaps xmm9,xmm11
  inc r15d
  cmp r15d,14
  jb .b
 .e:
  leave
  ret

; ymm0..2 = x,y,z -> ymm0 = odleglosc, ymm10 = lx, ymm11 = ly,
; ymm12 = lz-2.6, ymm13 = odl. od kapsuly, ymm14 = id; niszczy ymm1-9
sdf_pods:
  vmulps ymm3,ymm0,[cinv11]
  vroundps ymm3,ymm3,0
  vmulps ymm4,ymm3,[c11]
  vsubps ymm0,ymm0,ymm4      ; fx
  vmulps ymm5,ymm2,[cinv11]
  vroundps ymm5,ymm5,0
  vmulps ymm4,ymm5,[c11]
  vsubps ymm2,ymm2,ymm4      ; fz
  vmulps ymm14,ymm3,[c7]
  vmulps ymm5,ymm5,[c33]
  vaddps ymm14,ymm14,ymm5
  vandps ymm3,ymm0,[absm]
  vandps ymm4,ymm2,[absm]
  vmaxps ymm3,ymm3,ymm4
  vmovaps ymm9,[c78]
  vsubps ymm9,ymm9,ymm3      ; granica komorki
  vmulps ymm3,ymm0,ymm0
  vmulps ymm4,ymm2,ymm2
  vaddps ymm3,ymm3,ymm4
  vmovaps ymm8,ymm3          ; r^2
  ; y
  vmulps ymm4,ymm1,[c05]
  vroundps ymm4,ymm4,0
  vmulps ymm5,ymm4,[c128]
  vaddps ymm14,ymm14,ymm5
  vaddps ymm4,ymm4,ymm4
  vsubps ymm11,ymm1,ymm4     ; ly
  ; kat
  vmovaps ymm1,ymm0
  vmovaps ymm0,ymm2
  call atan2v
  vmulps ymm0,ymm0,[c12]
  vroundps ymm1,ymm0,0
  vaddps ymm14,ymm14,ymm1
  vsubps ymm0,ymm0,ymm1
  vmulps ymm0,ymm0,[cinv12]
  SINT ymm0,ymm1
  vsqrtps ymm7,ymm8          ; r
  vmulps ymm10,ymm0,ymm7     ; lx
  vmulps ymm1,ymm10,ymm10
  vsubps ymm1,ymm8,ymm1
  vmaxps ymm1,ymm1,[c0]
  vsqrtps ymm1,ymm1
  vsubps ymm12,ymm1,[c26]    ; lz
  ; kapsula
  vandps ymm2,ymm11,[absm]
  vsubps ymm2,ymm2,[c045]
  vmaxps ymm2,ymm2,[c0]
  vmulps ymm2,ymm2,ymm2
  vmulps ymm3,ymm10,ymm10
  vmulps ymm4,ymm12,ymm12
  vaddps ymm2,ymm2,ymm3
  vaddps ymm2,ymm2,ymm4
  vsqrtps ymm2,ymm2
  vsubps ymm13,ymm2,[c042]
  ; rdzen i polki
  vsubps ymm3,ymm7,[c22x]
  vandps ymm4,ymm11,[absm]
  vsubps ymm4,ymm4,[c1]
  vandps ymm4,ymm4,[absm]
  vsubps ymm4,ymm4,[c005]
  vsubps ymm5,ymm7,[c31x]
  vmaxps ymm4,ymm4,ymm5
  vminps ymm3,ymm3,ymm4
  ; przewody pionowe przy krawedzi sektora
  vandps ymm4,ymm10,[absm]
  vsubps ymm4,ymm4,[c062]
  vaddps ymm5,ymm12,[c01]
  vmulps ymm4,ymm4,ymm4
  vmulps ymm5,ymm5,ymm5
  vaddps ymm4,ymm4,ymm5
  vsqrtps ymm4,ymm4
  vsubps ymm4,ymm4,[c005]
  vminps ymm3,ymm3,ymm4
  vminps ymm0,ymm3,ymm13
  vminps ymm0,ymm0,ymm9
  ret

sh_pods:
  SHADER
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vaddps ymm2,ymm2,[c15]
  vsqrtps ymm2,ymm2
  vmovaps ymm3,[c1]
  vdivps ymm3,ymm3,ymm2
  vaddps ymm1,ymm1,[U3]
  vmulps ymm0,ymm0,ymm3
  vmulps ymm1,ymm1,ymm3
  vmulps ymm2,ymm3,[c122]
  vmovaps [L2],ymm0
  vmovaps [L3],ymm1
  vmovaps [L4],ymm2
  vxorps ymm15,ymm15,ymm15
  vxorps ymm0,ymm0,ymm0
  vmovaps [L5],ymm0          ; poswiata
  mov ecx,90
 .march:
  vmulps ymm0,ymm15,[L2]
  vaddps ymm0,ymm0,[U0]
  vmulps ymm1,ymm15,[L3]
  vaddps ymm1,ymm1,[U1]
  vmulps ymm2,ymm15,[L4]
  vaddps ymm2,ymm2,[U2]
  vmovaps [L6],ymm1
  call sdf_pods
  ; poswiata kapsul wzdluz promienia
  vmaxps ymm1,ymm13,[c0]
  vaddps ymm1,ymm1,[c015]
  vmovaps ymm2,[c0012]
  vdivps ymm2,ymm2,ymm1
  vmulps ymm2,ymm2,ymm0
  vmaxps ymm2,ymm2,[c0]
  vaddps ymm2,ymm2,[L5]
  vmovaps [L5],ymm2
  vmulps ymm1,ymm0,[c09]
  vaddps ymm15,ymm15,ymm1
  vcmpgtps ymm1,ymm0,[ceps3]
  vcmpltps ymm2,ymm15,[c50]
  vtestps ymm1,ymm2
  jz .hit
  dec ecx
  jnz .march
 .hit:
  ; metal: ciemny morski, rozswietlony sasiednia kapsula
  vmulps ymm1,ymm13,[cm15]
  vaddps ymm1,ymm1,[c1]
  CLAMP01 ymm1
  vmulps ymm1,ymm1,ymm1
  vmulps ymm1,ymm1,[c03]
  vaddps ymm3,ymm1,[c002]
  vmulps ymm4,ymm1,[c04]
  vaddps ymm4,ymm4,[c005]
  vmulps ymm5,ymm1,[c015]
  vaddps ymm5,ymm5,[c005]
  vmovaps [L7],ymm3
  vmovaps [L8],ymm4
  vmovaps [L9],ymm5
  ; --- czlowiek w plynie: sylwetka 2D w (lx,ly) ---
  ; unoszenie: ly += .03 sin(S*.3+id)
  vmulps ymm0,ymm14,[c0125]
  vmovaps ymm1,[vS]
  vmulps ymm1,ymm1,[c015]
  vaddps ymm0,ymm0,ymm1
  SINT ymm0,ymm1
  vmulps ymm0,ymm0,[c003]
  vaddps ymm1,ymm11,ymm0     ; y
  ; cialo wygiete w plynie: x przesuniety falowo, inny w kazdej kapsule
  vmulps ymm0,ymm1,[c03]
  vmulps ymm2,ymm14,[c0125]
  vaddps ymm0,ymm0,ymm2
  vmulps ymm2,ymm2,[c3]
  vmovaps ymm3,[vS]
  vmulps ymm3,ymm3,[c008]
  vaddps ymm0,ymm0,ymm3
  SINT ymm0,ymm3
  vmulps ymm0,ymm0,[c0045]
  vaddps ymm9,ymm10,ymm0     ; x ze znakiem
  ; glowa pochylona
  vsubps ymm2,ymm1,[c048]
  vmulps ymm2,ymm2,[c08]
  vmulps ymm2,ymm2,ymm2
  vsubps ymm3,ymm9,[c0015]
  vmulps ymm3,ymm3,ymm3
  vaddps ymm2,ymm2,ymm3
  vsqrtps ymm2,ymm2
  vsubps ymm2,ymm2,[c0075]
 irps part, 1 2 3 4 5 6
 {
  ; odcinek pionowy y w [lo,hi], os x = ymm5, promien = ymm6
  if part = 1                ; szyja i tulow zwezony w talii
   vminps ymm4,ymm1,[c03]
   vmaxps ymm4,ymm4,[cm01]
   vmulps ymm6,ymm4,ymm4
   vmulps ymm6,ymm6,[c07]
   vaddps ymm6,ymm6,[c0065]
   vxorps ymm5,ymm5,ymm5
  else if part = 2
   vminps ymm4,ymm1,[c04]
   vmaxps ymm4,ymm4,[c03]
   vmovaps ymm6,[c003]
   vxorps ymm5,ymm5,ymm5
  else if part = 3 | part = 4  ; nogi ugiete w kolanach
   vminps ymm4,ymm1,[cm015]
   if part = 3
    vmaxps ymm4,ymm4,[cm06]
   else
    vmaxps ymm4,ymm4,[cm05]
   end if
   vaddps ymm5,ymm4,[c036]
   vandps ymm5,ymm5,[absm]
   vmovaps ymm6,[c022]
   vsubps ymm5,ymm6,ymm5     ; kolano: max przy y=-.36
   if part = 3
    vmulps ymm5,ymm5,[c025]
    vaddps ymm5,ymm5,[c004]
   else
    vmulps ymm5,ymm5,[cm05]
    vsubps ymm5,ymm5,[c004]
   end if
   vmulps ymm6,ymm4,[c007]
   vaddps ymm6,ymm6,[c007]   ; lydka ciensza od uda
  else                       ; rece: jedna luzno, druga zgieta
   vminps ymm4,ymm1,[c025]
   vmaxps ymm4,ymm4,[cm015]
   vmovaps ymm5,[c025]
   vsubps ymm5,ymm5,ymm4
   if part = 5
    vmulps ymm5,ymm5,[c03]
    vaddps ymm5,ymm5,[c0125]
   else
    vmulps ymm5,ymm5,[cm015]
    vsubps ymm5,ymm5,[c0125]
   end if
   vmulps ymm6,ymm4,[c004]
   vaddps ymm6,ymm6,[c0025]
  end if
  vsubps ymm4,ymm1,ymm4
  vsubps ymm5,ymm9,ymm5
  vmulps ymm4,ymm4,ymm4
  vmulps ymm5,ymm5,ymm5
  vaddps ymm4,ymm4,ymm5
  vsqrtps ymm4,ymm4
  vsubps ymm4,ymm4,ymm6
  vminps ymm2,ymm2,ymm4
 }
  vandps ymm0,ymm9,[absm]
  ; przewod z glowy i z kregoslupa
  vsubps ymm4,ymm0,[c001]
  vmovaps ymm5,[c05]
  vsubps ymm5,ymm5,ymm1
  vmaxps ymm4,ymm4,ymm5
  vminps ymm2,ymm2,ymm4
  vmulps ymm2,ymm2,[c14x]
  vaddps ymm2,ymm2,[c07]
  CLAMP01 ymm2               ; 0 = cialo
  vmulps ymm2,ymm2,ymm2
  ; plyn: jasniej w srodku, babelki, przeplyw energii w pionie
  vmulps ymm3,ymm12,[c238]
  CLAMP01 ymm3               ; zwrot ku patrzacemu
  vmovaps ymm4,[L6]
  vmulps ymm4,ymm4,[c01]
  vmovaps ymm5,[vS]
  vmulps ymm5,ymm5,[c04]
  vsubps ymm4,ymm4,ymm5
  SINT ymm4,ymm5
  vmulps ymm4,ymm4,[c025]
  vaddps ymm4,ymm4,[c06]
  vmovaps ymm5,[U5]
  vmulps ymm5,ymm5,[c04]
  vaddps ymm4,ymm4,ymm5
  vaddps ymm5,ymm3,[c025]
  vmulps ymm4,ymm4,ymm5      ; jasnosc plynu
  vmulps ymm5,ymm2,[c09]
  vaddps ymm5,ymm5,[c01]
  vmulps ymm4,ymm4,ymm5
  ; rozblask krawedzi szkla
  vmovaps ymm5,[c1]
  vsubps ymm5,ymm5,ymm3
  vmulps ymm6,ymm5,ymm5
  vmulps ymm6,ymm6,ymm5
  vmulps ymm6,ymm6,[c04]
  ; odblask pionowy na szkle
  vaddps ymm7,ymm10,[c022]
  vandps ymm7,ymm7,[absm]
  vmulps ymm7,ymm7,[cm50]
  vaddps ymm7,ymm7,[c1]
  vmaxps ymm7,ymm7,[c0]
  vmulps ymm7,ymm7,[c03]
  vaddps ymm6,ymm6,ymm7
  vmulps ymm0,ymm6,[c036]
  vaddps ymm0,ymm0,ymm4
  vmulps ymm1,ymm4,[c045]
  vaddps ymm1,ymm1,ymm6
  vmulps ymm2,ymm4,[c015]
  vmulps ymm5,ymm6,[c08]
  vaddps ymm2,ymm2,ymm5
  vcmpltps ymm3,ymm13,[c001]
  vmovaps ymm4,[L7]
  vmovaps ymm5,[L8]
  vmovaps ymm6,[L9]
  vblendvps ymm0,ymm4,ymm0,ymm3
  vblendvps ymm1,ymm5,ymm1,ymm3
  vblendvps ymm2,ymm6,ymm2,ymm3
  ; blysk wyladowania
  vmovaps ymm3,[U4]
  vmulps ymm4,ymm3,[c008]
  vaddps ymm0,ymm0,ymm4
  vmulps ymm4,ymm3,[c015]
  vaddps ymm1,ymm1,ymm4
  vmulps ymm4,ymm3,[c025]
  vaddps ymm2,ymm2,ymm4
  ; mgla
  vmulps ymm3,ymm15,[c0022]
  vminps ymm3,ymm3,[c1]
  vmovaps ymm4,[c1]
  vsubps ymm4,ymm4,ymm3
  vmulps ymm4,ymm4,ymm4
  vmulps ymm0,ymm0,ymm4
  vmulps ymm1,ymm1,ymm4
  vmulps ymm2,ymm2,ymm4
  vmulps ymm5,ymm3,[c01]
  vaddps ymm1,ymm1,ymm5
  vmulps ymm5,ymm5,[c08]
  vaddps ymm2,ymm2,ymm5
  vmovaps ymm5,[L5]
  vmulps ymm5,ymm5,[c022]
  vaddps ymm0,ymm0,ymm5
  vmulps ymm6,ymm5,[c036]
  vaddps ymm1,ymm1,ymm6
  vmulps ymm6,ymm5,[c01]
  vaddps ymm2,ymm2,ymm6
  ENDSHADER

