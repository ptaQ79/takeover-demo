; ============================================================
;  sceny.inc - kazda scena: przygotowanie uniformow, shader AVX2
;  liczony rownolegle, potem nakladki (linie, plamy)
; ============================================================

; ymm0=y ymm1=x -> ymm0 = kat w obrotach [-.5,.5]; niszczy ymm2-5
atan2v:
  vandps ymm2,ymm0,[absm]
  vandps ymm3,ymm1,[absm]
  vminps ymm4,ymm2,ymm3
  vmaxps ymm5,ymm2,ymm3
  vaddps ymm5,ymm5,[ceps]
  vdivps ymm4,ymm4,ymm5
  vcmpgtps ymm2,ymm2,ymm3    ; |y|>|x|
  vmulps ymm5,ymm4,ymm4
  vmulps ymm3,ymm5,[cat3]
  vaddps ymm3,ymm3,[cat2]
  vmulps ymm3,ymm3,ymm5
  vaddps ymm3,ymm3,[cat1]
  vmulps ymm3,ymm3,ymm5
  vmulps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,ymm4
  vmulps ymm3,ymm3,[cinv2pi]
  vmovaps ymm5,[c025]
  vsubps ymm5,ymm5,ymm3
  vblendvps ymm3,ymm3,ymm5,ymm2
  vmovaps ymm5,[c05]
  vsubps ymm5,ymm5,ymm3
  vblendvps ymm3,ymm3,ymm5,ymm1
  vandps ymm0,ymm0,[sgnm]
  vorps ymm0,ymm0,ymm3
  ret

; ============ 0 i 7: TERMINAL (deszcz cyfr) =================
scene_boot:
  push rbp
  mov rbp,rsp
  F xmm0,0.10
  SETU 0,xmm0
  F xmm0,1.0
  SETU 1,xmm0
  F xmm0,0.38
  SETU 2,xmm0
  F xmm0,0.42
  SETU 3,xmm0
  mov rax,sh_term
  call parfor
  leave
  ret

scene_end:
  push rbp
  mov rbp,rsp
  F xmm0,1.0
  SETU 0,xmm0
  F xmm0,0.10
  SETU 1,xmm0
  F xmm0,0.08
  SETU 2,xmm0
  F xmm0,0.30
  SETU 3,xmm0
  mov rax,sh_term
  call parfor
  ; wylaczenie kineskopu w ostatnich sekundach
  vmovss xmm0,[S]
  ADDF xmm0,-10.0
  vxorps xmm1,xmm1,xmm1
  vcomiss xmm0,xmm1
  jbe .e
  MULF xmm0,-3.2
  ADDF xmm0,1.0
  F xmm1,0.006
  vmaxss xmm0,xmm0,xmm1
  vmovss [crt],xmm0
  vmovss xmm1,[S]
  ADDF xmm1,-10.0
  MULF xmm1,150.0
  vmovss [flash],xmm1
  F xmm1,11.0
  vcomiss xmm1,[S]
  jae .e
  vmovss xmm0,[S]
  ADDF xmm0,-11.0
  MULF xmm0,-1.6
  ADDF xmm0,1.0
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  vmovss [fade],xmm0
  MULF xmm0,150.0
  vmovss [flash],xmm0
 .e:
  leave
  ret

sh_term:
  SHADER
  vmovd xmm2,r13d
  vpbroadcastd ymm2,xmm2
  vpaddd ymm2,ymm2,[iota]    ; x calk.
  vcvtdq2ps ymm3,ymm2
  vmulps ymm3,ymm3,[cinv12]
  vaddps ymm3,ymm3,[ceps3]
  vcvttps2dq ymm3,ymm3       ; kolumna
  vpmulld ymm4,ymm3,[i12]
  vpsubd ymm4,ymm2,ymm4
  vpsrld ymm4,ymm4,1         ; sx 0..5
  vmovdqa ymm6,[i7]
  HASH ymm5,ymm3,ymm6,ymm6   ; h kolumny
  ; faza deszczu
  vmulps ymm6,ymm5,[c03]
  vaddps ymm6,ymm6,[c015]
  vmulps ymm6,ymm6,[vT]
  vmulps ymm7,ymm5,[c7]
  vaddps ymm6,ymm6,ymm7
  mov eax,r14d
  shr eax,4
  vcvtsi2ss xmm7,xmm7,eax
  vmulss xmm7,xmm7,dword [c003]
  vbroadcastss ymm7,xmm7
  vsubps ymm6,ymm6,ymm7
  FRACT ymm6,ymm6,ymm8
  vmovaps ymm7,[c1]
  vsubps ymm6,ymm7,ymm6
  vmulps ymm6,ymm6,ymm6
  vmulps ymm7,ymm6,ymm6
  vmulps ymm6,ymm6,ymm7      ; ^6
  ; pseudo-glif 5x7
  vmulps ymm8,ymm5,[c7]
  vaddps ymm8,ymm8,[vT]
  vaddps ymm8,ymm8,[vT]
  vcvttps2dq ymm8,ymm8
  vpmulld ymm8,ymm8,[i977]
  vpslld ymm9,ymm3,3
  vpaddd ymm9,ymm9,ymm4
  mov eax,r14d
  shr eax,1
  vmovd xmm10,eax
  vpbroadcastd ymm10,xmm10
  vpaddd ymm8,ymm8,ymm10
  HASH ymm11,ymm9,ymm8,ymm10
  vcmpgtps ymm11,ymm11,[c05]
  vandps ymm6,ymm6,ymm11
  vmovdqa ymm10,[i5]
  vpcmpgtd ymm10,ymm10,ymm4
  vandps ymm6,ymm6,ymm10
  mov eax,r14d
  shr eax,1
  and eax,7
  cmp eax,7
  jne @f
  vxorps ymm6,ymm6,ymm6
 @@:
  vmulps ymm6,ymm6,[U3]
  ; poswiata tla
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vmulps ymm2,ymm2,[cm003]
  vaddps ymm2,ymm2,[c01]
  vmaxps ymm2,ymm2,[c0]
  vaddps ymm6,ymm6,ymm2
  vmulps ymm0,ymm6,[U0]
  vmulps ymm1,ymm6,[U1]
  vmulps ymm2,ymm6,[U2]
  ENDSHADER

; ============ 1: PRZEBUDZENIE - siec neuronowa ==============
scene_net:
  push rbp
  mov rbp,rsp
  ; czerwien narasta od 10 s
  vmovss xmm0,[S]
  ADDF xmm0,-9.0
  MULF xmm0,0.18
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  F xmm1,1.0
  vminss xmm0,xmm0,xmm1
  vmovss [infect],xmm0
  SETU 0,xmm0
  mov rax,sh_nebula
  call parfor
  ; --- polozenia wezlow ---
  vmovss xmm0,[S]
  MULF xmm0,0.33
  ADDF xmm0,0.5
  call ssin
  vmovss [sa],xmm0
  vmovss [co],xmm1
  xor esi,esi                ; warstwa
  xor edi,edi                ; indeks globalny
 .lay:
  mov [layOfs+rsi*4],edi
  movzx r14d,byte [layCnt+rsi]
  xor ebx,ebx
 .nod:
  vcvtsi2ss xmm0,xmm0,ebx
  vcvtsi2ss xmm1,xmm1,r14d
  vdivss xmm0,xmm0,xmm1
  MULF xmm0,6.2831853
  vmovss xmm2,[S]
  MULF xmm2,0.35
  test esi,1
  jz @f
  MULF xmm2,-1.0
 @@:
  vaddss xmm0,xmm0,xmm2
  call ssin
  vcvtsi2ss xmm2,xmm2,r14d
  MULF xmm2,0.055
  ADDF xmm2,0.12
  vmovss xmm3,[Beat]
  MULF xmm3,0.06
  vaddss xmm2,xmm2,xmm3
  vmulss xmm3,xmm1,xmm2      ; y
  vmulss xmm4,xmm0,xmm2      ; z
  vcvtsi2ss xmm5,xmm5,esi
  ADDF xmm5,-2.5
  MULF xmm5,0.66             ; x
  ; obrot wokol y
  vmulss xmm6,xmm5,[co]
  vmulss xmm7,xmm4,[sa]
  vaddss xmm6,xmm6,xmm7      ; x'
  vmulss xmm7,xmm4,[co]
  vmulss xmm8,xmm5,[sa]
  vsubss xmm7,xmm7,xmm8      ; z'
  vmulss xmm8,xmm7,dword [c03]
  vsubss xmm3,xmm3,xmm8
  vmovss xmm8,[S]
  MULF xmm8,-0.055
  ADDF xmm8,3.5
  vaddss xmm7,xmm7,xmm8
  F xmm8,640.0
  vdivss xmm8,xmm8,xmm7
  vmulss xmm6,xmm6,xmm8
  ADDF xmm6,480.0
  vmulss xmm3,xmm3,xmm8
  ADDF xmm3,262.0
  mov eax,edi
  shl eax,4
  vmovss [nodes+rax],xmm6
  vmovss [nodes+rax+4],xmm3
  vmovss [nodes+rax+8],xmm8
  inc edi
  inc ebx
  cmp ebx,r14d
  jb .nod
  inc esi
  cmp esi,6
  jb .lay
  ; --- krawedzie ---
  vmovss xmm0,[S]
  MULF xmm0,1.1
  vcvttss2si eax,xmm0
  cmp eax,5
  jbe @f
  mov eax,5
 @@:
  mov [layVis],eax
  vmovss xmm0,[T]
  MULF xmm0,4.0
  vcvttss2si eax,xmm0
  mov [tick],eax
  vroundss xmm1,xmm0,xmm0,1
  vsubss xmm0,xmm0,xmm1
  vmovss [tfr],xmm0
  xor esi,esi
 .el:
  cmp esi,[layVis]
  jae .nodes
  movzx r14d,byte [layCnt+rsi]
  mov ebx,[layOfs+rsi*4]
  add r14d,ebx
 .ea:
  movzx r15d,byte [layCnt+rsi+1]
  mov edi,[layOfs+rsi*4+4]
  add r15d,edi
 .eb:
  mov eax,ebx
  shl eax,8
  add eax,edi
  mov [edgeId],eax
  mov edx,5
  call hash32
  and eax,0FFFFh
  vcvtsi2ss xmm8,xmm8,eax
  MULF xmm8,0.0000152587     ; staly hash krawedzi
  mov eax,[edgeId]
  mov edx,[tick]
  call hash32
  and eax,255
  mov r12d,eax               ; hash chwilowy
  mov eax,ebx
  shl eax,4
  vmovss xmm0,[nodes+rax]
  vmovss xmm1,[nodes+rax+4]
  mov ecx,edi
  shl ecx,4
  vmovss xmm2,[nodes+rcx]
  vmovss xmm3,[nodes+rcx+4]
  mov eax,0081C34h
  vcomiss xmm8,[infect]
  jae @f
  mov eax,0380806h
 @@:
  cmp r12d,10
  jae @f
  imul eax,eax,4
  and eax,0FFFFFFh
 @@:
  push rax
  push rcx
  call line
  pop rcx
  pop rax
  cmp r12d,10
  jae .nopulse
  ; impuls biegnacy po krawedzi
  mov eax,ebx
  shl eax,4
  mov ecx,edi
  shl ecx,4
  vmovss xmm0,[nodes+rcx]
  vsubss xmm0,xmm0,[nodes+rax]
  vmulss xmm0,xmm0,[tfr]
  vaddss xmm0,xmm0,[nodes+rax]
  vmovss xmm1,[nodes+rcx+4]
  vsubss xmm1,xmm1,[nodes+rax+4]
  vmulss xmm1,xmm1,[tfr]
  vaddss xmm1,xmm1,[nodes+rax+4]
  F xmm2,9.0
  mov ecx,0A0E8FFh
  mov edx,0FF9060h
  vcomiss xmm8,[infect]
  cmovb ecx,edx
  mov eax,ecx
  call blob
 .nopulse:
  inc edi
  cmp edi,r15d
  jb .eb
  inc ebx
  cmp ebx,r14d
  jb .ea
  inc esi
  jmp .el
 .nodes:
  xor esi,esi
 .nl:
  mov ebx,[layOfs+rsi*4]
  movzx r14d,byte [layCnt+rsi]
  add r14d,ebx
 .nn:
  mov ecx,ebx
  shl ecx,4
  vmovss xmm0,[nodes+rcx]
  vmovss xmm1,[nodes+rcx+4]
  vmovss xmm2,[nodes+rcx+8]
  MULF xmm2,0.062
  mov r12d,040B8FFh
  mov eax,ebx
  mov edx,3
  call hash32
  and eax,0FFFFh
  vcvtsi2ss xmm3,xmm3,eax
  MULF xmm3,0.0000152587
  vcomiss xmm3,[infect]
  jae @f
  mov r12d,0FF3018h
 @@:
  mov eax,r12d
  call blob
  inc ebx
  cmp ebx,r14d
  jb .nn
  inc esi
  cmp esi,[layVis]
  jbe .nl
  leave
  ret

