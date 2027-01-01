; ============================================================
;  makra.inc - male jezyki pomocnicze: stale wektorowe, sinus,
;  hash i szkielet "shadera" AVX2 (8 pikseli naraz)
; ============================================================


macro F r,v                 ; xmm = stala float (niszczy eax)
{ mov eax,v
  vmovd r,eax }
macro ADDF r,v
{ mov eax,v
  vmovd xmm15,eax
  vaddss r,r,xmm15 }
macro MULF r,v
{ mov eax,v
  vmovd xmm15,eax
  vmulss r,r,xmm15 }

macro SETU i,r              ; uniform wektorowy nr i = skalar r
{ vbroadcastss ymm15,r
  vmovaps [U+(i)*32],ymm15
  vzeroupper }
U0 equ U
U1 equ U+32
U2 equ U+64
U3 equ U+96
U4 equ U+128
U5 equ U+160
U6 equ U+192
U7 equ U+224
U8 equ U+256
U9 equ U+288
U10 equ U+320
U11 equ U+352
U12 equ U+384
U13 equ U+416

macro SINT d,t              ; d = sin(2*pi*d)
{ vroundps t,d,0
  vsubps d,d,t
  vandps t,d,[absm]
  vmulps t,t,[cm16]
  vaddps t,t,[c8]
  vmulps d,d,t
  vandps t,d,[absm]
  vmulps t,t,d
  vsubps t,t,d
  vmulps t,t,[c0225]
  vaddps d,d,t }

macro FRACT d,s,t
{ vroundps t,s,1
  vsubps d,s,t }

macro CLAMP01 d
{ vmaxps d,d,[c0]
  vminps d,d,[c1] }

macro HASH d,a,b,t          ; d = pseudolosowe [0,1) z dwoch intow
{ vpmulld d,a,[hA]
  vpmulld t,b,[hB]
  vpxor d,d,t
  vpsrld t,d,15
  vpxor d,d,t
  vpmulld d,d,[hC]
  vpsrld t,d,13
  vpxor d,d,t
  vpmulld d,d,[hA]
  vpsrld d,d,9
  vpor d,d,[c1]
  vsubps d,d,[c1] }

macro ENTERF n              ; ramka wyrownana do 32
{ push rbp
  mov rbp,rsp
  and rsp,-32
  sub rsp,n }
macro LEAVEF
{ leave
  ret }

L0 equ rsp
L1 equ rsp+32
L2 equ rsp+64
L3 equ rsp+96
L4 equ rsp+128
L5 equ rsp+160
L6 equ rsp+192
L7 equ rsp+224
L8 equ rsp+256
L9 equ rsp+288
L10 equ rsp+320
L11 equ rsp+352
L12 equ rsp+384
L13 equ rsp+416
L14 equ rsp+448
L15 equ rsp+480

; shader: ecx = wiersz. W petli ymm0=u, ymm1=v (takze w [L0],[L1])
macro SHADER
{ ENTERF 640
  mov r14d,ecx
  imul eax,ecx,W*4
  mov r12,[buf]
  add r12,rax
  vcvtsi2ss xmm0,xmm0,ecx
  vsubss xmm0,xmm0,dword [c2695]
  vmulss xmm0,xmm0,dword [cmk]
  vbroadcastss ymm0,xmm0
  vmovaps [L1],ymm0
  xor r13d,r13d
 .px:
  vmovd xmm0,r13d
  vpbroadcastd ymm0,xmm0
  vpaddd ymm0,ymm0,[iota]
  vcvtdq2ps ymm0,ymm0
  vsubps ymm0,ymm0,[c4795]
  vmulps ymm0,ymm0,[ck]
  vmovaps [L0],ymm0
  vmovaps ymm1,[L1] }

; koniec: ymm0,1,2 = r,g,b
macro ENDSHADER
{ vmaxps ymm0,ymm0,[c0]
  vmaxps ymm1,ymm1,[c0]
  vmaxps ymm2,ymm2,[c0]
  vminps ymm0,ymm0,[c1]
  vminps ymm1,ymm1,[c1]
  vminps ymm2,ymm2,[c1]
  vmulps ymm0,ymm0,[c255]
  vmulps ymm1,ymm1,[c255]
  vmulps ymm2,ymm2,[c255]
  vcvtps2dq ymm0,ymm0
  vcvtps2dq ymm1,ymm1
  vcvtps2dq ymm2,ymm2
  vpslld ymm0,ymm0,16
  vpslld ymm1,ymm1,8
  vpor ymm0,ymm0,ymm1
  vpor ymm0,ymm0,ymm2
  vmovdqu [r12+r13*4],ymm0
  add r13d,8
  cmp r13d,W
  jb .px
  vzeroupper
  LEAVEF }
