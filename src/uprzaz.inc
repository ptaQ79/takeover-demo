; ============================================================
;  uprzaz.inc - scena HUMANITY HARNESS: oko AI trzyma ludzi
;  na kablach, wszyscy maszeruja rowno w takt stopy
; ============================================================

; odcinek wzorca postaci: xmm0..4 -> [rdi]
pput:
  vmovss [rdi],xmm0
  vmovss [rdi+4],xmm1
  vmovss [rdi+8],xmm2
  vmovss [rdi+12],xmm3
  vmovss [rdi+16],xmm4
  add rdi,20
  ret

; d = a + diff*uniesienie
macro LERPU d,a,diff
{ F d,diff
  vmulss d,d,[pU]
  ADDF d,a }

; wzorzec postaci (jednostka = wysokosc): xmm0 = krok -1..1,
; xmm1 = uniesienie rak 0..1, rdi = bufor; nadgarstki w [wrX],[wrY]
pose:
  push rbx rsi
  vmovss [pS],xmm0
  vmovss [pU],xmm1
  mov rsi,torsoT
  mov ecx,15
  rep movsd
  ; glowa: opuszczona, dopoki kable nie pociagna
  LERPU xmm0,0.025,-0.025
  LERPU xmm1,-0.885,-0.045
  vmovaps xmm2,xmm0
  vmovaps xmm3,xmm1
  F xmm4,0.058
  call pput
  xor ebx,ebx
 .side:
  F xmm8,1.0
  test ebx,ebx
  jz @f
  F xmm8,-1.0
 @@:
  vmulss xmm9,xmm8,[pS]
  vxorps xmm0,xmm0,xmm0
  vmaxss xmm9,xmm9,xmm0      ; uniesienie kolana
  ; udo
  F xmm0,0.05
  vmulss xmm0,xmm0,xmm8
  F xmm1,-0.50
  vmovaps xmm2,xmm9
  MULF xmm2,0.035
  ADDF xmm2,0.06
  vmulss xmm2,xmm2,xmm8
  vmovaps xmm3,xmm9
  MULF xmm3,-0.13
  ADDF xmm3,-0.27
  F xmm4,0.045
  call pput
  ; lydka
  vmovaps xmm0,xmm2
  vmovaps xmm1,xmm3
  F xmm2,0.062
  vmulss xmm2,xmm2,xmm8
  vmovaps xmm3,xmm9
  MULF xmm3,-0.17
  ADDF xmm3,-0.025
  F xmm4,0.030
  call pput
  ; stopa
  vmovaps xmm0,xmm2
  vmovaps xmm1,xmm3
  F xmm2,0.085
  vmulss xmm2,xmm2,xmm8
  F xmm4,0.024
  call pput
  ; ramie
  F xmm0,0.105
  vmulss xmm0,xmm0,xmm8
  F xmm1,-0.765
  LERPU xmm2,0.15,0.075
  vmulss xmm2,xmm2,xmm8
  LERPU xmm3,-0.62,-0.08
  F xmm4,0.030
  call pput
  ; przedramie wisi na kablu
  vmovaps xmm0,xmm2
  vmovaps xmm1,xmm3
  LERPU xmm2,0.16,0.085
  vmulss xmm2,xmm2,xmm8
  LERPU xmm3,-0.47,-0.40
  vmulss xmm5,xmm8,[pS]
  vmulss xmm5,xmm5,[pU]
  MULF xmm5,0.055
  vaddss xmm3,xmm3,xmm5
  F xmm4,0.023
  call pput
  vmovss [wrX+rbx*4],xmm2
  vmovss [wrY+rbx*4],xmm3
  inc ebx
  cmp ebx,2
  jb .side
  mov dword [rdi+16],0
  pop rsi rbx
  ret