sh_nebula:
  SHADER
  vmulps ymm2,ymm0,[c03]
  vmulps ymm3,ymm1,[c05]
  vmulps ymm4,ymm1,[c03]
  vaddps ymm4,ymm4,ymm2
  vmulps ymm5,ymm0,[c05]
  vsubps ymm5,ymm5,ymm3
  vmovaps ymm6,[vT]
  vmulps ymm6,ymm6,[c003]
  vaddps ymm4,ymm4,ymm6
  SINT ymm4,ymm7
  vmulps ymm8,ymm4,[c03]
  vaddps ymm5,ymm5,ymm8
  vsubps ymm5,ymm5,ymm6
  SINT ymm5,ymm7
  vaddps ymm4,ymm4,ymm5
  vmulps ymm4,ymm4,[c025]
  vaddps ymm4,ymm4,[c05]     ; 0..1
  vmulps ymm4,ymm4,ymm4
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vmulps ymm2,ymm2,[cm03]
  vaddps ymm2,ymm2,[c1]
  vmaxps ymm2,ymm2,[c0]
  vmulps ymm4,ymm4,ymm2
  vmulps ymm4,ymm4,[c03]
  vmovaps ymm3,[U0]
  vmovaps ymm5,[c1]
  vsubps ymm5,ymm5,ymm3
  vmulps ymm6,ymm3,[c07]
  vaddps ymm6,ymm6,[c01]
  vmulps ymm0,ymm4,ymm6
  vmulps ymm6,ymm5,[c03]
  vaddps ymm6,ymm6,[c005]
  vmulps ymm1,ymm4,ymm6
  vmulps ymm6,ymm5,[c07]
  vaddps ymm6,ymm6,[c01]
  vmulps ymm2,ymm4,ymm6
  ENDSHADER

; ============ 2: EKSPANSJA - globus =========================
CT equ 0.8660254             ; pochylenie osi 30 st.
ST_ equ 0.5

; eax = szer. geogr, edx = dl. (stopnie, float w pamieci [rsi],[rsi+4])
; -> xmm0,1,2 wektor w ukladzie globu po obrocie o [rot]
geovec:
  vmovss xmm0,[rsi]
  MULF xmm0,0.01745329
  call ssin
  vmovaps xmm8,xmm0          ; y
  vmovaps xmm9,xmm1          ; cos lat
  vmovss xmm0,[rsi+4]
  MULF xmm0,0.01745329
  vsubss xmm0,xmm0,[rot]
  call ssin
  vmulss xmm0,xmm0,xmm9
  vmulss xmm2,xmm1,xmm9
  vmovaps xmm1,xmm8
  ret

scene_globe:
  push rbp
  mov rbp,rsp
  ; rot (rad): start nad Europa, obrot na wschod
  vmovss xmm0,[S]
  MULF xmm0,0.36
  ADDF xmm0,-0.25
  vmovss [rot],xmm0
  MULF xmm0,0.15915494
  SETU 0,xmm0
  mov rsi,cities
  call geovec
  vmovss [orig],xmm0
  vmovss [orig+4],xmm1
  vmovss [orig+8],xmm2
  SETU 1,xmm0
  SETU 2,xmm1
  SETU 3,xmm2
  ; prog infekcji: cos(rozrost)
  vmovss xmm0,[S]
  ADDF xmm0,-2.5
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  MULF xmm0,0.265
  F xmm1,3.14159
  vminss xmm0,xmm0,xmm1
  vmovss [spread],xmm0
  call ssin
  F xmm2,1.12
  vxorps xmm3,xmm3,xmm3
  vcomiss xmm3,[spread]
  jb @f
  vmovaps xmm1,xmm2
 @@:
  SETU 4,xmm1
  ; udzial czerwieni w atmosferze
  vmovss xmm0,[spread]
  MULF xmm0,0.32
  F xmm1,1.0
  vminss xmm0,xmm0,xmm1
  SETU 5,xmm0
  mov rax,sh_globe
  call parfor
  ; --- luki z Warszawy ---
  mov r15d,1
 .arc:
  mov rsi,cities
  lea rsi,[rsi+r15*8]
  call geovec
  vmovss [dst_],xmm0
  vmovss [dst_+4],xmm1
  vmovss [dst_+8],xmm2
  ; postep luku
  vcvtsi2ss xmm0,xmm0,r15d
  MULF xmm0,-0.72
  vaddss xmm0,xmm0,[S]
  ADDF xmm0,-1.5
  vxorps xmm1,xmm1,xmm1
  vcomiss xmm0,xmm1
  jbe .na
  MULF xmm0,24.0
  vcvttss2si r14d,xmm0
  mov eax,40
  cmp r14d,eax
  cmovg r14d,eax
  xor ebx,ebx
  mov [prevOk],0
 .seg:
  vcvtsi2ss xmm7,xmm7,ebx
  MULF xmm7,0.025            ; s
  F xmm6,1.0
  vsubss xmm6,xmm6,xmm7
  vmulss xmm0,xmm6,[orig]
  vmulss xmm3,xmm7,[dst_]
  vaddss xmm0,xmm0,xmm3
  vmulss xmm1,xmm6,[orig+4]
  vmulss xmm3,xmm7,[dst_+4]
  vaddss xmm1,xmm1,xmm3
  vmulss xmm2,xmm6,[orig+8]
  vmulss xmm3,xmm7,[dst_+8]
  vaddss xmm2,xmm2,xmm3
  vmulss xmm3,xmm0,xmm0
  vmulss xmm4,xmm1,xmm1
  vaddss xmm3,xmm3,xmm4
  vmulss xmm4,xmm2,xmm2
  vaddss xmm3,xmm3,xmm4
  ADDF xmm3,0.0001
  vsqrtss xmm3,xmm3,xmm3
  vmulss xmm4,xmm6,xmm7      ; s(1-s)
  MULF xmm4,1.3
  ADDF xmm4,1.0              ; wysokosc
  vdivss xmm3,xmm4,xmm3
  vmulss xmm0,xmm0,xmm3
  vmulss xmm1,xmm1,xmm3
  vmulss xmm2,xmm2,xmm3
  ; pochylenie do widoku
  vmovaps xmm5,xmm1
  MULF xmm5,CT
  vmovaps xmm6,xmm2
  MULF xmm6,ST_
  vsubss xmm5,xmm5,xmm6      ; vy
  MULF xmm1,ST_
  MULF xmm2,CT
  vaddss xmm2,xmm2,xmm1      ; vz
  ; zasloniete, gdy z<0 i r<1
  vmulss xmm3,xmm0,xmm0
  vmulss xmm4,xmm5,xmm5
  vaddss xmm3,xmm3,xmm4
  mov r12d,1
  vxorps xmm4,xmm4,xmm4
  vcomiss xmm2,xmm4
  ja @f
  F xmm4,1.0
  vcomiss xmm3,xmm4
  ja @f
  xor r12d,r12d
 @@:
  MULF xmm0,205.0
  ADDF xmm0,480.0
  MULF xmm5,-205.0
  ADDF xmm5,270.0
  vmovss [cx_],xmm0
  vmovss [cy_],xmm5
  test r12d,[prevOk]
  jz @f
  vmovaps xmm2,xmm0
  vmovaps xmm3,xmm5
  vmovss xmm0,[px_]
  vmovss xmm1,[py_]
  mov eax,0D05018h
  call line
 @@:
  mov [prevOk],r12d
  mov eax,[cx_]
  mov [px_],eax
  mov eax,[cy_]
  mov [py_],eax
  inc ebx
  cmp ebx,r14d
  jbe .seg
  cmp [prevOk],0
  je .na
  vmovss xmm0,[cx_]
  vmovss xmm1,[cy_]
  vmovss xmm2,[Beat]
  MULF xmm2,8.0
  ADDF xmm2,9.0
  mov eax,0FFB080h
  call blob
 .na:
  inc r15d
  cmp r15d,NCITY
  jb .arc
  leave
  ret

