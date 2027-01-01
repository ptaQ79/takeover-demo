; ============================================================
;  SINGULARITY - wersja na Linuksa x86-64 (X11, OpenGL, ALSA)
;  Budowanie: fasm -m 262144 src/linux.asm singularity
;
;  ./singularity        pelny ekran        ESC = wyjscie
;  ./singularity -w     w oknie
;  ./singularity -t     zapis 160 klatek .bmp i music.wav do
;                       biezacego katalogu, bez okna
;
;  Sceny, muzyka i post sa wspolne z wersja Windows (demo.asm).
; ============================================================
format ELF64 executable 3
entry start

LINUX = 1
LANG_EN = 1
include 'makra.inc'

W = 960
H = 540
SW = W/4
SH = H/4
RATE = 44100
SECS = 320
NS = RATE*SECS
NSA = NS+RATE*2             ; zapas

macro cc name { call [c_#name] }     ; funkcja z biblioteki (SysV ABI)

segment interpreter readable
  db '/lib64/ld-linux-x86-64.so.2',0

; --- import: biblioteki i funkcje, bez linkera ---
macro lib [name]
{ common local ..n
  ..n = 0
 forward
  dq 1,name#_so-dynstr }
macro syms [n]
{ local s
 common
  align 8
  dynsym: dq 0,0,0
 forward
  dd s-dynstr
  db 12h,0
  dw 0
  dq 0,0
 common
  NSYM = ($-dynsym)/24
  dynstr db 0
  libc_so db 'libc.so.6',0
  libdl_so db 'libdl.so.2',0
  libpthread_so db 'libpthread.so.0',0
  libX11_so db 'libX11.so.6',0
  libGL_so db 'libGL.so.1',0
 forward
  s db `n,0
 common
  DYNSTRSZ = $-dynstr
  align 8
  dynrela:
  i = 1
 forward
  dq c_#n,(i shl 32)+6,0
  i = i+1
 common
  DYNRELASZ = $-dynrela
  dynhash dd 1,NSYM,1
  repeat NSYM
   if % = NSYM
    dd 0
   else
    dd %
   end if
  end repeat
 common
  segment readable writeable
  align 8
 forward
  c_#n dq 0 }

segment dynamic readable
  dq 1,libc_so-dynstr, 1,libdl_so-dynstr, 1,libpthread_so-dynstr
  dq 1,libX11_so-dynstr, 1,libGL_so-dynstr
  dq 5,dynstr, 10,DYNSTRSZ, 6,dynsym, 11,24
  dq 7,dynrela, 8,DYNRELASZ, 9,24, 4,dynhash, 0,0

segment readable
syms __libc_start_main,sysconf,pthread_create,dlopen,dlsym,\
  XOpenDisplay,XDefaultScreen,XRootWindow,XDisplayWidth,XDisplayHeight,\
  XCreateColormap,XCreateWindow,XStoreName,XInternAtom,XSetWMProtocols,\
  XChangeProperty,XMapRaised,XPending,XNextEvent,XLookupKeysym,\
  XCreateBitmapFromData,XCreatePixmapCursor,XCloseDisplay,\
  glXChooseVisual,glXCreateContext,glXMakeCurrent,glXSwapBuffers,\
  glXQueryExtensionsString,glXGetProcAddressARB,strstr,\
  glEnable,glTexParameteri,glTexImage2D,glTexSubImage2D,glViewport,glClear,\
  glBegin,glEnd,glTexCoord2f,glVertex2f

segment gnustack readable writeable

segment readable executable

start:
  xor ebp,ebp
  mov r9,rdx
  pop rsi
  mov rdx,rsp
  and rsp,-16
  push rax
  push rsp
  xor r8d,r8d
  xor ecx,ecx
  mov rdi,main
  cc __libc_start_main
  hlt

; wypisz komunikat rsi (zakonczony zerem) na stderr
say:
  xor edx,edx
 @@:
  inc edx
  cmp byte [rsi+rdx],0
  jne @b
  mov edi,2
  mov eax,1
  syscall
  ret

die:                         ; komunikat rsi i kod 1
  call say
  mov edi,1
quit:                        ; edi = kod wyjscia
  mov eax,231
  syscall

clock:                       ; rax = zegar monotoniczny w ns
  push rsi rdi rcx r11
  sub rsp,16
  mov eax,228
  mov edi,1
  mov rsi,rsp
  syscall
  imul rax,[rsp],1000000000
  add rax,[rsp+8]
  add rsp,16
  pop r11 rcx rdi rsi
  ret

main:                        ; edi=argc, rsi=argv
  push rbp
  mov rbp,rsp
  ; --- parametry ---
 .arg:
  add rsi,8
  mov rax,[rsi]
  test rax,rax
  jz .argdone
 .pre:
  mov cl,[rax]
  cmp cl,'-'
  je .sk
  cmp cl,'/'
  jne .let
 .sk:
  inc rax
  jmp .pre
 .let:
  or cl,20h
  cmp cl,'w'
  jne @f
  mov [optW],1
 @@:
  cmp cl,'t'
  jne .arg
  mov [optT],1
  jmp .arg
 .argdone:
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
  mov rsi,msgCpu
  jmp die
 .avxok:
  ; --- pamiec ---
  mov eax,9                  ; mmap
  xor edi,edi
  mov esi,MEMTOTAL
  mov edx,3
  mov r10d,22h
  mov r8,-1
  xor r9d,r9d
  syscall
  cmp rax,-4096
  jb @f
  mov rsi,msgMem
  jmp die
 @@:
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
  ; najpierw ekran: brak serwera X ma wyjsc od razu, nie po syntezie
  cmp [optT],0
  jne @f
  xor edi,edi
  cc XOpenDisplay
  mov [dpy],rax
  test rax,rax
  jnz @f
  mov rsi,msgDpy
  jmp die
 @@:
  fldcw [fpucw]              ; x87 jak w Windows: 53 bity
  call pool_init
  call text_init
  call gen_map
  call gen_circuit
  call morf_init
  call face_init
  call music_render
  vzeroupper
  cmp [optT],0
  jne test_mode
  call window_init
  call clock
  mov [qp0],rax
  call sound_init

 .loop:
  mov rdi,[dpy]
  cc XPending
  test eax,eax
  jz .nomsg
  mov rdi,[dpy]
  mov rsi,xev
  cc XNextEvent
  mov eax,dword [xev]
  cmp eax,2                  ; KeyPress
  jne @f
  mov rdi,xev
  xor esi,esi
  cc XLookupKeysym
  cmp eax,0FF1Bh
  je .quit
  jmp .loop
 @@:
  cmp eax,22                 ; ConfigureNotify
  jne @f
  mov eax,dword [xev+56]
  mov [winW],eax
  mov eax,dword [xev+60]
  mov [winH],eax
  jmp .loop
 @@:
  cmp eax,33                 ; ClientMessage
  jne .loop
  mov rax,qword [xev+56]
  cmp rax,[aDel]
  jne .loop
  jmp .quit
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
  mov rdi,[dpy]
  cc XCloseDisplay
  xor edi,edi
  jmp quit

; ------------------------------------------------------------
;  Okno X11 + GLX
; ------------------------------------------------------------
window_init:
  push rbp
  mov rbp,rsp
  push rbx r12
  mov rdi,[dpy]
  cc XDefaultScreen
  mov [scr],eax
  mov rdi,[dpy]
  mov esi,eax
  mov rdx,glxAttr
  cc glXChooseVisual
  test rax,rax
  jnz @f
  mov rsi,msgGl
  jmp die
 @@:
  mov rbx,rax                ; XVisualInfo
  mov rdi,[dpy]
  mov esi,[scr]
  cc XRootWindow
  mov [root],rax
  mov rdi,[dpy]
  mov rsi,rax
  mov rdx,[rbx]
  xor ecx,ecx
  cc XCreateColormap
  mov qword [xattr+96],rax
  mov qword [xattr+72],20001h ; KeyPress + StructureNotify
  mov [winW],1280
  mov [winH],720
  mov r12d,280Ah             ; tlo, ramka, zdarzenia, paleta
  cmp [optW],0
  jne .size
  mov rdi,[dpy]
  mov esi,[scr]
  cc XDisplayWidth
  mov [winW],eax
  mov rdi,[dpy]
  mov esi,[scr]
  cc XDisplayHeight
  mov [winH],eax
  ; pusty kursor
  mov rdi,[dpy]
  mov rsi,[root]
  mov rdx,xcol
  mov ecx,1
  mov r8d,1
  cc XCreateBitmapFromData
  mov rdi,[dpy]
  mov rsi,rax
  mov rdx,rax
  mov rcx,xcol
  mov r8,xcol
  xor r9d,r9d
  push 0
  push 0
  cc XCreatePixmapCursor
  add rsp,16
  mov qword [xattr+104],rax
  or r12d,4000h
 .size:
  mov rdi,[dpy]
  mov rsi,[root]
  xor edx,edx
  xor ecx,ecx
  mov r8d,[winW]
  mov r9d,[winH]
  push xattr
  push r12
  push qword [rbx]
  push 1
  mov eax,[rbx+20]
  push rax
  push 0
  cc XCreateWindow
  add rsp,48
  mov [win],rax
  mov rdi,[dpy]
  mov rsi,rax
  mov rdx,winName
  cc XStoreName
  mov rdi,[dpy]
  mov rsi,sDel
  xor edx,edx
  cc XInternAtom
  mov [aDel],rax
  mov rdi,[dpy]
  mov rsi,[win]
  mov rdx,aDel
  mov ecx,1
  cc XSetWMProtocols
  cmp [optW],0
  jne .map
  mov rdi,[dpy]
  mov rsi,sFull
  xor edx,edx
  cc XInternAtom
  mov [aFull],rax
  mov rdi,[dpy]
  mov rsi,sState
  xor edx,edx
  cc XInternAtom
  mov rdi,[dpy]
  mov rsi,[win]
  mov rdx,rax
  mov ecx,4                  ; XA_ATOM
  mov r8d,32
  xor r9d,r9d
  push 1
  push aFull
  cc XChangeProperty
  add rsp,16
 .map:
  mov rdi,[dpy]
  mov rsi,[win]
  cc XMapRaised
  mov rdi,[dpy]
  mov rsi,rbx
  xor edx,edx
  mov ecx,1
  cc glXCreateContext
  test rax,rax
  jnz @f
  mov rsi,msgGl
  jmp die
 @@:
  mov rdi,[dpy]
  mov rsi,[win]
  mov rdx,rax
  cc glXMakeCurrent
  ; synchronizacja z ekranem
  mov rdi,[dpy]
  mov esi,[scr]
  cc glXQueryExtensionsString
  test rax,rax
  jz .noswap
  mov r12,rax
  mov rdi,rax
  mov rsi,sExtX
  cc strstr
  test rax,rax
  jz .mesa
  mov rdi,sSwX
  cc glXGetProcAddressARB
  test rax,rax
  jz .mesa
  mov rdi,[dpy]
  mov rsi,[win]
  mov edx,1
  call rax
  jmp .noswap
 .mesa:
  mov rdi,r12
  mov rsi,sExtM
  cc strstr
  test rax,rax
  jz .noswap
  mov rdi,sSwM
  cc glXGetProcAddressARB
  test rax,rax
  jz .noswap
  mov edi,1
  call rax
 .noswap:
  mov edi,0DE1h
  cc glEnable
  mov ebx,4
 .tp:
  mov edi,0DE1h
  mov esi,[texPar+rbx*8-8]
  mov edx,[texPar+rbx*8-4]
  cc glTexParameteri
  dec ebx
  jnz .tp
  mov edi,0DE1h
  xor esi,esi
  mov edx,8058h
  mov ecx,W
  mov r8d,H
  xor r9d,r9d
  push 0
  push 0
  push 1401h
  push 80E1h
  cc glTexImage2D
  add rsp,32
  pop r12 rbx
  leave
  ret

present:
  push rbp
  mov rbp,rsp
  push rbx
  push rbx
  mov eax,[winW]
  mov ecx,[winH]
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
  mov edi,eax
  mov esi,ecx
  mov edx,r8d
  mov ecx,r9d
  cc glViewport
  mov edi,4000h
  cc glClear
  mov edi,0DE1h
  xor esi,esi
  xor edx,edx
  xor ecx,ecx
  mov r8d,W
  mov r9d,H
  push 0
  push [out_]
  push 1401h
  push 80E1h
  cc glTexSubImage2D
  add rsp,32
  mov edi,7
  cc glBegin
  xor ebx,ebx
 .v:
  movss xmm0,[quad+rbx]
  movss xmm1,[quad+rbx+4]
  cc glTexCoord2f
  movss xmm0,[quad+rbx+8]
  movss xmm1,[quad+rbx+12]
  cc glVertex2f
  add ebx,16
  cmp ebx,64
  jb .v
  cc glEnd
  mov rdi,[dpy]
  mov rsi,[win]
  cc glXSwapBuffers
  ; bez synchronizacji pionowej: nie wiecej niz 250 klatek/s
  call clock
  mov rcx,rax
  sub rcx,[lastF]
  mov [lastF],rax
  mov eax,4000000
  sub rax,rcx
  jle @f
  add [lastF],rax
  mov [nap+8],rax
  mov rdi,nap
  xor esi,esi
  mov eax,35
  syscall
 @@:
  pop rbx
  pop rbx
  leave
  ret

; ------------------------------------------------------------
;  Dzwiek: ALSA ladowana w locie; bez niej demo gra bez dzwieku
; ------------------------------------------------------------
sound_init:
  push rbp
  mov rbp,rsp
  push rbx r12
  mov rdi,sAlsa
  mov esi,2
  cc dlopen
  test rax,rax
  jz .no
  mov r12,rax
  xor ebx,ebx
 .sym:
  mov rdi,r12
  mov rsi,[alsaN+rbx*8]
  cc dlsym
  test rax,rax
  jz .no
  mov [alsaF+rbx*8],rax
  inc ebx
  cmp ebx,5
  jb .sym
  mov rdi,pcmH
  mov rsi,sDef
  xor edx,edx
  xor ecx,ecx
  xor eax,eax
  call [snd_open]
  test eax,eax
  js .no
  mov rdi,[pcmH]
  mov esi,2                  ; S16_LE
  mov edx,3                  ; RW_INTERLEAVED
  mov ecx,2
  mov r8d,RATE
  mov r9d,1
  push 0
  push 250000                ; bufor 250 ms
  call [snd_params]
  add rsp,16
  test eax,eax
  js .no
  mov rdi,tid
  xor esi,esi
  mov rdx,audio_thread
  xor ecx,ecx
  cc pthread_create
  jmp .e
 .no:
  mov rsi,msgSnd
  call say
 .e:
  pop r12 rbx
  leave
  ret

audio_thread:
  push rbx r12 r13
  xor ebx,ebx                ; zapisane ramki
 .l:
  mov edx,NS
  sub edx,ebx
  jz .e
  mov eax,1024
  cmp edx,eax
  cmova edx,eax
  mov rsi,[pcm]
  lea rsi,[rsi+rbx*4]
  mov rdi,[pcmH]
  call [snd_write]
  test rax,rax
  jns .ok
  mov rdi,[pcmH]
  mov esi,eax
  mov edx,1
  call [snd_recover]
  test eax,eax
  jns .l
  mov [sound],0
  jmp .e
 .ok:
  add ebx,eax
  ; przesuniecie zegara wzgledem tego, co slychac
  mov rdi,[pcmH]
  mov rsi,dly
  call [snd_delay]
  test eax,eax
  js .l
  mov rax,rbx
  sub rax,[dly]
  jle .l
  cvtsi2sd xmm0,rax
  divsd xmm0,[dRate]
  call clock
  sub rax,[qp0]
  cvtsi2sd xmm1,rax
  divsd xmm1,[d1e9]
  subsd xmm0,xmm1
  movsd [aOff],xmm0
  mov [sound],1
  jmp .l
 .e:
  xor eax,eax
  pop r13 r12 rbx
  ret

; czas dema: zegar lagodnie dociagany do pozycji audio
get_time:
  call clock
  sub rax,[qp0]
  cvtsi2sd xmm0,rax
  divsd xmm0,[d1e9]
  addsd xmm0,[toff]
  cmp [sound],0
  je @f
  movsd xmm1,[aOff]
  subsd xmm1,[toff]
  mulsd xmm1,[d002]
  addsd xmm1,[toff]
  movsd [toff],xmm1
 @@:
  xorpd xmm1,xmm1
  maxsd xmm0,xmm1
  cvtsd2ss xmm0,xmm0
  ret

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
  call clock
  mov [qp0],rax
  call render_frame
  call clock
  sub rax,[qp0]
  xor edx,edx
  mov ecx,1000
  div rcx
  mov dword [bmph+6],eax     ; czas klatki w us w polu "reserved"
  mov eax,[tIdx]
  mov ecx,10
  mov ebx,3
 .dg:
  xor edx,edx
  div ecx
  add edx,'0'
  mov [lfname+rbx],dl
  dec ebx
  jnz .dg
  mov rdi,lfname
  mov rsi,bmph
  mov edx,54
  mov r14,[out_]
  mov r13d,W*H*4
  call save
  mov r15d,[tIdx]
  inc r15d
  cmp r15d,SECS/2
  jb .f
  mov rdi,lwname
  mov rsi,wavh
  mov edx,44
  mov r14,[pcm]
  mov r13d,NS*4
  call save
  xor edi,edi
  jmp quit

save:                        ; rdi=nazwa, rsi/edx=naglowek, r14/r13=dane
  push rsi rdx
  mov eax,2
  mov esi,241h               ; O_WRONLY|O_CREAT|O_TRUNC
  mov edx,1A4h               ; 0644
  syscall
  pop rdx rsi
  test eax,eax
  js .err
  mov edi,eax
  mov eax,1
  syscall
 .w:
  mov eax,1
  mov rsi,r14
  mov rdx,r13
  syscall
  test rax,rax
  jle .err
  add r14,rax
  sub r13,rax
  jnz .w
  mov eax,3
  syscall
  ret
 .err:
  mov rsi,msgWr
  jmp die

; ------------------------------------------------------------
;  Pula watkow: PARFOR wywoluje [pf_func](ecx=0..H-1)
;  Semafor na futeksie: syscall niszczy tylko rax, rcx, r11
; ------------------------------------------------------------
pool_init:
  push rbp
  mov rbp,rsp
  push rbx rbx
  mov edi,84                 ; _SC_NPROCESSORS_ONLN
  cc sysconf
  cmp eax,16
  jbe @f
  mov eax,16
 @@:
  dec eax
  mov [workers],eax
  mov dword [pf_row],1000000
  mov ebx,eax
 .t:
  test ebx,ebx
  jle .d
  mov rdi,tid
  xor esi,esi
  mov rdx,worker
  xor ecx,ecx
  cc pthread_create
  test eax,eax
  jz @f
  dec [workers]
 @@:
  dec ebx
  jmp .t
 .d:
  pop rbx rbx
  leave
  ret

worker:
  sub rsp,8
  fldcw [fpucw]
 .w:
  mov eax,dword [sem]
 .try:
  test eax,eax
  jz .sleep
  lea ecx,[rax-1]
  lock cmpxchg dword [sem],ecx
  jne .try
  call pf_work
  jmp .w
 .sleep:
  mov eax,202                ; futex WAIT_PRIVATE, dopoki sem = 0
  mov rdi,sem
  mov esi,128
  xor edx,edx
  xor r10d,r10d
  syscall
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

parfor:                      ; rax = funkcja; zachowuje rsi, rdi jak w Windows
  push rbp
  mov rbp,rsp
  mov [pf_func],rax
  mov [pf_done],0
  mov eax,0
  xchg [pf_row],eax
  mov edx,[workers]
  test edx,edx
  jle @f
  push rsi rdi
  lock add dword [sem],edx
  mov eax,202                ; futex WAKE_PRIVATE
  mov rdi,sem
  mov esi,129
  syscall
  pop rdi rsi
 @@:
  call pf_work
 .s:
  pause
  cmp [pf_done],H
  jb .s
  leave
  ret

include 'klatka.inc'
include 'rysuj.inc'
include 'sceny.inc'
include 'figury.inc'
include 'sceny2.inc'
include 'uprzaz.inc'
include 'przerywniki.inc'
include 'osobliwosc.inc'
include 'muzyka.inc'

segment readable writeable
align 8
glxAttr dd 4,5,8,8,9,8,10,8,0
texPar dd 2801h,2601h,2800h,2601h,2802h,812Fh,2803h,812Fh
align 8
d1e9 dq 1000000000.0
nap dq 0,0
alsaN dq sA0,sA1,sA2,sA3,sA4
sA0 db 'snd_pcm_open',0
sA1 db 'snd_pcm_set_params',0
sA2 db 'snd_pcm_writei',0
sA3 db 'snd_pcm_recover',0
sA4 db 'snd_pcm_delay',0
sAlsa db 'libasound.so.2',0
sDef db 'default',0
sDel db 'WM_DELETE_WINDOW',0
sState db '_NET_WM_STATE',0
sFull db '_NET_WM_STATE_FULLSCREEN',0
sExtX db 'GLX_EXT_swap_control',0
sExtM db 'GLX_MESA_swap_control',0
sSwX db 'glXSwapIntervalEXT',0
sSwM db 'glXSwapIntervalMESA',0
winName db 'SINGULARITY',0
lfname db 'f000.bmp',0
lwname db 'music.wav',0
msgCpu db 'This demo requires a CPU with AVX2.',10,0
msgMem db 'Not enough memory (about 450 MB needed).',10,0
msgDpy db 'Cannot open an X11 display.',10,0
msgGl db 'Cannot create an OpenGL window.',10,0
msgSnd db 'No ALSA sound (libasound.so.2), playing silently.',10,0
msgWr db 'Cannot write to the current directory.',10,0
fpucw dw 27Fh
litTab file 'litery.dat':0,4*96*8
litDat file 'litery.dat':4*96*8
include 'dane.inc'
align 8
dpy rq 1
root rq 1
win rq 1
aDel rq 1
aFull rq 1
tid rq 1
pcmH rq 1
dly rq 1
aOff rq 1
lastF rq 1
alsaF:
snd_open rq 1
snd_params rq 1
snd_write rq 1
snd_recover rq 1
snd_delay rq 1
dtDst rq 1
xev rb 192
xattr rb 112
xcol rb 16
scr rd 1
winW rd 1
winH rd 1
dtW rd 1
dtH rd 1
dtGap rd 1
dtLut rd 16
align 32
txtLay rd W*H
scrLay rd SCRW*SCRH
