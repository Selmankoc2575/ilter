<p align="center"><img src="resim/kapak.png" alt="İlter"></p>

<h1 align="center">İlter: İnternetsiz Cep Cihazı<br>Offline Pocket Companion</h1>

<p align="center">
Cebinde Vikipedi, çeviri, GPS, müzik ve ilk yardım. İnternet gerekmez.<br>
Wikipedia, translation, GPS, music and first aid in your pocket. No internet needed.
</p>

<p align="center">
<a href="#türkçe"><b>Türkçe</b></a> &nbsp;•&nbsp; <a href="#english"><b>English</b></a> &nbsp;•&nbsp;
<a href="https://github.com/Selmankoc2575/ilter/releases/latest"><b>İndir / Download</b></a> &nbsp;•&nbsp;
<a href="#kasa"><b>Kasa</b></a> / <a href="#case"><b>Case</b></a>
</p>

<p align="center"><img src="resim/tanitim.gif" width="420" alt="İlter ekranları / İlter screens"></p>

| Ön / Front | Üst / Top | Arka / Back |
|:---:|:---:|:---:|
| ![Ön](resim/urun_on.png) | ![Üst](resim/urun_ust.png) | ![Arka](resim/urun_arka.png) |

<p align="center"><sub>Cihaz görselleri kasa tasarımından üretilmiş 3B çizimlerdir, fotoğraf değildir. Ekranlardaki görüntüler gerçek cihazdan alındı.<br>
Device pictures are 3D renders of the case design, not photos. The screen contents were captured from the real device.</sub></p>

---

# Türkçe

## İlter nedir?
İlter, internet olmadan çalışan, kendin yapabileceğin bir el cihazıdır. Bilgiler microSD kartta durur. Dağda, yolda ya da şebeke yokken de açılır.

İçinde iki kart birlikte çalışır:
- **Nucleo F411RE** ekranı, dokunmatiği, microSD kartı ve sensörleri yönetir.
- **ESP32-S3 Zero** sesi, çeviriyi, fotoğraf çözmeyi ve kablosuz bağlantıyı yapar.

![Gerçek ekran görüntüleri](resim/ekranlar.png)

## Özellikler

| Bölüm | Neler yapar |
|---|---|
| **Wiki** | microSD karttan resimli Vikipedi okur, başlığa göre arar |
| **Çeviri** | Türkçe ya da İngilizce yazılanı Türkçe, İngilizce, Fransızca, Rusça, Çince ve Hintçeye çevirir |
| **Dil** | Menüler ve açılış sesi aynı altı dilde |
| **Medya** | MP3 ve JPG doğrudan açılır. Kitap (TXT) okur, hazırlanmış videoları oynatır |
| **Konum** | GPS, harita, hız, yürüyüş kaydı ve Eve Dön oku |
| **Haberleşme** | İki cihaz arasında internetsiz, şifreli mesaj. Mikrofon takılırsa telsiz |
| **Telefon** | Telefondan karta dosya atar, telefondaki şarkıyı hoparlörden çalar |
| **Acil** | 28 konuda resimli ilk yardım, SOS kartı, siren, fener |
| **Günlük** | Not, liste, takvim, 4 alarm, kronometre, hesap makinesi, birim çevirici |
| **Öğrenme** | Atlas, periyodik tablo, ders kartları ve testler |

> İlk yardım metinleri yalnız Türkçedir ve eğitimin yerine geçmez. Acilde önce 112'yi ara.

## Parçalar