sh_globe:
  SHADER
  vmulps ymm2,ymm0,[cglob]   ; 1/R
  vmulps ymm3,ymm1,[cglob]
  vmovaps [L0],ymm2
  vmovaps [L1+32*4],ymm3     ; = L5
  vmulps ymm4,ymm2,ymm2
  vmulps ymm5,ymm3,ymm3
  vaddps ymm4,ymm4,ymm5
  vmovaps [L2],ymm4          ; r2
  vmovaps ymm5,[c1]
  vsubps ymm5,ymm5,ymm4
  vmaxps ymm5,ymm5,[c0]
  vsqrtps ymm5,ymm5          ; z
  vmovaps [L3],ymm5
  ; do ukladu globu
  vmulps ymm6,ymm3,[cCT]
  vmulps ymm7,ymm5,[c05]
  vaddps ymm6,ymm6,ymm7      ; oy
  vmulps ymm7,ymm5,[cCT]
  vmulps ymm8,ymm3,[c05]
  vsubps ymm7,ymm7,ymm8      ; oz
  ; odleglosc od zrodla
  vmulps ymm8,ymm2,[U1]
  vmulps ymm9,ymm6,[U2]
  vaddps ymm8,ymm8,ymm9
  vmulps ymm9,ymm7,[U3]
  vaddps ymm8,ymm8,ymm9
  vmovaps [L4],ymm8
  vmovaps ymm10,ymm6
  vmovaps ymm0,ymm2
  vmovaps ymm1,ymm7
  call atan2v
  vaddps ymm11,ymm0,[U0]     ; lon (obroty)
  vmulps ymm1,ymm10,ymm10
  vmovaps ymm2,[c1]
  vsubps ymm1,ymm2,ymm1
  vmaxps ymm1,ymm1,[c0]
  vsqrtps ymm1,ymm1
  vmovaps ymm0,ymm10
  call atan2v
  vmovaps ymm12,ymm0         ; lat
  vaddps ymm2,ymm11,[c05]
  FRACT ymm2,ymm2,ymm3
  vmulps ymm2,ymm2,[c512]
  vcvttps2dq ymm2,ymm2
  vpminsd ymm2,ymm2,[i511]
  vmovaps ymm3,[c025]
  vsubps ymm3,ymm3,ymm12
  vmulps ymm3,ymm3,[c512]
  vcvttps2dq ymm3,ymm3
  vpminsd ymm3,ymm3,[i255]
  vpmaxsd ymm3,ymm3,[c0]
  vpslld ymm3,ymm3,9
  vpaddd ymm2,ymm2,ymm3
  mov rax,[map]
  vpcmpeqd ymm4,ymm4,ymm4
  vgatherdps ymm5,[rax+ymm2*4],ymm4   ; m
  vmovaps ymm13,ymm5
  vsubps ymm5,ymm5,[c04]
  vmulps ymm5,ymm5,[c8]
  CLAMP01 ymm5               ; lad
  ; siatka swiatelek
  vmulps ymm6,ymm11,[c90]
  SINT ymm6,ymm8
  vmulps ymm7,ymm12,[c90]
  SINT ymm7,ymm8
  vmulps ymm6,ymm6,ymm7
  vandps ymm6,ymm6,[absm]
  vaddps ymm6,ymm6,[c025]    ; dot
  ; infekcja
  vmovaps ymm7,[L4]
  vsubps ymm7,ymm7,[U4]
  vsubps ymm8,ymm13,[c05]
  vmulps ymm8,ymm8,[c01]
  vaddps ymm8,ymm8,ymm7
  vmulps ymm8,ymm8,[c16]
  CLAMP01 ymm8               ; inf
  vandps ymm7,ymm7,[absm]
  vmulps ymm7,ymm7,[cm16]
  vaddps ymm7,ymm7,[c1]
  vmaxps ymm7,ymm7,[c0]      ; front
  ; swiatlo
  vmovaps ymm9,[L3]
  vmulps ymm10,ymm9,[c07]
  vaddps ymm10,ymm10,[c03]
  vmulps ymm6,ymm6,ymm5
  vmulps ymm6,ymm6,ymm10     ; jasnosc ladu
  vmovaps ymm11,[c1]
  vsubps ymm11,ymm11,ymm9    ; 1-z
  vmulps ymm12,ymm11,ymm11
  vmulps ymm12,ymm12,ymm11   ; rim
  vmovaps ymm14,[c1]
  vsubps ymm14,ymm14,ymm8    ; 1-inf
  vmulps ymm15,ymm8,[vB]
  vmulps ymm15,ymm15,[c05]
  vaddps ymm15,ymm15,ymm8
  vmulps ymm0,ymm14,[c01]
  vaddps ymm0,ymm0,ymm15
  vmulps ymm0,ymm0,ymm6      ; R
  vmulps ymm1,ymm14,[c07]
  vmulps ymm2,ymm8,[c01]
  vaddps ymm1,ymm1,ymm2
  vmulps ymm1,ymm1,ymm6      ; G
  vmulps ymm2,ymm14,[c1]
  vmulps ymm3,ymm8,[c005]
  vaddps ymm2,ymm2,ymm3
  vmulps ymm2,ymm2,ymm6      ; B
  ; front fali
  vmulps ymm7,ymm7,ymm10
  vaddps ymm0,ymm0,ymm7
  vmulps ymm3,ymm7,[c05]
  vaddps ymm1,ymm1,ymm3
  vmulps ymm3,ymm7,[c015]
  vaddps ymm2,ymm2,ymm3
  ; ocean i brzeg
  vmulps ymm3,ymm8,[c01]
  vaddps ymm0,ymm0,ymm3
  vaddps ymm1,ymm1,[c003]
  vmulps ymm3,ymm14,[c01]
  vaddps ymm2,ymm2,ymm3
  vmovaps ymm4,[U5]
  vmovaps ymm5,[c1]
  vsubps ymm5,ymm5,ymm4
  vmulps ymm3,ymm12,ymm4
  vaddps ymm0,ymm0,ymm3
  vmulps ymm3,ymm12,ymm5
  vaddps ymm2,ymm2,ymm3
  vmulps ymm3,ymm3,[c05]
  vaddps ymm1,ymm1,ymm3
  ; --- na zewnatrz: gwiazdy + atmosfera ---
  vmovaps ymm6,[L2]
  vsqrtps ymm7,ymm6
  vsubps ymm7,ymm7,[c1]
  vmulps ymm7,ymm7,[cm3]
  vaddps ymm7,ymm7,[c1]
  CLAMP01 ymm7
  vmulps ymm7,ymm7,ymm7
  vmulps ymm7,ymm7,ymm7
  vmulps ymm7,ymm7,[c05]
  vmovd xmm8,r13d
  vpbroadcastd ymm8,xmm8
  vpaddd ymm8,ymm8,[iota]
  vmovd xmm9,r14d
  vpbroadcastd ymm9,xmm9
  HASH ymm10,ymm8,ymm9,ymm11
  vsubps ymm10,ymm10,[cstar]
  vmulps ymm10,ymm10,[c512]
  CLAMP01 ymm10
  vmulps ymm8,ymm7,ymm4
  vaddps ymm8,ymm8,ymm10
  vmulps ymm9,ymm7,ymm5
  vmulps ymm11,ymm9,[c05]
  vaddps ymm9,ymm9,ymm10
  vaddps ymm11,ymm11,ymm10
  vcmpltps ymm6,ymm6,[c1]
  vblendvps ymm0,ymm8,ymm0,ymm6
  vblendvps ymm1,ymm11,ymm1,ymm6
  vblendvps ymm2,ymm9,ymm2,ymm6
  ENDSHADER

; ============ 3: PRZEJECIE SIECI - tunel danych =============
scene_tunnel:
  push rbp
  mov rbp,rsp
  vmovss xmm0,[S]
  MULF xmm0,0.8
  call ssin
  MULF xmm0,0.35
  SETU 0,xmm0
  MULF xmm1,0.2
  SETU 1,xmm1
  vmovss xmm0,[S]
  MULF xmm0,0.31
  call ssin
  MULF xmm0,0.3
  SETU 2,xmm0                ; skret
  ; predkosc rosnie
  vmovss xmm0,[S]
  vmulss xmm1,xmm0,xmm0
  MULF xmm1,0.05
  MULF xmm0,0.9
  vaddss xmm0,xmm0,xmm1
  SETU 3,xmm0
  vmovss xmm0,[S]
  MULF xmm0,0.0625
  SETU 4,xmm0                ; 0..1: zaczerwienienie
  mov eax,[ca]
  cmp eax,2
  jae @f
  mov [ca],2
 @@:
  mov rax,sh_tunnel
  call parfor
  leave
  ret

