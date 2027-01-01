; klatka.inc - jedna klatka: wybor sceny, bloom, post (wspolne dla Windows i Linuksa)
; ------------------------------------------------------------
;  Klatka
; ------------------------------------------------------------
render_frame:
  push rbp
  mov rbp,rsp
  inc [frameNo]
  vmovss xmm0,[T]
  xor ecx,ecx
 .find:
  vcomiss xmm0,[scStart+rcx*4+4]
  jb .found
  inc ecx
  cmp ecx,NSCENE-1
  jb .find
 .found:
  mov [scene],ecx
  vmovss xmm1,[scStart+rcx*4+4]
  vsubss xmm1,xmm1,xmm0
  vmovss [Rem],xmm1
  vsubss xmm0,xmm0,[scStart+rcx*4]
  vmovss [S],xmm0
  ; puls stopy
  vmovss xmm0,[T]
  MULF xmm0,0.5
  vcvttss2si ecx,xmm0
  vmovss xmm0,[T]
  vaddss xmm0,xmm0,xmm0
  vroundss xmm1,xmm0,xmm0,1
  vsubss xmm0,xmm0,xmm1
  F xmm1,1.0
  vsubss xmm1,xmm1,xmm0
  vmulss xmm0,xmm1,xmm1
  vmulss xmm0,xmm0,xmm1
  test [bars+rcx*2],1
  jnz @f
  vxorps xmm0,xmm0,xmm0
 @@:
  vmovss [Beat],xmm0
  vbroadcastss ymm0,[T]
  vmovaps [vT],ymm0
  vbroadcastss ymm0,[S]
  vmovaps [vS],ymm0
  vbroadcastss ymm0,[Beat]
  vmovaps [vB],ymm0
  vzeroupper
  ; domyslny post: blysk na wejsciu, zaklocenia na granicach scen
  mov [fade],1.0
  mov [crt],1.0
  mov [ca],1
  mov [flash],0
  mov [glitch],0
  mov [bloomk],0.9
  mov [txtDis],0
  cmp [scene],0
  je .nofl
  vmovss xmm0,[S]
  MULF xmm0,-2.2
  ADDF xmm0,1.0
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  vmulss xmm0,xmm0,xmm0
  MULF xmm0,200.0
  vmovss [flash],xmm0
 .nofl:
  F xmm1,0.45
  vcomiss xmm1,[Rem]
  jb .nogl
  mov [glitch],0.45
  mov [ca],7
 .nogl:
  F xmm1,0.3
  vcomiss xmm1,[S]
  jb .nogl2
  cmp [scene],0
  je .nogl2
  mov [glitch],0.3
  mov [ca],6
 .nogl2:
  mov eax,[scene]
  call [scFunc+rax*8]
  call text_draw
  ; bloom + post
  mov rax,bloom1
  call parfor
  mov rax,bloom2
  call parfor
  mov rax,post
  call parfor
  leave
  ret

; box blur: rsi/r8 zrodlo+krok, rdi/r9 cel+krok, ecx=liczba (promien 5)
boxblur:
  vmovaps xmm0,[rsi]
  vmulps xmm1,xmm0,[kf6]
  mov rax,rsi
  mov edx,5
 @@:
  add rax,r8
  vaddps xmm1,xmm1,[rax]
  dec edx
  jnz @b
  add rax,r8                 ; -> src[6]
  mov r10,rsi                ; -> src[max(i-5,0)]
  xor edx,edx
 .l:
  vmulps xmm2,xmm1,[kf11]
  vmovaps [rdi],xmm2
  add rdi,r9
  vaddps xmm1,xmm1,[rax]
  vsubps xmm1,xmm1,[r10]
  lea r11d,[rdx+7]
  cmp r11d,ecx
  jae @f
  add rax,r8
 @@:
  cmp edx,5
  jb @f
  add r10,r8
 @@:
  inc edx
  cmp edx,ecx
  jb .l
  ret