| Parça | Görevi | Gerekli mi |
|---|---|---|
| ST Nucleo F411RE | Ana kart | Evet |
| Waveshare 2.8" TFT Touch Shield (HX8347D) | Ekran, dokunmatik, microSD yuvası | Evet |
| ESP32-S3 Zero (4 MB flash, 2 MB PSRAM) | Ses, çeviri, kablosuz | Evet |
| microSD kart (FAT32 ya da exFAT) | Vikipedi ve dosyalar | Evet |
| MAX98357A ve hoparlör | Ses | Ses için |
| Açma kapama anahtarı (kontak) | Ekranı ve sesi kapatır | Önerilir |
| KY-023 joystick | Dokunmadan kullanım | İsteğe bağlı |
| GY-NEO6MV2 GPS | Konum ve saat | İsteğe bağlı |
| HW-290 | İvme, pusula, basınç | İsteğe bağlı |
| INMP441 mikrofon | Telsiz ve ses kaydı | İsteğe bağlı |

İsteğe bağlı parçalar takılı olmasa da cihaz açılır.

![Parçalar](resim/parcalar.png)

## Kasa
İki parçalı, vidasız kapanan kasayı 3B yazıcıda basabilirsin:
- [MakerWorld](https://makerworld.com/tr/models/3998543): Bambu Lab yazıcılar için hazır baskı profili
- [Printables](https://www.printables.com/model/1994705)

Malzeme PETG, en büyük parça 204 x 92 x 34 mm. Kasa MIT lisansına dahil değildir, lisansı model sayfalarında yazar.

## Bağlantı şeması
![Bağlantı şeması](resim/baglanti_tr.png)

Lehim yaparken: [Nucleo pin haritası](resim/pinler_tr.png) • Yazılı liste: [BAGLANTILAR.txt](Ilter/BAGLANTILAR.txt)

## Hızlı kurulum
1. Parçaları şemaya göre bağla.
2. [Son sürümden](https://github.com/Selmankoc2575/ilter/releases/latest) hazır dosyaları indir ve iki kartı yükle. Kod derlemen gerekmez.
3. `Ilter_6.0_SD_Kart.zip` içindekileri microSD kartın köküne çıkar.
4. Cihazı aç. İlk şifre `1234`.
5. Vikipedi'yi ekle: [Wiki kurulumu](wiki-kurulum/WIKI_KURULUM.md)

**Ayrıntılı anlatım:** [Kurulum rehberi](docs/KURULUM.md) • [Kullanım rehberi](docs/KULLANIM.md) • [Yapılacaklar](YAPILACAKLAR.md)

## Durum
6.0 sürümünde ekran, dokunmatik, altı dil, çeviri ve açılış sesi gerçek kartta denendi.
Joystick, GPS, HW-290 ve mikrofonun kodu hazır, fakat bu sürümde hepsi birlikte henüz sınanmadı.

## Geliştirmeye katıl
Hata bildirebilir, fikir yazabilir ya da kod gönderebilirsin. [Katkı rehberi](CONTRIBUTING.md), [yapılacaklar](YAPILACAKLAR.md) ve [sürüm geçmişi](SURUMLER.md) sayfalarına bak.

| Klasör | İçinde |
|---|---|
| `Ilter/ArmutSTM` | Nucleo programı |
| `Ilter/ArmutSes` | ESP32 programı |
| `Ilter/IkinciCihaz` | Mesajlaşmak için ekransız ikinci ESP32 |
| `Ilter/SD` | microSD kartın başlangıç dosyaları |
| `wiki-kurulum` | Vikipedi dönüştürücü |
| `docs` | Kurulum ve kullanım rehberleri |
| `kaynak`, `dil`, `varlik`, `yardim`, `arac` | Arayüz kaynakları, çeviriler ve üretim araçları |

## Lisans
Projenin kendi kodu [MIT lisansıyla](LICENSE) yayınlanır. Başkalarına ait parçalar kendi lisanslarında kalır: [LISANSLAR.txt](LISANSLAR.txt), [Kaynaklar.txt](Ilter/ArmutSTM/data/Kaynaklar.txt).
Vikipedi metinleri CC BY-SA 4.0 lisanslıdır ve bu depoda yer almaz.

---

# English

## What is İlter?
İlter is a handheld you can build yourself that works without internet. Its data lives on a microSD card, so it still works in the mountains, on the road or when the network is down.

Two boards work together:
- **Nucleo F411RE** runs the display, touch, microSD card and sensors.
- **ESP32-S3 Zero** handles sound, translation, photo decoding and wireless.

## Features

| Area | What it does |
|---|---|
| **Wiki** | Reads Wikipedia with pictures from the microSD card and searches by title |
| **Translate** | Type in Turkish or English and translate to Turkish, English, French, Russian, Chinese or Hindi |
| **Languages** | Menus and startup voice in the same six languages |
| **Media** | Opens MP3 and JPG directly, reads TXT books and plays prepared videos |
| **Location** | GPS, map, speed, walk recording and a Return Home arrow |
| **Messages** | Encrypted messages between two devices without internet, and walkie-talkie if a microphone is fitted |
| **Phone** | Sends files from your phone to the card and plays phone music on the speaker |
| **Emergency** | Illustrated first aid on 28 topics, SOS card, siren and torch |
| **Everyday** | Notes, to-do list, calendar, 4 alarms, stopwatch, calculator and unit converter |
| **Learning** | World atlas, periodic table, flashcards and quizzes |

> First aid texts are in Turkish only and do not replace training. In an emergency, call your local emergency number first.

## Parts

| Part | Purpose | Required |
|---|---|---|
| ST Nucleo F411RE | Main board | Yes |
| Waveshare 2.8" TFT Touch Shield (HX8347D) | Display, touch, microSD slot | Yes |
| ESP32-S3 Zero (4 MB flash, 2 MB PSRAM) | Sound, translation, wireless | Yes |
| microSD card (FAT32 or exFAT) | Wikipedia and files | Yes |
| MAX98357A and speaker | Sound | For sound |
| On/off key switch | Turns off display and sound | Recommended |
| KY-023 joystick | Use without touch | Optional |
| GY-NEO6MV2 GPS | Position and time | Optional |
| HW-290 | Motion, compass, pressure | Optional |
| INMP441 microphone | Walkie-talkie and voice recording | Optional |

The device starts even if the optional parts are missing.

![Parts](resim/parcalar.png)

## Case
Print the two-part, screwless snap-fit case yourself:
- [MakerWorld](https://makerworld.com/en/models/3998543): ready-made print profile for Bambu Lab printers
- [Printables](https://www.printables.com/model/1994705)

Material is PETG and the largest part is 204 x 92 x 34 mm. The case is not covered by the MIT License; see the model pages for its licence.

## Wiring diagram
![Wiring diagram](resim/baglanti_en.png)

For soldering: [Nucleo pin map](resim/pinler_en.png) • Wiring table: [Installation guide](docs/INSTALL.md#1-wiring)

## Quick start
1. Wire the parts as shown in the diagram.
2. Download the ready-made files from the [latest release](https://github.com/Selmankoc2575/ilter/releases/latest) and flash both boards. You don't need to compile anything.
3. Extract the contents of `Ilter_6.0_SD_Kart.zip` to the root of the microSD card.
4. Turn the device on. The first PIN is `1234`. To change the language, open the gear icon (**Ayarlar**) and tap the first row, **Dil / Language**.
5. Add Wikipedia: [Wikipedia guide](wiki-kurulum/WIKI_KURULUM.md#english)

**Detailed guides:** [Installation](docs/INSTALL.md) • [User guide](docs/USER_GUIDE.md) • [Roadmap](YAPILACAKLAR.md#english)

## Status
In version 6.0 the display, touch, six languages, translation and startup voice were tested on real hardware.
The code for the joystick, GPS, HW-290 and microphone is ready, but they have not all been tested together in this version.

## Contributing
Bug reports, ideas and code are welcome in Turkish or English. See [Contributing](CONTRIBUTING.md#contributing) and the [roadmap](YAPILACAKLAR.md#english).

## Licence
The project's own code is under the [MIT License](LICENSE). Third-party parts keep their own licences, listed in [LISANSLAR.txt](LISANSLAR.txt).
Wikipedia text is licensed under CC BY-SA 4.0 and is not included in this repository.
