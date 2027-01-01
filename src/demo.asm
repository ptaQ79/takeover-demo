; ============================================================
;  PRZEJECIE V2 - demo w assemblerze x64 (FASM), Windows
;  Obraz: liczony w calosci na CPU (AVX2, wiele watkow)
;  Muzyka: syntezowana przy starcie. Zadnych plikow z danymi.
;
;  demo.exe        pelny ekran        ESC = wyjscie
;  demo.exe /w     w oknie
;  demo.exe /test  zapis 160 klatek .bmp i music.wav do biezacego
;                  katalogu, bez okna
; ============================================================
format PE64 GUI 6.0
stack 200000h,200000h
entry start

include 'win64w.inc'
include 'encoding\utf8.inc'
include 'makra.inc'

W = 960
H = 540
SW = W/4
SH = H/4
RATE = 44100
SECS = 320
NS = RATE*SECS
NSA = NS+RATE*2             ; zapas

section '.text' code readable executable

start:
  sub rsp,8
 if defined DEBUG
  invoke SetUnhandledExceptionFilter,crashdump
 end if
  ; --- AVX2? ---
  mov eax,1
  cpuid
  and ecx,18000000h
  cmp ecx,18000000h
  jne .noavx
  xor ecx,ecx
  xgetbv
  and eax,6
  cmp eax,6
  jne .noavx
  mov eax,7
  xor ecx,ecx
  cpuid
  test ebx,20h
  jnz .avxok
 .noavx:
  invoke MessageBoxW,0,msgAvx,title,10h
  invoke ExitProcess,1
 .avxok:
  ; --- parametry ---
  invoke GetCommandLineW
 .arg:
  movzx ecx,word [rax]
  test ecx,ecx
  jz .argdone
  add rax,2
  cmp ecx,'/'
  jne .arg
  movzx ecx,word [rax]
  or ecx,20h
  cmp ecx,'w'
  jne @f
  mov [optW],1
 @@:
  cmp ecx,'t'
  jne .arg
  mov [optT],1
  jmp .arg
 .argdone:
  ; --- pamiec ---
  invoke VirtualAlloc,0,MEMTOTAL,3000h,4
  test rax,rax
  jz .quit
  lea rcx,[rax+M_BUF]
  mov [buf],rcx
  lea rcx,[rax+M_OUT]
  mov [out_],rcx
  lea rcx,[rax+M_SB1]
  mov [sb1],rcx
  lea rcx,[rax+M_SB2]
  mov [sb2],rcx
  lea rcx,[rax+M_MAP]
  mov [map],rcx
  lea rcx,[rax+M_TEX]
  mov [tex],rcx
  lea rcx,[rax+M_PCM]
  mov [pcm],rcx
  lea rcx,[rax+M_AUD]
  mov [aud],rcx

  invoke SetProcessDPIAware
  ; bez tego Windows potrafi zepchnac demo na wolne rdzenie (12 fps)
  invoke GetCurrentProcess
  invoke SetProcessInformation,rax,4,noEco,12
  invoke QueryPerformanceFrequency,qpf
  call pool_init
  call text_init
  call gen_map
  call gen_circuit
  call morf_init
  call face_init
  call music_render
  vzeroupper
 if defined FILM
  jmp film_mode
 end if
  cmp [optT],0
  jne test_mode

  ; --- okno ---
  invoke GetModuleHandleW,0
  mov [wc.hInstance],rax
  invoke LoadCursorW,0,32512
  mov [wc.hCursor],rax
  invoke RegisterClassExW,wc
  cmp [optW],0
  jne .windowed
  invoke GetSystemMetrics,0
  mov [scrW],eax
  invoke GetSystemMetrics,1
  inc eax                    ; +1: sterownik nie wlaczy trybu wylacznego
  mov [scrH],eax
  invoke CreateWindowExW,0,cls,title,90000000h,0,0,[scrW],[scrH],0,0,[wc.hInstance],0
  mov [hwnd],rax
  invoke ShowCursor,0
  jmp .haswin
 .windowed:
  invoke CreateWindowExW,0,cls,title,10CF0000h,80,60,1296,759,0,0,[wc.hInstance],0
  mov [hwnd],rax
 .haswin:
  invoke GetDC,[hwnd]
  mov [hdc],rax
  invoke ChoosePixelFormat,[hdc],pfd
  mov ebx,eax
  invoke SetPixelFormat,[hdc],ebx,pfd
  invoke wglCreateContext,[hdc]
  mov [hrc],rax
  invoke wglMakeCurrent,[hdc],[hrc]
  invoke wglGetProcAddress,sSwap
  test rax,rax
  jz @f
  xor ecx,ecx                ; tempo narzuca DwmFlush w present
  sub rsp,32
  call rax
  add rsp,32
 @@:
  invoke glEnable,0DE1h
  invoke glTexParameteri,0DE1h,2801h,2601h
  invoke glTexParameteri,0DE1h,2800h,2601h
  invoke glTexParameteri,0DE1h,2802h,812Fh
  invoke glTexParameteri,0DE1h,2803h,812Fh
  invoke glTexImage2D,0DE1h,0,8058h,W,H,0,80E1h,1401h,0
  invoke SetForegroundWindow,[hwnd]

  ; --- dzwiek ---
  invoke waveOutOpen,hwo,-1,wfx,0,0,0
  test eax,eax
  jnz .nosound
  mov rax,[pcm]
  mov [whdr.lpData],rax
  invoke waveOutPrepareHeader,[hwo],whdr,48
  invoke waveOutWrite,[hwo],whdr,48
  test eax,eax
  jnz .nosound
  mov [sound],1
 .nosound:
  invoke QueryPerformanceCounter,qp0

 .loop:
  invoke PeekMessageW,msg,0,0,0,1
  test eax,eax
  jz .nomsg
  cmp [msg.message],12h
  je .quit
  cmp [msg.message],100h
  jne @f
  cmp [msg.wParam],1Bh
  je .quit
 @@:
  invoke TranslateMessage,msg
  invoke DispatchMessageW,msg
  jmp .loop
 .nomsg:
  call get_time
  F xmm1,319.9
  vcomiss xmm0,xmm1
  jae .quit
  vmovss [T],xmm0
  call render_frame
  call present
  jmp .loop
 .quit:
  cmp [sound],0
  je @f
  invoke waveOutReset,[hwo]
 @@:
  invoke ExitProcess,0

