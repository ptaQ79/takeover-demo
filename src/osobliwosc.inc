; ============================================================
;  osobliwosc.inc - final: z rozrzuconych pikseli sklada sie
;  twarz 3D, potem wylania sie napis I AM SINGULARITY
; ============================================================
NFP = 90000                  ; pikseli twarzy
FPS_ = 48                    ; cel xyz, normalna xyz, start xyz, los, opoznienie, jasnosc

; wysokosc twarzy: xmm0 = x, xmm1 = y (w gore) -> xmm0 = z (do widza),
; 0 poza obrysem; glowa to elipsoida plus garby z tabeli. Niszczy xmm1-7
fheight:
  vandps xmm0,xmm0,dqword [absm]
  vmulss xmm2,xmm1,xmm1
  vxorps xmm7,xmm7,xmm7
  vcomiss xmm1,xmm7
  vmovaps xmm3,xmm2
  ja @f
  MULF xmm3,-0.20            ; zuchwa sie zweza
  jmp .w
 @@:
  MULF xmm3,-0.10
 .w:
  ADDF xmm3,1.0
  MULF xmm3,0.84
  vdivss xmm3,xmm0,xmm3
  vmulss xmm3,xmm3,xmm3
  MULF xmm2,0.84
  vaddss xmm3,xmm3,xmm2
  vmulss xmm3,xmm3,xmm3
  F xmm4,1.0
  vsubss xmm3,xmm4,xmm3
  vcomiss xmm3,xmm7
  ja @f
  vxorps xmm0,xmm0,xmm0
  ret
 @@:
  vsqrtss xmm3,xmm3,xmm3
  MULF xmm3,0.72
  mov rdx,faceTab
 .b:
  vmovss xmm5,[rdx+8]
  vcomiss xmm5,xmm7
  jbe .e
  vsubss xmm2,xmm0,[rdx]
  vmulss xmm6,xmm2,[rdx+20]  ; skos garbu
  vsubss xmm6,xmm1,xmm6
  vdivss xmm2,xmm2,xmm5
  vmulss xmm2,xmm2,xmm2
  vsubss xmm6,xmm6,[rdx+4]
  vdivss xmm6,xmm6,[rdx+12]
  vmulss xmm6,xmm6,xmm6
  vaddss xmm2,xmm2,xmm6
  vsubss xmm2,xmm4,xmm2
  vcomiss xmm2,xmm7
  jbe @f
  vmulss xmm6,xmm2,xmm2
  vmulss xmm2,xmm2,xmm6
  vmulss xmm2,xmm2,[rdx+16]
  vaddss xmm3,xmm3,xmm2
 @@:
  add rdx,24
  jmp .b
 .e:
  vmovaps xmm0,xmm3
  ret

