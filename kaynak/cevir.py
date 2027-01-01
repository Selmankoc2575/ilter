# UTF-8 kaynagi, metinleri ISO-8859-9 sekizli kacislarla ArmutSTM'e yazar
import glob,sys,os
B=os.path.dirname(os.path.abspath(__file__));H=os.path.join(B,'..','Ilter','ArmutSTM','')
for f in glob.glob(os.path.join(B,'*.h')):
    o=''
    for c in open(f,encoding='utf-8').read():
        o+=c if ord(c)<128 else '\\205' if c=='…' else '\\%03o'%c.encode('iso-8859-9')[0]
    open(H+os.path.basename(f),'w',encoding='ascii',newline='\n').write(o)
