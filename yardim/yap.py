import struct,glob,sys
from PIL import Image
from icerik import KONU
enc=lambda t:t.encode('iso-8859-9')
res=[];
for k in KONU:
    for r,m in k[3]:
        if r not in res:res.append(r)
        if len(m)>125:print('UZUN',len(m),k[0],m[:30])
    assert len(enc(k[0]))<28
def paket(f):
    im=Image.open(f'png/{f}.png').convert('RGB').resize((240,150),Image.BOX).quantize(16,method=Image.Quantize.MEDIANCUT,kmeans=4,dither=Image.Dither.NONE)
    p=(im.getpalette()+[0]*48)[:48];pal=b''.join(struct.pack('<H',(p[i]>>3)<<11|(p[i+1]>>2)<<5|p[i+2]>>3) for i in range(0,48,3))
    d=im.tobytes();o=bytearray();i=0
    while i<len(d):
        j=i
        while j<len(d) and d[j]==d[i] and j-i<271:j+=1
        n=j-i
        if n<=15:o.append((n-1)<<4|d[i])
        else:o+=bytes([0xF0|d[i],n-16])
        i=j
    return pal+bytes(o),im
im=[paket(r)[0] for r in res];adim=sum(len(k[3]) for k in KONU)
bas=16;kb=bas+36*len(KONU);ab=kb+136*adim;tb=ab
off=ab+8*len(im);konu=b'';ad=b'';n=0
for k in KONU:
    r,g,b=k[1];konu+=struct.pack('<28sBBHI',enc(k[0]),len(k[3]),k[2],(r>>3)<<11|(g>>2)<<5|b>>3,kb+136*n)
    for x,m in k[3]:ad+=struct.pack('<B135s',res.index(x),enc(m));n+=1
dz=b''
for x in im:dz+=struct.pack('<II',off,len(x));off+=len(x)
B=struct.pack('<4sHHII',b'IY1\0',len(KONU),len(im),bas,ab)+konu+ad+dz+b''.join(im)
print(len(KONU),'konu',adim,'adim',len(im),'resim',len(B),'bayt, en buyuk resim',max(map(len,im)))
open('ilkyardim.bin','wb').write(B)
open('../Ilter/ArmutSes/IlkYardim.h','w').write('#pragma once\n// yardim/yap.py ile uretildi: ilk yardim rehberi (yazi + resim)\nconst uint8_t ILKYARDIM[]={\n'+',\n'.join(','.join(map(str,B[i:i+64])) for i in range(0,len(B),64))+'};\n')
