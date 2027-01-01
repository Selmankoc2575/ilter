#pragma once
constexpr int IGNITION=PB12;
constexpr int LCD_CS = D10;
constexpr int LCD_DC = D7;
constexpr int LCD_BL = D9;
constexpr int TOUCH_CS = D4;
constexpr int TOUCH_IRQ = D3;
constexpr int SD_CS = D5;

constexpr uint16_t LCD_WIDTH = 240;
constexpr uint16_t LCD_HEIGHT = 320;

constexpr uint16_t MARKER_MARGIN = 45;      // kasanin kenari koselere basmayi engelliyor, artilar iceride
constexpr uint8_t DOKUNMA_SURUM = 2;        // arti yeri degisirse artir, eski ayar gecersiz olur
// Kontak iki yoldan ogrenilir: PB12 kablosu ve ESP32 ile SPI hatti. Kablo hatla uyusmazsa hatta guvenilir.
namespace kontak{
bool hatVar=false,hatAcik=true,kabloIyi=true,test=false;   // test: kablo testi sayfasi, kontaga bakma
int farkli=0;uint32_t hatAn=0,kapaliAn=0;
}
// ESP32 hic gorunmezse 4 sn sonra tek basina devam et.
bool kontakAcik(){
  static bool goruldu=false,son=false;
  if(TEK_KART||kontak::test)return true;
  const uint32_t t=millis();const bool tel=digitalRead(IGNITION);if(tel)goruldu=true;
  // Veri hatti CRC'li oldugu icin once ona bakilir. Kablodaki bir anlik titreme cihazi kapatip acmasin.
  const bool taze=kontak::hatVar&&t-kontak::hatAn<2500;
  const bool acik=taze?kontak::hatAcik||(!son&&tel&&kontak::kabloIyi):kontak::kabloIyi?tel||(!goruldu&&!kontak::hatVar&&t>4000):kontak::hatAcik;
  if(acik){kontak::kapaliAn=taze&&!tel&&kontak::kabloIyi?(t|1):0;return son=true;}
  if(!son)return false;
  if(!kontak::kapaliAn)kontak::kapaliAn=t|1;
  if(t-kontak::kapaliAn<(taze?500u:kontak::hatVar?6000u:800u))return true;     // hat sustuysa ESP32 yeniden aciliyor olabilir
  return son=false;
}
#include "Hiz.h"
#define lcdSettings SPISettings(hiz::ekranHz, MSBFIRST, SPI_MODE0)
const SPISettings touchSettings(1000000, MSBFIRST, SPI_MODE0);

struct Point {
  int32_t x;
  int32_t y;
};

bool rawTouch(Point& point);
Point readTarget(int x, int y);
Point screenPoint(const Point& raw);

Point rawTopLeft;
Point rawTopRight;
Point rawBottomLeft;
int32_t determinant;

uint8_t rowPixels[LCD_WIDTH * 2];
void writeRegister(uint8_t address, uint8_t value) {
  digitalWrite(LCD_CS, LOW);
  digitalWrite(LCD_DC, LOW);
  SPI.transfer(address);
  digitalWrite(LCD_DC, HIGH);
  SPI.transfer(value);
  digitalWrite(LCD_CS, HIGH);
}

void initDisplay() {
  const uint8_t settings[][2] = {
    {0xEA, 0x00}, {0xEB, 0x20}, {0xEC, 0x0C}, {0xED, 0xC4},
    {0xE8, 0x40}, {0xE9, 0x38}, {0xF1, 0x01}, {0xF2, 0x10},
    {0x27, 0xA3}, {0x1B, 0x1B}, {0x1A, 0x01}, {0x24, 0x2F},
    {0x25, 0x57}, {0x23, 0x8D}, {0x18, 0x36}, {0x19, 0x01},
    {0x01, 0x00}
  };
  SPI.beginTransaction(lcdSettings);
  for (const auto& setting : settings) {
    writeRegister(setting[0], setting[1]);
  }

  const uint8_t powerSteps[] = {0x88, 0x80, 0x90, 0xD0};
  for (uint8_t step : powerSteps) {
    writeRegister(0x1F, step);
    delay(10);
  }

  writeRegister(0x17, 0x05);
  writeRegister(0x16, 0x00);
  writeRegister(0x36, 0x00);
  writeRegister(0x28, 0x38);
  delay(40);
  writeRegister(0x28, 0x3C);
  SPI.endTransaction();
}

void beginPixels(uint16_t x, uint16_t y, uint16_t width, uint16_t height) {
  const uint16_t right = x + width - 1;
  const uint16_t bottom = y + height - 1;
  const uint8_t window[] = {
    uint8_t(x >> 8), uint8_t(x), uint8_t(right >> 8), uint8_t(right),
    uint8_t(y >> 8), uint8_t(y), uint8_t(bottom >> 8), uint8_t(bottom)
  };

  SPI.beginTransaction(lcdSettings);
  for (uint8_t i = 0; i < sizeof(window); i++) {
    writeRegister(0x02 + i, window[i]);
  }

  digitalWrite(LCD_CS, LOW);
  digitalWrite(LCD_DC, LOW);
  SPI.transfer(0x22);
  digitalWrite(LCD_DC, HIGH);
}

