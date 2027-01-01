; ============================================================
;  film.inc - zapis dema do MP4 (tylko w kompilacji -d FILM=1)
;  Media Foundation: H.264 1440p60 + AAC. Skalowanie i konwersja
;  RGB -> NV12 (BT.709, zakres 16-235) liczone tutaj w AVX2.
; ============================================================
OW = 2560
OH = 1440
FPS = 60
APF = RATE/FPS               ; 735 probek dzwieku na klatke

macro COM obj,idx            ; rdx, r8, r9 ustawione wczesniej
{ mov rcx,[obj]
  mov rax,[rcx]
  sub rsp,32
  call qword [rax+idx*8]
  add rsp,32 }
macro CHK n
{ mov ecx,n
  test eax,eax
  js film_fail }

film_fail:
  invoke ExitProcess,ecx

; rsi = tabela atrybutow -> rax = nowy IMFMediaType
make_type:
  push rbp
  mov rbp,rsp
  invoke MFCreateMediaType,mtype
  CHK 20
 .n:
  mov eax,[rsi+16]
  test eax,eax
  jz .e
  mov rdx,rsi
  mov r8,[rsi+24]
  mov rcx,[mtype]
  mov r10,[rcx]
  sub rsp,32
  call qword [r10+rax*8]     ; 21 = SetUINT32, 22 = SetUINT64, 24 = SetGUID
  add rsp,32
  CHK 21
  add rsi,32
  jmp .n
 .e:
  mov rax,[mtype]
  leave
  ret

; r12d = rozmiar -> [mbuf], [mptr]
new_buffer:
  push rbp
  mov rbp,rsp
  invoke MFCreateMemoryBuffer,r12d,mbuf
  CHK 30
  lea rdx,[mptr]
  xor r8d,r8d
  xor r9d,r9d
  COM mbuf,3
  CHK 31
  leave
  ret

; r12d = rozmiar, r13d = strumien, r14 = czas, r15 = trwanie (100 ns)
send_buffer:
  push rbp
  mov rbp,rsp
  COM mbuf,4
  mov edx,r12d
  COM mbuf,6
  CHK 32
  invoke MFCreateSample,msmp
  CHK 33
  mov rdx,[mbuf]
  COM msmp,42
  CHK 34
  mov rdx,r14
  COM msmp,36
  mov rdx,r15
  COM msmp,38
  mov edx,r13d
  mov r8,[msmp]
  COM mwr,6
  CHK 35
  COM msmp,2
  COM mbuf,2
  leave
  ret

film_mode:
  invoke CoInitializeEx,0,0
  invoke MFStartup,20070h,0
  CHK 10
  invoke MFCreateAttributes,mattr,1
  CHK 11
  lea rdx,[gHW]
  mov r8d,1
  COM mattr,21
  invoke MFCreateSinkWriterFromURL,filmName,0,[mattr],mwr
  CHK 12
  mov rsi,tVidOut
  call make_type
  mov rdx,rax
  lea r8,[sVid]
  COM mwr,3
  CHK 13
  mov rsi,tAudOut
  call make_type
  mov rdx,rax
  lea r8,[sAud]
  COM mwr,3
  CHK 14
  mov rsi,tVidIn
  call make_type
  mov edx,[sVid]
  mov r8,rax
  xor r9d,r9d
  COM mwr,4
  CHK 15
  mov rsi,tAudIn
  call make_type
  mov edx,[sAud]
  mov r8,rax
  xor r9d,r9d
  COM mwr,4
  CHK 16
  COM mwr,5
  CHK 17
 .f:
  cvtsi2ss xmm0,[fidx]
  mov eax,60.0
  movd xmm1,eax
  divss xmm0,xmm1
  movss [T],xmm0
  call render_frame
  ; obraz
  mov r12d,OW*OH*3/2
  call new_buffer
  mov rax,film_row
  call parfor
  mov r12d,OW*OH*3/2
  mov r13d,[sVid]
  call .time
  call send_buffer
  ; dzwiek
  mov r12d,APF*4
  call new_buffer
  mov eax,[fidx]
  imul eax,eax,APF*4
  mov rsi,[pcm]
  add rsi,rax
  mov rdi,[mptr]
  mov ecx,APF
  rep movsd
  mov r13d,[sAud]
  call .time
  call send_buffer
  inc [fidx]
  cmp [fidx],SECS*FPS
  jb .f
  COM mwr,11
  CHK 18
  invoke ExitProcess,0
 .time:                      ; dokladnie n*10^7/60, bez dryfu
  mov eax,[fidx]
  imul rax,rax,10000000
  xor edx,edx
  mov ecx,FPS
  div rcx
  mov r14,rax
  mov eax,[fidx]
  inc eax
  imul rax,rax,10000000
  xor edx,edx
  div rcx
  sub rax,r14
  mov r15,rax
  ret

