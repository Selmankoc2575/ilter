# Vikipedi kurulumu

İlter, Vikipedi'yi microSD karttaki `WIKI.BIN` (yazılar) ve `PIC0.BIN`, `PIC1.BIN`… (resimler) dosyalarından okur.
Bu dosyalar çok büyük olduğu için depoda yok. Aşağıdaki adımlarla kendin hazırlarsın.

## Önce dene (2 dakika)
`DENEME` klasöründeki `WIKI.BIN` ve `PIC0.BIN` dosyalarını kartın köküne kopyala. Kartta gerçek Vikipedi varsa üstüne yazma.
Wiki uygulaması açılıyorsa kartın doğru çalışıyor demektir.

## 1. Gerekenler
- Windows bilgisayar ve [Python](https://www.python.org/downloads/) 3.11, 3.12, 3.13 ya da 3.14. Kurarken **Add python.exe to PATH** kutusunu işaretle.
- FAT32 ya da exFAT biçimli microSD kart
- Bilgisayarda ZIM dosyasının birkaç katı boş yer

## 2. Vikipedi dosyasını indir
<https://download.kiwix.org/zim/wikipedia/> adresinden bir `.zim` dosyası seç. Sonu tarihle biter, en yenisini al.

| Dosya adı | Yaklaşık boyut | İçinde |
|---|---|---|
| `wikipedia_tr_top_maxi` | 1,6 GB | Seçilmiş maddeler, resimli. **Başlamak için bunu öneririm** |
| `wikipedia_tr_all_maxi` | 8,3 GB | Bütün Türkçe Vikipedi, resimli |
| `wikipedia_tr_all_nopic` | 3,5 GB | Bütün maddeler, resimsiz |
| `wikipedia_tr_all_mini` | 1,1 GB | Maddelerin yalnız giriş bölümü |

Boyutlar Ocak 2027 tarihlidir.

Başka diller: İngilizce (`en`), Fransızca, Almanca, İspanyolca, İtalyanca, Portekizce ve Felemenkçe Vikipedi de çevrilebilir.
Rusça, Çince ve Hintçe Vikipedi çalışmaz; Wiki uygulamasında o harfler yok. İngilizcenin tamamı sığmaz, `wikipedia_en_top` ile başla.

## 3. Dönüştür
1. İndirdiğin `.zim` dosyasını `BASLAT.bat` dosyasının **üstüne sürükle**.
2. İlk seferde gerekli Python paketlerini internetten kendisi kurar.
3. Pencereyi kapatma. Büyük dosyalar uzun sürer, ilerlemeyi "sayfa tarandı" satırlarından izleyebilirsin.
4. Bitince `CIKTI` klasöründe `WIKI.BIN` ve `PIC?.BIN` dosyaları oluşur.

## 4. Karta kopyala
1. `CIKTI` içindeki **bütün** `.BIN` dosyalarını kartın köküne kopyala. Klasör içine koyma.
2. İstersen karttaki `WIKI.BIN` dosyasını `KONTROL.bat` üstüne sürükle, eksik dosya varsa söyler.
3. Cihaz kapalıyken kartı tak ve Wiki uygulamasını aç.

## Sorun çıkarsa
| Yazı | Çözüm |
|---|---|
| WIKI.BIN bulunamadı | Dosya kartın kökünde olmalı |
| FAT32 ya da exFAT gerekli | Kartı yedekle, exFAT olarak biçimlendir |
| Dosya fazla parçalı | Kartı yedekle, biçimlendir ve önce Wiki dosyalarını kopyala |
| Çıktı 4 GiB sınırını aşıyor | Adında `nopic`, `mini` ya da `top` geçen daha küçük bir ZIM seç |
| `py` bulunamadı | Python'u yeniden kur, PATH kutusunu işaretle |
| WIKI.BIN zaten var | Eski `CIKTI` klasörünü başka yere taşı |

Vikipedi metinleri [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/deed.tr) ile lisanslıdır. Kaynak bağlantısı her maddenin sonuna eklenir.
Resimlerin ayrı lisansları olabilir. Hazırladığın dosyaları paylaşacaksan bunlara uy.

---

# English

İlter reads Wikipedia from `WIKI.BIN` (text) and `PIC0.BIN`, `PIC1.BIN`… (pictures) in the root of the microSD card.

**Quick test:** copy the two files in `DENEME` to the card root. Do not overwrite a real Wikipedia.

1. Install [Python](https://www.python.org/downloads/) 3.11 to 3.14 on Windows and tick **Add python.exe to PATH**.
2. Download a `.zim` file from <https://download.kiwix.org/zim/wikipedia/>. `wikipedia_en_top_mini` (about 0.3 GB) is a small start.
   `maxi` has pictures, `nopic` has full text only, `mini` has introductions only.
3. Drag the `.zim` file onto `BASLAT.bat`. The first run downloads the required Python packages. Large files take a long time.
4. Copy **all** `.BIN` files from `CIKTI` to the root of the card.

Supported: Turkish, English, French, German, Spanish, Italian, Portuguese and Dutch. Russian, Chinese and Hindi Wikipedia cannot be displayed.
`WIKI.BIN` cannot exceed 4 GiB, so the complete English Wikipedia does not fit.

Wikipedia text is licensed under CC BY-SA 4.0. Pictures may have their own licences.