void endPixels() {
  digitalWrite(LCD_CS, HIGH);
  SPI.endTransaction();
}

void fillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
  if(!w||!h)return;
  beginPixels(x, y, w, h);
  for (uint16_t column = 0; column < w; column++) {
    rowPixels[column * 2] = color >> 8;
    rowPixels[column * 2 + 1] = color & 0xFF;
  }
  for (uint16_t row = 0; row < h; row++) hiz::gonder(rowPixels, uint32_t(w) * 2);
  endPixels();
}

bool isPressed() {
  return digitalRead(TOUCH_IRQ) == LOW;
}

uint16_t readAxis(uint8_t command) {
  SPI.beginTransaction(touchSettings);
  digitalWrite(TOUCH_CS, LOW);
  SPI.transfer(command);
  const uint16_t hi = SPI.transfer(uint8_t(0));
  const uint16_t lo = SPI.transfer(uint8_t(0));
  digitalWrite(TOUCH_CS, HIGH);
  SPI.endTransaction();
  return ((hi << 8) | lo) >> 3;
}

bool rawTouch(Point& point) {
  if (!isPressed()) {
    return false;
  }
  // 7 okumanin ortadaki 3'u: tek tuk sicrayan deger sonucu bozmasin
  int32_t a[2][7];
  for (int s = 0; s < 7; s++) {
    const int32_t v[2] = {readAxis(0xD0), readAxis(0x90)};
    for (int e = 0; e < 2; e++) {
      int k = s;
      while (k > 0 && a[e][k - 1] > v[e]) { a[e][k] = a[e][k - 1]; k--; }
      a[e][k] = v[e];
    }
  }
  point = {(a[0][2] + a[0][3] + a[0][4]) / 3, (a[1][2] + a[1][3] + a[1][4]) / 3};
  return isPressed();
}

Point readTarget(int x, int y) {
  fillRect(x - 8, y - 1, 17, 3, 0xFFFF);
  fillRect(x - 1, y - 8, 3, 17, 0xFFFF);
  Point point;uint32_t deadline=millis();
  while (true) {
    if(!kontakAcik()||millis()-deadline>30000)return {-1,-1};
    if (isPressed()) {
      // Parmak yerine otursun: 150 ms boyunca ayni yerde kalmali
      Point ilk;
      delay(40);
      if (rawTouch(ilk)) {
        delay(110);
        if (rawTouch(point) && abs(point.x - ilk.x) < 120 && abs(point.y - ilk.y) < 120) break;
      }
    }
    delay(5);
  }
  while (isPressed()) {
    if(!kontakAcik()||millis()-deadline>30000)return {-1,-1};
    delay(5);
  }
  delay(25);
  fillRect(x - 8, y - 8, 17, 17, 0x0000);
  return point;
}

Point screenPoint(const Point& raw);
bool calibrate() {
  do {
    rawTopLeft = readTarget(MARKER_MARGIN, MARKER_MARGIN);if(rawTopLeft.x<0)return false;
    rawTopRight = readTarget(LCD_WIDTH - 1 - MARKER_MARGIN, MARKER_MARGIN);if(rawTopRight.x<0)return false;
    rawBottomLeft = readTarget(MARKER_MARGIN, LCD_HEIGHT - 1 - MARKER_MARGIN);if(rawBottomLeft.x<0)return false;
    const int32_t ax = rawTopRight.x - rawTopLeft.x;
    const int32_t ay = rawTopRight.y - rawTopLeft.y;
    const int32_t bx = rawBottomLeft.x - rawTopLeft.x;
    const int32_t by = rawBottomLeft.y - rawTopLeft.y;
    determinant = ax * by - ay * bx;
  } while(false);
  if(abs(determinant)<100000)return false;
  // Dorduncu arti: ilk ucu dogruysa hesap buraya denk gelmeli
  const Point ham=readTarget(LCD_WIDTH-1-MARKER_MARGIN,LCD_HEIGHT-1-MARKER_MARGIN);if(ham.x<0)return false;
  const Point p=screenPoint(ham);
  return abs(p.x-(LCD_WIDTH-1-MARKER_MARGIN))<=18&&abs(p.y-(LCD_HEIGHT-1-MARKER_MARGIN))<=18;
}

Point screenPoint(const Point& raw) {
  const int32_t ax = rawTopRight.x - rawTopLeft.x;
  const int32_t ay = rawTopRight.y - rawTopLeft.y;
  const int32_t bx = rawBottomLeft.x - rawTopLeft.x;
  const int32_t by = rawBottomLeft.y - rawTopLeft.y;
  const int32_t dx = raw.x - rawTopLeft.x;
  const int32_t dy = raw.y - rawTopLeft.y;
  const int32_t x = MARKER_MARGIN + int64_t(dx * by - dy * bx) *
                    (LCD_WIDTH - 1 - 2 * MARKER_MARGIN) / determinant;
  const int32_t y = MARKER_MARGIN + int64_t(ax * dy - ay * dx) *
                    (LCD_HEIGHT - 1 - 2 * MARKER_MARGIN) / determinant;
  return {constrain(x, 0, LCD_WIDTH - 1), constrain(y, 0, LCD_HEIGHT - 1)};
}

