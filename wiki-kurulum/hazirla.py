"""Yerel bir Vikipedi ZIM dosyasını İlter'in okuduğu WIKI.BIN ve PIC?.BIN dosyalarına çevirir."""
import os
import re
import sqlite3
import struct
import sys
import tempfile
import textwrap
import unicodedata
from pathlib import Path
from urllib.parse import quote, unquote, urljoin, urlsplit
from io import BytesIO
from PIL import Image, ImageOps

WIDTH = 30
FOLD = str.maketrans("ıİçÇşŞğĞüÜöÖ", "iIcCsSgGuUoO")


# Ekrandaki Wiki yazı tipi yalnız Türkçe ve Batı Avrupa harflerini gösterir (cp1254)
DILLER = {"tur": "tr", "eng": "en", "fra": "fr", "fre": "fr", "deu": "de", "ger": "de", "spa": "es", "ita": "it", "por": "pt", "nld": "nl"}


def wiki_language(archive, path):
    def meta(name):
        try:
            return bytes(archive.get_metadata(name)).decode("utf8", "replace").strip().lower()
        except Exception:
            return ""
    name = meta("Name") or Path(path).name.lower()
    if not name.startswith("wikipedia"):
        raise ValueError("Bu dosya bir Vikipedi ZIM dosyası değil.")
    code = meta("Language").split(",")[0]
    code = DILLER.get(code, code) or (name.split("_") + [""])[1]
    if code not in DILLER.values():
        raise ValueError(f"'{code}' dili desteklenmiyor. Desteklenenler: " + ", ".join(sorted(set(DILLER.values()))))
    return code


def source_note(path, lang):
    url = f"https://{lang}.wikipedia.org/wiki/" + quote(path.removeprefix("A/"), safe="/_()")
    if lang == "tr":
        return f"\nKaynak: Türkçe Vikipedi\n{url}\nYazarlar: madde geçmişi\nCC BY-SA 4.0, metin uyarlaması"
    return f"\nSource: Wikipedia ({lang})\n{url}\nAuthors: see article history\nCC BY-SA 4.0, adapted text"


def key(title):
    s = unicodedata.normalize("NFKD", title.translate(FOLD).upper())
    s = s.encode("ascii", "ignore").decode()
    return re.sub("[^A-Z0-9]", "", s).encode()[:32]


def wrap(text):
    for paragraph in text.splitlines():
        paragraph = " ".join(paragraph.split())
        if paragraph:
            for line in textwrap.wrap(paragraph, WIDTH, break_on_hyphens=False):
                yield line.encode("cp1254", "replace").ljust(WIDTH)
            yield b' ' * WIDTH


