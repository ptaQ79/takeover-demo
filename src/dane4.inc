; dane4.inc - final: twarz; przelot przez krate
align 16
fmask dd 0FFFFFFh,0FFFFFFh,0,0
brushA dd 9.0
brushB dd 5.0
flx dd -0.26
fly dd 0.40                  ; swiatlo z gory, oczodoly w cieniu
flz dd 0.88
; garby twarzy: |x|, y, szerokosc, wysokosc, sila, skos; koniec: szerokosc 0
faceTab:
  dd 0.0,0.03,0.13,0.42,0.15,0.0         ; grzbiet nosa
  dd 0.0,-0.19,0.14,0.13,0.13,0.0        ; czubek nosa
  dd 0.10,-0.225,0.085,0.085,0.08,0.0    ; skrzydelka
  dd 0.055,-0.285,0.05,0.035,-0.06,0.0   ; nozdrza
  dd 0.27,0.14,0.24,0.17,-0.18,0.15      ; oczodoly
  dd 0.28,0.14,0.14,0.09,0.08,0.15       ; galki
  dd 0.23,0.29,0.30,0.10,0.11,0.28       ; sciagniete brwi
  dd 0.05,0.31,0.035,0.12,-0.04,0.0      ; bruzdy gniewu
  dd 0.42,-0.06,0.28,0.20,0.07,0.20      ; kosci policzkowe
  dd 0.42,-0.42,0.22,0.30,-0.10,0.0      ; zapadle policzki
  dd 0.22,-0.36,0.05,0.20,-0.03,-0.7     ; bruzdy przy ustach
  dd 0.07,-0.455,0.18,0.060,0.07,-0.10   ; gorna warga
  dd 0.0,-0.565,0.18,0.075,0.085,0.0     ; dolna warga
  dd 0.0,-0.508,0.25,0.024,-0.06,-0.10   ; usta
  dd 0.0,-0.67,0.20,0.06,-0.05,0.0       ; pod warga
  dd 0.0,-0.82,0.22,0.17,0.12,0.0        ; broda
  dd 0.0,0.0,0.0,0.0,0.0,0.0
; ciemne miejsca na twarzy, uklad jak wyzej, sila 0..1
albTab:
  dd 0.28,0.16,0.27,0.17,1.1,0.22        ; oczodoly
  dd 0.60,0.16,0.20,0.32,0.95,0.0        ; skronie
  dd 0.26,0.30,0.27,0.060,0.9,0.35       ; brwi
  dd 0.05,0.32,0.030,0.13,0.6,0.0        ; bruzdy
  dd 0.06,-0.275,0.075,0.045,1.1,0.0     ; nozdrza
  dd 0.0,-0.33,0.17,0.06,0.6,0.0         ; cien pod nosem
  dd 0.14,-0.02,0.06,0.20,0.5,0.0        ; boki nosa
  dd 0.0,-0.460,0.24,0.050,0.80,-0.10    ; gorna warga
  dd 0.0,-0.508,0.28,0.028,1.1,-0.10     ; szpara ust
  dd 0.0,-0.560,0.20,0.065,0.60,0.0       ; dolna warga
  dd 0.0,-0.665,0.18,0.05,0.4,0.0         ; pod warga
  dd 0.50,-0.42,0.26,0.36,0.75,0.0       ; policzki
  dd 0.23,-0.36,0.06,0.20,0.35,-0.7      ; bruzdy przy ustach
  dd 0.0,0.0,0.0,0.0,0.0,0.0
; zmiany pasa w kracie: srodek (z), dx, dy. Srodek = 2 mod 4, wiec statek
; mija prety w polowie drogi miedzy wezlami
lanes dd 50.0,4.0,0.0, 70.0,0.0,4.0, 94.0,-4.0,0.0, 118.0,0.0,-4.0
      dd 142.0,4.0,0.0, 162.0,0.0,4.0, 182.0,-4.0,0.0, 0.0,0.0,0.0
