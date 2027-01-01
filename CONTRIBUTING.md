# Katkıda bulunma

Hata bildirmek ya da fikir yazmak için [Issues](https://github.com/Selmankoc2575/ilter/issues) bölümünü kullan.
Hata yazarken şunları ekle: sürüm, takılı parçalar, ne yaptığın, ekranda ne yazdığı.

## Kod göndermek
1. Sağ üstteki **Fork** ile projenin kopyasını al.
2. Yeni bir dal aç: `git checkout -b yeni-ozellik`
3. Değişikliği yap ve mümkünse gerçek kartta dene.
4. **Pull request** gönder. Neyi değiştirdiğini ve nasıl denediğini yaz. Denemediysen onu da yaz.

Değişiklikler incelendikten sonra projeye eklenir ve sonraki sürümde yayınlanır.

## Bilmen gerekenler
- `kaynak/` içindeki dosyaların `Ilter/ArmutSTM` kopyasını elle değiştirme. `kaynak/` içinde düzenle, sonra `py kaynak/cevir.py` çalıştır.
- `WireFormat.h` üç yerde birebir aynı olmalı: `ArmutSTM`, `ArmutSes`, `IkinciCihaz`. Kartlar arası biçim değişirse `surum` sayısını artır.
- Nucleo programı 393216 baytı geçmemeli. Son 128 KB'ta ayarlar ve dil paketi var.
- Yeni ekran yazısını `dil/arayuz3.txt` dosyasına altı dilde ekle, `py arac/dil_paketle.py` çalıştır.
- Şifre, kart yedeği ya da kişisel bilgi yükleme.

## Sürüm numaraları
- **6.1, 6.2:** küçük özellik ve düzeltmeler
- **7.0:** büyük değişiklikler

Gönderdiğin kod MIT lisansıyla yayınlanır.

---

# Contributing

Report bugs and ideas in [Issues](https://github.com/Selmankoc2575/ilter/issues), in Turkish or English.
To send code: fork the project, create a branch, test on real hardware if you can, then open a pull request that says what you changed and how you tested it.
Edit the files in `kaynak/`, not their generated copies in `Ilter/ArmutSTM`, then run `py kaynak/cevir.py`.
`WireFormat.h` must stay identical in all three sketches. Contributions are released under the MIT License.