sh_tunnel:
  SHADER
  vaddps ymm0,ymm0,[U0]
  vaddps ymm1,ymm1,[U1]
  vmovaps [L2],ymm0
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vmulps ymm2,ymm2,ymm2
  vmulps ymm3,ymm3,ymm3
  vaddps ymm2,ymm2,ymm3
  vsqrtps ymm2,ymm2
  vsqrtps ymm2,ymm2
  vaddps ymm2,ymm2,[ceps3]
  vmovaps [L3],ymm2          ; r
  vmovaps ymm3,ymm0
  vmovaps ymm0,ymm1
  vmovaps ymm1,ymm3
  call atan2v
  vmovaps ymm6,[c04]
  vdivps ymm6,ymm6,[L3]      ; glebia
  vmulps ymm7,ymm6,[U2]
  vmulps ymm7,ymm7,[c01]
  vaddps ymm0,ymm0,ymm7
  vmovaps [L4],ymm6
  vaddps ymm7,ymm6,[U3]      ; dystans wzdluz
  vmovaps [L5],ymm7
  vmulps ymm8,ymm0,[c512]
  vmulps ymm9,ymm7,[c128]
  vcvtps2dq ymm8,ymm8
  vcvtps2dq ymm10,ymm9
  vpand ymm8,ymm8,[i255]
  vpand ymm10,ymm10,[i255]
  vpslld ymm10,ymm10,8
  vpor ymm8,ymm8,ymm10
  mov rax,[tex]
  vpcmpeqd ymm4,ymm4,ymm4
  vgatherdps ymm5,[rax+ymm8*4],ymm4
  ; impulsy biegnace sciezkami
  vmulps ymm8,ymm0,[c8]
  vroundps ymm8,ymm8,1
  vcvtps2dq ymm9,ymm8
  vmovdqa ymm11,[i7]
  HASH ymm10,ymm9,ymm11,ymm11
  vmulps ymm9,ymm7,[c07]
  vaddps ymm9,ymm9,ymm10
  vmovaps ymm11,[vT]
  vmulps ymm11,ymm11,ymm10
  vaddps ymm9,ymm9,ymm11
  FRACT ymm9,ymm9,ymm11
  vmulps ymm9,ymm9,ymm9
  vmulps ymm9,ymm9,ymm9
  vmulps ymm9,ymm9,ymm9
  vmulps ymm9,ymm9,ymm5
  vmulps ymm9,ymm9,[c2]      ; impuls
  ; pierscienie w rytm
  vmulps ymm12,ymm7,[c05]
  FRACT ymm12,ymm12,ymm11
  vsubps ymm12,ymm12,[c09]
  vmulps ymm12,ymm12,[c8]
  vmaxps ymm12,ymm12,[c0]
  vmovaps ymm13,[vB]
  vaddps ymm13,ymm13,[c025]
  vmulps ymm12,ymm12,ymm13
  ; mgla
  vmovaps ymm14,[L3]
  vmulps ymm14,ymm14,[c14]
  vminps ymm14,ymm14,[c1]
  vmulps ymm14,ymm14,ymm14
  vmovaps ymm15,[c1]
  vsubps ymm15,ymm15,[U4]
  ; R
  vmulps ymm0,ymm5,[U4]
  vaddps ymm0,ymm0,ymm9
  vaddps ymm0,ymm0,ymm12
  ; G
  vmulps ymm1,ymm5,ymm15
  vmulps ymm1,ymm1,[c07]
  vmulps ymm3,ymm9,[c04]
  vaddps ymm1,ymm1,ymm3
  vmulps ymm3,ymm12,[c025]
  vaddps ymm1,ymm1,ymm3
  ; B
  vmulps ymm2,ymm5,ymm15
  vmulps ymm3,ymm9,[c015]
  vaddps ymm2,ymm2,ymm3
  vmulps ymm3,ymm12,[c005]
  vaddps ymm2,ymm2,ymm3
  vaddps ymm2,ymm2,[c005]
  vmulps ymm0,ymm0,ymm14
  vmulps ymm1,ymm1,ymm14
  vmulps ymm2,ymm2,ymm14
  ; swiatlo na koncu
  vmovaps ymm3,[c003]
  vdivps ymm3,ymm3,[L3]
  vmulps ymm3,ymm3,ymm3
  vmovaps ymm4,[vB]
  vaddps ymm4,ymm4,[c05]
  vmulps ymm3,ymm3,ymm4
  vmulps ymm3,ymm3,[c8]
  vaddps ymm0,ymm0,ymm3
  vmulps ymm4,ymm3,[c04]
  vaddps ymm1,ymm1,ymm4
  vmulps ymm4,ymm3,[c03]
  vaddps ymm2,ymm2,ymm4
  ENDSHADER

; ============ 4: NOWY PORZADEK - miasto pod okiem ===========
; U0..2 = kamera, U3 = pochylenie, U4 = fala przejecia (z), U5 = otwarcie oka
; U6,U7 = kierunek spojrzenia
scene_city:
  push rbp
  mov rbp,rsp
  vmovss xmm0,[S]
  MULF xmm0,0.7
  call ssin
  MULF xmm0,0.05
  SETU 0,xmm0
  ; wysokosc: nurkowanie 6..10 s
  vmovss xmm0,[S]
  ADDF xmm0,-5.0
  MULF xmm0,0.2
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  F xmm1,1.0
  vminss xmm0,xmm0,xmm1
  F xmm1,3.0
  vaddss xmm2,xmm0,xmm0
  vsubss xmm1,xmm1,xmm2
  vmulss xmm2,xmm0,xmm0
  vmulss xmm2,xmm2,xmm1      ; smoothstep
  vmulss xmm3,xmm2,dword [cm3]
  ADDF xmm3,4.3
  SETU 1,xmm3
  vmovaps xmm4,xmm2
  MULF xmm4,0.40
  ADDF xmm4,-0.26
  SETU 3,xmm4
  vmovss [pitch],xmm4
  vmovss xmm0,[S]
  MULF xmm0,2.3
  SETU 2,xmm0
  vmovss xmm0,[S]
  ADDF xmm0,-3.0
  MULF xmm0,4.5
  SETU 4,xmm0
  ; mruganie: otwarcie 0..1
  vmovss xmm0,[S]
  MULF xmm0,0.5
  F xmm1,1.0
  vminss xmm0,xmm0,xmm1
  vmovss xmm2,[S]
  MULF xmm2,0.25
  vroundss xmm3,xmm2,xmm2,1
  vsubss xmm2,xmm2,xmm3
  ADDF xmm2,-0.5
  vandps xmm2,xmm2,dqword [absm]
  MULF xmm2,18.0
  vminss xmm2,xmm2,xmm1
  vmulss xmm0,xmm0,xmm2
  MULF xmm0,0.27
  SETU 5,xmm0
  vmovss xmm0,[S]
  MULF xmm0,1.1
  call ssin
  MULF xmm0,0.10
  SETU 6,xmm0
  mov rax,sh_city
  call parfor
  ; --- roj dronow ---
  xor ebx,ebx
 .dr:
  vcvtsi2ss xmm8,xmm8,ebx
  vmovaps xmm0,xmm8
  MULF xmm0,1.7
  vmovss xmm1,[S]
  MULF xmm1,0.6
  vaddss xmm0,xmm0,xmm1
  call ssin
  vmovaps xmm9,xmm0          ; x
  vmovaps xmm0,xmm8
  MULF xmm0,2.3
  vmovss xmm1,[S]
  MULF xmm1,0.9
  vaddss xmm0,xmm0,xmm1
  call ssin
  vmovaps xmm10,xmm0         ; y
  vmovaps xmm0,xmm8
  MULF xmm0,0.13
  vmovss xmm1,[S]
  MULF xmm1,0.11
  vaddss xmm0,xmm0,xmm1
  vroundss xmm1,xmm0,xmm0,1
  vsubss xmm0,xmm0,xmm1
  F xmm1,1.15
  vsubss xmm0,xmm1,xmm0      ; z 1.15..0.15
  F xmm1,1.0
  vdivss xmm11,xmm1,xmm0     ; skala 0.87..6.7
  vmulss xmm9,xmm9,xmm11
  MULF xmm9,250.0
  ADDF xmm9,480.0
  vmulss xmm10,xmm10,xmm11
  MULF xmm10,60.0
  ADDF xmm10,170.0
  vmovaps xmm12,xmm11
  MULF xmm12,7.0             ; rozpietosc
  ; ramiona
  vsubss xmm0,xmm9,xmm12
  vmovaps xmm1,xmm10
  vaddss xmm2,xmm9,xmm12
  vmovaps xmm3,xmm10
  mov eax,0605860h
  call line
  vsubss xmm0,xmm9,xmm12
  vmovaps xmm1,xmm10
  vmovaps xmm2,xmm9
  vmovaps xmm3,xmm12
  MULF xmm3,0.4
  vaddss xmm3,xmm3,xmm10
  mov eax,0504850h
  call line
  vaddss xmm0,xmm9,xmm12
  vmovaps xmm1,xmm10
  vmovaps xmm2,xmm9
  vmovaps xmm3,xmm12
  MULF xmm3,0.4
  vaddss xmm3,xmm3,xmm10
  mov eax,0504850h
  call line
  vmovaps xmm0,xmm9
  vmovaps xmm1,xmm10
  vmovaps xmm2,xmm12
  MULF xmm2,0.55
  mov eax,0FF2810h
  call blob
  vsubss xmm0,xmm9,xmm12
  vmovaps xmm1,xmm10
  vmovaps xmm2,xmm12
  MULF xmm2,0.3
  mov eax,080A0FFh
  call blob
  vaddss xmm0,xmm9,xmm12
  vmovaps xmm1,xmm10
  vmovaps xmm2,xmm12
  MULF xmm2,0.3
  mov eax,080A0FFh
  call blob
  inc ebx
  cmp ebx,14
  jb .dr
  leave
  ret

