K cfsc,0.375                 ; W/OW
K cxmax,958.999
K yR,0.18259
K yG,0.61423
K yB,0.06201
K uR,-0.10064
K uG,-0.33857
K uB,0.43922
K vG,-0.39894
K vB_,-0.04027
fskala dd 0.375              ; H/OH
fymax dd 538.999
macro GUID name,a,b,c,d,e
{ name dd a
  dw b,c
  db (d shr 8) and 255,d and 255
  db (e shr 40) and 255,(e shr 32) and 255,(e shr 24) and 255
  db (e shr 16) and 255,(e shr 8) and 255,e and 255 }
macro ATT kind,val,a,b,c,d,e
{ GUID ,a,b,c,d,e
  dd kind,0
  dq val }
macro A_MAJOR v { ATT 24,v,48eba18eh,0f8c9h,4687h,0bf11h,0a74c9f96a8fh }
macro A_SUB v   { ATT 24,v,0f7e34c9ah,42e8h,4714h,0b74bh,0cb29d72c35e5h }
macro A_VID
{ ATT 21,2,0e2724bb8h,0e676h,4806h,0b4b2h,0a8d6efb44ccdh        ; progresywnie
  ATT 22,(OW shl 32)+OH,1652c33dh,0d6b2h,4012h,0b834h,72030849a37dh
  ATT 22,(FPS shl 32)+1,0c459a2e8h,3d2ch,4e44h,0b132h,0fee5156c7bb0h
  ATT 22,(1 shl 32)+1,0c6376a1eh,8d0ah,4027h,0be45h,6d9a0ad39bb6h
  ATT 21,1,3e23d450h,2c75h,4d25h,0a00eh,0b91670d12327h          ; BT.709
  ATT 21,2,0dbfbe4d7h,0740h,4ee0h,8192h,850ab0e21935h
  ATT 21,5,5fb0fce9h,0be5ch,4935h,0a811h,0ec838f8eed93h
  ATT 21,2,0c21b8ee5h,0b956h,4071h,8dafh,325edf5cab11h }        ; 16-235
macro A_AUD bps
{ ATT 21,2,37e48bf5h,645eh,4c5bh,89deh,0ada9e29b696ah
  ATT 21,RATE,5faeeae7h,0290h,4c31h,9e8ah,0c534f68d9dbah
  ATT 21,16,0f2deb57fh,40fah,4764h,0aa33h,0ed4f2d1ff669h
  ATT 21,bps,1aab75c8h,0cfefh,451ch,0ab95h,0ac034b8e1731h }
align 8
GUID gHW,0a634a91ch,822bh,41b9h,0a494h,4de4643612b0h
GUID gVid,73646976h,0,10h,8000h,0AA00389B71h
GUID gAud,73647561h,0,10h,8000h,0AA00389B71h
GUID gH264,34363248h,0,10h,8000h,0AA00389B71h
GUID gNV12,3231564Eh,0,10h,8000h,0AA00389B71h
GUID gPCM,1,0,10h,8000h,0AA00389B71h
GUID gAAC,1610h,0,10h,8000h,0AA00389B71h
tVidOut:
  A_MAJOR gVid
  A_SUB gH264
  A_VID
  ATT 21,32000000,20332624h,0fb0dh,4d9eh,0bd0dh,0cbf6786c102eh  ; 32 Mb/s
  ATT 21,100,0ad76a80bh,2d5ch,4e0bh,0b375h,64e520137036h        ; High
  dq 0,0,0,0
tVidIn:
  A_MAJOR gVid
  A_SUB gNV12
  A_VID
  dq 0,0,0,0
tAudOut:
  A_MAJOR gAud
  A_SUB gAAC
  A_AUD 24000                ; 192 kb/s
  dq 0,0,0,0
tAudIn:
  A_MAJOR gAud
  A_SUB gPCM
  A_AUD RATE*4
  ATT 21,4,322de230h,9eebh,43bdh,0ab7ah,0ff412251541dh
  dq 0,0,0,0
align 8
mtype dq 0
mattr dq 0
mwr dq 0
mbuf dq 0
mptr dq 0
msmp dq 0
sVid dd 0
sAud dd 0
fidx dd 0