bloom1:                      ; pomniejszenie 4x + rozmycie poziome
  cmp ecx,SH
  jb @f
  ret
 @@:
  ENTERF SW*16*2
  mov r12d,ecx
  imul eax,ecx,W*16
  mov rsi,[buf]
  lea rsi,[rsi+rax+W*4]
  xor edx,edx
 .d:
  vmovdqu xmm0,[rsi]
  vpavgb xmm0,xmm0,[rsi+W*4]
  vpsrldq xmm1,xmm0,8
  vpavgb xmm0,xmm0,xmm1
  vpsrldq xmm1,xmm0,4
  vpavgb xmm0,xmm0,xmm1
  vpmovzxbd xmm0,xmm0
  vcvtdq2ps xmm0,xmm0
  vmulps xmm0,xmm0,xmm0
  vmulps xmm0,xmm0,[kinv255]
  vmovaps [rsp+rdx],xmm0
  add rsi,16
  add edx,16
  cmp edx,SW*16
  jb .d
  mov rsi,rsp
  lea rdi,[rsp+SW*16]
  mov r8d,16
  mov r9d,16
  mov ecx,SW
  call boxblur
  lea rsi,[rsp+SW*16]
  imul eax,r12d,SW*16
  mov rdi,[sb1]
  add rdi,rax
  mov ecx,SW
  call boxblur
  LEAVEF

bloom2:                      ; rozmycie pionowe
  cmp ecx,SW
  jb @f
  ret
 @@:
  ENTERF SH*16+16
  shl ecx,4
  mov r12d,ecx
  mov rsi,[sb1]
  add rsi,r12
  mov rdi,rsp
  mov r8d,SW*16
  mov r9d,16
  mov ecx,SH
  call boxblur
  mov rsi,rsp
  mov rdi,[sb2]
  add rdi,r12
  mov r8d,16
  mov r9d,SW*16
  mov ecx,SH
  call boxblur
  LEAVEF