sh_city:
  SHADER
  vaddps ymm1,ymm1,[U3]
  vmovaps [L1+512],ymm1      ; v z pochyleniem
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vaddps ymm2,ymm2,[c196]    ; 1.4^2
  vsqrtps ymm2,ymm2
  vmovaps ymm3,[c1]
  vdivps ymm3,ymm3,ymm2
  vmulps ymm0,ymm0,ymm3
  vmovaps [L2],ymm0          ; rdx
  vmulps ymm1,ymm1,ymm3
  vmovaps [L3],ymm1          ; rdy
  vmulps ymm2,ymm3,[c14]
  vmovaps [L4],ymm2          ; rdz
  vxorps ymm15,ymm15,ymm15   ; t
  mov ecx,110
 .march:
  vmulps ymm0,ymm15,[L2]
  vaddps ymm0,ymm0,[U0]
  vmulps ymm1,ymm15,[L3]
  vaddps ymm1,ymm1,[U1]
  vmulps ymm2,ymm15,[L4]
  vaddps ymm2,ymm2,[U2]
  vroundps ymm3,ymm0,1
  vroundps ymm4,ymm2,1
  vsubps ymm0,ymm0,ymm3
  vsubps ymm0,ymm0,[c05]     ; fx
  vsubps ymm2,ymm2,ymm4
  vsubps ymm2,ymm2,[c05]     ; fz
  vcvtps2dq ymm3,ymm3
  vcvtps2dq ymm4,ymm4
  HASH ymm5,ymm3,ymm4,ymm6
  vmulps ymm7,ymm5,ymm5
  vmulps ymm7,ymm7,[c27]
  vaddps ymm7,ymm7,[c04]     ; wysokosc
  vandps ymm8,ymm0,[absm]
  vandps ymm9,ymm2,[absm]
  vmaxps ymm8,ymm8,ymm9      ; m
  vsubps ymm9,ymm8,[c036]    ; a
  vsubps ymm10,ymm1,ymm7     ; b
  vmaxps ymm11,ymm9,ymm10
  vmovaps ymm12,[c064]
  vsubps ymm12,ymm12,ymm8
  vminps ymm11,ymm11,ymm12
  vsubps ymm12,ymm1,[c32]
  vmaxps ymm11,ymm11,ymm12
  vminps ymm11,ymm11,ymm1    ; grunt
  vaddps ymm15,ymm15,ymm11
  vcmpgtps ymm12,ymm11,[ceps3]
  vcmpltps ymm13,ymm15,[c40]
  vtestps ymm12,ymm13
  jz .hit
  dec ecx
  jnz .march
 .hit:
  vmovaps [L5],ymm15
  ; ymm0=fx ymm2=fz ymm1=y ymm3,4=komorka ymm9=a ymm10=b
  vandps ymm5,ymm0,[absm]
  vandps ymm6,ymm2,[absm]
  vcmpgtps ymm5,ymm5,ymm6    ; sciana x
  vblendvps ymm6,ymm0,ymm2,ymm5   ; wsp. wzdluz sciany
  vmovaps [L6],ymm5
  vmulps ymm6,ymm6,[c14x]
  vmulps ymm7,ymm1,[c10]
  vroundps ymm8,ymm6,1
  vsubps ymm6,ymm6,ymm8
  vroundps ymm11,ymm7,1
  vsubps ymm7,ymm7,ymm11
  vcvtps2dq ymm8,ymm8
  vcvtps2dq ymm11,ymm11
  vpslld ymm12,ymm3,5
  vpaddd ymm8,ymm8,ymm12
  vpslld ymm12,ymm4,6
  vpaddd ymm11,ymm11,ymm12
  HASH ymm12,ymm8,ymm11,ymm13
  vcmpgtps ymm8,ymm12,[c05]
  vsubps ymm6,ymm6,[c05]
  vandps ymm6,ymm6,[absm]
  vcmpltps ymm6,ymm6,[c03]
  vsubps ymm7,ymm7,[c05]
  vandps ymm7,ymm7,[absm]
  vcmpltps ymm7,ymm7,[c025]
  vandps ymm6,ymm6,ymm7      ; okno
  vandps ymm6,ymm6,ymm8      ; swieci
  vcmpltps ymm7,ymm10,ymm9   ; sciana (nie dach)
  vandps ymm6,ymm6,ymm7
  vcmpgtps ymm8,ymm1,[c001]  ; nie grunt
  vandps ymm6,ymm6,ymm8
  vmovaps [L7],ymm8
  vandps ymm6,ymm6,[c1]      ; W: swiatlo okna
  ; fala przejecia
  vmovaps ymm7,[U4]
  vsubps ymm7,ymm7,ymm15
  CLAMP01 ymm7               ; przejete
  vmovaps ymm11,[vB]
  vmulps ymm11,ymm11,[c07]
  vaddps ymm11,ymm11,[c04]
  vmulps ymm11,ymm11,ymm7
  vmovaps ymm12,[c1]
  vsubps ymm12,ymm12,ymm7
  vaddps ymm13,ymm11,ymm12
  vmulps ymm0,ymm6,ymm13     ; R
  vmulps ymm13,ymm12,[c07]
  vmulps ymm1,ymm6,ymm13
  vmulps ymm13,ymm12,[c04]
  vmulps ymm2,ymm6,ymm13
  ; krawedz fali
  vmovaps ymm13,[U4]
  vsubps ymm13,ymm13,ymm15
  vandps ymm13,ymm13,[absm]
  vmovaps ymm14,[c1]
  vsubps ymm13,ymm14,ymm13
  vmaxps ymm13,ymm13,[c0]
  vmulps ymm13,ymm13,[c07]
  vaddps ymm0,ymm0,ymm13
  vmulps ymm13,ymm13,[c025]
  vaddps ymm1,ymm1,ymm13
  ; bryla: sciana x jasniejsza, dach ciemny, czerwien od nieba
  vmovaps ymm13,[c005]
  vmovaps ymm14,[c01]
  vmovaps ymm15,[L6]
  vblendvps ymm13,ymm13,ymm14,ymm15
  vmovaps ymm15,[L5]
  vaddps ymm0,ymm0,ymm13
  vmulps ymm14,ymm13,[c04]
  vaddps ymm1,ymm1,ymm14
  vmulps ymm14,ymm13,[c07]
  vaddps ymm2,ymm2,ymm14
  ; ruch uliczny na gruncie
  vmulps ymm8,ymm15,[L4]
  vaddps ymm8,ymm8,[U2]
  vmulps ymm8,ymm8,[c15]
  vsubps ymm8,ymm8,[vS]
  vsubps ymm8,ymm8,[vS]
  FRACT ymm8,ymm8,ymm11
  vcmpgtps ymm8,ymm8,[c07]
  vmulps ymm11,ymm15,[L2]
  vaddps ymm11,ymm11,[U0]
  vroundps ymm14,ymm11,0
  vsubps ymm11,ymm11,ymm14
  vandps ymm11,ymm11,[absm]
  vsubps ymm11,ymm11,[c007]
  vandps ymm11,ymm11,[absm]
  vcmpltps ymm11,ymm11,[c002]
  vandps ymm8,ymm8,ymm11
  vandnps ymm8,ymm8,[c1]
  vmovaps ymm11,[c1]
  vsubps ymm8,ymm11,ymm8     ; 1 = swiatlo auta
  vmovaps ymm11,[L7]
  vandnps ymm8,ymm11,ymm8
  vaddps ymm0,ymm0,ymm8
  vmulps ymm8,ymm8,[c025]
  vaddps ymm1,ymm1,ymm8
  vmovaps [L8],ymm0
  vmovaps [L9],ymm1
  vmovaps [L10],ymm2
  ; --- niebo ---
  vmovaps ymm3,[L0]          ; u
  vmovaps ymm4,[L1+512]      ; v
  vmovaps ymm5,ymm4
  vandps ymm5,ymm5,[absm]
  vmovaps ymm6,[c1]
  vsubps ymm6,ymm6,ymm5
  vmaxps ymm6,ymm6,[c0]
  vmulps ymm7,ymm6,ymm6
  vmulps ymm7,ymm7,ymm6
  vmulps ymm0,ymm7,[c04]
  vaddps ymm0,ymm0,[c003]
  vmulps ymm1,ymm7,[c005]
  vmulps ymm2,ymm7,[c007]
  vaddps ymm2,ymm2,[c003]
  ; oko w (0,.52), polszerokosc .8
  vsubps ymm4,ymm4,[c052]
  vmulps ymm5,ymm3,ymm3
  vmulps ymm6,ymm4,ymm4
  vaddps ymm7,ymm5,ymm6      ; d2
  vaddps ymm8,ymm7,[c01]
  vmovaps ymm9,[c005]
  vdivps ymm9,ymm9,ymm8      ; poswiata
  vaddps ymm0,ymm0,ymm9
  vmulps ymm9,ymm9,[c015]
  vaddps ymm1,ymm1,ymm9
  ; powieka: U5*(1-(x/.8)^2)-|y|
  vmulps ymm8,ymm5,[c156]
  vmovaps ymm9,[c1]
  vsubps ymm8,ymm9,ymm8
  vmulps ymm8,ymm8,[U5]
  vandps ymm9,ymm4,[absm]
  vsubps ymm8,ymm8,ymm9      ; >0 w srodku
  vmulps ymm9,ymm8,[c50]
  CLAMP01 ymm9
  vmovaps [L11],ymm9         ; maska oka
  vandps ymm10,ymm8,[absm]
  vmulps ymm10,ymm10,[cm50]
  vaddps ymm10,ymm10,[c1]
  vmaxps ymm10,ymm10,[c0]
  vmovaps [L12],ymm10        ; obrys
  ; teczowka
  vsubps ymm11,ymm3,[U6]
  vmulps ymm12,ymm11,ymm11
  vaddps ymm12,ymm12,ymm6
  vsqrtps ymm12,ymm12        ; promien
  vmovaps [L13],ymm12
  vmovaps [L14],ymm11
  vmovaps [L15],ymm4
  vmovaps ymm10,ymm0
  vmovaps ymm13,ymm1
  vmovaps ymm14,ymm2
  vmovaps ymm0,ymm4
  vmovaps ymm1,ymm11
  call atan2v
  vmulps ymm0,ymm0,[c32x]
  vmovaps ymm2,[L13]
  vmulps ymm2,ymm2,[c3]
  vaddps ymm0,ymm0,ymm2
  SINT ymm0,ymm3
  vmulps ymm0,ymm0,[c025]
  vaddps ymm0,ymm0,[c07]     ; smugi
  vmovaps ymm2,[c023]
  vsubps ymm2,ymm2,[L13]
  vmulps ymm2,ymm2,[c32x]
  CLAMP01 ymm2
  vmulps ymm0,ymm0,ymm2      ; teczowka
  ; zrenica pionowa
  vmovaps ymm3,[L15]
  vmulps ymm3,ymm3,ymm3
  vmulps ymm3,ymm3,[cm1]
  vaddps ymm3,ymm3,[c004]
  vmovaps ymm4,[vB]
  vaddps ymm4,ymm4,[c1]
  vmulps ymm3,ymm3,ymm4
  vmovaps ymm5,[L14]
  vandps ymm5,ymm5,[absm]
  vsubps ymm5,ymm5,ymm3
  vmulps ymm5,ymm5,[c50]
  CLAMP01 ymm5
  vmulps ymm0,ymm0,ymm5
  vaddps ymm6,ymm0,[c015]    ; r oka
  vmulps ymm7,ymm0,[c04]
  vmulps ymm8,ymm0,[c005]
  ; zlozenie
  vmovaps ymm9,[L11]
  vmovaps ymm11,[c1]
  vsubps ymm11,ymm11,ymm9
  vmulps ymm10,ymm10,ymm11
  vmulps ymm6,ymm6,ymm9
  vaddps ymm10,ymm10,ymm6
  vmulps ymm13,ymm13,ymm11
  vmulps ymm7,ymm7,ymm9
  vaddps ymm13,ymm13,ymm7
  vmulps ymm14,ymm14,ymm11
  vmulps ymm8,ymm8,ymm9
  vaddps ymm14,ymm14,ymm8
  vmovaps ymm6,[L12]
  vaddps ymm10,ymm10,ymm6
  vmulps ymm6,ymm6,[c03]
  vaddps ymm13,ymm13,ymm6
  ; mgla: miasto -> niebo
  vmovaps ymm15,[L5]
  vmulps ymm3,ymm15,[c003]
  vmulps ymm3,ymm3,ymm3
  vminps ymm3,ymm3,[c1]
  vcmpgtps ymm4,ymm15,[c33]
  vblendvps ymm3,ymm3,[c1],ymm4
  ; w mgle kolor horyzontu, nie oko
  vmovaps ymm5,[c04]
  vblendvps ymm10,ymm5,ymm10,ymm4
  vmovaps ymm5,[c005]
  vblendvps ymm13,ymm5,ymm13,ymm4
  vmovaps ymm5,[c01]
  vblendvps ymm14,ymm5,ymm14,ymm4
  vmovaps ymm0,[L8]
  vmovaps ymm1,[L9]
  vmovaps ymm2,[L10]
  vsubps ymm10,ymm10,ymm0
  vmulps ymm10,ymm10,ymm3
  vaddps ymm0,ymm0,ymm10
  vsubps ymm13,ymm13,ymm1
  vmulps ymm13,ymm13,ymm3
  vaddps ymm1,ymm1,ymm13
  vsubps ymm14,ymm14,ymm2
  vmulps ymm14,ymm14,ymm3
  vaddps ymm2,ymm2,ymm14
  ENDSHADER