wndproc:
  cmp edx,2
  je .destroy
  cmp edx,14h
  je .erase
  jmp [DefWindowProcW]
 .destroy:
  sub rsp,40
  mov ecx,0
  call [PostQuitMessage]
  add rsp,40
  xor eax,eax
  ret
 .erase:
  mov eax,1
  ret

; czas dema: zegar QPC lagodnie dociagany do pozycji audio
get_time:
  push rbp
  mov rbp,rsp
  invoke QueryPerformanceCounter,qp1
  mov rax,[qp1]
  sub rax,[qp0]
  cvtsi2sd xmm0,rax
  cvtsi2sd xmm1,[qpf]
  divsd xmm0,xmm1
  addsd xmm0,[toff]
  movsd [tnow],xmm0
  cmp [sound],0
  je .done
  mov [mmt],2                ; TIME_SAMPLES
  invoke waveOutGetPosition,[hwo],mmt,12
  cmp [mmt],2
  jne .done
  mov eax,[mmt+4]
  test eax,eax
  jz .done
  cvtsi2sd xmm1,rax
  divsd xmm1,[dRate]
  subsd xmm1,[tnow]
  mulsd xmm1,[d002]
  addsd xmm1,[toff]
  movsd [toff],xmm1
 .done:
  xorpd xmm1,xmm1
  movsd xmm0,[tnow]
  maxsd xmm0,xmm1
  cvtsd2ss xmm0,xmm0
  leave
  ret

present:
  push rbp
  mov rbp,rsp
  invoke GetClientRect,[hwnd],rect
  mov eax,[rect.right]
  mov ecx,[rect.bottom]
  mov r8d,eax                ; szer, wys obrazu 16:9
  imul r9d,eax,9
  shr r9d,4
  cmp r9d,ecx
  jbe @f
  mov r9d,ecx
  imul r8d,ecx,16
  mov r10d,eax
  mov eax,r8d
  xor edx,edx
  mov r8d,9
  div r8d
  mov r8d,eax
  mov eax,r10d
 @@:
  sub eax,r8d
  sar eax,1
  sub ecx,r9d
  sar ecx,1
  mov edx,ecx
  mov ecx,eax
  invoke glViewport,ecx,edx,r8d,r9d
  invoke glClear,4000h
  invoke glTexSubImage2D,0DE1h,0,0,0,W,H,80E1h,1401h,[out_]
  invoke glBegin,7
  xor ebx,ebx
 .v:
  movss xmm0,[quad+rbx]
  movss xmm1,[quad+rbx+4]
  sub rsp,32
  call [glTexCoord2f]
  movss xmm0,[quad+rbx+8]
  movss xmm1,[quad+rbx+12]
  call [glVertex2f]
  add rsp,32
  add ebx,16
  cmp ebx,64
  jb .v
  invoke glEnd
  invoke SwapBuffers,[hdc]
  invoke DwmFlush
  leave
  ret

