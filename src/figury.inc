; ============================================================
;  figury.inc - postacie z kapsul (gruba linia o zaokraglonych
;  koncach) i szum wartosciowy. Nowosc w V2.
; ============================================================

; kapsula kryjaca: xmm0..3 = x0 y0 x1 y1, xmm4 = promien, eax = RRGGBB
; niszczy rax rcx rdx r8-r11, ymm0-7, xmm15
kaps:
  vmovd xmm7,eax
  vpbroadcastd ymm7,xmm7
  vmovdqa [kCol],ymm7
  ; prostokat otaczajacy
  F xmm7,1.5
  vaddss xmm7,xmm7,xmm4
  vminss xmm5,xmm0,xmm2
  vsubss xmm5,xmm5,xmm7
  vcvttss2si r8d,xmm5
  vmaxss xmm5,xmm0,xmm2
  vaddss xmm5,xmm5,xmm7
  vcvttss2si r10d,xmm5
  vminss xmm5,xmm1,xmm3
  vsubss xmm5,xmm5,xmm7
  vcvttss2si r9d,xmm5
  vmaxss xmm5,xmm1,xmm3
  vaddss xmm5,xmm5,xmm7
  vcvttss2si r11d,xmm5
  xor eax,eax
  test r8d,r8d
  cmovs r8d,eax
  test r9d,r9d
  cmovs r9d,eax
  mov eax,W-1
  cmp r10d,eax
  cmovg r10d,eax
  mov eax,H-1
  cmp r11d,eax
  cmovg r11d,eax
  and r8d,-8
  cmp r8d,r10d
  jg .ret
  vsubss xmm2,xmm2,xmm0
  vsubss xmm3,xmm3,xmm1
  vmulss xmm5,xmm2,xmm2
  vmulss xmm6,xmm3,xmm3
  vaddss xmm5,xmm5,xmm6
  ADDF xmm5,0.0001
  F xmm6,1.0
  vdivss xmm5,xmm6,xmm5
  ADDF xmm4,0.5
  vmovss [kY],xmm1
  vbroadcastss ymm0,xmm0
  vmovaps [kAx],ymm0
  vbroadcastss ymm2,xmm2
  vmovaps [kBx],ymm2
  vbroadcastss ymm3,xmm3
  vmovaps [kBy],ymm3
  vbroadcastss ymm5,xmm5
  vmovaps [kInv],ymm5
  vbroadcastss ymm4,xmm4
  vmovaps [kR],ymm4
 .y:
  cmp r9d,r11d
  jg .e
  vcvtsi2ss xmm1,xmm1,r9d
  vsubss xmm1,xmm1,[kY]
  vbroadcastss ymm1,xmm1     ; py
  imul eax,r9d,W*4
  mov rdx,[buf]
  add rdx,rax
  mov ecx,r8d
 .x:
  vmovd xmm0,ecx
  vpbroadcastd ymm0,xmm0
  vpaddd ymm0,ymm0,[iota]
  vcvtdq2ps ymm0,ymm0
  vsubps ymm0,ymm0,[kAx]     ; px
  vmulps ymm2,ymm0,[kBx]
  vmulps ymm3,ymm1,[kBy]
  vaddps ymm2,ymm2,ymm3
  vmulps ymm2,ymm2,[kInv]
  CLAMP01 ymm2
  vmulps ymm3,ymm2,[kBx]
  vsubps ymm3,ymm0,ymm3
  vmulps ymm4,ymm2,[kBy]
  vsubps ymm4,ymm1,ymm4
  vmulps ymm3,ymm3,ymm3
  vmulps ymm4,ymm4,ymm4
  vaddps ymm3,ymm3,ymm4
  vsqrtps ymm3,ymm3
  vmovaps ymm4,[kR]
  vsubps ymm3,ymm4,ymm3
  CLAMP01 ymm3               ; krycie
  vptest ymm3,ymm3
  jz .n
  vmulps ymm3,ymm3,[c128]
  vcvtps2dq ymm3,ymm3
  vpslld ymm4,ymm3,16
  vpor ymm3,ymm3,ymm4        ; krycie w slowach
  vpunpckldq ymm4,ymm3,ymm3
  vpunpckhdq ymm5,ymm3,ymm3
  vpxor ymm6,ymm6,ymm6
  vmovdqu ymm7,[rdx+rcx*4]
  vpunpcklbw ymm2,ymm7,ymm6
  vpunpckhbw ymm3,ymm7,ymm6
  vmovdqa ymm7,[kCol]
  vpunpcklbw ymm7,ymm7,ymm6  ; wszystkie piksele takie same
  vpsubw ymm0,ymm7,ymm2
  vpmullw ymm0,ymm0,ymm4
  vpsraw ymm0,ymm0,7
  vpaddw ymm2,ymm2,ymm0
  vpsubw ymm0,ymm7,ymm3
  vpmullw ymm0,ymm0,ymm5
  vpsraw ymm0,ymm0,7
  vpaddw ymm3,ymm3,ymm0
  vpackuswb ymm2,ymm2,ymm3
  vmovdqu [rdx+rcx*4],ymm2
 .n:
  add ecx,8
  cmp ecx,r10d
  jle .x
  inc r9d
  jmp .y
 .e:
  vzeroupper
 .ret:
  ret

