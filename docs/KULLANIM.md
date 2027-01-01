# Kullanım rehberi
[English](USER_GUIDE.md)

## Temel hareketler

| Ne yapmak istiyorsun | Nasıl |
|---|---|
| Kilidi açmak | Dokun, şifreni gir. İlk şifre `1234` |
| Sayfa değiştirmek | Sağa ya da sola kaydır |
| Bütün uygulamalar | Yukarı kaydır |
| Parlaklık, ses, fener, müzik | Üst kenardan aşağı çek |
| Simge taşımak | Basılı tut ve sürükle. Kırmızı alana bırakırsan ana ekrandan kalkar |
| Widget ve duvar kâğıdı | Basılı tut, kıpırdatmadan bırak |
| Joystick | Kısa basış seçer, uzun basış geri döner |

## Uygulamalar
- **Wiki:** Başlık yaz, maddeyi seç. Vikipedi dosyası kartta olmalı: [Wiki kurulumu](../wiki-kurulum/WIKI_KURULUM.md)
- **Çeviri:** Soldaki kutu yazdığın dil, sağdaki kutu çevrilecek dil. Hazır cümleler doğru çevrilir. Ötekiler "Kelime kelime çeviri" notuyla gelir ve hatalı olabilir.
- **Müzik:** `MUZIK` klasöründeki MP3, WAV ve ILS dosyalarını çalar. Başka uygulamaya geçince de sürer.
- **Galeri:** `FOTO` klasöründeki JPG dosyalarını açar. Büyük fotoğraf birkaç saniye sürer. PNG ve HEIC açılmaz.
- **Video:** `VIDEO` klasöründeki ILV dosyalarını oynatır. MP4 dosyanı önce `Ilter/ILTER_HAZIRLA.html` ile çevir.
- **Kitap:** `KITAP` klasöründeki TXT dosyalarını okur ve kaldığın yeri hatırlar.
- **GPS, Hız, Yürüyüş, Eve Dön:** Açık havada çalışır. Eve Dön düz çizgi yönünü gösterir, sokakları bilmez.
- **Mesaj:** İki cihazda aynı oda şifresini yaz. Açık alanda menzil kabaca 100-200 metredir, ölçülmedi. Uzun ve tahmin edilmesi zor bir şifre seç.
- **Telsiz:** Basılı tut, konuş. Konuşmak için INMP441 mikrofon gerekir.
- **Telefon:** İki kodu sırayla okut. Açılan sayfadan karta dosya at ya da "Şarkı seç ve çal"a bas. Sayfa gelmezse mobil veriyi kapat, tarayıcıya `192.168.4.1` yaz.
- **İlk yardım:** 28 konu, resimli adımlar ve kalp masajı ritmi. Eğitimin yerine geçmez, acilde önce 112.
- **SOS:** Acil bilgilerin, konumun, siren ve SOS feneri.
- **Kartlar:** `KART` klasöründeki TXT dosyalarından ders kartı ve test yapar. Her satır: `soru ; cevap`. Test için: `soru ; doğru ; yanlış ; yanlış ; yanlış`
- **Saat:** 4 alarm, geri sayım ve kronometre. Alarm yalnız cihazda elektrik varken çalar.
- **SD Apps:** `APPS` klasöründeki küçük uygulamaları açar. Kendin yapmak için `Ilter/Paketleyici` klasörüne bak.
- **Sistem:** Nucleo ve ESP32'nin durumu, belleği ve son açılış nedeni.

Notlar, Liste, Takvim, Hesap, Birim, Kasa, QR, Ton ve metronom, Tablo, Atlas, Adım, Sensör ve Dosya uygulamaları da var.

## Bilmen gerekenler
- Güç kesilince saat durur. GPS uydu bulunca saati kendisi ayarlar.
- Son değişiklikler ekran kilitlenince ya da 12 saniye dokunmayınca kaydedilir. Hemen ardından elektriği kesme.
- Dosya yazılırken kartı çıkarma.
- Kontak ekranı ve sesi kapatır, elektriği kesmez.
- Önemli bilgilerini başka bir yerde de sakla.
