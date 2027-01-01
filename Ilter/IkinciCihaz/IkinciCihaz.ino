// ILTER ARKADAS: ikinci bir ESP32 (S3, C3 ya da klasik) + telefon ile Ilter'e mesaj.
// Ekran, kablo, parca gerekmez. ESP32'yi powerbank'e tak, telefondan "Ilter-Arkadas" agina baglan,
// tarayicida 192.168.4.1 ac, adini ve Ilter'deki oda sifresinin aynisini yaz.
// Kart: hangi ESP32 ise onu sec. S3 Zero icin "ESP32S3 Dev Module", Partition: Huge APP.
#include <Arduino.h>
const char WIFI_AD[]="Ilter-Arkadas";
const char WIFI_SIFRE[]="ilter1234";                    // en az 8 harf, istersen degistir
#include "Arkadas.h"

void setup(){arkadasBasla();}
void loop(){arkadasTur();}