; --- lista odcinkow figury: x0 y0 x1 y1 r ---
addseg:                      ; xmm0..4 w pikselach
  mov eax,[segN]
  imul eax,eax,20
  vmovss [segs+rax],xmm0
  vmovss [segs+rax+4],xmm1
  vmovss [segs+rax+8],xmm2
  vmovss [segs+rax+12],xmm3
  vmovss [segs+rax+16],xmm4
  inc [segN]
  ret

; narysuj liste: eax = kolor, xmm0,1 = przesuniecie
drawsegs:
  push rbx rsi
  mov [segC],eax
  vmovss [segDx],xmm0
  vmovss [segDy],xmm1
  xor ebx,ebx
  mov rsi,segs
 .l:
  cmp ebx,[segN]
  jae .e
  vmovss xmm0,[rsi]
  vaddss xmm0,xmm0,[segDx]
  vmovss xmm1,[rsi+4]
  vaddss xmm1,xmm1,[segDy]
  vmovss xmm2,[rsi+8]
  vaddss xmm2,xmm2,[segDx]
  vmovss xmm3,[rsi+12]
  vaddss xmm3,xmm3,[segDy]
  vmovss xmm4,[rsi+16]
  mov eax,[segC]
  call kaps
  add rsi,20
  inc ebx
  jmp .l
 .e:
  pop rsi rbx
  ret

; czlon ciala: xmm0 = kat (0 = w dol, dodatni = do przodu),
; xmm1 = dlugosc, xmm2 = promien (w wysokosciach postaci)
limb:
  vmulss xmm5,xmm1,[figS]
  vmulss xmm4,xmm2,[figS]
  call ssin
  vmulss xmm2,xmm0,xmm5
  vmulss xmm2,xmm2,[figD]
  vmulss xmm3,xmm1,xmm5
  vmovss xmm0,[penX]
  vmovss xmm1,[penY]
  vaddss xmm2,xmm2,xmm0
  vaddss xmm3,xmm3,xmm1
  vmovss [penX],xmm2
  vmovss [penY],xmm3
  jmp addseg

macro LIMB len,rad           ; kat w xmm0
{ F xmm1,len
  F xmm2,rad
  call limb }
macro PENTO a,b
{ mov eax,[a]
  mov [penX],eax
  mov eax,[b]
  mov [penY],eax }