face_init:
  push rbp
  mov rbp,rsp
  push rbx rdi r12 r13
  mov rdi,fpts
  xor ebx,ebx
  mov r12d,NFP
 .p:
  xor edx,edx                ; co dwunasty piksel: smugi jak palce w mroku
  mov eax,r12d
  mov ecx,12
  div ecx
  test edx,edx
  jz .claw
  call .rnd
  vmovaps xmm8,xmm0
  MULF xmm8,0.78
  call .rnd
  vmovaps xmm9,xmm0
  MULF xmm9,1.1
  vmovaps xmm0,xmm8
  vmovaps xmm1,xmm9
  call fheight
  F xmm1,0.12
  vcomiss xmm0,xmm1
  jb .p
  vmovss [rdi],xmm8
  vmovss [rdi+4],xmm9
  vmovss [rdi+8],xmm0
  ; normalna z roznic
  vmovaps xmm0,xmm8
  ADDF xmm0,-0.009
  vmovaps xmm1,xmm9
  call fheight
  vmovaps xmm10,xmm0
  vmovaps xmm0,xmm8
  ADDF xmm0,0.009
  vmovaps xmm1,xmm9
  call fheight
  vsubss xmm10,xmm10,xmm0
  vmovaps xmm0,xmm8
  vmovaps xmm1,xmm9
  ADDF xmm1,-0.009
  call fheight
  vmovaps xmm11,xmm0
  vmovaps xmm0,xmm8
  vmovaps xmm1,xmm9
  ADDF xmm1,0.009
  call fheight
  vsubss xmm11,xmm11,xmm0
  F xmm12,0.018
  vmulss xmm0,xmm10,xmm10
  vmulss xmm1,xmm11,xmm11
  vaddss xmm0,xmm0,xmm1
  ADDF xmm0,0.000324
  vsqrtss xmm0,xmm0,xmm0
  vdivss xmm10,xmm10,xmm0
  vdivss xmm11,xmm11,xmm0
  vdivss xmm12,xmm12,xmm0
  vmovss [rdi+12],xmm10
  vmovss [rdi+16],xmm11
  vmovss [rdi+20],xmm12
  call .albedo
  vmovss [rdi+44],xmm0
  F xmm1,0.02
  vcomiss xmm0,xmm1
  jb .p                      ; w calkowitej czerni szkoda pikseli
  vmovss xmm12,[rdi+20]
  ; jednakowa gestosc na powierzchni: strome miejsca czesciej
  call .rnd
  vandps xmm0,xmm0,dqword [absm]
  vmulss xmm0,xmm0,xmm12
  F xmm1,0.3
  vcomiss xmm0,xmm1
  ja .p
 .start:
  ; start: rozsypane po calej przestrzeni
  call .rnd
  MULF xmm0,3.4
  vmovss [rdi+24],xmm0
  call .rnd
  MULF xmm0,2.0
  vmovss [rdi+28],xmm0
  call .rnd
  MULF xmm0,1.6
  vmovss [rdi+32],xmm0
  call .rnd
  vandps xmm0,xmm0,dqword [absm]
  vmovss [rdi+36],xmm0
  ; kolejnosc: od srodka twarzy na zewnatrz, z losem
  vmovss xmm8,[rdi]
  vmovss xmm9,[rdi+4]
  vmulss xmm1,xmm8,xmm8
  vmulss xmm2,xmm9,xmm9
  vaddss xmm1,xmm1,xmm2
  MULF xmm1,0.5
  F xmm2,0.9
  vminss xmm1,xmm1,xmm2
  MULF xmm0,0.5
  vaddss xmm0,xmm0,xmm1
  vmovss [rdi+40],xmm0
  add rdi,FPS_
  dec r12d
  jnz .p
  pop r13 r12 rdi rbx
  leave
  ret
 .claw:
  call .rnd
  vmovaps xmm10,xmm0         ; t wzdluz smugi
  vmulss xmm11,xmm0,xmm0
  F xmm1,1.0
  vsubss xmm11,xmm1,xmm11    ; zwezenie na koncach
  call .rnd
  vmovaps xmm12,xmm0
  call .rnd
  vmulss xmm12,xmm12,xmm0    ; gesciej w srodku
  vmulss xmm12,xmm12,xmm11
  MULF xmm12,0.085
  vmovaps xmm8,xmm10
  MULF xmm8,0.23
  ADDF xmm8,1.20
  vmovaps xmm1,xmm11
  MULF xmm1,-0.07
  vaddss xmm8,xmm8,xmm1
  vaddss xmm8,xmm8,xmm12
  vmovaps xmm9,xmm10
  MULF xmm9,0.41
  ADDF xmm9,-0.05
  MULF xmm12,0.5
  vsubss xmm9,xmm9,xmm12
  call .rnd
  vxorps xmm1,xmm1,xmm1
  vcomiss xmm0,xmm1
  jb @f
  ADDF xmm8,0.27
  ADDF xmm9,-0.37
 @@:
  call .rnd
  vxorps xmm1,xmm1,xmm1
  vcomiss xmm0,xmm1
  jb @f
  MULF xmm8,-1.0
 @@:
  vmovss [rdi],xmm8
  vmovss [rdi+4],xmm9
  mov dword [rdi+8],0
  mov dword [rdi+12],0
  mov dword [rdi+16],0
  mov dword [rdi+20],1.0
  vmulss xmm0,xmm8,[brushA]
  vmulss xmm1,xmm9,[brushB]
  call .fb
  ADDF xmm0,-0.30
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  vmulss xmm0,xmm0,xmm11
  MULF xmm0,0.9
  vmovss [rdi+44],xmm0
  jmp .start

 .fb:                        ; szum w punkcie xmm0,xmm1
  ADDF xmm0,31.7
  ADDF xmm1,17.3
  vbroadcastss ymm0,xmm0
  vbroadcastss ymm1,xmm1
  push rbp
  call fbm
  pop rbp
  vzeroupper
  ret

