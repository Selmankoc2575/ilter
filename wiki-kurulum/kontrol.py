import sys,struct
from pathlib import Path
p=Path(sys.argv[1])
with p.open('rb') as f:
 h=f.read(512)
 if len(h)!=512 or h[:8] not in (b'CEPWIKI1',b'CEPWIKI2'):sys.exit("Bu bir CepWiki WIKI.BIN dosyasi degil.")
 n=struct.unpack_from('<I',h,8)[0]
 if not n or 512+128*n>p.stat().st_size:sys.exit("Eksik dosya")
 print(n,"madde")
 if h[:8]==b'CEPWIKI1':sys.exit("Bu surum yalnizca metin. Orijinal ZIM dosyasinin adina bak.")
 parts={};total=0
 for i in range(n):
  part,off,length=struct.unpack_from('<III',f.read(128),108)
  if length:
   if part>=36:sys.exit("Hatali gorsel dizini")
   total+=1;parts[part]=max(parts.get(part,0),off+length)
 print(total,"resimli madde")
 for part,sz in sorted(parts.items()):
  q=p.with_name('PIC'+'0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ'[part]+'.BIN')
  print(q.name,'mevcut, boyut uygun' if q.exists() and q.stat().st_size>=sz else 'eksik veya kisa')