; biegnacy czlowiek: xmm0 = x, xmm1 = y gruntu, xmm2 = wysokosc,
; xmm3 = faza; kierunek w [figD]. Zostawia odcinki na liscie.
runner:
  vmovss [figS],xmm2
  vmovss [figP],xmm3
  vmovss [hipX],xmm0
  vmovss [hipY],xmm1
  mov [segN],0
  vmovaps xmm0,xmm3
  call ssin
  vmovss [fsn],xmm0
  vmovss [fcs],xmm1
  vandps xmm1,xmm1,dqword [absm]
  MULF xmm1,-0.05
  ADDF xmm1,-0.45
  vmulss xmm1,xmm1,[figS]
  vaddss xmm1,xmm1,[hipY]
  vmovss [hipY],xmm1
  ; nogi
  mov [fleg],0
 .leg:
  PENTO hipX,hipY
  vmovss xmm0,[fsn]
  MULF xmm0,0.85
  ADDF xmm0,0.18
  vmovss [fang],xmm0
  LIMB 0.235,0.045
  vmovss xmm0,[fcs]
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  MULF xmm0,-1.45
  ADDF xmm0,-0.25
  vaddss xmm0,xmm0,[fang]
  vmovss [fang],xmm0
  LIMB 0.235,0.031
  vmovss xmm0,[fang]
  ADDF xmm0,1.35
  LIMB 0.07,0.022
  xor [fsn],80000000h
  xor [fcs],80000000h
  xor [fleg],1
  jnz .leg
  ; tulow pochylony do przodu
  PENTO hipX,hipY
  F xmm0,2.90
  LIMB 0.27,0.062
  mov eax,[penX]
  mov [shX],eax
  mov eax,[penY]
  mov [shY],eax
  F xmm0,2.75
  LIMB 0.125,0.022
  F xmm0,2.75
  LIMB 0.02,0.064
  ; rece
  mov [fleg],0
 .arm:
  PENTO shX,shY
  vmovss xmm0,[fsn]
  MULF xmm0,-1.05
  ADDF xmm0,-0.1
  vmovss [fang],xmm0
  LIMB 0.15,0.027
  vmovss xmm0,[fang]
  ADDF xmm0,1.45
  LIMB 0.14,0.021
  xor [fsn],80000000h
  xor [fleg],1
  jnz .arm
  ret

; maszyna kroczaca: xmm0 = x, xmm1 = y gruntu, xmm2 = wysokosc,
; xmm3 = faza -> lista odcinkow, oko w [eyeX],[eyeY]
walker:
  push rbx
  vmovss [hipX],xmm0
  vmovss [hipY],xmm1
  vmovss [figS],xmm2
  vmovss [figP],xmm3
  mov [segN],0
  xor ebx,ebx
 .leg:
  lea eax,[rbx-1]
  vcvtsi2ss xmm8,xmm8,eax    ; -1,0,1
  vcvtsi2ss xmm0,xmm0,ebx
  MULF xmm0,2.0944
  vaddss xmm0,xmm0,[figP]
  call ssin
  ; stopa
  MULF xmm0,0.16
  vmovaps xmm5,xmm8
  MULF xmm5,0.30
  vaddss xmm0,xmm0,xmm5
  vmulss xmm0,xmm0,[figS]
  vaddss xmm9,xmm0,[hipX]
  vxorps xmm5,xmm5,xmm5
  vmaxss xmm1,xmm1,xmm5
  MULF xmm1,-0.10
  vmulss xmm1,xmm1,[figS]
  vaddss xmm10,xmm1,[hipY]
  ; biodro
  vmovaps xmm0,xmm8
  MULF xmm0,0.10
  vmulss xmm0,xmm0,[figS]
  vaddss xmm11,xmm0,[hipX]
  vmovss xmm0,[figS]
  MULF xmm0,-0.84
  vaddss xmm12,xmm0,[hipY]
  ; kolano
  vaddss xmm0,xmm9,xmm11
  MULF xmm0,0.5
  vmovaps xmm5,xmm8
  MULF xmm5,0.13
  ADDF xmm5,0.03
  vmulss xmm5,xmm5,[figS]
  vaddss xmm13,xmm0,xmm5
  vsubss xmm0,xmm10,[hipY]
  MULF xmm0,0.8
  vmovss xmm5,[figS]
  MULF xmm5,-0.60
  vaddss xmm0,xmm0,xmm5
  vaddss xmm14,xmm0,[hipY]
  vmovaps xmm0,xmm11
  vmovaps xmm1,xmm12
  vmovaps xmm2,xmm13
  vmovaps xmm3,xmm14
  vmovss xmm4,[figS]
  MULF xmm4,0.026
  call addseg
  vmovaps xmm0,xmm13
  vmovaps xmm1,xmm14
  vmovaps xmm2,xmm9
  vmovaps xmm3,xmm10
  vmovss xmm4,[figS]
  MULF xmm4,0.017
  call addseg
  inc ebx
  cmp ebx,3
  jb .leg
  mov rsi,walkBody
  call figtab
  vmovss xmm0,[figS]
  MULF xmm0,-0.13
  vmulss xmm0,xmm0,[figD]
  vaddss xmm0,xmm0,[hipX]
  ; figD=1: przod w lewo
  vmovss [eyeX],xmm0
  vmovss xmm0,[figS]
  MULF xmm0,-0.90
  vaddss xmm0,xmm0,[hipY]
  vmovss [eyeY],xmm0
  pop rbx
  ret