; ymm0 = x zrodla, ymm15 = waga y, r8 = wiersz zrodla
; -> ymm0,1,2 = R,G,B (dwuliniowo); niszczy ymm3-9
sample8:
  vmaxps ymm0,ymm0,[c0]
  vminps ymm0,ymm0,[cxmax]
  vroundps ymm1,ymm0,1
  vsubps ymm9,ymm0,ymm1
  vcvtps2dq ymm1,ymm1
  vpcmpeqd ymm2,ymm2,ymm2
  vpgatherdd ymm3,[r8+ymm1*4],ymm2
  vpcmpeqd ymm2,ymm2,ymm2
  vpgatherdd ymm4,[r8+ymm1*4+4],ymm2
  vpcmpeqd ymm2,ymm2,ymm2
  vpgatherdd ymm5,[r8+ymm1*4+W*4],ymm2
  vpcmpeqd ymm2,ymm2,ymm2
  vpgatherdd ymm6,[r8+ymm1*4+W*4+4],ymm2
 irps ch, 0 1 2
 {
  vpsrld ymm7,ymm3,16-ch*8
  vpand ymm7,ymm7,[i255]
  vcvtdq2ps ymm7,ymm7
  vpsrld ymm8,ymm4,16-ch*8
  vpand ymm8,ymm8,[i255]
  vcvtdq2ps ymm8,ymm8
  vsubps ymm8,ymm8,ymm7
  vmulps ymm8,ymm8,ymm9
  vaddps ymm7,ymm7,ymm8
  vpsrld ymm8,ymm5,16-ch*8
  vpand ymm8,ymm8,[i255]
  vcvtdq2ps ymm8,ymm8
  vpsrld ymm10,ymm6,16-ch*8
  vpand ymm10,ymm10,[i255]
  vcvtdq2ps ymm10,ymm10
  vsubps ymm10,ymm10,ymm8
  vmulps ymm10,ymm10,ymm9
  vaddps ymm8,ymm8,ymm10
  vsubps ymm8,ymm8,ymm7
  vmulps ymm8,ymm8,ymm15
  vaddps ymm#ch,ymm7,ymm8
 }
  ret

; xmm0 = srodek wiersza w ukladzie wyjscia -> r8, ymm15
rowsetup:
  vmulss xmm0,xmm0,[fskala]
  vsubss xmm0,xmm0,dword [c05]
  vmaxss xmm0,xmm0,dword [c0]
  vminss xmm0,xmm0,[fymax]
  vcvttss2si eax,xmm0
  vcvtsi2ss xmm1,xmm1,eax
  vsubss xmm0,xmm0,xmm1
  vbroadcastss ymm15,xmm0
  imul eax,eax,W*4
  mov r8,[out_]
  add r8,rax
  ret

; ecx = wiersz zrodla; liczy odpowiadajace mu wiersze wyjscia
film_row:
  ENTERF 64
  imul eax,ecx,OH
  xor edx,edx
  mov r9d,H
  div r9d
  mov r12d,eax
  lea eax,[rcx+1]
  imul eax,eax,OH
  xor edx,edx
  div r9d
  mov r13d,eax
 .y:
  cmp r12d,r13d
  jae .e
  vcvtsi2ss xmm0,xmm0,r12d
  vaddss xmm0,xmm0,dword [c05]
  call rowsetup
  imul eax,r12d,OW
  mov rdi,[mptr]
  add rdi,rax
  xor ebx,ebx
 .x:
  vmovd xmm0,ebx
  vpbroadcastd ymm0,xmm0
  vpaddd ymm0,ymm0,[iota]
  vcvtdq2ps ymm0,ymm0
  vaddps ymm0,ymm0,[c05]
  vmulps ymm0,ymm0,[cfsc]
  vsubps ymm0,ymm0,[c05]
  call sample8
  vmulps ymm0,ymm0,[yR]
  vmulps ymm1,ymm1,[yG]
  vmulps ymm2,ymm2,[yB]
  vaddps ymm0,ymm0,ymm1
  vaddps ymm0,ymm0,ymm2
  vaddps ymm0,ymm0,[c16]
  vcvtps2dq ymm0,ymm0
  vextracti128 xmm1,ymm0,1
  vpackusdw xmm0,xmm0,xmm1
  vpackuswb xmm0,xmm0,xmm0
  vmovq [rdi+rbx],xmm0
  add ebx,8
  cmp ebx,OW
  jb .x
  test r12d,1
  jnz .ny
  ; barwa: co drugi wiersz i kolumna
  vcvtsi2ss xmm0,xmm0,r12d
  vaddss xmm0,xmm0,dword [c1]
  call rowsetup
  mov eax,r12d
  shr eax,1
  add eax,OH
  imul eax,eax,OW
  mov rdi,[mptr]
  add rdi,rax
  xor ebx,ebx
 .c:
  vmovd xmm0,ebx
  vpbroadcastd ymm0,xmm0
  vpaddd ymm0,ymm0,[iota]
  vpaddd ymm0,ymm0,[iota]
  vcvtdq2ps ymm0,ymm0
  vaddps ymm0,ymm0,[c05]
  vmulps ymm0,ymm0,[cfsc]
  vsubps ymm0,ymm0,[c05]
  call sample8
  vmulps ymm3,ymm0,[uR]
  vmulps ymm4,ymm1,[uG]
  vmulps ymm5,ymm2,[uB]
  vaddps ymm3,ymm3,ymm4
  vaddps ymm3,ymm3,ymm5
  vaddps ymm3,ymm3,[c128]
  vmulps ymm0,ymm0,[uB]      ; V: ten sam wspolczynnik 0.4392 dla R
  vmulps ymm1,ymm1,[vG]
  vmulps ymm2,ymm2,[vB_]
  vaddps ymm0,ymm0,ymm1
  vaddps ymm0,ymm0,ymm2
  vaddps ymm0,ymm0,[c128]
  vcvtps2dq ymm3,ymm3
  vcvtps2dq ymm0,ymm0
  vpslld ymm0,ymm0,8
  vpor ymm0,ymm0,ymm3
  vextracti128 xmm1,ymm0,1
  vpackusdw xmm0,xmm0,xmm1
  vmovdqu [rdi+rbx],xmm0
  add ebx,16
  cmp ebx,OW
  jb .c
 .ny:
  inc r12d
  jmp .y
 .e:
  vzeroupper
  LEAVEF