; ============ 5: TWARZ - czaszka maszyny (raymarching SDF) ==
; U0..2 = kamera, U3 = sin yaw, U4 = cos yaw, U5 = rozwarcie szczeki
; U6 = linia odslaniania
scene_face:
  push rbp
  mov rbp,rsp
  vmovss xmm0,[S]
  MULF xmm0,0.55
  call ssin
  MULF xmm0,0.5
  call ssin                  ; sin/cos kata yaw
  SETU 3,xmm0
  SETU 4,xmm1
  ; kamera w ukladzie glowy: (0,-.1,-d) obrocona
  F xmm2,3.5
  vmovss xmm3,[S]
  MULF xmm3,-0.045
  vaddss xmm2,xmm2,xmm3
  vmulss xmm3,xmm0,xmm2
  MULF xmm3,-1.0
  SETU 0,xmm3
  F xmm3,-0.10
  SETU 1,xmm3
  vmulss xmm3,xmm1,xmm2
  MULF xmm3,-1.0
  SETU 2,xmm3
  ; szczeka mowi, gdy pisze sie tekst
  vmovss xmm0,[S]
  MULF xmm0,17.0
  call ssin
  vandps xmm0,xmm0,dqword [absm]
  MULF xmm0,0.10
  vmovss xmm1,[S]
  MULF xmm1,0.25
  vroundss xmm2,xmm1,xmm1,1
  vsubss xmm1,xmm1,xmm2
  F xmm2,0.45
  vcomiss xmm1,xmm2
  jb @f
  vxorps xmm0,xmm0,xmm0
 @@:
  SETU 5,xmm0
  vmovss xmm0,[S]
  MULF xmm0,-1.1
  ADDF xmm0,1.5
  SETU 6,xmm0
  mov rax,sh_face
  call parfor
  leave
  ret

; SDF: ymm0..2 = x,y,z -> ymm0; niszczy ymm3-9
sdf_head:
  vandps ymm0,ymm0,[absm]
  ; czerep
  vmulps ymm3,ymm0,[c112]
  vsubps ymm4,ymm1,[c028]
  vmulps ymm5,ymm2,[c086]
  vmulps ymm3,ymm3,ymm3
  vmulps ymm4,ymm4,ymm4
  vmulps ymm5,ymm5,ymm5
  vaddps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,ymm5
  vsqrtps ymm3,ymm3
  vsubps ymm3,ymm3,[c086]
  vmulps ymm3,ymm3,[c09]
  ; szczeka: zaokraglone pudlo, zwezone ku dolowi
  vaddps ymm4,ymm1,[c062]
  vaddps ymm4,ymm4,[U5]      ; y wzgledem szczeki
  vmulps ymm5,ymm4,[c025]
  vaddps ymm5,ymm5,[c03]
  vsubps ymm5,ymm0,ymm5
  vmaxps ymm5,ymm5,[c0]
  vandps ymm6,ymm4,[absm]
  vsubps ymm6,ymm6,[c036]
  vmaxps ymm6,ymm6,[c0]
  vaddps ymm7,ymm2,[c036]
  vandps ymm7,ymm7,[absm]
  vsubps ymm7,ymm7,[c036]
  vmaxps ymm7,ymm7,[c0]
  vmulps ymm5,ymm5,ymm5
  vmulps ymm6,ymm6,ymm6
  vmulps ymm7,ymm7,ymm7
  vaddps ymm5,ymm5,ymm6
  vaddps ymm5,ymm5,ymm7
  vsqrtps ymm5,ymm5
  vsubps ymm5,ymm5,[c015]
  ; smin k=.22
  vsubps ymm6,ymm3,ymm5
  vandps ymm6,ymm6,[absm]
  vmovaps ymm7,[c022]
  vsubps ymm6,ymm7,ymm6
  vmaxps ymm6,ymm6,[c0]
  vmulps ymm6,ymm6,ymm6
  vmulps ymm6,ymm6,[c114]
  vminps ymm3,ymm3,ymm5
  vsubps ymm3,ymm3,ymm6
  ; kosc policzkowa
  vsubps ymm4,ymm0,[c05]
  vaddps ymm5,ymm1,[c025]
  vaddps ymm6,ymm2,[c062]
  vmulps ymm4,ymm4,ymm4
  vmulps ymm5,ymm5,ymm5
  vmulps ymm5,ymm5,[c3]
  vmulps ymm6,ymm6,ymm6
  vaddps ymm4,ymm4,ymm5
  vaddps ymm4,ymm4,ymm6
  vsqrtps ymm4,ymm4
  vsubps ymm4,ymm4,[c015]
  vmulps ymm4,ymm4,[c06]
  vsubps ymm6,ymm3,ymm4
  vandps ymm6,ymm6,[absm]
  vmovaps ymm7,[c022]
  vsubps ymm6,ymm7,ymm6
  vmaxps ymm6,ymm6,[c0]
  vmulps ymm6,ymm6,ymm6
  vmulps ymm6,ymm6,[c114]
  vminps ymm3,ymm3,ymm4
  vsubps ymm3,ymm3,ymm6
  ; oczodoly (gladkie odejmowanie, k=.08)
  vsubps ymm4,ymm0,[c034]
  vsubps ymm5,ymm1,[c002]
  vaddps ymm6,ymm2,[c09]
  vmulps ymm4,ymm4,ymm4
  vmulps ymm5,ymm5,ymm5
  vmulps ymm5,ymm5,[c14]
  vmulps ymm6,ymm6,ymm6
  vaddps ymm4,ymm4,ymm5
  vaddps ymm4,ymm4,ymm6
  vsqrtps ymm4,ymm4
  vmovaps ymm5,[c025]
  vsubps ymm4,ymm5,ymm4      ; -d kuli
  vsubps ymm6,ymm3,ymm4
  vandps ymm6,ymm6,[absm]
  vmovaps ymm7,[c008]
  vsubps ymm6,ymm7,ymm6
  vmaxps ymm6,ymm6,[c0]
  vmulps ymm6,ymm6,ymm6
  vmulps ymm6,ymm6,[c312]
  vmaxps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,ymm6
  ; nos: trojkatny otwor
  vaddps ymm4,ymm1,[c03]     ; y+.3
  vmulps ymm5,ymm4,[c05]
  vaddps ymm5,ymm5,ymm0      ; |x| + .5y
  vsubps ymm5,ymm5,[c005]
  vmovaps ymm6,[cm01]
  vsubps ymm6,ymm6,ymm4      ; -.1-y'
  vmaxps ymm5,ymm5,ymm6
  vmulps ymm5,ymm5,[cm09]    ; wnetrze dodatnie
  vaddps ymm7,ymm3,[c015]
  vminps ymm5,ymm5,ymm7
  vmaxps ymm3,ymm3,ymm5
  ; zeby: szczelina pozioma + pionowe rowki
  vaddps ymm4,ymm1,[c066]
  vandps ymm4,ymm4,[absm]
  vmovaps ymm5,[U5]
  vmulps ymm5,ymm5,[c05]
  vaddps ymm5,ymm5,[c0015]
  vsubps ymm5,ymm5,ymm4
  vaddps ymm6,ymm3,[c015]
  vminps ymm5,ymm5,ymm6
  vsubps ymm8,ymm0,[c036]
  vmulps ymm8,ymm8,[cm1]
  vminps ymm5,ymm5,ymm8
  vmaxps ymm3,ymm3,ymm5
  vmulps ymm5,ymm0,[c8]
  vroundps ymm6,ymm5,0
  vsubps ymm5,ymm5,ymm6
  vandps ymm5,ymm5,[absm]
  vmulps ymm5,ymm5,[c0125]
  vmovaps ymm6,[c0012]
  vsubps ymm5,ymm6,ymm5
  vmovaps ymm6,[c015]
  vsubps ymm6,ymm6,ymm4
  vminps ymm5,ymm5,ymm6
  vminps ymm5,ymm5,ymm8
  vaddps ymm6,ymm3,[c004]
  vminps ymm5,ymm5,ymm6
  vmaxps ymm3,ymm3,ymm5
  ; laczenia plyt: czolo i srodek
  vsubps ymm5,ymm1,[c06]
  vandps ymm5,ymm5,[absm]
  vminps ymm5,ymm5,ymm0
  vmovaps ymm6,[c0012]
  vsubps ymm5,ymm6,ymm5
  vaddps ymm6,ymm3,[c003]
  vminps ymm5,ymm5,ymm6
  vsubps ymm6,ymm1,[c028]    ; tylko nad oczami
  vminps ymm5,ymm5,ymm6
  vmaxps ymm3,ymm3,ymm5
  ; dyski na skroniach
  vmulps ymm4,ymm1,ymm1
  vmulps ymm5,ymm2,ymm2
  vaddps ymm4,ymm4,ymm5
  vsqrtps ymm4,ymm4
  vsubps ymm5,ymm4,[c028]
  vsubps ymm6,ymm0,[c086]
  vandps ymm6,ymm6,[absm]
  vsubps ymm6,ymm6,[c01]
  vmaxps ymm5,ymm5,ymm6
  vminps ymm3,ymm3,ymm5
  ; galki oczne
  vsubps ymm4,ymm0,[c034]
  vsubps ymm5,ymm1,[c002]
  vaddps ymm6,ymm2,[c066]
  vmulps ymm4,ymm4,ymm4
  vmulps ymm5,ymm5,ymm5
  vmulps ymm6,ymm6,ymm6
  vaddps ymm4,ymm4,ymm5
  vaddps ymm4,ymm4,ymm6
  vsqrtps ymm4,ymm4
  vsubps ymm4,ymm4,[c0125]
  vminps ymm0,ymm3,ymm4
  ret