; malowanie twarzy: maska o postrzepionych brzegach, brudna faktura
; i ciemne miejsca z albTab; punkt [rdi] -> xmm0
 .albedo:
  vmovss xmm0,[rdi]
  MULF xmm0,4.0
  vmovss xmm1,[rdi+4]
  MULF xmm1,3.0
  call .fb
  vmovaps xmm13,xmm0
  vmovss xmm0,[rdi]
  vmovss xmm1,[rdi+4]
  vmulss xmm2,xmm1,xmm0      ; pociagniecia pedzla ukladaja sie skosnie
  MULF xmm2,12.0
  MULF xmm0,17.0
  vaddss xmm0,xmm0,xmm2
  MULF xmm1,12.0
  call .fb
  ADDF xmm0,-0.5
  MULF xmm0,1.6
  ADDF xmm0,0.68
  F xmm1,0.05
  vmaxss xmm14,xmm0,xmm1
  ; maska
  vmovss xmm1,[rdi+4]
  ADDF xmm1,0.07
  vmulss xmm2,xmm1,xmm1
  F xmm3,-0.22
  vxorps xmm4,xmm4,xmm4
  vcomiss xmm1,xmm4
  ja @f
  F xmm3,-0.42
 @@:
  vmulss xmm3,xmm3,xmm2
  ADDF xmm3,1.0
  MULF xmm3,0.62
  vmovss xmm0,[rdi]
  vdivss xmm0,xmm0,xmm3
  vmulss xmm0,xmm0,xmm0
  vmulss xmm2,xmm2,xmm2
  vaddss xmm0,xmm0,xmm2
  F xmm1,1.0
  vsubss xmm0,xmm1,xmm0
  MULF xmm0,1.25
  MULF xmm13,1.5
  vaddss xmm0,xmm0,xmm13
  ADDF xmm0,-0.80
  vxorps xmm7,xmm7,xmm7
  vmaxss xmm0,xmm0,xmm7
  F xmm1,1.0
  vminss xmm0,xmm0,xmm1
  vmulss xmm0,xmm0,xmm0      ; miekko gasnie ku brzegom
  vmulss xmm0,xmm0,xmm14
  ; ciemne miejsca
  vmovss xmm8,[rdi]
  vandps xmm8,xmm8,dqword [absm]
  vmovss xmm9,[rdi+4]
  F xmm4,1.0
  mov rdx,albTab
 .a:
  vmovss xmm5,[rdx+8]
  vcomiss xmm5,xmm7
  jbe .ae
  vsubss xmm2,xmm8,[rdx]
  vmulss xmm6,xmm2,[rdx+20]
  vsubss xmm6,xmm9,xmm6
  vdivss xmm2,xmm2,xmm5
  vmulss xmm2,xmm2,xmm2
  vsubss xmm6,xmm6,[rdx+4]
  vdivss xmm6,xmm6,[rdx+12]
  vmulss xmm6,xmm6,xmm6
  vaddss xmm2,xmm2,xmm6
  vsubss xmm2,xmm4,xmm2
  vcomiss xmm2,xmm7
  jbe @f
  vmulss xmm2,xmm2,[rdx+16]
  vsubss xmm2,xmm4,xmm2
  vmaxss xmm2,xmm2,xmm7
  vmulss xmm0,xmm0,xmm2
 @@:
  add rdx,24
  jmp .a
 .ae:
  ret
 .rnd:                       ; -1..1
  mov eax,ebx
  inc ebx
  mov edx,9091
  call hash32
  vcvtsi2ss xmm0,xmm0,eax
  MULF xmm0,0.000000000465661
  ret