post:
  ENTERF 64
  imul eax,ecx,W*4
  mov r13,[out_]
  add r13,rax
  ; pionowe "wylaczanie" kineskopu
  vcvtsi2ss xmm0,xmm0,ecx
  ADDF xmm0,-269.5
  vdivss xmm1,xmm0,[crt]
  vmovaps xmm8,xmm0
  ADDF xmm1,270.0
  vcvttss2si eax,xmm1
  cmp eax,H
  jb .in
  mov rdi,r13
  xor eax,eax
  mov ecx,W
  rep stosd
  LEAVEF
 .in:
  imul edx,eax,W*4
  mov r14,[buf]
  add r14,rdx
  mov r12d,eax
  ; zaklocenia poziome
  xor r15d,r15d
  vxorps xmm1,xmm1,xmm1
  vcomiss xmm1,[glitch]
  jae .ngl
  mov eax,ecx
  shr eax,3
  mov edx,[frameNo]
  shr edx,1
  call hash32
  mov edx,eax
  and eax,0FFFFh
  vcvtsi2ss xmm1,xmm1,eax
  MULF xmm1,0.0000152587
  vcomiss xmm1,[glitch]
  jae .ngl
  shr edx,16
  and edx,127
  sub edx,64
  mov r15d,edx
 .ngl:
  ; wspolczynnik wiersza: winieta, scanline, fade
  MULF xmm8,0.0037037
  vmulss xmm8,xmm8,xmm8
  F xmm9,1.0
  test ecx,1
  jz @f
  F xmm9,0.87
 @@:
  vmulss xmm9,xmm9,[fade]
  ; bloom: dwa wiersze i waga
  mov eax,r12d
  shr eax,2
  cmp eax,SH-2
  jbe @f
  mov eax,SH-2
 @@:
  mov edx,r12d
  and edx,3
  vbroadcastss xmm10,[w4+rdx*4]
  imul eax,SW*16
  mov r10,[sb2]
  add r10,rax
  lea r11,[r10+SW*16]
  imul r8d,ecx,7919
  mov eax,[frameNo]
  imul eax,eax,104729
  add r8d,eax
  imul r8d,r8d,1664525
  vbroadcastss xmm11,[bloomk]
  vbroadcastss xmm12,[flash]
  mov r9d,[ca]
  xor ebx,ebx
 .x:
  lea esi,[rbx+r15]
  mov edi,W-1
  xor eax,eax
  test esi,esi
  cmovs esi,eax
  cmp esi,edi
  cmovg esi,edi
  mov edx,[r14+rsi*4]
  and edx,0FF00h
  lea ecx,[rsi+r9]
  cmp ecx,edi
  cmovg ecx,edi
  mov ecx,[r14+rcx*4]
  and ecx,0FF0000h
  or edx,ecx
  mov ecx,esi
  sub ecx,r9d
  cmovs ecx,eax
  movzx ecx,byte [r14+rcx*4]
  or edx,ecx
  vmovd xmm0,edx
  vpmovzxbd xmm0,xmm0
  vcvtdq2ps xmm0,xmm0
  ; bloom dwuliniowo
  mov eax,ebx
  shr eax,2
  cmp eax,SW-2
  jbe @f
  mov eax,SW-2
 @@:
  shl eax,4
  mov edx,ebx
  and edx,3
  vbroadcastss xmm5,[w4+rdx*4]
  vmovaps xmm1,[r10+rax]
  vmovaps xmm2,[r10+rax+16]
  vmovaps xmm3,[r11+rax]
  vmovaps xmm4,[r11+rax+16]
  vsubps xmm2,xmm2,xmm1
  vsubps xmm4,xmm4,xmm3
  vmulps xmm2,xmm2,xmm5
  vmulps xmm4,xmm4,xmm5
  vaddps xmm1,xmm1,xmm2
  vaddps xmm3,xmm3,xmm4
  vsubps xmm3,xmm3,xmm1
  vmulps xmm3,xmm3,xmm10
  vaddps xmm1,xmm1,xmm3
  vmulps xmm1,xmm1,xmm11
  vaddps xmm0,xmm0,xmm1
  ; winieta
  vcvtsi2ss xmm6,xmm6,ebx
  vsubss xmm6,xmm6,dword [c4795]
  vmulss xmm6,xmm6,dword [ck]
  vmulss xmm6,xmm6,xmm6
  vaddss xmm6,xmm6,xmm8
  vmulss xmm6,xmm6,dword [cvig]
  vaddss xmm6,xmm6,dword [c1]
  vmulss xmm6,xmm6,xmm9
  vshufps xmm6,xmm6,xmm6,0
  vmulps xmm0,xmm0,xmm6
  ; ziarno (maskuje pasy na gradientach)
  imul r8d,r8d,1664525
  add r8d,1013904223
  vcvtsi2ss xmm7,xmm7,r8d
  vmulss xmm7,xmm7,dword [cgrain]
  vshufps xmm7,xmm7,xmm7,0
  vmulps xmm7,xmm7,xmm9
  vaddps xmm0,xmm0,xmm7
  vaddps xmm0,xmm0,xmm12
  vcvtps2dq xmm0,xmm0
  vpackusdw xmm0,xmm0,xmm0
  vpackuswb xmm0,xmm0,xmm0
  vmovd [r13+rbx*4],xmm0
  inc ebx
  cmp ebx,W
  jb .x
  LEAVEF

; eax,edx -> eax (hash 32 bit), niszczy edx
hash32:
  imul eax,eax,374761393
  imul edx,edx,668265263
  xor eax,edx
  mov edx,eax
  shr edx,15
  xor eax,edx
  imul eax,eax,1274126177
  mov edx,eax
  shr edx,13
  xor eax,edx
  imul eax,eax,374761393
  mov edx,eax
  shr edx,16
  xor eax,edx
  ret

; xmm0 (rad) -> xmm0=sin, xmm1=cos
ssin:
  push rax
  vmovss [rsp],xmm0
  fld dword [rsp]
  fsincos
  fstp dword [rsp]
  vmovss xmm1,[rsp]
  fstp dword [rsp]
  vmovss xmm0,[rsp]
  pop rax
  ret