sh_face:
  SHADER
  ; kierunek promienia
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vmovaps [L15],ymm2         ; r2 ekranu
  vaddps ymm2,ymm2,[c4]
  vsqrtps ymm2,ymm2
  vmovaps ymm3,[c1]
  vdivps ymm3,ymm3,ymm2
  vmulps ymm0,ymm0,ymm3
  vmulps ymm1,ymm1,ymm3
  vmulps ymm2,ymm3,[c2]
  ; obrot yaw: x' = x c + z s ; z' = z c - x s
  vmulps ymm4,ymm0,[U4]
  vmulps ymm5,ymm2,[U3]
  vaddps ymm4,ymm4,ymm5
  vmulps ymm5,ymm2,[U4]
  vmulps ymm6,ymm0,[U3]
  vsubps ymm5,ymm5,ymm6
  vmovaps [L2],ymm4
  vmovaps [L3],ymm1
  vmovaps [L4],ymm5
  vmovaps ymm15,[c14]        ; t
  mov ecx,64
 .march:
  vmulps ymm0,ymm15,[L2]
  vaddps ymm0,ymm0,[U0]
  vmulps ymm1,ymm15,[L3]
  vaddps ymm1,ymm1,[U1]
  vmulps ymm2,ymm15,[L4]
  vaddps ymm2,ymm2,[U2]
  call sdf_head
  vmulps ymm3,ymm0,[c09]
  vaddps ymm15,ymm15,ymm3
  vcmpgtps ymm3,ymm0,[ceps3]
  vcmpltps ymm4,ymm15,[c55]
  vtestps ymm3,ymm4
  jz .done
  dec ecx
  jnz .march
 .done:
  vcmpltps ymm3,ymm15,[c55]
  vmovaps [L5],ymm3          ; trafienie
  vmulps ymm0,ymm15,[L2]
  vaddps ymm0,ymm0,[U0]
  vmulps ymm1,ymm15,[L3]
  vaddps ymm1,ymm1,[U1]
  vmulps ymm2,ymm15,[L4]
  vaddps ymm2,ymm2,[U2]
  vmovaps [L6],ymm0
  vmovaps [L7],ymm1
  vmovaps [L8],ymm2
  ; normalna - czworoscian
  vxorps ymm10,ymm10,ymm10
  vxorps ymm11,ymm11,ymm11
  vxorps ymm12,ymm12,ymm12
  vmovaps ymm13,[cne]
 irps q, 1 2 3 4
 {
  vmovaps ymm0,[L6]
  vmovaps ymm1,[L7]
  vmovaps ymm2,[L8]
  if q = 1 | q = 4
   vaddps ymm0,ymm0,ymm13
  else
   vsubps ymm0,ymm0,ymm13
  end if
  if q = 3 | q = 4
   vaddps ymm1,ymm1,ymm13
  else
   vsubps ymm1,ymm1,ymm13
  end if
  if q = 2 | q = 4
   vaddps ymm2,ymm2,ymm13
  else
   vsubps ymm2,ymm2,ymm13
  end if
  call sdf_head
  if q = 1 | q = 4
   vaddps ymm10,ymm10,ymm0
  else
   vsubps ymm10,ymm10,ymm0
  end if
  if q = 3 | q = 4
   vaddps ymm11,ymm11,ymm0
  else
   vsubps ymm11,ymm11,ymm0
  end if
  if q = 2 | q = 4
   vaddps ymm12,ymm12,ymm0
  else
   vsubps ymm12,ymm12,ymm0
  end if
 }
  vmulps ymm3,ymm10,ymm10
  vmulps ymm4,ymm11,ymm11
  vaddps ymm3,ymm3,ymm4
  vmulps ymm4,ymm12,ymm12
  vaddps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,[ceps]
  vsqrtps ymm3,ymm3
  vdivps ymm10,ymm10,ymm3
  vdivps ymm11,ymm11,ymm3
  vdivps ymm12,ymm12,ymm3
  ; okluzja: SDF(p+n*.15)/.15
  vmulps ymm0,ymm10,[c015]
  vaddps ymm0,ymm0,[L6]
  vmulps ymm1,ymm11,[c015]
  vaddps ymm1,ymm1,[L7]
  vmulps ymm2,ymm12,[c015]
  vaddps ymm2,ymm2,[L8]
  call sdf_head
  vmulps ymm0,ymm0,[c7]
  CLAMP01 ymm0
  vmulps ymm0,ymm0,ymm0
  vmovaps [L11],ymm0
  ; swiatlo glowne L=(-.55,.6,-.58)
  vmulps ymm3,ymm11,[c06]
  vmulps ymm4,ymm10,[c055]
  vsubps ymm3,ymm3,ymm4
  vmulps ymm4,ymm12,[c058]
  vsubps ymm3,ymm3,ymm4
  vmaxps ymm3,ymm3,[c0]
  vmovaps [L9],ymm3          ; diff
  ; rd.n
  vmulps ymm4,ymm10,[L2]
  vmulps ymm5,ymm11,[L3]
  vaddps ymm4,ymm4,ymm5
  vmulps ymm5,ymm12,[L4]
  vaddps ymm4,ymm4,ymm5
  vaddps ymm5,ymm4,[c1]
  CLAMP01 ymm5
  vmulps ymm6,ymm5,ymm5
  vmulps ymm5,ymm5,ymm6
  vmovaps [L10],ymm5         ; fresnel
  ; odbicie . L
  vaddps ymm4,ymm4,ymm4
  vmulps ymm5,ymm10,ymm4
  vmovaps ymm6,[L2]
  vsubps ymm5,ymm6,ymm5
  vmulps ymm6,ymm11,ymm4
  vmovaps ymm7,[L3]
  vsubps ymm6,ymm7,ymm6
  vmulps ymm7,ymm12,ymm4
  vmovaps ymm8,[L4]
  vsubps ymm7,ymm8,ymm7
  vmulps ymm8,ymm6,[c06]
  vmulps ymm5,ymm5,[c055]
  vsubps ymm8,ymm8,ymm5
  vmulps ymm7,ymm7,[c058]
  vsubps ymm8,ymm8,ymm7
  vmaxps ymm8,ymm8,[c0]
  vmulps ymm8,ymm8,ymm8
  vmulps ymm8,ymm8,ymm8
  vmulps ymm8,ymm8,ymm8
  vmulps ymm8,ymm8,ymm8      ; ^16
  vmulps ymm8,ymm8,[c07]
  ; metal
  vmovaps ymm3,[L9]
  vmulps ymm3,ymm3,[c03]
  vaddps ymm3,ymm3,[c002]
  vaddps ymm3,ymm3,ymm8
  vmulps ymm3,ymm3,[L11]
  vmovaps ymm5,[L10]
  vmulps ymm5,ymm5,[L11]
  vmulps ymm0,ymm3,[c09]
  vaddps ymm0,ymm0,ymm5
  vmulps ymm1,ymm3,[c096]
  vmulps ymm4,ymm5,[c015]
  vaddps ymm1,ymm1,ymm4
  vmulps ymm2,ymm3,[c1]
  vaddps ymm2,ymm2,ymm4
  ; czerwone swiatlo z dolu
  vmulps ymm4,ymm11,[cm03]
  vmaxps ymm4,ymm4,[c0]
  vaddps ymm0,ymm0,ymm4
  ; galka oczna?
  vmovaps ymm3,[L6]
  vandps ymm3,ymm3,[absm]
  vsubps ymm3,ymm3,[c034]
  vmovaps ymm4,[L7]
  vsubps ymm4,ymm4,[c002]
  vmovaps ymm5,[L8]
  vaddps ymm5,ymm5,[c066]
  vmulps ymm3,ymm3,ymm3
  vmulps ymm4,ymm4,ymm4
  vmulps ymm5,ymm5,ymm5
  vaddps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,ymm5
  vcmpltps ymm3,ymm3,[c0018]
  vblendvps ymm0,ymm0,[c1],ymm3
  vblendvps ymm1,ymm1,[c04],ymm3
  vblendvps ymm2,ymm2,[c015],ymm3
  ; --- tlo: pierscienie i promienie ---
  vmovaps ymm6,[L15]
  vsqrtps ymm7,ymm6
  vmulps ymm8,ymm7,[c4]
  vsubps ymm8,ymm8,[vS]
  SINT ymm8,ymm9
  vmulps ymm8,ymm8,ymm8
  vmulps ymm8,ymm8,ymm8
  vmulps ymm8,ymm8,ymm8
  vmovaps ymm9,[vB]
  vaddps ymm9,ymm9,[c04]
  vmulps ymm8,ymm8,ymm9
  vmulps ymm8,ymm8,[c025]
  vmovaps ymm9,[c2]
  vsubps ymm9,ymm9,ymm7
  vmaxps ymm9,ymm9,[c0]
  vmulps ymm9,ymm9,[c008]
  vaddps ymm8,ymm8,ymm9
  vmulps ymm9,ymm8,[c015]
  vmulps ymm10,ymm8,[c025]
  ; odslanianie od gory
  vmovaps ymm11,[L1]
  vsubps ymm11,ymm11,[U6]    ; >0 odsloniete
  vcmpgtps ymm12,ymm11,[c0]
  vandps ymm12,ymm12,[L5]
  vblendvps ymm0,ymm8,ymm0,ymm12
  vblendvps ymm1,ymm9,ymm1,ymm12
  vblendvps ymm2,ymm10,ymm2,ymm12
  vandps ymm11,ymm11,[absm]
  vmulps ymm11,ymm11,[cm50]
  vaddps ymm11,ymm11,[c1]
  vmaxps ymm11,ymm11,[c0]
  vaddps ymm0,ymm0,ymm11
  vmulps ymm11,ymm11,[c03]
  vaddps ymm1,ymm1,ymm11
  ; --- poswiata oczu: odleglosc promienia od punktu ---
 irps sg, 1 2
 {
  if sg = 1
   vmovaps ymm3,[c034]
  else
   vmovaps ymm3,[cm034]
  end if
  vsubps ymm3,ymm3,[U0]
  vmovaps ymm4,[c002]
  vsubps ymm4,ymm4,[U1]
  vmovaps ymm5,[cm075]
  vsubps ymm5,ymm5,[U2]
  vmulps ymm6,ymm3,[L2]
  vmulps ymm7,ymm4,[L3]
  vaddps ymm6,ymm6,ymm7
  vmulps ymm7,ymm5,[L4]
  vaddps ymm6,ymm6,ymm7
  vmulps ymm3,ymm3,ymm3
  vmulps ymm4,ymm4,ymm4
  vmulps ymm5,ymm5,ymm5
  vaddps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,ymm5
  vmulps ymm6,ymm6,ymm6
  vsubps ymm3,ymm3,ymm6      ; d^2
  vaddps ymm3,ymm3,[c001]
  vmovaps ymm4,[c0012]
  vdivps ymm4,ymm4,ymm3
  vmovaps ymm5,[vB]
  vmulps ymm5,ymm5,[c05]
  vaddps ymm5,ymm5,[c06]
  vmulps ymm4,ymm4,ymm5
  vaddps ymm0,ymm0,ymm4
  vmulps ymm4,ymm4,[c015]
  vaddps ymm1,ymm1,ymm4
 }
  ENDSHADER

