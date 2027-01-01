; ============================================================
;  rysuj.inc - linie, plamy swiatla, tekst, tekstury proceduralne
;  line/blob niszcza tylko: rax rcx rdx r8-r11 xmm0-xmm7 xmm15
; ============================================================

; linia addytywna z antyaliasingiem: xmm0..3 = x0 y0 x1 y1, eax = 0RRGGBBh
line:
  push rbx rsi rdi r12
  vmovd xmm7,eax
  vpmovzxbw xmm7,xmm7
  vsubss xmm4,xmm2,xmm0
  vsubss xmm5,xmm3,xmm1
  vandps xmm2,xmm4,dqword [absm]
  vandps xmm3,xmm5,dqword [absm]
  mov ebx,W*4                ; sasiad w pionie (linia x-major)
  xor r12d,r12d
  vcomiss xmm2,xmm3
  jae @f
  mov ebx,4
  inc r12d
 @@:
  vmaxss xmm6,xmm2,xmm3
  vcvttss2si ecx,xmm6
  inc ecx
  cmp ecx,4000
  ja .e
  vcvtsi2ss xmm6,xmm6,ecx
  F xmm3,65536.0
  vdivss xmm6,xmm3,xmm6
  vmulss xmm4,xmm4,xmm6
  vmulss xmm5,xmm5,xmm6
  vmulss xmm0,xmm0,xmm3
  vmulss xmm1,xmm1,xmm3
  vcvttss2si r8d,xmm0
  vcvttss2si r9d,xmm1
  vcvttss2si r10d,xmm4
  vcvttss2si r11d,xmm5
  mov rsi,[buf]
 .l:
  mov eax,r8d
  sar eax,16
  cmp eax,W-1
  jae .s
  mov edx,r9d
  sar edx,16
  cmp edx,H-1
  jae .s
  imul edx,edx,W
  add edx,eax
  lea rdi,[rsi+rdx*4]
  movzx eax,r9w
  test r12d,r12d
  jz @f
  movzx eax,r8w
 @@:
  vmovd xmm1,eax
  xor eax,0FFFFh
  vmovd xmm0,eax
  vpshuflw xmm0,xmm0,0
  vpshuflw xmm1,xmm1,0
  vpmulhuw xmm0,xmm0,xmm7
  vpmulhuw xmm1,xmm1,xmm7
  vpackuswb xmm0,xmm0,xmm0
  vpackuswb xmm1,xmm1,xmm1
  vmovd xmm2,[rdi]
  vpaddusb xmm0,xmm0,xmm2
  vmovd [rdi],xmm0
  vmovd xmm2,[rdi+rbx]
  vpaddusb xmm1,xmm1,xmm2
  vmovd [rdi+rbx],xmm1
 .s:
  add r8d,r10d
  add r9d,r11d
  dec ecx
  jnz .l
 .e:
  pop r12 rdi rsi rbx
  ret

; plama swiatla: xmm0=x xmm1=y xmm2=promien eax=kolor
blob:
  push rbx rsi rdi
  vmovd xmm7,eax
  vpmovzxbd xmm7,xmm7
  vcvtdq2ps xmm7,xmm7
  vsubss xmm3,xmm0,xmm2
  vcvttss2si r8d,xmm3
  vaddss xmm3,xmm0,xmm2
  vcvttss2si r10d,xmm3
  vsubss xmm3,xmm1,xmm2
  vcvttss2si r9d,xmm3
  vaddss xmm3,xmm1,xmm2
  vcvttss2si r11d,xmm3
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
  vmulss xmm2,xmm2,xmm2
  F xmm3,1.0
  vdivss xmm2,xmm3,xmm2      ; 1/r^2
 .y:
  cmp r9d,r11d
  jg .e
  vcvtsi2ss xmm4,xmm4,r9d
  vsubss xmm4,xmm4,xmm1
  vmulss xmm4,xmm4,xmm4
  imul eax,r9d,W*4
  mov rdi,[buf]
  add rdi,rax
  movsxd rcx,r8d
 .x:
  cmp ecx,r10d
  jg .ny
  vcvtsi2ss xmm5,xmm5,ecx
  vsubss xmm5,xmm5,xmm0
  vmulss xmm5,xmm5,xmm5
  vaddss xmm5,xmm5,xmm4
  vmulss xmm5,xmm5,xmm2
  vsubss xmm5,xmm3,xmm5
  vxorps xmm6,xmm6,xmm6
  vcomiss xmm5,xmm6
  jbe .n
  vmulss xmm5,xmm5,xmm5
  vshufps xmm5,xmm5,xmm5,0
  vmulps xmm5,xmm5,xmm7
  vcvtps2dq xmm5,xmm5
  vpackusdw xmm5,xmm5,xmm5
  vpackuswb xmm5,xmm5,xmm5
  vmovd xmm6,[rdi+rcx*4]
  vpaddusb xmm5,xmm5,xmm6
  vmovd [rdi+rcx*4],xmm5
 .n:
  inc ecx
  jmp .x
 .ny:
  inc r9d
  jmp .y
 .e:
  pop rdi rsi rbx
  ret