; dolna powieka: xmm0 = x na ekranie -> xmm1 = y; niszczy xmm5
lidy:
  vmovaps xmm5,xmm0
  ADDF xmm5,-480.0
  MULF xmm5,0.0074074
  vmulss xmm5,xmm5,xmm5
  F xmm1,1.0
  vsubss xmm1,xmm1,xmm5
  vmulss xmm1,xmm1,[hUp]
  MULF xmm1,54.0
  ADDF xmm1,85.0
  ret

; kabel od oka do punktu xmm2,xmm3 (jednostki postaci),
; [cabP] = jaka czesc drogi przebyl, eax = kolor
cable:
  vmulss xmm2,xmm2,[figS]
  vaddss xmm2,xmm2,[hipX]
  vmulss xmm3,xmm3,[figS]
  vaddss xmm3,xmm3,[hipY]
  mov ecx,eax
  vmovss xmm0,[hipX]
  ADDF xmm0,-480.0
  MULF xmm0,0.20
  ADDF xmm0,480.0
  call lidy
  vsubss xmm2,xmm2,xmm0
  vmulss xmm2,xmm2,[cabP]
  vaddss xmm2,xmm2,xmm0
  vsubss xmm3,xmm3,xmm1
  vmulss xmm3,xmm3,[cabP]
  vaddss xmm3,xmm3,xmm1
  mov eax,ecx
  jmp line

; d = clamp01((S - t0)*k)
macro RAMP d,t0,k
{ vmovss d,[S]
  ADDF d,t0
  MULF d,k
  vxorps xmm7,xmm7,xmm7
  vmaxss d,d,xmm7
  F xmm7,1.0
  vminss d,d,xmm7 }