def thumbnail(raw):
    with Image.open(BytesIO(raw)) as src:
        if min(src.size)<40 or src.width*src.height>16000000:
            return None
        src.thumbnail((240,192),Image.Resampling.LANCZOS)
        pic=ImageOps.exif_transpose(src).convert("RGBA")
        bg=Image.new("RGB",(240,192),(246,246,241))
        bg.paste(pic,((240-pic.width)//2,(192-pic.height)//2),pic.getchannel("A"))
        data=BytesIO()
        bg.save(data,"JPEG",quality=83,subsampling=2,progressive=False)
        return data.getvalue()

def cover(archive,tree,path):
    for tag in tree.xpath("//img[@src]")[:12]:
        src=tag.get("src","")
        if not src or src.startswith(("http:","https:","data:","//")):continue
        if any(x in src.lower() for x in ("icon","logo","flag_of","wikiquote","commons-")):continue
        target=urlsplit(urljoin("/"+path,src)).path.lstrip("/")
        for candidate in dict.fromkeys([unquote(target),target]):
            try:
                if not archive.has_entry_by_path(candidate):continue
                entry=archive.get_entry_by_path(candidate)
                item=entry.get_item()
                if item.size>8000000 or not item.mimetype.startswith("image/"):continue
                img=thumbnail(bytes(item.content))
                if img:return img
            except Exception:
                continue
    return None

class Pictures:
    def __init__(self,folder):
        self.folder=folder
        self.part=-1
        self.file=None
        self.count=0
    def close(self):
        if self.file:
            if self.file.tell()<512:self.file.write(bytes(512-self.file.tell()))
            self.file.close()
            self.file=None
    def add(self,data):
        if not data:return (0,0,0)
        if not self.file or self.file.tell()+len(data)>1024**3:
            self.close()
            self.part+=1
            if self.part>=36:raise ValueError("36 GiB görsel sınırı aşıldı.")
            label="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"[self.part]
            self.file=(self.folder/f"PIC{label}.BIN").open("wb")
        pos=self.file.tell()
        self.file.write(data)
        self.count+=1
        return self.part,pos,len(data)

def articles(path):
    from libzim.reader import Archive
    from lxml import html, etree
    archive = Archive(str(path))
    lang = wiki_language(archive, path)
    total = 0
    skipped = 0
    for entry in archive.iter_efficient():
        if entry.is_redirect:
            continue
        item = entry.get_item()
        if not item.mimetype.startswith("text/html"):
            continue
        total += 1
        if total % 2000 == 0:
            print(f"{total:,} sayfa tarandı", flush=True)
        try:
            tree = html.fromstring(bytes(item.content).decode("utf8", "replace"))
        except (etree.ParserError, ValueError):
            skipped += 1
            continue
        image=cover(archive,tree,entry.path)
        etree.strip_elements(tree, 'script', 'style', 'nav', 'figure', 'table',
                             'sup', 'footer', 'noscript', 'svg', with_tail=False)
        blocks = tree.xpath('//p[not(ancestor::li)]|//h2|//h3|//h4|//li[not(ancestor::li)]|//dd|//dt')
        body = '\n'.join(b.text_content() for b in blocks)
        if body.strip():
            yield entry.title, body, source_note(entry.path, lang), image
        else:
            skipped += 1
    print(f"{total} HTML sayfası, {skipped} boş veya okunamayan sayfa.")


def build(entries, destination):
    destination = Path(destination)
    destination.parent.mkdir(parents=True, exist_ok=True)
    if destination.exists() or any(destination.parent.glob('PIC?.BIN')):
        raise FileExistsError(f"{destination} zaten var. Önce eski çıktıyı başka bir klasöre taşı.")
    with tempfile.TemporaryDirectory(dir=destination.parent) as folder:
        temp = Path(folder)
        pics=Pictures(temp)
        db = sqlite3.connect(temp / 'sort.db')
        try:
            db.execute("CREATE TABLE titles (k BLOB, title BLOB, pos INTEGER, lines INTEGER, part INTEGER, off INTEGER, n INTEGER)")
            with (temp / 'body').open('wb') as body:
                for title, text, source, img in entries:
                    title = " ".join(title.split())
                    k = key(title)
                    if not k:
                        continue
                    position = body.tell()
                    body.writelines(wrap(title + '\n' + text + source))
                    lines = (body.tell() - position) // WIDTH
                    db.execute("INSERT INTO titles VALUES(?,?,?,?,?,?,?)",
                               (k, title.encode('cp1254','replace')[:75], position, lines, *pics.add(img)))
            pics.close()
            db.commit()
            count = db.execute('SELECT count(*) FROM titles').fetchone()[0]
            if not count:
                raise ValueError("Okunabilir madde bulunamadı.")
            base = 512 + count * 128
            if base + (temp / 'body').stat().st_size >= 2**32:
                raise ValueError("Çıktı 4 GiB sınırını aşıyor. Adında nopic, mini ya da top geçen daha küçük bir ZIM seç.")
            with (temp/'result').open('wb') as out:
                out.write(struct.pack('<8sI', b'CEPWIKI2', count).ljust(512,b'\0'))
                for k, title, pos, lines, part, off, n in db.execute('SELECT * FROM titles ORDER BY k,title'):
                    out.write(struct.pack('<32s76sIIIII', k, title, part, off, n, base + pos, lines))
                with (temp/'body').open('rb') as body:
                    while block := body.read(1024*1024):
                        out.write(block)
            for photo in temp.glob("PIC?.BIN"):
                os.rename(photo,destination.parent/photo.name)
            os.rename(temp/'result', destination)
            print(f"{count:,} madde, {pics.count:,} görsel. Kart köküne tüm BIN dosyalarını kopyala: {destination.parent}")
        finally:
            pics.close()
            db.close()


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit('ZIM dosyasını BASLAT.bat üzerine sürükle.')
    archive_path = Path(sys.argv[1]).resolve(strict=True)
    build(articles(archive_path), Path(__file__).resolve().parent/'CIKTI'/'WIKI.BIN')