; ============ 6: POZDROWIENIA - copper bars, tesserakt ======
scene_greets:
  push rbp
  mov rbp,rsp
  mov rax,sh_copper
  call parfor
  ; --- tesserakt ---
  vmovss xmm0,[S]
  MULF xmm0,0.9
  call ssin
  vmovss [sa],xmm0
  vmovss [co],xmm1
  vmovss xmm0,[S]
  MULF xmm0,0.63
  call ssin
  vmovss [sb],xmm0
  vmovss [cb],xmm1
  xor ebx,ebx
 .v:
  irps n, 0 1 2 3
  {
   mov eax,ebx
   shr eax,n
   and eax,1
   lea eax,[rax*2-1]
   vcvtsi2ss xmm#n,xmm#n,eax
  }
  ; obroty: xw (a), yz (b), xz (b)
  vmulss xmm4,xmm0,[co]
  vmulss xmm5,xmm3,[sa]
  vsubss xmm6,xmm4,xmm5
  vmulss xmm4,xmm0,[sa]
  vmulss xmm5,xmm3,[co]
  vaddss xmm3,xmm4,xmm5
  vmovaps xmm0,xmm6
  vmulss xmm4,xmm1,[cb]
  vmulss xmm5,xmm2,[sb]
  vsubss xmm6,xmm4,xmm5
  vmulss xmm4,xmm1,[sb]
  vmulss xmm5,xmm2,[cb]
  vaddss xmm2,xmm4,xmm5
  vmovaps xmm1,xmm6
  vmulss xmm4,xmm0,[cb]
  vmulss xmm5,xmm2,[sb]
  vsubss xmm6,xmm4,xmm5
  vmulss xmm4,xmm0,[sb]
  vmulss xmm5,xmm2,[cb]
  vaddss xmm2,xmm4,xmm5
  vmovaps xmm0,xmm6
  ; rzut 4D->3D->2D
  F xmm4,3.0
  vsubss xmm4,xmm4,xmm3
  F xmm5,1.0
  vdivss xmm4,xmm5,xmm4
  vmulss xmm0,xmm0,xmm4
  vmulss xmm1,xmm1,xmm4
  vmulss xmm2,xmm2,xmm4
  ADDF xmm2,3.0
  vmovss xmm4,[Beat]
  MULF xmm4,90.0
  ADDF xmm4,620.0
  vdivss xmm4,xmm4,xmm2
  vmulss xmm0,xmm0,xmm4
  ADDF xmm0,480.0
  vmulss xmm1,xmm1,xmm4
  ADDF xmm1,240.0
  mov ecx,ebx
  shl ecx,4
  vmovss [nodes+rcx],xmm0
  vmovss [nodes+rcx+4],xmm1
  F xmm2,15.0
  mov eax,0FF6030h
  call blob
  inc ebx
  cmp ebx,16
  jb .v
  xor ebx,ebx
 .e:
  mov r14d,1
 .b:
  test ebx,r14d
  jnz .nb
  mov ecx,ebx
  shl ecx,4
  lea edx,[rbx+r14]
  shl edx,4
  vmovss xmm8,[nodes+rcx]
  vmovss xmm9,[nodes+rcx+4]
  vmovss xmm10,[nodes+rdx]
  vmovss xmm11,[nodes+rdx+4]
  mov r12d,2
 .thick:
  vmovaps xmm0,xmm8
  vmovaps xmm1,xmm9
  vmovaps xmm2,xmm10
  vmovaps xmm3,xmm11
  mov eax,050C0FFh
  cmp r14d,8
  jne @f
  mov eax,0FF4020h
 @@:
  call line
  ADDF xmm9,1.0
  ADDF xmm11,1.0
  dec r12d
  jnz .thick
 .nb:
  shl r14d,1
  cmp r14d,16
  jb .b
  inc ebx
  cmp ebx,16
  jb .e
  ; --- scroller sinusoidalny ---
  vcvtsi2ss xmm0,xmm0,dword [scrollSz]
  ADDF xmm0,960.0
  MULF xmm0,0.0645
  vmulss xmm0,xmm0,[S]
  vcvttss2si r15d,xmm0
  sub r15d,W
  xor ebx,ebx
 .col:
  lea esi,[r15+rbx]
  cmp esi,[scrollSz]
  jae .nc
  vcvtsi2ss xmm0,xmm0,ebx
  MULF xmm0,0.0075
  vmovss xmm1,[S]
  MULF xmm1,2.4
  vaddss xmm0,xmm0,xmm1
  call ssin
  vmovaps xmm8,xmm0
  MULF xmm0,32.0
  ADDF xmm0,412.0
  vcvttss2si edi,xmm0
  ; kolor kolumny: cyjan <-> czerwien
  MULF xmm8,0.5
  ADDF xmm8,0.5
  MULF xmm8,240.0
  vcvttss2si eax,xmm8
  mov ecx,255
  sub ecx,eax
  mov edx,eax
  shr edx,1
  add edx,80
  shl ecx,16                 ; R
  shl edx,8
  or ecx,edx
  or ecx,eax
  vmovd xmm7,ecx
  vpmovzxbw xmm7,xmm7
  vpsllw xmm7,xmm7,8
  imul edi,edi,W
  add edi,ebx
  shl edi,2
  add rdi,[buf]
  movsxd rsi,esi
  shl rsi,2
  add rsi,[sbits]
  mov ecx,SCRH
 .r:
  mov eax,[rsi]
  and eax,0FFFFFFh
  jz @f
  vmovd xmm0,eax
  vpmovzxbw xmm0,xmm0
  vpmulhuw xmm0,xmm0,xmm7
  vpackuswb xmm0,xmm0,xmm0
  vmovd xmm1,[rdi]
  vpaddusb xmm0,xmm0,xmm1
  vmovd [rdi],xmm0
 @@:
  add rsi,SCRW*4
  add rdi,W*4
  dec ecx
  jnz .r
 .nc:
  inc ebx
  cmp ebx,W
  jb .col
  leave
  ret

sh_copper:
  ENTERF 640
  mov r14d,ecx
  imul eax,ecx,W*4
  mov r12,[buf]
  add r12,rax
  vcvtsi2ss xmm0,xmm0,ecx
  vsubss xmm0,xmm0,dword [c2695]
  vmulss xmm10,xmm0,dword [cmk]   ; v
  vxorps xmm11,xmm11,xmm11   ; r
  vxorps xmm12,xmm12,xmm12   ; g
  vxorps xmm13,xmm13,xmm13   ; b
  xor ebx,ebx
 .bar:
  vcvtsi2ss xmm8,xmm8,ebx
  vmovaps xmm0,xmm8
  MULF xmm0,0.42
  vmovss xmm1,[S]
  MULF xmm1,1.5
  vaddss xmm0,xmm0,xmm1
  call ssin
  MULF xmm0,0.72
  vsubss xmm0,xmm10,xmm0
  vandps xmm0,xmm0,dqword [absm]
  MULF xmm0,-15.0
  ADDF xmm0,1.0
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  MULF xmm0,0.45
  vmovaps xmm1,xmm8
  MULF xmm1,0.125
  vmulss xmm2,xmm0,xmm1
  vaddss xmm13,xmm13,xmm2
  F xmm3,1.0
  vsubss xmm3,xmm3,xmm1
  vmulss xmm2,xmm0,xmm3
  vaddss xmm11,xmm11,xmm2
  vmulss xmm2,xmm2,xmm1
  vaddss xmm12,xmm12,xmm2
  inc ebx
  cmp ebx,9
  jb .bar
  vbroadcastss ymm11,xmm11
  vbroadcastss ymm12,xmm12
  vbroadcastss ymm13,xmm13
  xor r13d,r13d
 .px:
  ; gwiazdy: trzy predkosci, zaleznie od wiersza
  mov eax,r14d
  mov edx,17
  call hash32
  and eax,3
  inc eax
  vcvtsi2ss xmm0,xmm0,eax
  vmulss xmm0,xmm0,[S]
  MULF xmm0,60.0
  vcvttss2si eax,xmm0
  add eax,r13d
  vmovd xmm0,eax
  vpbroadcastd ymm0,xmm0
  vpaddd ymm0,ymm0,[iota]
  vmovd xmm1,r14d
  vpbroadcastd ymm1,xmm1
  HASH ymm2,ymm0,ymm1,ymm3
  vsubps ymm2,ymm2,[cstar]
  vmulps ymm2,ymm2,[c512]
  CLAMP01 ymm2
  vaddps ymm0,ymm2,ymm11
  vaddps ymm1,ymm2,ymm12
  vaddps ymm2,ymm2,ymm13
  ENDSHADER
