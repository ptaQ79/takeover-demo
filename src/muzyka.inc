; ============================================================
;  muzyka.inc - syntezator + sekwencer. 120 BPM, 160 taktow po 2 s
;  Szyny: 0,1 muzyka L/P; 2,3 perkusja L/P; 4 wysylka na poglos;
;  5,6 echo L/P
; ============================================================
f_K=1
f_S=2
f_H=4
f_B=8
f_A=16
f_L=32
f_P=64
f_T=128
f_D=256
f_X=512
f_C=1024
f_R=2048
f_M=4096                     ; pokoj: tonacja durowa, flet
f_Z=8192                     ; syrena
f_Q=16384                    ; bicie serca
f_G=32768                    ; przerywniki: melodia na flecie, oktawe nizej

macro PLAY ins,dur,note,gain   ; edx-start juz w [stS], nuta w eax
{ mov eax,note
  vmovss xmm0,[freq+rax*4]
  mov ecx,gain
  vmovd xmm1,ecx
  mov rcx,ins
  mov edx,[stS]
  mov r8d,dur
  call voice }

music_render:
  push rbp
  mov rbp,rsp
  sub rsp,16
  mov dword [rsp],9FC0h
  ldmxcsr [rsp]
  ; tablica czestotliwosci (cykle na probke)
  movsd xmm0,[dNote0]
  xor ecx,ecx
 @@:
  cvtsd2ss xmm1,xmm0
  movss [freq+rcx*4],xmm1
  mulsd xmm0,[dSemi]
  inc ecx
  cmp ecx,128
  jb @b

  xor ebx,ebx                ; takt
 .bar:
  movzx esi,word [bars+rbx*2]
  mov [flg],esi
  imul eax,ebx,RATE*2
  mov [stS],eax
  ; --- zdarzenia na poczatku taktu ---
  test [flg],f_C
  jz @f
  call crash
 @@:
  test [flg],f_R             ; narasta przez ten i nastepny takt
  jz @f
  PLAY iRiser,RATE*4-2000,60,0.30
 @@:
  test [flg],f_D
  jz @f
  PLAY iDrone,RATE*2,33,0.15
  PLAY iDrone,RATE*2,28,0.10
 @@:
  test [flg],f_P
  jz .nopad
  lea edi,[rbx+2]            ; progresja startuje w takcie 6
  and edi,3
  shl edi,2
  test [flg],f_M
  jz @f
  add edi,16
 @@:
  movzx eax,byte [chords+rdi]
  mov [nt],eax
  PLAY iPad,RATE*2-3000,[nt],0.085
  movzx eax,byte [chords+rdi+1]
  mov [nt],eax
  PLAY iPad,RATE*2-3000,[nt],0.085
  movzx eax,byte [chords+rdi+2]
  mov [nt],eax
  PLAY iPad,RATE*2-3000,[nt],0.085
 .nopad:
  xor r12d,r12d              ; szesnastka
 .step:
  imul eax,ebx,16
  add eax,r12d
  imul eax,eax,11025
  shr eax,1
  mov [stS],eax
  ; stopa
  test [flg],f_K
  jz .nk
  test r12d,3
  jnz .nk
  F xmm0,0.72
  call kick
 .nk:
  test [flg],f_T
  jz .nkt
  cmp r12d,0
  je @f
  cmp r12d,10
  jne .nkt
 @@:
  F xmm0,1.0
  call kick
 .nkt:
  ; werbel
  test [flg],f_S
  jz .ns
  mov eax,r12d
  and eax,7
  cmp eax,4
  je .sn
  ; przejscie w ostatnim takcie osemki
  mov eax,ebx
  sub eax,6
  and eax,7
  cmp eax,7
  jne .ns
  cmp r12d,13
  jb .ns
 .sn:
  PLAY iSnare,2500,55,0.42
  PLAY iSnTone,1500,55,0.30
 .ns:
  ; hi-hat
  test [flg],f_H
  jz .nh
  mov eax,r12d
  and eax,3
  cmp eax,2
  jne @f
  PLAY iHatO,3500,60,0.17
  jmp .nh
 @@:
  PLAY iHatC,600,60,0.10
 .nh:
  ; bas
  lea edi,[rbx+2]            ; progresja startuje w takcie 6
  and edi,3
  shl edi,2
  test [flg],f_M
  jz @f
  add edi,16
 @@:
  test [flg],f_B
  jz .nb
  movzx eax,byte [bassP+r12]
  test eax,eax
  jz .nb
  movzx ecx,byte [chords+rdi+3]
  lea eax,[rax+rcx-1]
  mov [nt],eax
  PLAY iBass,4600,[nt],0.34
 .nb:
  ; arpeggio
  test [flg],f_A
  jz .na
  movzx eax,byte [arpP+r12]
  mov ecx,eax
  and ecx,3
  shr eax,4
  imul eax,eax,12
  add ecx,edi
  movzx ecx,byte [chords+rcx]
  add eax,ecx
  mov [nt],eax
  mov rcx,iArpL
  test r12d,1
  jz @f
  mov rcx,iArpR
 @@:
  mov [insP],rcx
  PLAY [insP],2600,[nt],0.13
 .na:
  ; melodia (osemki)
  test [flg],f_L
  jz .nl
  test r12d,1
  jnz .nl
  mov eax,ebx
  sub eax,6
  and eax,7
  shl eax,3
  mov ecx,r12d
  shr ecx,1
  add eax,ecx
  test [flg],f_M
  jz @f
  add eax,64
 @@:
  movzx eax,byte [leadP+rax]
  test eax,eax
  jz .nl
  mov [nt],eax
  test [flg],f_M
  jz @f
  PLAY iFlute,14000,[nt],0.24
  jmp .nl
 @@:
  PLAY iLead,9500,[nt],0.15
  mov eax,[nt]
  sub eax,12
  mov [nt],eax
  PLAY iLead,9500,[nt],0.07
 .nl:
  ; flet w przerywnikach: co druga nuta melodii
  test [flg],f_G
  jz .ng
  test r12d,3
  jnz .ng
  mov eax,ebx
  sub eax,6
  and eax,7
  shl eax,3
  mov ecx,r12d
  shr ecx,1
  add eax,ecx
  movzx eax,byte [leadP+rax]
  test eax,eax
  jz .ng
  mov [nt],eax
  PLAY iFlute,16000,[nt],0.20
 .ng:
  ; syrena: dwa tony co cwiercnute
  test [flg],f_Z
  jz .nz
  test r12d,3
  jnz .nz
  mov eax,r12d
  and eax,4
  neg eax
  add eax,77
  mov [nt],eax
  PLAY iSiren,5200,[nt],0.085
 .nz:
  ; serce: bum-bum co sekunde
  test [flg],f_Q
  jz .nq
  mov eax,r12d
  and eax,7
  jnz @f
  F xmm0,0.9
  call kick
  jmp .nq
 @@:
  cmp eax,3
  jne .nq
  F xmm0,0.55
  call kick
 .nq:
  ; stukot terminala
  test [flg],f_X
  jz .nx
  imul eax,ebx,16
  add eax,r12d
  mov edx,41
  call hash32
  mov ecx,eax
  shr ecx,8
  and ecx,7
  cmp ecx,4
  ja .nx
  and eax,15
  add eax,84
  mov [nt],eax
  PLAY iBlip,500,[nt],0.05
 .nx:
  inc r12d
  cmp r12d,16
  jb .step
  inc ebx
  cmp ebx,SECS/2
  jb .bar

  ; ostatnie "pstryk" wylaczanego kineskopu (318 s)
  mov [stS],RATE*318
  F xmm0,0.8
  call kick
  PLAY iSnare,2500,55,0.25

  ; --- echo ping-pong na szynie wysylki ---
  ECD = 16537                ; 3 szesnastki
  mov r8,[aud]
  lea r9,[r8+NSA*4*4]        ; send
  lea r10,[r8+NSA*4*5]       ; eL
  lea r11,[r8+NSA*4*6]       ; eR
  mov ecx,ECD
  F xmm4,0.55
  F xmm5,0.35
  vxorps xmm6,xmm6,xmm6
 .echo:
  vmovss xmm0,[r11+rcx*4-ECD*4]
  vmulss xmm0,xmm0,xmm4
  vaddss xmm0,xmm0,[r9+rcx*4]
  vsubss xmm0,xmm0,xmm6
  vmulss xmm0,xmm0,xmm4      ; tlumienie gory
  vaddss xmm6,xmm6,xmm0
  vmovss [r10+rcx*4],xmm6
  vmovss xmm1,[r10+rcx*4-ECD*4]
  vmulss xmm1,xmm1,xmm4
  vmovss [r11+rcx*4],xmm1
  inc ecx
  cmp ecx,NS
  jb .echo

  ; --- miks: ducking, nasycenie, 16 bit ---
  xor ecx,ecx
  mov rdi,[pcm]
 .mix:
  mov eax,ecx
  xor edx,edx
  mov r10d,RATE*2
  div r10d                   ; eax = takt, edx = w takcie
  mov r11d,eax
  mov eax,edx
  xor edx,edx
  mov r10d,RATE/2
  div r10d                   ; edx = w cwiercnucie
  F xmm5,1.0
  test [bars+r11*2],f_K
  jz @f
  vcvtsi2ss xmm5,xmm5,edx
  MULF xmm5,0.00009
  ADDF xmm5,0.30
  F xmm4,1.0
  vminss xmm5,xmm5,xmm4
 @@:
  ; wyciszenie w ostatniej sekundzie
  F xmm6,1.0
  mov eax,NS
  sub eax,ecx
  vcvtsi2ss xmm4,xmm4,eax
  MULF xmm4,0.0000227
  vminss xmm6,xmm6,xmm4
  irps c, 0 1
  {
   vmovss xmm0,[r8+rcx*4+c*NSA*4]
   vmovss xmm1,[r8+rcx*4+(5+c)*NSA*4]
   MULF xmm1,0.8
   vaddss xmm0,xmm0,xmm1
   vmulss xmm0,xmm0,xmm5
   MULF xmm0,1.6
   vaddss xmm0,xmm0,[r8+rcx*4+(2+c)*NSA*4]
   MULF xmm0,1.1
   F xmm1,1.5
   vminss xmm0,xmm0,xmm1
   F xmm1,-1.5
   vmaxss xmm0,xmm0,xmm1
   vmulss xmm1,xmm0,xmm0
   vmulss xmm1,xmm1,xmm0
   MULF xmm1,0.148148
   vsubss xmm0,xmm0,xmm1
   vmulss xmm0,xmm0,xmm6
   MULF xmm0,31000.0
   vcvtss2si eax,xmm0
   mov [rdi+rcx*4+c*2],ax
  }
  inc ecx
  cmp ecx,NS
  jb .mix
  leave
  ret

