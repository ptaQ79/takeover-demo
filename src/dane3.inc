; dane3.inc - stale i tabele przerywnikow oraz sceny "discard"
K i127,127
K iman,7FFFFFh
K i1f,1F1F1Fh
K i57,57
K clg0,-2.1536207
K clg1,3.0478841
K clg2,-1.0518750
K clg3,0.1582488
K clgk,0.8825425             ; .5*ln2*16/(2pi)
K ceps4,0.00001
K cinv16,0.0625
K cpx,0.0057
K cm08,-0.8
K c0037,0.037
K c38,38.0
K cinv38,0.0263158
K c18x,18.0
K c0055,0.0555
K i1023,1023
K cinv1k,0.0009775
; "ptaszek" (x rosnie w lewo): A(.2,.02) -> B(.05,-.17) -> C(-.24,.2)
K cta0,0.2
K cta1,0.02
K ctb0,-0.15
K ctb1,-0.19
K ctbi,17.0648
K ctc0,0.05
K ctc1,-0.17
K ctd0,-0.29
K ctd1,0.37
K ctdi,4.52489
; plany morfow: od czasu, z ksztaltu, na ksztalt, kolor B G R
macro ETAP t,a,b,cb,cg,cr
{ dd t,a,b,cb,cg,cr }
planAsk:
  ETAP 0.0,0,1, 110.0,70.0,15.0
  ETAP 3.0,1,6, 25.0,80.0,115.0
  ETAP 6.0,6,2, 55.0,18.0,120.0
  ETAP 9.0,2,3, 30.0,70.0,115.0
  ETAP 12.5,3,5, 15.0,28.0,125.0
  ETAP 15.25,5,0, 15.0,28.0,125.0
  ETAP 1000.0,0,0, 0.0,0.0,0.0
planSwitch:
  ETAP 0.0,0,4, 35.0,115.0,40.0
  ETAP 4.5,4,7, 110.0,90.0,60.0
  ETAP 9.0,7,4, 20.0,60.0,115.0
  ETAP 12.0,4,5, 15.0,28.0,125.0
  ETAP 1000.0,0,0, 0.0,0.0,0.0
cRing dd 0.0,0,0, 60.0,34.0,26.0, 0.0