if defined LINUX
 include 'napisy.inc'
else
; ------------------------------------------------------------
;  Tekst: GDI rysuje litery do osobnej warstwy, my ja dodajemy
; ------------------------------------------------------------
macro MKFONT i,h,w,name
{ invoke CreateFontW,h,0,0,0,w,0,0,0,1,0,0,4,0,name
  mov [fonts+i*8],rax }

SCRW = 12288
SCRH = 80

text_init:
  push rbp
  mov rbp,rsp
  MKFONT 0,-23,600,fnCon
  MKFONT 1,-66,700,fnBah
  MKFONT 2,-30,400,fnBah
  MKFONT 3,-60,700,fnCon
  invoke CreateCompatibleDC,0
  mov [tdc],rax
  invoke CreateDIBSection,[tdc],bmiT,0,tbits,0,0
  invoke SelectObject,[tdc],rax
  invoke SetBkMode,[tdc],1
  ; pasek scrollera
  invoke CreateCompatibleDC,0
  mov [sdc],rax
  invoke CreateDIBSection,[sdc],bmiS,0,sbits,0,0
  invoke SelectObject,[sdc],rax
  invoke SetBkMode,[sdc],1
  invoke SetTextColor,[sdc],0FFFFFFh
  invoke SelectObject,[sdc],[fonts+3*8]
  invoke TextOutW,[sdc],0,4,scrollTxt,scrollLen
  invoke GetTextExtentPoint32W,[sdc],scrollTxt,scrollLen,scrollSz
  invoke GdiFlush
  leave
  ret

; wpis TXT: rozmiar,t0,t1,x,y,font,kolor,znaki/s,dlugosc,tekst
text_draw:
  push rbp
  mov rbp,rsp
  mov [txtAny],0
  mov rbx,texts
 .n:
  cmp dword [rbx],0
  je .done
  vmovss xmm0,[T]
  vcomiss xmm0,[rbx+4]
  jb .skip
  vcomiss xmm0,[rbx+8]
  jae .skip
  cmp [txtAny],0
  jne @f
  mov [txtAny],1
  mov rdi,[tbits]
  xor eax,eax
  mov ecx,W*H
  rep stosd
 @@:
  vsubss xmm0,xmm0,[rbx+4]
  vmulss xmm0,xmm0,[rbx+28]
  vcvttss2si esi,xmm0
  cmp esi,[rbx+32]
  jle @f
  mov esi,[rbx+32]
 @@:
  mov eax,[rbx+20]
  invoke SelectObject,[tdc],[fonts+rax*8]
  invoke SetTextColor,[tdc],dword [rbx+24]
  mov edi,[rbx+12]
  xor edx,edx
  test edi,edi
  jns @f
  mov edi,W/2
  mov edx,6                  ; TA_CENTER
 @@:
  invoke SetTextAlign,[tdc],edx
  xor edx,edx
  cmp dword [rbx+20],1
  jne @f
  mov edx,5
 @@:
  invoke SetTextCharacterExtra,[tdc],edx
  lea r9,[rbx+36]
  invoke TextOutW,[tdc],edi,dword [rbx+16],r9,esi
 .skip:
  mov eax,[rbx]
  add rbx,rax
  jmp .n
 .done:
  cmp [txtAny],0
  je .e
  invoke GdiFlush
  cmp [txtDis],0
  je @f
  call text_dissolve
 @@:
  mov rsi,[tbits]
  mov rdi,[buf]
  xor ecx,ecx
 .a:
  vmovdqu ymm0,[rsi+rcx]
  vpaddusb ymm0,ymm0,[rdi+rcx]
  vmovdqu [rdi+rcx],ymm0
  add ecx,32
  cmp ecx,W*H*4
  jb .a
  vzeroupper
 .e:
  leave
  ret

end if

