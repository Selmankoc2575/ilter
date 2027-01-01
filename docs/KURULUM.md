# Kurulum rehberi
[English](INSTALL.md)

## 1. Bağlantılar
Bütün kabloları **enerji kesikken** bağla. Ekran Nucleo'nun üstüne doğrudan takılır.

![Bağlantı şeması](../resim/baglanti_tr.png)

Lehimlerken [pin haritasını](../resim/pinler_tr.png) kullan. Yazılı liste: [BAGLANTILAR.txt](../Ilter/BAGLANTILAR.txt)

**Dikkat et**
- Joystick'in `+5V` yazan ucunu **3.3V**'a bağla.
- Hoparlörü GND'ye bağlama. Yalnız amfinin `+` ve `-` uçlarına takılır.
- Enerji vermeden önce multimetreyle 5V-GND ve 3.3V-GND arasında kısa devre olmadığını kontrol et.

## 2. Besleme

| | Bilgisayardan yüklerken | Kullanırken |
|---|---|---|
| ESP32 | Kendi Type-C kablosu | Powerbank, Type-C'den |
| Nucleo | Kendi USB kablosu | ESP32'nin 5V ucundan, E5V pinine |
| ESP32 5V ile E5V arasındaki kablo | **Sökülü** | Takılı |
| JP5 | U5V (1-2) | E5V (2-3) |
| JP1 | Takılı kalabilir | Çıkarılmış |

GND kablosu iki durumda da takılı kalır. Kullanım düzenindeyken Nucleo'yu bilgisayara takma.

## 3. Kartları yükle

### A) Hazır dosyalarla (derleme yok)
[Son sürümden](https://github.com/Selmankoc2575/ilter/releases/latest) dosyaları indir. **İki kart da aynı sürüm olmalı.**

**ESP32-S3 Zero**
1. ESP32'yi bilgisayara tak. Chrome ya da Edge ile [Espressif'in yükleme sayfasını](https://espressif.github.io/esptool-js/) aç.
2. **Connect**'e bas, kartın portunu seç. Bağlanmazsa BOOT düğmesini basılı tutup kartı yeniden tak.
3. Flash Address kutusuna `0x0` yaz, `Ilter_6.0_ESP32_ilk_kurulum_0x0.bin` dosyasını seç.
4. **Program**'a bas. Bitince kartı çıkarıp tak.

İlter zaten yüklüyse `0x10000` adresine `Ilter_6.0_ESP32_guncelleme_0x10000.bin` yükle. Böylece ESP32'deki ayarların silinmez.

**Nucleo F411RE**
1. Nucleo'yu bilgisayara tak. `NODE_F411RE` ya da `NOD_F411RE` adlı bir disk görünür.
2. `Ilter_6.0_Nucleo.bin` dosyasını bu diske sürükle. Işık yanıp sönmeyi bırakınca bitmiştir.

Nucleo'da notların varsa diske sürükleme yerine STM32CubeProgrammer kullan: dosyayı `0x08000000` adresine yükle ve **Full chip erase yapma**.

### B) Kaynak koddan
1. Arduino IDE 2 ve STM32CubeProgrammer'ı kur.
2. Kart paketleri: **esp32 3.2.1** ve **STM32 MCU based boards 3.1.0**. Kütüphane: **JPEGDEC 1.8.5**.
3. `Ilter/YUKLE_1_ESP32.bat`, sonra `Ilter/YUKLE_2_NUCLEO.bat` dosyasını çalıştır.

Elle yükleyeceksen ESP32 ayarları: ESP32S3 Dev Module, Flash 4MB, QSPI PSRAM, Huge APP, Hardware CDC and JTAG, CDC On Boot açık.
Nucleo ayarları: Nucleo-64, Nucleo F411RE, yükleme yöntemi STM32CubeProgrammer (SWD).

## 4. microSD kart
1. Kartı FAT32 ya da exFAT olarak biçimlendir. Biçimlendirme karttaki her şeyi siler.
2. `Ilter_6.0_SD_Kart.zip` içindekileri (ya da `Ilter/SD` klasörünün içindekileri) kartın **köküne** kopyala.
3. Vikipedi için [Wiki kurulumunu](../wiki-kurulum/WIKI_KURULUM.md) uygula.
4. Kartı cihaz kapalıyken ekranın yuvasına tak.

## 5. İlk açılış
1. Artılara dokunarak dokunmatik ayarını yap. Yalnız ilk seferde sorar.
2. İlk şifre `1234`. Ayarlar'dan değiştir.
3. **Ayarlar > Dil / Language** ile dili seç. Açılış sesi de değişir.
4. **Ayarlar > Kablo testi** ile bağlantıları kontrol et. Kırmızı satır hangi kabloya bakacağını söyler.

## Sorun çözme

| Sorun | Bak |
|---|---|
| ESP32 cevap vermiyor | İki kart aynı sürüm mü? GND ortak mı? GP11, GP12, GP13, GP1, GP2 kabloları doğru mu? |
| GPS, HW-290 ve joystick birlikte yok | Üçünün ortak 3.3V ve GND hattı |
| Kendi kendine yeniden başlıyor | Ayarlar > Sistem bilgisi > Son açılış. "Voltaj düştü" yazıyorsa powerbank ya da kablo zayıf |
| Powerbank kapanıyor | Düşük akım modu olan bir powerbank kullan |
| Ekranda bozuk çizgi | Ayarlar > Hızlı ekran'ı kapat |
| Dokunma kaymış | Ayarlar > Dokunmatik ayarı |
| Ses yok | Kablo testindeki ses denemesi ve hızlı paneldeki ses ayarı |

Çözemezsen [Issues](https://github.com/Selmankoc2575/ilter/issues) bölümüne yaz.