; dolacz odcinki z tabeli rsi (jednostki = wysokosc), poczatek [hipX],[hipY]
figtab:
  vmovss xmm4,[rsi+16]
  vxorps xmm5,xmm5,xmm5
  vcomiss xmm4,xmm5
  jbe .e
  vmovss xmm5,[figS]
  vmulss xmm4,xmm4,xmm5
  vmulss xmm0,xmm5,[rsi]
  vaddss xmm0,xmm0,[hipX]
  vmulss xmm1,xmm5,[rsi+4]
  vaddss xmm1,xmm1,[hipY]
  vmulss xmm2,xmm5,[rsi+8]
  vaddss xmm2,xmm2,[hipX]
  vmulss xmm3,xmm5,[rsi+12]
  vaddss xmm3,xmm3,[hipY]
  call addseg
  add rsi,20
  jmp figtab
 .e:
  ret

; los: ebx = numer, edx = kanal -> xmm0 w [0,1); niszczy eax,edx
frnd:
  mov eax,ebx
  call hash32
  and eax,0FFFFh
  vcvtsi2ss xmm0,xmm0,eax
  MULF xmm0,0.0000152587
  ret

; szum wartosciowy: ymm0,ymm1 = x,y -> ymm0 [0,1]; niszczy ymm1-8
vnoise:
  vroundps ymm2,ymm0,1
  vroundps ymm3,ymm1,1
  vsubps ymm0,ymm0,ymm2
  vsubps ymm1,ymm1,ymm3
  vcvtps2dq ymm2,ymm2
  vcvtps2dq ymm3,ymm3
  vaddps ymm4,ymm0,ymm0
  vmovaps ymm5,[c3]
  vsubps ymm4,ymm5,ymm4
  vmulps ymm0,ymm0,ymm0
  vmulps ymm0,ymm0,ymm4
  vaddps ymm4,ymm1,ymm1
  vsubps ymm4,ymm5,ymm4
  vmulps ymm1,ymm1,ymm1
  vmulps ymm1,ymm1,ymm4
  vpaddd ymm6,ymm2,[i1]
  HASH ymm4,ymm2,ymm3,ymm5
  HASH ymm7,ymm6,ymm3,ymm5
  vsubps ymm7,ymm7,ymm4
  vmulps ymm7,ymm7,ymm0
  vaddps ymm4,ymm4,ymm7
  vpaddd ymm3,ymm3,[i1]
  HASH ymm7,ymm2,ymm3,ymm5
  HASH ymm8,ymm6,ymm3,ymm5
  vsubps ymm8,ymm8,ymm7
  vmulps ymm8,ymm8,ymm0
  vaddps ymm7,ymm7,ymm8
  vsubps ymm7,ymm7,ymm4
  vmulps ymm7,ymm7,ymm1
  vaddps ymm0,ymm4,ymm7
  ret

; 4 oktawy szumu, wynik [0,1]; niszczy ymm1-8, rax
fbm:
  ENTERF 128
  vmovaps [rsp],ymm0
  vmovaps [rsp+32],ymm1
  vxorps ymm2,ymm2,ymm2
  vmovaps [rsp+64],ymm2
  vmovaps ymm2,[c0533]
  vmovaps [rsp+96],ymm2
  mov eax,4
 .o:
  call vnoise
  vmovaps ymm2,[rsp+96]
  vmulps ymm0,ymm0,ymm2
  vaddps ymm0,ymm0,[rsp+64]
  vmovaps [rsp+64],ymm0
  vmulps ymm2,ymm2,[c05]
  vmovaps [rsp+96],ymm2
  vmovaps ymm0,[rsp]
  vmulps ymm0,ymm0,[c203]
  vmovaps [rsp],ymm0
  vmovaps ymm1,[rsp+32]
  vmulps ymm1,ymm1,[c203]
  vaddps ymm1,ymm1,[c7]
  vmovaps [rsp+32],ymm1
  dec eax
  jnz .o
  vmovaps ymm0,[rsp+64]
  LEAVEF
