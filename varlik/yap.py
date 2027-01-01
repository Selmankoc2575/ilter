import json,re,numpy as np
from PIL import Image,ImageDraw,ImageFont
D='/usr/share/fonts/opentype/inter/'
tr='ÇĞİÖŞÜçğıöşüâîû°·×÷…'
def kod(c):
    if c=='…':return 0x85
    return c.encode('iso-8859-9')[0]
HARF=[chr(i) for i in range(32,127)]+list(tr)
o=['// Yazi tipi: Inter (SIL OFL 1.1). Simgeler: Phosphor Icons (MIT). varlik/yap.py ile uretildi.']
tot=0
def nib(a):  # 0-15, cift nibble
    a=np.clip(np.round(np.asarray(a,float)/17),0,15).astype(int).ravel().tolist()
    if len(a)%2:a.append(0)
    return [a[i]<<4|a[i+1] for i in range(0,len(a),2)]
def yazdir(ad,v,tip='uint8_t'):
    global tot;tot+=len(v)*(1 if tip=='uint8_t' else 2 if '16' in tip else 4)
    o.append(f'const {tip} {ad}[]={{'+',\n'.join(','.join(map(str,v[i:i+40])) for i in range(0,len(v),40))+'};')
def font(ad,dosya,px,harfler,aralik=0):
    f=ImageFont.truetype(D+dosya,px);asc,desc=f.getmetrics()
    veri=[];tab=[]
    ys=[f.getbbox(c) for c in harfler if c!=' '];top=min(b[1] for b in ys);bot=max(b[3] for b in ys)
    for c in harfler:
        x0,y0,x1,y1=f.getbbox(c);adv=round(f.getlength(c))+aralik
        if c==' ' or x1<=x0:tab+= [(len(veri),0,0,0,0,adv)];continue
        im=Image.new('L',(x1-x0+2,y1-y0+2),0);ImageDraw.Draw(im).text((1-x0,1-y0),c,font=f,fill=255)
        a=np.array(im);r=np.where(a.max(1)>12)[0];k=np.where(a.max(0)>12)[0]
        a=a[r[0]:r[-1]+1,k[0]:k[-1]+1];ox=x0-1+k[0];oy=y0-1+r[0]-top
        tab.append((len(veri),a.shape[1],a.shape[0],ox,oy,adv));veri+=nib(a)
    yazdir(f'{ad}_veri',veri)
    o.append(f'const Harf {ad}_tab[]={{'+','.join('{%d,%d,%d,%d,%d,%d}'%t for t in tab)+'};');global tot;tot+=8*len(tab)
    o.append(f'const Font {ad}={{{ad}_veri,{ad}_tab,{bot-top}}};');print(ad,bot-top,len(veri),len(tab))
o.append('struct Harf{uint16_t yer;uint8_t w,h;int8_t x,y;uint8_t adim;};struct Font{const uint8_t*veri;const Harf*tab;int boy;};')
o.append('// 32-126 ascii, sonra bu sira')
o.append('const uint8_t ekHarf[]={'+','.join(str(kod(c)) for c in tr)+'};constexpr int EK_HARF=%d;'%len(tr))
font('F1','Inter-Medium.otf',12,HARF)
font('F2','Inter-SemiBold.otf',15,HARF)
font('F3','InterDisplay-Bold.otf',20,HARF)
R=[chr(i) for i in range(48,59)]
font('FS','InterDisplay-Light.otf',62,R)      # buyuk saat 0-9 :
font('FM','InterDisplay-Medium.otf',34,R)     # orta rakam
ik=json.load(open('ikon.json'))
for g,px in(('B',26),('K',20)):
    v=[];ads=[]
    for k,(p,a) in ik.items():
        if k[0]==g:v+=nib(a);ads.append(k)
    yazdir('simge'+g,v);o.append('enum Simge%s:uint8_t{%s};'%(g,','.join(ads)))
# uygulama simgesi kose maskesi, 42 px kare, yaricap 11
im=Image.new('L',(42*8,42*8),0);ImageDraw.Draw(im).rounded_rectangle((0,0,42*8-1,42*8-1),11*8+4,fill=255)
a=np.array(im.resize((42,42),Image.BOX))[:12,:12];yazdir('kose',nib(a))
# isirik armut: satir sikistirma (sayi, deger) ; deger 0/255 kosulari + ham
s=open('../Ilter/ArmutSTM/Pear.h').read().split('={',1)[1];n=[int(x) for x in re.findall(r'\d+',s)]
r=[];i=0
while i<len(n):
    q=n[i]>>4;j=i
    while j<len(n) and n[j]>>4==q and j-i<16*16:j+=1
    L=j-i
    while L>0:
        t=min(L,64)
        if t<=8:r.append((t-1)<<4|q)
        else:t=t//8*8;r.append(0x80|((t//8-1)<<4)|q)
        L-=t
    i=j
# coz ve denetle
c=[]
for b in r:c+=[b&15]*(((b>>4&7)+1)*(8 if b&128 else 1))
assert c==[x>>4 for x in n],(len(c),len(n))
yazdir('armutKisa',r);print('armut',len(r),'toplam',tot)
open('Gorsel.h','w').write('\n'.join(o)+'\n')