if defined DEBUG             ; fasm -d DEBUG=1: zrzut rejestrow do crash.bin
crashdump:
  push rbp
  mov rbp,rsp
  and rsp,-16
  mov rax,[rcx]
  mov rsi,[rcx+8]
  mov rax,[rax+16]
  mov [dbg],rax
  invoke CreateFileW,cname,40000000h,0,0,2,80h,0
  mov rbx,rax
  invoke WriteFile,rbx,dbg,8,written,0
  lea rsi,[rsi+78h]
  invoke WriteFile,rbx,rsi,88h,written,0
  invoke ExitProcess,3
end if

; ------------------------------------------------------------
;  Tryb testowy: klatki co 2 s + WAV
; ------------------------------------------------------------
test_mode:
  xor r15d,r15d
 .f:
  mov [tIdx],r15d
  lea eax,[r15*2+1]
  cvtsi2ss xmm0,eax
  movss [T],xmm0
  invoke QueryPerformanceCounter,qp0
  call render_frame
  invoke QueryPerformanceCounter,qp1
  mov rax,[qp1]
  sub rax,[qp0]
  imul rax,1000000
  cqo
  idiv [qpf]
  mov dword [bmph+6],eax     ; czas klatki w us w polu "reserved"
  mov eax,[tIdx]
  mov ecx,10
  mov ebx,4
 .dg:
  xor edx,edx
  div ecx
  add edx,'0'
  mov [fname+rbx+2],dx
  sub ebx,2
  jns .dg
  invoke CreateFileW,fname,40000000h,0,0,2,80h,0
  mov rbx,rax
  invoke WriteFile,rbx,bmph,54,written,0
  invoke WriteFile,rbx,[out_],W*H*4,written,0
  invoke CloseHandle,rbx
  mov r15d,[tIdx]
  inc r15d
  cmp r15d,SECS/2
  jb .f
  invoke CreateFileW,wname,40000000h,0,0,2,80h,0
  mov rbx,rax
  invoke WriteFile,rbx,wavh,44,written,0
  invoke WriteFile,rbx,[pcm],NS*4,written,0
  invoke CloseHandle,rbx
  invoke ExitProcess,0

; ------------------------------------------------------------
;  Pula watkow: PARFOR wywoluje [pf_func](ecx=0..H-1)
; ------------------------------------------------------------
pool_init:
  push rbp
  mov rbp,rsp
  invoke GetSystemInfo,sysinfo
  mov eax,dword [sysinfo+32]
  cmp eax,16
  jbe @f
  mov eax,16
 @@:
  dec eax
  mov [workers],eax
  invoke CreateSemaphoreW,0,0,1000000,0
  mov [sem],rax
  mov dword [pf_row],1000000
  mov ebx,[workers]
 .t:
  test ebx,ebx
  jle .d
  invoke CreateThread,0,0,worker,0,0,0
  dec ebx
  jmp .t
 .d:
  leave
  ret

worker:
  sub rsp,8
 .w:
  invoke WaitForSingleObject,[sem],-1
  call pf_work
  jmp .w

pf_work:
  push rbp
  mov rbp,rsp
 .n:
  mov ecx,1
  lock xadd [pf_row],ecx
  cmp ecx,H
  jae .e
  call [pf_func]
  lock inc [pf_done]
  jmp .n
 .e:
  leave
  ret

parfor:                      ; rax = funkcja
  push rbp
  mov rbp,rsp
  mov [pf_func],rax
  mov [pf_done],0
  mov eax,0
  xchg [pf_row],eax
  cmp [workers],0
  jle @f
  invoke ReleaseSemaphore,[sem],[workers],0
 @@:
  call pf_work
 .s:
  pause
  cmp [pf_done],H
  jb .s
  leave
  ret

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

include 'rysuj.inc'
include 'sceny.inc'
include 'figury.inc'
include 'sceny2.inc'
include 'uprzaz.inc'
include 'przerywniki.inc'
include 'osobliwosc.inc'
include 'muzyka.inc'
if defined FILM
 include 'film.inc'
end if