scene_singularity:
  push rbp
  mov rbp,rsp
  push rbx r12
  mov [flash],0
  mov [glitch],0
  mov [ca],1
  ; tlo: ledwo widoczna niebieska mglawica
  vxorps xmm0,xmm0,xmm0
  SETU 0,xmm0
  mov rax,sh_nebula
  call parfor
  ; przygaszenie tla na poczatku
  RAMP xmm0,-12.0,0.08
  call .dimbg
  ; obrot glowy: szeroki podczas skladania, potem patrzy na widza
  RAMP xmm8,-12.0,0.25
  F xmm0,1.0
  vsubss xmm8,xmm0,xmm8
  MULF xmm8,0.50
  ADDF xmm8,0.10
  vmovss xmm0,[S]
  MULF xmm0,0.62
  call ssin
  vmulss xmm0,xmm0,xmm8
  call ssin
  vmovss [mS],xmm0
  vmovss [mC],xmm1
  vmovss xmm0,[S]
  MULF xmm0,0.9
  call ssin
  MULF xmm0,0.03
  RAMP xmm1,-11.0,0.2        ; pochyla glowe, patrzy spode lba
  MULF xmm1,-0.08
  vaddss xmm0,xmm0,xmm1
  vmovss [fTilt],xmm0
  RAMP xmm0,-0.3,0.5
  RAMP xmm1,-22.0,0.8
  F xmm2,1.0
  vsubss xmm1,xmm2,xmm1
  vmulss xmm0,xmm0,xmm1
  vmovss [fVis],xmm0         ; jasnosc pikseli
  RAMP xmm0,-14.0,0.4        ; oczy rozzarzaja sie raz i plona stalym swiatlem
  vmovss [fEye],xmm0
  mov rbx,fpts
  mov r12d,NFP
 .pt:
  ; postep
  vmovss xmm8,[rbx+40]
  MULF xmm8,-7.5
  ADDF xmm8,-2.5
  vaddss xmm8,xmm8,[S]
  MULF xmm8,0.25
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm8,xmm8,xmm1
  F xmm1,1.0
  vminss xmm8,xmm8,xmm1
  F xmm1,3.0
  vsubss xmm1,xmm1,xmm8
  vsubss xmm1,xmm1,xmm8
  vmulss xmm8,xmm8,xmm8
  vmulss xmm8,xmm8,xmm1      ; e
  F xmm9,1.0
  vsubss xmm9,xmm9,xmm8      ; 1-e
  ; start dryfuje w wirze wokol osi pionowej
  vmovss xmm0,[rbx+36]
  ADDF xmm0,0.35
  MULF xmm0,0.16
  vmulss xmm0,xmm0,[S]
  vaddss xmm1,xmm8,xmm8
  vaddss xmm0,xmm0,xmm1
  call ssin
  vmovss xmm2,[rbx+24]
  vmovss xmm3,[rbx+32]
  vmulss xmm4,xmm2,xmm1
  vmulss xmm5,xmm3,xmm0
  vaddss xmm4,xmm4,xmm5
  vmulss xmm5,xmm3,xmm1
  vmulss xmm6,xmm2,xmm0
  vsubss xmm5,xmm5,xmm6
  vmulss xmm10,xmm4,xmm9
  vmulss xmm11,xmm9,[rbx+28]
  vmulss xmm12,xmm5,xmm9
  ; cel obrocony razem z glowa
  vmovss xmm0,[rbx]
  vmovss xmm2,[rbx+8]
  vmulss xmm3,xmm0,[mC]
  vmulss xmm4,xmm2,[mS]
  vaddss xmm3,xmm3,xmm4
  vmulss xmm4,xmm2,[mC]
  vmulss xmm5,xmm0,[mS]
  vsubss xmm4,xmm4,xmm5
  vmovss xmm1,[rbx+4]
  vmulss xmm5,xmm4,[fTilt]
  vaddss xmm1,xmm1,xmm5
  vmulss xmm3,xmm3,xmm8
  vmulss xmm1,xmm1,xmm8
  vmulss xmm4,xmm4,xmm8
  vaddss xmm10,xmm10,xmm3
  vaddss xmm11,xmm11,xmm1
  vaddss xmm12,xmm12,xmm4
  ; normalna
  vmovss xmm0,[rbx+12]
  vmovss xmm2,[rbx+20]
  vmulss xmm3,xmm0,[mC]
  vmulss xmm4,xmm2,[mS]
  vaddss xmm3,xmm3,xmm4      ; nx
  vmulss xmm4,xmm2,[mC]
  vmulss xmm5,xmm0,[mS]
  vsubss xmm4,xmm4,xmm5      ; nz
  vmovss xmm1,[rbx+16]
  ; swiatlo z lewej z gory, kontra z prawej
  vmulss xmm5,xmm3,dword [flx]
  vmulss xmm6,xmm1,dword [fly]
  vaddss xmm5,xmm5,xmm6
  vmulss xmm6,xmm4,dword [flz]
  vaddss xmm5,xmm5,xmm6
  vxorps xmm7,xmm7,xmm7
  vmaxss xmm5,xmm5,xmm7
  vmulss xmm6,xmm5,xmm5
  vmulss xmm5,xmm5,xmm6
  MULF xmm5,1.75
  vmulss xmm5,xmm5,[rbx+44]
  vcomiss xmm4,xmm7
  ja @f
  vxorps xmm5,xmm5,xmm5      ; tyl zaslony nie widac
 @@:
  vmulss xmm5,xmm5,xmm8
  ; luzne piksele migocza
  vmovss xmm6,[rbx+36]
  MULF xmm6,0.40
  ADDF xmm6,0.04
  vmulss xmm6,xmm6,xmm9
  vaddss xmm5,xmm5,xmm6
  vmulss xmm5,xmm5,[fVis]
  ; rzut
  F xmm0,3.4
  vsubss xmm1,xmm0,xmm12
  F xmm2,0.5
  vcomiss xmm1,xmm2
  jb .next
  vdivss xmm0,xmm0,xmm1
  MULF xmm0,190.0
  vmulss xmm10,xmm10,xmm0
  ADDF xmm10,479.0
  vmulss xmm11,xmm11,xmm0
  F xmm1,212.0
  vsubss xmm11,xmm1,xmm11
  vcvttss2si r8d,xmm10
  vcvttss2si r9d,xmm11
  cmp r8d,W-4
  jae .next
  cmp r9d,H-4
  jae .next
  ; kolor: blekit, tylko najjasniejsze miejsca bledna
  vmovaps xmm0,xmm5
  MULF xmm0,26.0
  vcvttss2si r11d,xmm0       ; eax psuja makra
  vmovaps xmm0,xmm5
  MULF xmm0,112.0
  vcvttss2si ecx,xmm0
  MULF xmm5,270.0
  vcvttss2si edx,xmm5
  mov r10d,255
  mov eax,r11d
  cmp ecx,r10d
  cmova ecx,r10d
  cmp edx,r10d
  cmova edx,r10d
  shl eax,16
  shl ecx,8
  or eax,ecx
  or eax,edx
  vmovd xmm0,eax
  vpshufd xmm0,xmm0,0
  vpand xmm0,xmm0,dqword [fmask] ; 2x2 piksele
  imul r9d,r9d,W*4
  mov rdx,[buf]
  add rdx,r9
  lea rdx,[rdx+r8*4]
  irps k, 0 1
  {
   vpmaxub xmm1,xmm0,[rdx+k*W*4]
   vmovdqu [rdx+k*W*4],xmm1
  }
 .next:
  add rbx,FPS_
  dec r12d
  jnz .pt
  ; zar oczu
  vmovss xmm8,[fEye]
  vxorps xmm0,xmm0,xmm0
  vcomiss xmm8,xmm0
  jbe .noglow
  irp sx, -0.28,0.28
  {
   F xmm0,sx
   vmulss xmm1,xmm0,[mC]
   F xmm2,0.50
   vmulss xmm3,xmm2,[mS]
   vaddss xmm1,xmm1,xmm3
   vmulss xmm2,xmm2,[mC]
   vmulss xmm0,xmm0,[mS]
   vsubss xmm2,xmm2,xmm0
   F xmm0,3.4
   vsubss xmm3,xmm0,xmm2
   vdivss xmm0,xmm0,xmm3
   MULF xmm0,190.0
   vmulss xmm2,xmm2,[fTilt]
   ADDF xmm2,0.15
   vmulss xmm2,xmm2,xmm0
   vmulss xmm0,xmm0,xmm1
   ADDF xmm0,480.0
   F xmm1,213.0
   vsubss xmm1,xmm1,xmm2
   vmovss [mP],xmm0
   vmovss [mP+4],xmm1
   F xmm2,30.0                ; poswiata
   vmulss xmm2,xmm2,xmm8
   ADDF xmm2,1.0
   mov eax,700000h
   call blob
   vmovss xmm0,[mP]
   vmovss xmm1,[mP+4]
   F xmm2,11.0                ; zrenica
   vmulss xmm2,xmm2,xmm8
   ADDF xmm2,1.0
   mov eax,0FF1408h
   call blob
  }
 .noglow:
  ; napis wylania sie z pikseli
  RAMP xmm0,-14.5,0.1538
  ADDF xmm0,0.0001
  vmovss [txtDis],xmm0
  ; ostatni oddech i ciemnosc
  RAMP xmm0,-22.6,0.95
  F xmm1,1.0
  vsubss xmm0,xmm1,xmm0
  vmovss [fade],xmm0
  pop r12 rbx
  leave
  ret
 .dimbg:                     ; buf *= xmm0
  MULF xmm0,255.0
  vcvttss2si eax,xmm0
  vmovd xmm1,eax
  vpbroadcastw ymm1,xmm1
  vpxor ymm2,ymm2,ymm2
  mov rdx,[buf]
  mov ecx,W*H/8
 .db:
  vmovdqu ymm3,[rdx]
  vpunpcklbw ymm4,ymm3,ymm2
  vpunpckhbw ymm5,ymm3,ymm2
  vpmullw ymm4,ymm4,ymm1
  vpmullw ymm5,ymm5,ymm1
  vpsrlw ymm4,ymm4,8
  vpsrlw ymm5,ymm5,8
  vpackuswb ymm4,ymm4,ymm5
  vmovdqu [rdx],ymm4
  add rdx,32
  dec ecx
  jnz .db
  vzeroupper
  ret