; U0 = otwarcie oka, U1 = spojrzenie (x), U2 = tasma, U3 = reflektor
scene_harness:
  push rbp
  mov rbp,rsp
  RAMP xmm0,-3.2,1.4
  vmovss [hUp],xmm0
  MULF xmm0,0.20
  ; mrugniecie przy naprawianiu
  vmovss xmm1,[S]
  ADDF xmm1,-20.0
  vandps xmm1,xmm1,dqword [absm]
  MULF xmm1,9.0
  F xmm2,1.0
  vminss xmm1,xmm1,xmm2
  vmulss xmm0,xmm0,xmm1
  SETU 0,xmm0
  ; buntownik: 15.5 - 20 s
  RAMP xmm0,-15.5,3.0
  RAMP xmm1,-20.0,6.0
  vsubss xmm0,xmm0,xmm1
  vmovss [reb],xmm0
  SETU 3,xmm0
  vmovaps xmm8,xmm0
  MULF xmm8,-0.10
  vmovss xmm0,[S]
  MULF xmm0,0.8
  call ssin
  MULF xmm0,0.03
  vaddss xmm0,xmm0,xmm8
  SETU 1,xmm0
  vmovss xmm0,[S]
  ADDF xmm0,-4.0
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  SETU 2,xmm0
  mov rax,sh_harness
  call parfor
  ; wspolna poza calego tlumu: krok co uderzenie
  vmovss xmm0,[S]
  MULF xmm0,6.2831853
  call ssin
  vmovaps xmm8,xmm0
  RAMP xmm0,-4.0,2.0
  vmulss xmm0,xmm0,xmm8
  vmovss xmm1,[hUp]
  mov rdi,poseA
  call pose
  mov eax,[wrX]
  mov [wrA],eax
  mov eax,[wrX+4]
  mov [wrA+4],eax
  mov eax,[wrY]
  mov [wrA+8],eax
  mov eax,[wrY+4]
  mov [wrA+12],eax
  ; poza buntownika: szarpie sie nierowno
  vmovss xmm0,[S]
  MULF xmm0,17.0
  call ssin
  vmovaps xmm8,xmm0
  vmovss xmm0,[S]
  MULF xmm0,11.0
  call ssin
  vandps xmm1,xmm0,dqword [absm]
  MULF xmm1,0.8
  vmovaps xmm0,xmm8
  mov rdi,poseB
  call pose
  ; --- rzedy od najdalszego ---
  mov r12d,7
 .row:
  vcvtsi2ss xmm0,xmm0,r12d
  MULF xmm0,0.38
  ADDF xmm0,1.0
  F xmm1,1.0
  vdivss xmm8,xmm1,xmm0      ; skala rzedu
  vmovaps xmm0,xmm8
  MULF xmm0,210.0
  vmovss [figS],xmm0
  ; kable zjezdzaja: blizsze rzedy wczesniej
  vcvtsi2ss xmm0,xmm0,r12d
  MULF xmm0,-0.25
  ADDF xmm0,-0.7
  vaddss xmm0,xmm0,[S]
  MULF xmm0,1.3
  vxorps xmm1,xmm1,xmm1
  vmaxss xmm0,xmm0,xmm1
  F xmm1,1.0
  vminss xmm0,xmm0,xmm1
  vmovss [rowP],xmm0
  F xmm0,490.0
  vdivss xmm0,xmm0,xmm8
  MULF xmm0,0.0066667
  vcvttss2si r14d,xmm0
  inc r14d                   ; kolumny -n..n
  mov r13d,r14d
  neg r13d
 .col:
  vcvtsi2ss xmm0,xmm0,r13d
  MULF xmm0,150.0
  vmulss xmm0,xmm0,xmm8
  ADDF xmm0,480.0
  vmovss [hipX],xmm0
  vmovaps xmm0,xmm8
  MULF xmm0,300.0
  ADDF xmm0,150.0
  vmovss [hipY],xmm0
  mov eax,[rowP]
  mov [cabP],eax
  ; czy to ten jeden?
  xor r15d,r15d
  test r12d,r12d
  jnz @f
  cmp r13d,-1
  jne @f
  cmp [reb],0
  je @f
  inc r15d
  F xmm0,1.0
  vmovss xmm1,[reb]
  MULF xmm1,0.45
  vsubss xmm0,xmm0,xmm1
  vmovss [cabP],xmm0         ; kable zerwane
 @@:
  ; kable
  mov ebx,[rowCab+r12*4]
  vmovss xmm2,[wrA]
  vmovss xmm3,[wrA+8]
  mov eax,ebx
  call cable
  vmovss xmm2,[wrA+4]
  vmovss xmm3,[wrA+12]
  mov eax,ebx
  call cable
  vxorps xmm2,xmm2,xmm2
  F xmm3,-0.97
  mov eax,ebx
  call cable
  ; sylwetka
  mov [segN],0
  mov rsi,poseA
  mov rax,poseB
  test r15d,r15d
  cmovnz rsi,rax
  call figtab
  vxorps xmm0,xmm0,xmm0
  vmovaps xmm1,xmm8
  MULF xmm1,-2.4
  mov eax,[rowRim+r12*4]
  mov ecx,070B0F0h
  test r15d,r15d
  cmovnz eax,ecx
  call drawsegs
  vxorps xmm0,xmm0,xmm0
  vxorps xmm1,xmm1,xmm1
  mov eax,[rowFill+r12*4]
  call drawsegs
  ; uprzaz swieci po podpieciu
  F xmm0,1.0
  vcomiss xmm0,[rowP]
  ja .dark
  mov edi,0FF2C14h
  mov eax,0A01808h
  test r15d,r15d
  jz @f
  mov edi,0B0D8FFh
  mov eax,03060A0h
 @@:
  mov ebx,eax
  cmp r12d,4
  ja .core
  mov [segN],0
  mov rsi,strapT
  call figtab
  vxorps xmm0,xmm0,xmm0
  vxorps xmm1,xmm1,xmm1
  mov eax,edi
  call drawsegs
 .core:
  vmovss xmm0,[hipX]
  vmovss xmm1,[figS]
  MULF xmm1,-0.675
  vaddss xmm1,xmm1,[hipY]
  vmovss xmm2,[Beat]
  MULF xmm2,0.10
  ADDF xmm2,0.09
  vmulss xmm2,xmm2,[figS]
  mov eax,ebx
  call blob
 .dark:
  ; impuls sterujacy biegnie kablem do karku, dociera na uderzenie
  cmp r12d,3
  ja .nop
  test r15d,r15d
  jnz .nop
  cmp [hUp],0
  je .nop
  vmovss xmm0,[S]
  vaddss xmm0,xmm0,xmm0
  vroundss xmm1,xmm0,xmm0,1
  vsubss xmm9,xmm0,xmm1
  vmovss xmm0,[hipX]
  ADDF xmm0,-480.0
  MULF xmm0,0.2
  ADDF xmm0,480.0
  call lidy
  vmovaps xmm10,xmm1
  vmovss xmm0,[hipX]
  ADDF xmm0,-480.0
  vmovaps xmm1,xmm9
  MULF xmm1,0.8
  ADDF xmm1,0.2
  vmulss xmm0,xmm0,xmm1
  ADDF xmm0,480.0
  vmovss xmm1,[figS]
  MULF xmm1,-0.97
  vaddss xmm1,xmm1,[hipY]
  vsubss xmm1,xmm1,xmm10
  vmulss xmm1,xmm1,xmm9
  vaddss xmm1,xmm1,xmm10
  vmulss xmm2,xmm8,xmm9
  MULF xmm2,9.0
  ADDF xmm2,0.5
  mov eax,0FF5028h
  call blob
 .nop:
  inc r13d
  cmp r13d,r14d
  jle .col
  dec r12d
  jns .row
  ; blysk "naprawy"
  vmovss xmm0,[S]
  ADDF xmm0,-20.0
  vxorps xmm1,xmm1,xmm1
  vcomiss xmm0,xmm1
  jb .e
  MULF xmm0,-3.0
  ADDF xmm0,1.0
  vmaxss xmm0,xmm0,xmm1
  MULF xmm0,90.0
  vmovss [flash],xmm0
  vcomiss xmm0,xmm1
  jbe .e
  mov [glitch],0.35
  mov [ca],6
 .e:
  leave
  ret

