// Turkce ulke adlarindan bolge kodu bulur, diger dillerdeki adlarini yazar
const fs=require('fs'),path=require('path');const t=fs.readFileSync(path.join(__dirname,'../Ilter/ArmutSTM/Reference.h'),'latin1');
const coz=s=>s.replace(/\\(\d{3})/g,(m,o)=>new TextDecoder('iso-8859-9').decode(Uint8Array.of(parseInt(o,8))));
const w=t.slice(t.indexOf('world[]'),t.indexOf('struct Element'));const L=[...w.matchAll(/\{"([^"]*)","([^"]*)",/g)].map(m=>[coz(m[1]),coz(m[2])]);
const D={};for(const d of['tr','en','fr','ru','zh','hi'])D[d]=new Intl.DisplayNames([d],{type:'region'});
const kat=s=>s.toLocaleLowerCase('tr').normalize('NFD').replace(/[^a-zı]/g,'');const K={};const A='ABCDEFGHIJKLMNOPQRSTUVWXYZ';
for(const a of A)for(const b of A){let n;try{n=D.tr.of(a+b)}catch{continue}if(n&&n!==a+b&&!K[kat(n)])K[kat(n)]=a+b}
const el=JSON.parse(process.argv[2]||'{}');Object.assign(el,{'Lihtenştayn':'LI','Bhutan':'BT','Myanmar':'MM','Filistin':'PS','Doğu Timor':'TL','Kongo Cumhuriyeti':'CG','Kongo Demokratik Cum.':'CD','Fildişi Sahili':'CI','ABD':'US'});const o=[],yok=[];
for(const[n,c]of L){const k=el[n]||K[kat(n)];if(!k){yok.push(n);continue}o.push([n,c,k,...['en','fr','ru','zh','hi'].map(d=>D[d].of(k).replace(/\s*\(.*\)|（.*）/,''))])}
if(yok.length)console.error('YOK',yok.join(', '));fs.writeFileSync(path.join(__dirname,'../dil/ulkeler.json'),JSON.stringify(o));console.error(L.length,o.length,'en uzun',o.flatMap(x=>x.slice(3)).sort((a,b)=>b.length-a.length).slice(0,8).join(' / '));
