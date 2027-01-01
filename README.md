# İlter

İnternetsiz çalışan el cihazı: cebinde Vikipedi, çeviri, GPS, müzik, video ve ilk yardım rehberi.
Nucleo F411RE, 2.8" dokunmatik ekran ve ESP32-S3 Zero ile yapıldı. *(English below)*

![Ekranlar](resim/ekranlar.png)

## Neler var
- **Wiki:** microSD karttan resimli Vikipedi
- **Çeviri:** Türkçe ve İngilizceden; Türkçe, İngilizce, Fransızca, Rusça, Çince, Hintçeye
- **6 dilde menü ve açılış sesi**
- **Medya:** MP3, JPG, kitap ve özel biçimli video
- **Konum:** GPS, harita, hız, Eve Dön, yürüyüş kaydı
- **Haberleşme:** İki cihaz arasında şifreli mesaj ve telsiz, telefondan dosya gönderme
- **İlk yardım:** 28 konu (yalnız Türkçe). Eğitimin yerine geçmez, acilde önce 112'yi ara.
- Notlar, takvim, alarm, hesap makinesi, birim çevirici, periyodik tablo, atlas, ders kartları ve daha fazlası

## Parçalar
| Parça | Görevi |
|---|---|
| ST Nucleo F411RE | Ana kart |
| Waveshare 2.8" TFT Touch Shield (HX8347D) | Ekran, dokunmatik, microSD yuvası |
| ESP32-S3 Zero (4 MB flash, 2 MB PSRAM) | Ses, çeviri, resim çözme, kablosuz |
| MAX98357A ve hoparlör | Ses |
| KY-023 joystick | İsteğe bağlı |
| GY-NEO6MV2 GPS | İsteğe bağlı |
| HW-290 (ivme, pusula, basınç) | İsteğe bağlı |
| INMP441 mikrofon | İsteğe bağlı |

Sensörler takılı değilse cihaz yine açılır.

> **Durum:** Ekran, dokunmatik, diller, çeviri ve açılış sesi 6.0 sürümünde gerçek kartta denendi.
> Joystick, GPS, HW-290 ve mikrofonun kodu var ama 6.0 sürümünde henüz hepsi birlikte sınanmadı.

## Kurulum
1. Kabloları bağla: [BAGLANTILAR.txt](Ilter/BAGLANTILAR.txt) ve [şema](resim/baglantilar.png)
2. Arduino IDE 2'yi kur. Kart paketleri: **esp32 3.0.7** ve **STM32 MCU based boards 3.1.0**. Kütüphane: **JPEGDEC 1.8.5**.
   Nucleo için ayrıca STM32CubeProgrammer gerekir.
3. Önce `Ilter/YUKLE_1_ESP32.bat`, sonra `Ilter/YUKLE_2_NUCLEO.bat` dosyasını çalıştır. İki kart da aynı sürüm olmalı.
4. `Ilter/SD` klasörünün **içindekileri** microSD kartın köküne kopyala.
5. Vikipedi için: **[WIKI_KURULUM.md](wiki-kurulum/WIKI_KURULUM.md)**

İlk ekran şifresi `1234`, ayarlardan değiştir. Ayrıntılı kullanım: [BASLA.txt](Ilter/BASLA.txt)

Nucleo'yu güncellerken tam silme (Full chip erase) yapma, notların ve ayarların silinir.

## Klasörler
| Klasör | İçinde |
|---|---|
| `Ilter/ArmutSTM` | Nucleo programı |
| `Ilter/ArmutSes` | ESP32 programı |
| `Ilter/IkinciCihaz` | Mesajlaşmak için ekransız ikinci ESP32 (isteğe bağlı) |
| `wiki-kurulum` | Vikipedi dönüştürücü ve deneme dosyaları |
| `kaynak` | ArmutSTM'deki bazı dosyaların UTF-8 asılları. Burada düzenle, `py kaynak/cevir.py` çalıştır |
| `dil` | Menü çevirileri ve sözlükler |
| `arac`, `varlik`, `yardim` | Dil paketi, ses, simge ve ilk yardım içeriğini üreten araçlar |

Yeni bir menü çevirisi için `dil/` dosyalarını düzenle, `py arac/dil_paketle.py` ve `py kaynak/cevir.py` çalıştır.

## Geliştirmeye katıl
Hata bildirebilir, fikir yazabilir ya da kod gönderebilirsin: [CONTRIBUTING.md](CONTRIBUTING.md). Değişiklikler: [SURUMLER.md](SURUMLER.md)

## Lisanslar
Projenin kendi kodu [MIT lisansıyla](LICENSE) yayınlanır. Başkalarına ait parçalar kendi lisanslarında kalır.
Kullanılan yazı tipi, ses ve kütüphaneler: [LISANSLAR.txt](LISANSLAR.txt) ve [Kaynaklar.txt](Ilter/ArmutSTM/data/Kaynaklar.txt).
Vikipedi içeriği CC BY-SA 4.0 ile lisanslıdır ve bu depoda yer almaz.

---

# English

İlter is an offline handheld built from an ST Nucleo F411RE, a Waveshare 2.8" touch shield and an ESP32-S3 Zero.
It offers offline Wikipedia, translation, GPS tools, music, video, encrypted device-to-device messages and everyday apps.
The interface and startup voice support Turkish, English, French, Russian, Chinese and Hindi. First aid texts are Turkish only.

**Setup**
1. Wire the boards using [BAGLANTILAR.txt](Ilter/BAGLANTILAR.txt) and the [diagram](resim/baglantilar.png) (pin names are universal, notes are in Turkish).
2. Install Arduino IDE 2 with **esp32 3.0.7**, **STM32 MCU based boards 3.1.0** and the **JPEGDEC 1.8.5** library, plus STM32CubeProgrammer.
3. Run `Ilter/YUKLE_1_ESP32.bat`, then `Ilter/YUKLE_2_NUCLEO.bat`. Both boards must run the same version.
4. Copy the **contents** of `Ilter/SD` to the root of the microSD card.
5. Follow the [Wikipedia guide](wiki-kurulum/WIKI_KURULUM.md#english).

Contributions are welcome, see [CONTRIBUTING.md](CONTRIBUTING.md#contributing). The project's own code is under the [MIT License](LICENSE); third-party parts keep their own licences.

The default PIN is `1234`. Change the language in *Ayarlar > Dil / Language*.

**Status:** display, touch, languages, translation and startup voice were tested on real hardware in 6.0.
Joystick, GPS, HW-290 and microphone are supported in code but have not all been tested together in 6.0.