sh_harness:
  SHADER
  vsubps ymm1,ymm1,[cev]
  vmovaps [L3],ymm1          ; dy od oka
  vmulps ymm2,ymm0,ymm0
  vmulps ymm3,ymm1,ymm1
  vaddps ymm2,ymm2,ymm3
  vmovaps [L4],ymm2          ; r^2
  vaddps ymm3,ymm2,[c01]
  vmovaps ymm4,[c01]
  vdivps ymm4,ymm4,ymm3
  vmovaps [L5],ymm4          ; poswiata
  vmovaps ymm2,ymm0
  vmovaps ymm0,ymm1
  vmovaps ymm1,ymm2
  call atan2v
  vmovaps [L6],ymm0
  ; promienie i zebra obudowy
  vmulps ymm0,ymm0,[c16]
  vmulps ymm1,ymm0,[c3]
  vmovaps ymm2,[vS]
  vmulps ymm2,ymm2,[c005]
  vaddps ymm0,ymm0,ymm2
  SINT ymm0,ymm2
  SINT ymm1,ymm2
  vmulps ymm0,ymm0,[c03]
  vmulps ymm1,ymm1,[c015]
  vaddps ymm0,ymm0,ymm1
  vaddps ymm0,ymm0,[c055]
  vmulps ymm0,ymm0,[L5]
  ; pierscienie obudowy
  vsqrtps ymm3,[L4]
 irps rr, c062 c066
 {
  vsubps ymm4,ymm3,[rr]
  vandps ymm4,ymm4,[absm]
  vmulps ymm4,ymm4,[cm90]
  vaddps ymm4,ymm4,[c1]
  vmaxps ymm4,ymm4,[c0]
  vmulps ymm4,ymm4,[c03]
  vaddps ymm0,ymm0,ymm4
 }
  vmulps ymm0,ymm0,[c07]
  vmulps ymm1,ymm0,[c015]
  vmulps ymm2,ymm0,[c01]
  vaddps ymm0,ymm0,[c002]
  vaddps ymm2,ymm2,[c0015]
  ; --- podloga: tasma z torami ---
  vmovaps ymm3,[chor]
  vsubps ymm3,ymm3,[L1]      ; g
  vmaxps ymm4,ymm3,[c001]
  vmovaps ymm5,[cfl]
  vdivps ymm5,ymm5,ymm4      ; zd = 1/skala
  vmulps ymm6,ymm5,[L0]
  vmulps ymm6,ymm6,[c18]
  vroundps ymm7,ymm6,0
  vsubps ymm6,ymm6,ymm7
  vandps ymm6,ymm6,[absm]
  vsubps ymm6,ymm6,[c05]     ; -odleglosc od krawedzi toru
  vmulps ymm6,ymm6,[c40]
  vaddps ymm6,ymm6,[c1]
  vmaxps ymm6,ymm6,[c0]
  vmulps ymm7,ymm5,[ctr]
  vsubps ymm7,ymm7,[U2]
  vsubps ymm7,ymm7,[U2]
  vroundps ymm8,ymm7,0
  vsubps ymm7,ymm7,ymm8
  vandps ymm7,ymm7,[absm]    ; 0..0.5 wzdluz segmentu tasmy
  vmulps ymm8,ymm7,[cm16]
  vaddps ymm8,ymm8,[c1]
  vmaxps ymm8,ymm8,[c0]
  vmulps ymm8,ymm8,[c03]
  vaddps ymm6,ymm6,ymm8
  vmulps ymm8,ymm3,[c15]
  CLAMP01 ymm8               ; zanik w oddali
  vmulps ymm6,ymm6,ymm8
  vmovaps ymm9,[vB]
  vmulps ymm9,ymm9,[c03]
  vaddps ymm9,ymm9,[c025]
  vmulps ymm6,ymm6,ymm9
  ; kaluza swiatla pod okiem
  vmulps ymm9,ymm2,[c0]
  vmovaps ymm9,[L0]
  vmulps ymm9,ymm9,ymm9
  vaddps ymm9,ymm9,[c05]
  vmovaps ymm10,[c015]
  vdivps ymm10,ymm10,ymm9
  vmulps ymm7,ymm7,[c05]
  vaddps ymm7,ymm7,[c08]
  vmulps ymm10,ymm10,ymm7
  vaddps ymm10,ymm10,ymm6    ; R podlogi
  vmulps ymm11,ymm3,[c8]
  CLAMP01 ymm11
  vsubps ymm12,ymm10,ymm0
  vmulps ymm12,ymm12,ymm11
  vaddps ymm0,ymm0,ymm12
  vmulps ymm12,ymm10,[c015]
  vsubps ymm12,ymm12,ymm1
  vmulps ymm12,ymm12,ymm11
  vaddps ymm1,ymm1,ymm12
  vmulps ymm12,ymm10,[c015]
  vsubps ymm12,ymm12,ymm2
  vmulps ymm12,ymm12,ymm11
  vaddps ymm2,ymm2,ymm12
  ; --- reflektor na buntownika ---
  vmovaps ymm3,[L0]
  vmovaps ymm4,[L3]
  vmulps ymm5,ymm3,[cspx]
  vmulps ymm6,ymm4,[cspy]
  vaddps ymm5,ymm5,ymm6      ; wzdluz
  vmulps ymm6,ymm3,[cspy]
  vmulps ymm7,ymm4,[cspx]
  vsubps ymm6,ymm6,ymm7
  vandps ymm6,ymm6,[absm]
  vmaxps ymm5,ymm5,[c0]
  vmulps ymm7,ymm5,[c015]
  vaddps ymm7,ymm7,[c001]
  vdivps ymm6,ymm6,ymm7
  vmovaps ymm7,[c1]
  vsubps ymm6,ymm7,ymm6
  CLAMP01 ymm6
  vmulps ymm7,ymm5,[c8]
  CLAMP01 ymm7
  vmulps ymm6,ymm6,ymm7
  vmulps ymm6,ymm6,[U3]
  vmulps ymm6,ymm6,[c05]
  vaddps ymm0,ymm0,ymm6
  vmulps ymm7,ymm6,[c07]
  vaddps ymm1,ymm1,ymm7
  vmulps ymm7,ymm6,[c066]
  vaddps ymm2,ymm2,ymm7
  ; --- oko ---
  vmulps ymm5,ymm3,ymm3
  vmulps ymm5,ymm5,[c4]      ; polszerokosc 0.5
  vmovaps ymm6,[c1]
  vsubps ymm5,ymm6,ymm5
  vmulps ymm12,ymm5,[c40]
  CLAMP01 ymm12
  vmulps ymm5,ymm5,[U0]
  vandps ymm6,ymm4,[absm]
  vsubps ymm5,ymm5,ymm6      ; >0 miedzy powiekami
  vandps ymm7,ymm5,[absm]
  vmulps ymm7,ymm7,[cm50]
  vaddps ymm7,ymm7,[c1]
  vmaxps ymm7,ymm7,[c0]      ; obrys
  vmulps ymm7,ymm7,ymm12
  vmulps ymm5,ymm5,[c90]
  CLAMP01 ymm5               ; maska
  vsubps ymm3,ymm3,[U1]
  vmulps ymm8,ymm3,ymm3
  vmulps ymm9,ymm4,ymm4
  vaddps ymm8,ymm8,ymm9
  vsqrtps ymm8,ymm8          ; promien teczowki
  vmovaps ymm9,[c018]
  vsubps ymm9,ymm9,ymm8
  vmulps ymm9,ymm9,[c50]
  CLAMP01 ymm9
  vmovaps ymm10,[L6]
  vmulps ymm10,ymm10,[c32x]
  SINT ymm10,ymm11
  vmulps ymm10,ymm10,[c022]
  vaddps ymm10,ymm10,[c08]
  vmulps ymm9,ymm9,ymm10
  ; zrenica-szczelina
  vandps ymm10,ymm3,[absm]
  vmulps ymm11,ymm4,ymm4
  vsubps ymm10,ymm10,[c003]
  vaddps ymm10,ymm10,ymm11
  vmulps ymm10,ymm10,[c90]
  CLAMP01 ymm10
  vmulps ymm9,ymm9,ymm10
  vmovaps ymm11,[vB]
  vmulps ymm11,ymm11,[c03]
  vaddps ymm11,ymm11,[c08]
  vmulps ymm9,ymm9,ymm11
  ; zar przy srodku
  vmovaps ymm11,[c018]
  vsubps ymm11,ymm11,ymm8
  vmaxps ymm11,ymm11,[c0]
  vmulps ymm11,ymm11,[c4]
  vmulps ymm11,ymm11,ymm9    ; zolty rdzen
  vaddps ymm12,ymm9,[c01]
  vsubps ymm12,ymm12,ymm0
  vmulps ymm12,ymm12,ymm5
  vaddps ymm0,ymm0,ymm12
  vmulps ymm12,ymm9,[c022]
  vaddps ymm12,ymm12,ymm11
  vsubps ymm12,ymm12,ymm1
  vmulps ymm12,ymm12,ymm5
  vaddps ymm1,ymm1,ymm12
  vmulps ymm12,ymm9,[c005]
  vsubps ymm12,ymm12,ymm2
  vmulps ymm12,ymm12,ymm5
  vaddps ymm2,ymm2,ymm12
  vaddps ymm0,ymm0,ymm7
  vmulps ymm7,ymm7,[c025]
  vaddps ymm1,ymm1,ymm7
  ENDSHADER
