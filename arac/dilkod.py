# Dil yazilarini kod dizisine cevirir. Turkce yazi tipindeki harf tek bayt, digerleri iki bayt (0x0E-0x1A, 0x80-0xFF).
import re,unicodedata
TABAN={chr(i):bytes([i]) for i in range(32,127)};TABAN['\n']=b'\n'
for b in(199,208,221,214,222,220,231,240,253,246,254,252,226,238,251,176,183,215,247):TABAN[bytes([b]).decode('iso-8859-9')]=bytes([b])
TABAN.update({'…':b'\x85','’':b"'",'«':b'"','»':b'"','–':b'-','—':b'-','\u00a0':b' ','\u202f':b' '})
KIRIL=dict(zip('АВЕМНОРСТХаеорсухё'[:-1],'ABEMHOPCTXaeopcyx'))      # Inter'de ayni cizilen harfler
HINT=re.compile('(?:[\u0915-\u0939]\u093c?(?:\u094d[\u200c\u200d]?[\u0915-\u0939]\u093c?)*\u094d?|[\u0904-\u0914])[\u093e-\u094c]*[\u0900-\u0903]*|.',re.S)
class Kodlayici:
    def __init__(s,dil):s.dil=dil;s.no={};s.liste=[]
    def bol(s,t):
        t=unicodedata.normalize('NFC',t)
        return HINT.findall(t) if s.dil=='hi' else list(t)
    def kod(s,t):
        o=b''
        for c in s.bol(t):
            if s.dil=='ru':c=KIRIL.get(c,c)
            if c in TABAN:o+=TABAN[c];continue
            if c not in s.no:s.no[c]=len(s.liste);s.liste.append(c)
            n=s.no[c];assert n<13*128,'harf cok';o+=bytes([14+(n>>7),128|n&127])
        return o
def fnv(b):
    h=2166136261
    for x in b:h=(h^x)*16777619&0xffffffff
    return h
def yazitipi(dil,punto):                                # punto: 0 F1, 1 F2, 2 F3
    if dil=='zh':return f'500 {(12,16,20)[punto]}px Z'
    if dil=='hi':return f'{(500,600,600)[punto]} {(13,16,21)[punto]}px H'
    return f'{(500,600,600)[punto]} {(12,15,20)[punto]}px '+('L5' if not punto else 'L6')
def resim(g,dil):                                       # ciz() sonucu -> 4 bayt bilgi + 2 bit gri
    ad,w,h,x,y,s=g;a=int(ad+(.3 if dil=='hi' else .5));y+=0
    if not w:x=y=0
    assert w<64 and h<32 and -4<=x<28 and a<64,(g[:5],dil)
    return w,h,x,y,a,s
def paketle(w,h,x,y,a,s):
    assert -4<=y<28,('y',y);b=(w|h<<6|(x+4)<<11|(y+4)<<16|a<<21).to_bytes(4,'little');s=s+'0'*(-len(s)%4)
    b+=bytes(int(s[i])<<6|int(s[i+1])<<4|int(s[i+2])<<2|int(s[i+3]) for i in range(0,len(s),4));return b+b'\0'*(len(b)%2)
