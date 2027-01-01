; ============================================================
;  napisy.inc - tekst w wersji na Linuksa: litery z litery.dat
;  (4 bity krycia, RLE) zamiast GDI. Tabele i strumien robi czcionki.py
; ============================================================
SCRW = 12288
SCRH = 80

text_init:
  mov [tbits],txtLay
  mov [sbits],scrLay
  ; pasek scrollera
  mov rsi,scrollTxt
  mov ecx,scrollLen
  xor edi,edi
  mov r8d,4
  mov r9d,3
  mov r10d,0FFFFFFh
  mov [dtDst],scrLay
  mov [dtW],SCRW
  mov [dtH],SCRH
  call draw_text
  mov [scrollSz],edi
  ret

; szerokosc napisu: rsi=tekst, ecx=liczba, r9d=font -> eax
text_width:
  push rsi rcx rdx rdi
  imul edi,r9d,96*8
  xor eax,eax
  jmp .t
 .l:
  movzx edx,word [rsi]
  add rsi,2
  movzx edx,byte [litTab+rdi+(rdx-32)*8]
  add eax,edx
  dec ecx
 .t:
  test ecx,ecx
  jg .l
  pop rdi rdx rcx rsi
  ret

; rsi=tekst (UTF-16), ecx=liczba, edi=x, r8d=y, r9d=font, r10d=kolor BGR
; cel: dtDst, dtW x dtH; zwraca edi = x za napisem
draw_text:
  push rbx rbp r12 r13 r14 r15
  ; 16 odcieni koloru, od razu w ukladzie 0RGB
  xor ebx,ebx
 .lut:
  xor r11d,r11d
  mov ebp,r10d
  mov r12d,3
 .ch:
  movzx eax,bpl
  imul eax,ebx
  add eax,7
  xor edx,edx
  mov r13d,15
  div r13d
  shl r11d,8
  or r11d,eax
  shr ebp,8
  dec r12d
  jnz .ch
  mov [dtLut+rbx*4],r11d
  inc ebx
  cmp ebx,16
  jb .lut
  imul r9d,r9d,96*8
 .glyph:
  test ecx,ecx
  jle .done
  dec ecx
  movzx eax,word [rsi]
  add rsi,2
  lea rbx,[litTab+r9+(rax-32)*8]
  movsx r10d,byte [rbx+1]
  add r10d,edi               ; x lewej krawedzi litery
  movzx r11d,byte [rbx+2]
  add r11d,r8d               ; y
  movzx eax,byte [rbx]
  add edi,eax
  add edi,[dtGap]
  movzx r12d,byte [rbx+3]    ; szerokosc
  movzx ebp,byte [rbx+4]     ; wysokosc
  imul ebp,r12d              ; ile pikseli zostalo
  test ebp,ebp
  jz .glyph
  movzx r14d,word [rbx+6]    ; poczatek w strumieniu (bajty)
  add r14d,r14d
  xor r13d,r13d              ; kolumna
 .run:
  call .nib
  mov r15d,eax               ; krycie
  mov edx,1
  test eax,eax
  jz .long
  cmp eax,15
  jne .px
 .long:
  call .nib
  lea edx,[rax+1]
  cmp eax,15
  jne .px
  call .nib
  mov edx,eax
  shl edx,4
  call .nib
  lea edx,[rdx+rax+16]
 .px:
  test r15d,r15d
  jz .next
  lea eax,[r10+r13]
  cmp eax,[dtW]
  jae .next
  cmp r11d,[dtH]
  jae .next
  mov ebx,r11d
  imul ebx,[dtW]
  add ebx,eax
  mov rax,[dtDst]
  lea rbx,[rax+rbx*4]
  vmovd xmm0,dword [rbx]
  vmovd xmm1,[dtLut+r15*4]
  vpaddusb xmm0,xmm0,xmm1
  vmovd dword [rbx],xmm0
 .next:
  inc r13d
  cmp r13d,r12d
  jb @f
  xor r13d,r13d
  inc r11d
 @@:
  dec ebp
  jz .glyph
  dec edx
  jnz .px
  jmp .run
 .done:
  pop r15 r14 r13 r12 rbp rbx
  ret
 .nib:                       ; kolejne 4 bity, najpierw starsze
  mov eax,r14d
  shr eax,1
  movzx eax,byte [litDat+rax]
  test r14d,1
  jnz @f
  shr eax,4
 @@:
  and eax,15
  inc r14d
  ret

; wpis TXT: rozmiar,t0,t1,x,y,font,kolor,znaki/s,dlugosc,tekst
text_draw:
  push rbp
  mov rbp,rsp
  mov [txtAny],0
  mov [dtDst],txtLay
  mov [dtW],W
  mov [dtH],H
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
  vcvttss2si ecx,xmm0
  cmp ecx,[rbx+32]
  jle @f
  mov ecx,[rbx+32]
 @@:
  lea rsi,[rbx+36]
  mov r9d,[rbx+20]
  xor edx,edx
  cmp r9d,1
  jne @f
  mov edx,5                  ; rozstrzelony naglowek
 @@:
  mov [dtGap],edx
  mov edi,[rbx+12]
  test edi,edi
  jns @f
  call text_width
  imul edx,ecx
  add eax,edx
  sar eax,1
  mov edi,W/2
  sub edi,eax
 @@:
  mov r8d,[rbx+16]
  mov r10d,[rbx+24]
  call draw_text
 .skip:
  mov eax,[rbx]
  add rbx,rax
  jmp .n
 .done:
  cmp [txtAny],0
  je .e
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
