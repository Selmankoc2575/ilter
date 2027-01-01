# Installation guide
[Türkçe](KURULUM.md)

## 1. Wiring
Connect everything **with the power off**. The display shield plugs directly on top of the Nucleo.

![Wiring diagram](../resim/baglanti_en.png)

Use the [pin map](../resim/pinler_en.png) when soldering.

### Nucleo to ESP32-S3 Zero

| Nucleo | Header | ESP32 | Purpose |
|---|---|---|---|
| PB12 | CN10-16 | GP8 | Key switch state |
| PB14 | CN10-28 | GP9 | Voice finished |
| PB13 | CN10-30 | GP10 | Voice request |
| PC9 | CN10-1 | GP11 | CS |
| PC12 | CN7-3 | GP12 | MOSI |
| PC11 | CN7-2 | GP13 | MISO |
| PC10 | CN7-1 | GP1 | SCK |
| PC8 | CN10-2 | GP2 | READY |
| GND | CN10-20 | GND | Common ground |
| E5V | CN7-6 | 5V | Power in normal use only |

### Sensors to Nucleo

| Module | Pin | Nucleo | Header |
|---|---|---|---|
| All three sensors | Power | 3.3V | CN7-16 |
| All three sensors | GND | GND | CN7-20 |
| KY-023 joystick | VRX / VRY / SW | PA0 / PA1 / PA4 | CN7-28 / 30 / 32 |
| GY-NEO6MV2 GPS | TX | PA10 | CN10-33 |
| HW-290 | SCL / SDA | PB8 / PB9 | CN10-3 / CN10-5 |

Leave GPS `RX` and HW-290 `VCC_IN` unconnected.

### Modules to ESP32

| Module | Connections |
|---|---|
| MAX98357A amplifier | BCLK to GP4, LRC to GP5, DIN to GP6, VIN to 5V, GND to GND. Leave GAIN and SD unconnected |
| INMP441 microphone | SCK to GP4, WS to GP5, SD to GP16, VDD to 3V3, GND and L/R to GND |
| Key switch | One pin to GP7, the other to GND. Never apply a voltage to it |

**Important**
- Connect the joystick pin marked `+5V` to **3.3V**.
- Never connect the speaker to GND. It connects only to the amplifier's `+` and `-` outputs.
- Before powering on, use a multimeter to check for shorts between 5V and GND, and between 3.3V and GND.

## 2. Power

| | Flashing from a computer | Normal use |
|---|---|---|
| ESP32 | Its own Type-C cable | Power bank through Type-C |
| Nucleo | Its own USB cable | From the ESP32 5V pin to E5V |
| Wire between ESP32 5V and E5V | **Removed** | Connected |
| JP5 | U5V (1-2) | E5V (2-3) |
| JP1 | May stay fitted | Removed |

Keep the GND wire connected in both cases. Do not plug the Nucleo into a computer while it is set up for normal use.

## 3. Flash the boards

### A) Ready-made files (no compiling)
Download the files from the [latest release](https://github.com/Selmankoc2575/ilter/releases/latest). **Both boards must run the same version.**

**ESP32-S3 Zero**
1. Connect the ESP32 to your computer and open [Espressif's web flasher](https://espressif.github.io/esptool-js/) in Chrome or Edge.
2. Press **Connect** and choose the board's port. If it fails, hold the BOOT button while plugging the board in.
3. Enter `0x0` as the flash address and choose `Ilter_6.0_ESP32_ilk_kurulum_0x0.bin`.
4. Press **Program**. Unplug and reconnect the board when it finishes.

If İlter is already installed, flash `Ilter_6.0_ESP32_guncelleme_0x10000.bin` at `0x10000` instead. This keeps the settings stored on the ESP32.

**Nucleo F411RE**
1. Connect the Nucleo to your computer. A drive named `NODE_F411RE` or `NOD_F411RE` appears.
2. Drag `Ilter_6.0_Nucleo.bin` onto that drive. It is done when the light stops blinking.

If you have notes on the device, use STM32CubeProgrammer instead: write the file to `0x08000000` and **do not use Full chip erase**.

### B) From source
1. Install Arduino IDE 2 and STM32CubeProgrammer.
2. Board packages: **esp32 3.2.1** and **STM32 MCU based boards 3.1.0**. Library: **JPEGDEC 1.8.5**.
3. Run `Ilter/YUKLE_1_ESP32.bat`, then `Ilter/YUKLE_2_NUCLEO.bat`. Their messages are in Turkish.

Manual ESP32 settings: ESP32S3 Dev Module, 4MB flash, QSPI PSRAM, Huge APP, Hardware CDC and JTAG, CDC On Boot enabled.
Manual Nucleo settings: Nucleo-64, Nucleo F411RE, upload method STM32CubeProgrammer (SWD).

## 4. microSD card
1. Format the card as FAT32 or exFAT. Formatting erases everything on it.
2. Copy the contents of `Ilter_6.0_SD_Kart.zip` (or of the `Ilter/SD` folder) to the **root** of the card.
3. Follow the [Wikipedia guide](../wiki-kurulum/WIKI_KURULUM.md#english).
4. Insert the card into the display's slot while the device is off.

## 5. First start
1. Tap the crosses to calibrate the touch screen. It only asks once.
2. The first PIN is `1234`. Change it in Settings.
3. The device starts in Turkish. Open the gear icon (**Ayarlar**) and tap the first row, **Dil / Language**. The startup voice changes too.
4. Open **Settings > Wiring test** to check the connections. A red row tells you which wire to look at.

## Troubleshooting

| Problem | Check |
|---|---|
| ESP32 does not answer | Same version on both boards? Common GND? Wires GP11, GP12, GP13, GP1 and GP2 correct? |
| GPS, HW-290 and joystick all missing | Their shared 3.3V and GND wires |
| Restarts by itself | Settings > System info > Last start. A voltage drop means a weak power bank or cable |
| Power bank turns off | Use one with a low-current mode |
| Broken lines on the display | Turn off fast display in Settings |
| Touch is off target | Repeat the touch calibration in Settings |
| No sound | The sound test on the Wiring test page, and the volume in the quick panel |

Still stuck? Open an [issue](https://github.com/Selmankoc2575/ilter/issues) in Turkish or English.