; ------------------------------------------------------------
;  Mapa swiata 512x256 (float) z zakresow dlugosci geogr.
; ------------------------------------------------------------
gen_map:
  push rbp
  mov rbp,rsp
  mov rsi,landRows
  xor r8d,r8d                ; pas 5 stopni
 .row:
  movsx eax,word [rsi]
  add rsi,2
  cmp eax,-1
  je .next
  movsx edx,word [rsi]
  add rsi,2
  ; stopnie 0..360 -> 0..512
  shl eax,9
  shl edx,9
  mov r9d,edx
  xor edx,edx
  mov ecx,360
  div ecx
  mov r10d,eax               ; od
  mov eax,r9d
  xor edx,edx
  div ecx
  mov r11d,eax               ; do
  ; wiersze r8*256/36 .. (r8+1)*256/36
  mov eax,r8d
  shl eax,8
  xor edx,edx
  mov ecx,36
  div ecx
  mov r9d,eax
  lea eax,[r8+1]
  shl eax,8
  xor edx,edx
  div ecx
  mov ebx,eax
 .y:
  cmp r9d,ebx
  jae .row
  mov eax,r9d
  shl eax,11
  mov rdi,[map]
  add rdi,rax
  mov ecx,r10d
 .x:
  cmp ecx,r11d
  jae @f
  mov dword [rdi+rcx*4],1.0
  inc ecx
  jmp .x
 @@:
  inc r9d
  jmp .y
 .next:
  inc r8d
  cmp r8d,36
  jb .row
  ; szum + wygladzenie (3 przebiegi srednia krzyzowa)
  mov rdi,[map]
  xor ebx,ebx
 .nz:
  mov eax,ebx
  mov edx,77
  call hash32
  shr eax,8
  vcvtsi2ss xmm0,xmm0,eax
  MULF xmm0,0.00000004768      ; 0.8/2^24
  ADDF xmm0,-0.4
  vaddss xmm0,xmm0,[rdi+rbx*4]
  vmovss [rdi+rbx*4],xmm0
  inc ebx
  cmp ebx,512*256
  jb .nz
  mov edx,5
  F xmm5,0.2
 .p:
  mov ecx,512
 .s:
  vmovss xmm0,[rdi+rcx*4]
  vaddss xmm0,xmm0,[rdi+rcx*4-4]
  vaddss xmm0,xmm0,[rdi+rcx*4+4]
  vaddss xmm0,xmm0,[rdi+rcx*4-2048]
  vaddss xmm0,xmm0,[rdi+rcx*4+2048]
  vmulss xmm0,xmm0,xmm5
  vmovss [rdi+rcx*4],xmm0
  inc ecx
  cmp ecx,512*255
  jb .s
  dec edx
  jnz .p
  leave
  ret

; ------------------------------------------------------------
;  Tekstura obwodu drukowanego 256x256 (float): sciezki + pola
; ------------------------------------------------------------
gen_circuit:
  push rbp
  mov rbp,rsp
  mov rdi,[tex]
  xor r15d,r15d              ; numer sciezki
 .trace:
  mov eax,r15d
  mov edx,1234
  call hash32
  mov r8d,eax
  and r8d,0F8h               ; x na siatce co 8
  mov r9d,eax
  shr r9d,8
  and r9d,0F8h
  call .pad
  mov r14d,7                 ; odcinki
 .seg:
  imul eax,r15d,16
  add eax,r14d
  mov edx,99
  call hash32
  mov ecx,eax
  shr ecx,20
  and ecx,31
  add ecx,8
  and ecx,38h
  and eax,3
  movsx r10d,byte [dirs+rax*2]
  movsx r11d,byte [dirs+rax*2+1]
 .st:
  and r8d,255
  and r9d,255
  mov eax,r9d
  shl eax,8
  add eax,r8d
  mov dword [rdi+rax*4],0.55
  lea edx,[r8+1]
  and edx,255
  mov eax,r9d
  shl eax,8
  add eax,edx
  mov dword [rdi+rax*4],0.4
  add r8d,r10d
  add r9d,r11d
  dec ecx
  jnz .st
  dec r14d
  jnz .seg
  call .pad
  inc r15d
  cmp r15d,46
  jb .trace
  leave
  ret
 .pad:                       ; pole lutownicze 5x5
  mov r12d,-2
 .py:
  mov r13d,-2
 .pxx:
  lea eax,[r9+r12]
  and eax,255
  shl eax,8
  lea edx,[r8+r13]
  and edx,255
  add eax,edx
  mov dword [rdi+rax*4],1.0
  inc r13d
  cmp r13d,2
  jle .pxx
  inc r12d
  cmp r12d,2
  jle .py
  ret
