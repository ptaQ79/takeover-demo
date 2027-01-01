; dane4.inc - final: twarz; przelot przez krate
align 16
fmask dd 0FFFFFFh,0FFFFFFh,0FFFFFFh,0
flx dd -0.52
fly dd 0.48
flz dd 0.71
; garby twarzy: |x|, y, szerokosc, wysokosc, sila; koniec: szerokosc 0
faceTab:
  dd 0.0,0.04,0.12,0.40,0.15       ; grzbiet nosa
  dd 0.0,-0.19,0.15,0.17,0.17      ; czubek nosa
  dd 0.095,-0.235,0.09,0.10,0.08   ; skrzydelka
  dd 0.285,0.16,0.25,0.18,-0.17    ; oczodoly
  dd 0.285,0.15,0.16,0.10,0.10     ; galki
  dd 0.285,0.15,0.17,0.022,-0.02   ; szpara powiek
  dd 0.27,0.36,0.36,0.12,0.08      ; luki brwiowe
  dd 0.44,-0.06,0.30,0.26,0.07     ; kosci policzkowe
  dd 0.40,-0.42,0.22,0.34,-0.06    ; zapadle policzki
  dd 0.06,-0.455,0.17,0.065,0.07   ; gorna warga
  dd 0.0,-0.565,0.21,0.075,0.085   ; dolna warga
  dd 0.0,-0.508,0.26,0.026,-0.06   ; usta
  dd 0.0,-0.36,0.05,0.10,-0.03     ; rynienka
  dd 0.0,-0.67,0.22,0.07,-0.05     ; pod warga
  dd 0.0,-0.85,0.25,0.20,0.11      ; broda
  dd 0.66,0.32,0.20,0.40,-0.07     ; skronie
  dd 0.0,0.0,0.0,0.0,0.0
; zmiany pasa w kracie: srodek (z), dx, dy. Srodek = 2 mod 4, wiec statek
; mija prety w polowie drogi miedzy wezlami
lanes dd 50.0,4.0,0.0, 70.0,0.0,4.0, 94.0,-4.0,0.0, 118.0,0.0,-4.0
      dd 142.0,4.0,0.0, 162.0,0.0,4.0, 182.0,-4.0,0.0, 0.0,0.0,0.0