section '.data' data readable writeable
include 'dane.inc'

section '.idata' import data readable writeable
if defined FILM
  library kernel32,'KERNEL32.DLL',user32,'USER32.DLL',gdi32,'GDI32.DLL',\
          opengl32,'OPENGL32.DLL',winmm,'WINMM.DLL',dwmapi,'DWMAPI.DLL',mfplat,'MFPLAT.DLL',mfreadwrite,'MFREADWRITE.DLL',ole32,'OLE32.DLL'
  import mfplat,MFStartup,'MFStartup',MFCreateMediaType,'MFCreateMediaType',\
    MFCreateSample,'MFCreateSample',MFCreateMemoryBuffer,'MFCreateMemoryBuffer',\
    MFCreateAttributes,'MFCreateAttributes'
  import mfreadwrite,MFCreateSinkWriterFromURL,'MFCreateSinkWriterFromURL'
  import ole32,CoInitializeEx,'CoInitializeEx'
else
  library kernel32,'KERNEL32.DLL',user32,'USER32.DLL',gdi32,'GDI32.DLL',\
          opengl32,'OPENGL32.DLL',winmm,'WINMM.DLL',dwmapi,'DWMAPI.DLL'
end if
  import kernel32,ExitProcess,'ExitProcess',GetCommandLineW,'GetCommandLineW',\
    VirtualAlloc,'VirtualAlloc',GetModuleHandleW,'GetModuleHandleW',\
    QueryPerformanceFrequency,'QueryPerformanceFrequency',\
    QueryPerformanceCounter,'QueryPerformanceCounter',GetSystemInfo,'GetSystemInfo',\
    CreateSemaphoreW,'CreateSemaphoreW',ReleaseSemaphore,'ReleaseSemaphore',\
    CreateThread,'CreateThread',WaitForSingleObject,'WaitForSingleObject',\
    CreateFileW,'CreateFileW',WriteFile,'WriteFile',CloseHandle,'CloseHandle',\
    GetCurrentProcess,'GetCurrentProcess',SetProcessInformation,'SetProcessInformation',\
    SetUnhandledExceptionFilter,'SetUnhandledExceptionFilter'
  import user32,MessageBoxW,'MessageBoxW',SetProcessDPIAware,'SetProcessDPIAware',\
    LoadCursorW,'LoadCursorW',RegisterClassExW,'RegisterClassExW',\
    GetSystemMetrics,'GetSystemMetrics',CreateWindowExW,'CreateWindowExW',\
    ShowCursor,'ShowCursor',GetDC,'GetDC',SetForegroundWindow,'SetForegroundWindow',\
    PeekMessageW,'PeekMessageW',TranslateMessage,'TranslateMessage',\
    DispatchMessageW,'DispatchMessageW',DefWindowProcW,'DefWindowProcW',\
    PostQuitMessage,'PostQuitMessage',GetClientRect,'GetClientRect'
  import gdi32,ChoosePixelFormat,'ChoosePixelFormat',SetPixelFormat,'SetPixelFormat',\
    SwapBuffers,'SwapBuffers',CreateCompatibleDC,'CreateCompatibleDC',\
    CreateDIBSection,'CreateDIBSection',SelectObject,'SelectObject',\
    CreateFontW,'CreateFontW',SetTextColor,'SetTextColor',SetBkMode,'SetBkMode',\
    SetTextAlign,'SetTextAlign',TextOutW,'TextOutW',GdiFlush,'GdiFlush',\
    SetTextCharacterExtra,'SetTextCharacterExtra',\
    GetTextExtentPoint32W,'GetTextExtentPoint32W'
  import opengl32,wglCreateContext,'wglCreateContext',wglMakeCurrent,'wglMakeCurrent',\
    wglGetProcAddress,'wglGetProcAddress',glEnable,'glEnable',\
    glTexParameteri,'glTexParameteri',glTexImage2D,'glTexImage2D',\
    glTexSubImage2D,'glTexSubImage2D',glViewport,'glViewport',glClear,'glClear',\
    glBegin,'glBegin',glEnd,'glEnd',glTexCoord2f,'glTexCoord2f',glVertex2f,'glVertex2f'
  import winmm,waveOutOpen,'waveOutOpen',waveOutPrepareHeader,'waveOutPrepareHeader',\
    waveOutWrite,'waveOutWrite',waveOutGetPosition,'waveOutGetPosition',\
    waveOutReset,'waveOutReset'
  import dwmapi,DwmFlush,'DwmFlush'
