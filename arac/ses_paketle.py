# varlik/ses/<dil><no>.wav -> ArmutSes/AnonsDil.h (24 kHz, IMA ADPCM) ve ArmutSTM/AnonsSure.h
import re,wave,numpy as np,os
K=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..')
A=os.path.join(K,'Ilter/ArmutSes/');N=os.path.join(K,'Ilter/ArmutSTM/')
DIL=['en','fr','ru','zh','hi']
t=open(A+'Anons.h',encoding='utf-8').read()
tr=[np.array(list(map(int,re.findall(r'-?\d+',re.search(r'parca%d\[\]=\{(.*?)\};'%n,t,re.S)[1]))),float) for n in (1,2,3)]
def guc(x):
    w=x[:len(x)//480*480].reshape(-1,480);r=np.sqrt((w**2).mean(1));return np.sqrt((r[r>r.max()*.15]**2).mean())
hedef=np.mean([guc(x) for x in tr]);tepe=max(abs(x).max() for x in tr)
print('turkce guc',hedef,'tepe',tepe)
STEP=[7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767]
IDX=[-1,-1,-1,-1,2,4,6,8]
def adpcm(x):
    p=i=0;o=[];geri=[]
    for s in x:
        d=s-p;c=0
        if d<0:c=8;d=-d
        st=STEP[i];f=st>>3
        for b in(4,2,1):
            if d>=st:c|=b;d-=st;f+=st
            st>>=1
        p=max(-32768,min(32767,p-f if c&8 else p+f));i=max(0,min(88,i+IDX[c&7]));o.append(c);geri.append(p)
    if len(o)&1:o.append(0)
    return bytes(o[k]|o[k+1]<<4 for k in range(0,len(o),2)),np.array(geri,float)
cik=['#pragma once','// arac/ses_paketle.py uretir. 24000 Hz mono, IMA ADPCM. Dil sirasi: en fr ru zh hi','struct DilParca{const uint8_t*veri;uint32_t ornek;};'];sure=[[round(len(x)/24) for x in tr]];ad=[]
for d in DIL:
    ad.append([]);sure.append([])
    for n in range(3):
        w=wave.open(os.path.join(K,f'varlik/ses/{d}{n}.wav'));r=w.getframerate();x=np.frombuffer(w.readframes(w.getnframes()),np.int16).astype(float);x-=x.mean()
        # 22050 -> 24000: sinirli bant ile
        L=int(len(x)*24000/r);F=np.fft.rfft(np.pad(x,(0,r)));M=int((len(x)+r)*24000/r);G=np.zeros(M//2+1,complex);k=min(len(F),len(G));G[:k]=F[:k];y=np.fft.irfft(G,M)[:L]*M/(len(x)+r)
        e=np.convolve(abs(y),np.ones(240)/240,'same');v=np.where(e>e.max()*.012)[0];y=y[max(0,v[0]-480):v[-1]+1200]
        lo,hi=0.,50.
        for _ in range(40):          # yumusak sinirlayici: hepsi Turkce kayit kadar yuksek
            o=(lo+hi)/2
            if guc(tepe*np.tanh(o*y/tepe))<hedef*.95:lo=o
            else:hi=o
        y=tepe*np.tanh(lo*y/tepe)
        f=min(240,len(y)//4);y[:f]*=np.linspace(0,1,f);y[-f:]*=np.linspace(1,0,f)
        y=np.concatenate([np.zeros(960),y,np.zeros(960)]).round().astype(int)
        b,g=adpcm(y.tolist());snr=10*np.log10((y**2.).sum()/((y-g)**2).sum())
        isim=f'dil_{d}{n+1}';cik.append(f'static const uint8_t {isim}[]={{\n'+'\n'.join(','.join(map(str,b[q:q+40]))+',' for q in range(0,len(b),40))+'\n};')
        ad[-1].append(f'{{{isim},{len(y)}}}');sure[-1].append(round(len(y)/24));print(d,n,round(len(y)/24),'ms tepe',int(abs(y).max()),'guc',int(guc(y.astype(float))),'snr %.1f'%snr)
cik.append('static const DilParca dilParca[5][3]={'+','.join('{'+','.join(a)+'}' for a in ad)+'};')
open(A+'AnonsDil.h','w',encoding='utf-8',newline='\n').write('\n'.join(cik)+'\n')
son=int(re.search(r'\{(?:\d+,){3}(\d+)\}',open(N+'AnonsSure.h').read())[1]) if 'dilSure' not in open(N+'AnonsSure.h').read() else 2590
open(N+'AnonsSure.h','w',newline='\n').write('#pragma once\n// arac/ses_paketle.py uretir. Ses suresi, ms: tr en fr ru zh hi. Dorduncu parca muzik.\nconstexpr uint32_t jenerikSure=%d;\nconstexpr uint16_t dilSure[6][3]={%s};\n'%(son,','.join('{'+','.join(map(str,s))+'}' for s in sure)))
print(open(N+'AnonsSure.h').read())