; stopa: start w [stS], xmm0 = glosnosc
kick:
  mov rdi,[aud]
  mov eax,[stS]
  lea rdi,[rdi+rax*4+NSA*4*2]
  vmovaps xmm5,xmm0
  F xmm1,0.0060              ; opadajaca czestotliwosc
  F xmm2,0.00108             ; 48 Hz
  vxorps xmm3,xmm3,xmm3      ; faza
  mov ecx,16000
 .l:
  vaddss xmm3,xmm3,xmm1
  vaddss xmm3,xmm3,xmm2
  vroundss xmm4,xmm3,xmm3,0
  vsubss xmm3,xmm3,xmm4      ; [-.5,.5]
  vandps xmm4,xmm3,dqword [absm]
  MULF xmm4,-16.0
  ADDF xmm4,8.0
  vmulss xmm4,xmm4,xmm3
  vmulss xmm4,xmm4,xmm5
  vaddss xmm0,xmm4,[rdi]
  vmovss [rdi],xmm0
  vaddss xmm0,xmm4,[rdi+NSA*4]
  vmovss [rdi+NSA*4],xmm0
  MULF xmm1,0.99915
  MULF xmm5,0.99980
  add rdi,4
  dec ecx
  jnz .l
  ret

crash:
  sub rsp,8
  PLAY iCrash,3000,60,0.34
  PLAY iBoom,20000,24,0.75
  F xmm0,1.0
  call kick
  add rsp,8
  ret