; rozsypany tekst: kratki 4x4 warstwy tekstu znikaja, dopoki
; los > postep; litery wylaniaja sie od lewej
text_dissolve:
  push rbx rsi rdi r12
  mov rdi,[tbits]
  add rdi,W*4*420
  mov ebx,420/4
 .y:
  xor r12d,r12d
 .x:
  lea eax,[r12+1000]
  mov edx,ebx
  call hash32
  and eax,0FFFFh
  vcvtsi2ss xmm0,xmm0,eax
  MULF xmm0,0.0000152587     ; los kratki
  vcvtsi2ss xmm1,xmm1,r12d
  MULF xmm1,0.0062           ; przesuniecie od lewej
  vaddss xmm0,xmm0,xmm1
  vmovss xmm2,[txtDis]
  MULF xmm2,2.5
  vcomiss xmm0,xmm2
  jb .keep
  mov eax,r12d
  shl eax,4
  lea rsi,[rdi+rax]
  vpxor xmm0,xmm0,xmm0
  irps k, 0 1 2 3
  { vmovdqu [rsi+k*W*4],xmm0 }
 .keep:
  inc r12d
  cmp r12d,W/4
  jb .x
  add rdi,W*16
  inc ebx
  cmp ebx,H/4
  jb .y
  pop r12 rdi rsi rbx
  ret