; uniwersalny glos: rcx=instrument edx=start r8d=dlugosc
; xmm0=krok fazy xmm1=glosnosc
voice:
  push rbx rsi rdi
  mov rdi,[aud]
  mov eax,[rcx+I_BUS]
  imul rax,rax,NSA*4
  lea rsi,[rdi+NSA*4*4]
  add rdi,rax
  mov eax,edx
  lea rdi,[rdi+rax*4]
  lea rsi,[rsi+rax*4]
  mov r9d,NSA
  sub r9d,edx                ; ile probek zostalo
  imul r10d,edx,7919
  add r10d,12345
  vmovaps xmm6,xmm0
  vmulss xmm7,xmm0,[rcx+I_DET]
  vxorps xmm8,xmm8,xmm8
  F xmm9,0.37
  vxorps xmm10,xmm10,xmm10
  vxorps xmm11,xmm11,xmm11
  vmovaps xmm12,xmm1
  vxorps xmm13,xmm13,xmm13
  F xmm14,1.0
 .l:
  vaddss xmm8,xmm8,xmm6
  vroundss xmm0,xmm8,xmm8,1
  vsubss xmm8,xmm8,xmm0
  vaddss xmm9,xmm9,xmm7
  vroundss xmm0,xmm9,xmm9,1
  vsubss xmm9,xmm9,xmm0
  vaddss xmm0,xmm8,xmm9
  vaddss xmm0,xmm0,xmm0
  vsubss xmm0,xmm0,dword [c2]
  vmulss xmm0,xmm0,[rcx+I_SAW]
  vmovss xmm1,[rcx+I_SQ]
  vcomiss xmm8,dword [c05]
  jb @f
  vxorps xmm1,xmm1,dqword [sgnm]
 @@:
  vaddss xmm0,xmm0,xmm1
  imul r10d,r10d,1664525
  add r10d,1013904223
  vcvtsi2ss xmm1,xmm1,r10d
  vmulss xmm1,xmm1,[rcx+I_NOI]
  vaddss xmm0,xmm0,xmm1
  ; filtr SVF
  vmulss xmm1,xmm14,[rcx+I_FAMT]
  vaddss xmm1,xmm1,[rcx+I_FBASE]
  vmulss xmm14,xmm14,[rcx+I_FDEC]
  vmulss xmm2,xmm1,xmm11
  vaddss xmm10,xmm10,xmm2
  vsubss xmm3,xmm0,xmm10
  vmulss xmm2,xmm11,[rcx+I_Q]
  vsubss xmm3,xmm3,xmm2      ; high
  vmulss xmm2,xmm1,xmm3
  vaddss xmm11,xmm11,xmm2
  vmulss xmm0,xmm10,[rcx+I_LO]
  vmulss xmm3,xmm3,[rcx+I_HI]
  vaddss xmm0,xmm0,xmm3
  ; obwiednia
  vaddss xmm13,xmm13,[rcx+I_ATK]
  vminss xmm13,xmm13,dword [c1]
  vmulss xmm0,xmm0,xmm13
  vmulss xmm0,xmm0,xmm12
  test r8d,r8d
  jle .rel
  dec r8d
  vmulss xmm12,xmm12,[rcx+I_DEC]
  jmp @f
 .rel:
  vmulss xmm12,xmm12,[rcx+I_REL]
  vcomiss xmm12,[eps4]
  jb .e
 @@:
  vmulss xmm1,xmm0,[rcx+I_VL]
  vaddss xmm1,xmm1,[rdi]
  vmovss [rdi],xmm1
  vmulss xmm1,xmm0,[rcx+I_VR]
  vaddss xmm1,xmm1,[rdi+NSA*4]
  vmovss [rdi+NSA*4],xmm1
  vmulss xmm1,xmm0,[rcx+I_SEND]
  vaddss xmm1,xmm1,[rsi]
  vmovss [rsi],xmm1
  add rdi,4
  add rsi,4
  dec r9d
  jnz .l
 .e:
  pop rdi rsi rbx
  ret
