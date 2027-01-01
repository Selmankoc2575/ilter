@echo off
setlocal
title Ilter - ESP32 yukleme
set "TASLAK=%~dp0ArmutSes"
set "KART=esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,FlashSize=4M,PartitionScheme=huge_app,PSRAM=enabled"
echo.
echo  ILTER - ESP32 KODUNU YUKLEME
echo  Kart ayarlari bu dosyanin icinde hazir, secmene gerek yok.
echo.
if exist "%TASLAK%\ArmutSes.ino" goto bul
echo  HATA: ArmutSes klasoru bulunamadi.
echo  Once ZIP dosyasini bir klasore cikar, sonra bu dosyayi oradan calistir.
goto son

:bul
set "CLI=%LOCALAPPDATA%\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
if exist "%CLI%" goto ayar
set "CLI=%ProgramFiles%\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
if exist "%CLI%" goto ayar
set "CLI="
for /f "delims=" %%A in ('where arduino-cli 2^>nul') do set "CLI=%%A"
if defined CLI goto ayar
echo  Arduino IDE 2 alisilmis yerinde bulunamadi.
echo  Arduino IDE klasorundeki arduino-cli.exe dosyasini bu pencereye surukle, Enter'a bas:
set /p "CLI=> "
if not defined CLI goto son
set "CLI=%CLI:"=%"
if exist "%CLI%" goto ayar
echo  HATA: Dosya bulunamadi.
goto son

:ayar
set "CONF="
if exist "%USERPROFILE%\.arduinoIDE\arduino-cli.yaml" set "CONF=%USERPROFILE%\.arduinoIDE\arduino-cli.yaml"
if defined CONF goto confvar
"%CLI%" core list > "%TEMP%\ilter_paket.txt" 2>&1
goto surum
:confvar
"%CLI%" --config-file "%CONF%" core list > "%TEMP%\ilter_paket.txt" 2>&1
:surum
findstr /R /C:"^esp32:esp32  *3.0.7 " "%TEMP%\ilter_paket.txt" >nul
if not errorlevel 1 goto port
echo  UYARI: esp32:esp32 paketinin 3.0.7 surumu kurulu gorunmuyor. Kurulu olanlar:
type "%TEMP%\ilter_paket.txt"
echo.
choice /C EH /M " Yine de devam edilsin mi (E: evet, H: hayir)"
if errorlevel 2 goto son

:port
set "PORT="
for /f "usebackq delims=" %%P in (`powershell -NoProfile -Command "Get-CimInstance Win32_PnPEntity | Where-Object {$_.DeviceID -match 'VID_303A' -and $_.Name -match 'COM\d+'} | ForEach-Object {[regex]::Match($_.Name,'COM\d+').Value} | Select-Object -First 1"`) do set "PORT=%%P"
if defined PORT goto yukle
echo  ESP32 kendiliginden bulunamadi. Kablosunun takili oldugundan emin ol.
set /p "PORT= Port numarasini yaz (ornek COM5): "
if not defined PORT goto son

:yukle
echo  Port: %PORT%
echo  Derleme basliyor. Ilk seferde birkac dakika surebilir, pencereyi kapatma.
echo.
if defined CONF goto yukle2
"%CLI%" compile --upload --port %PORT% --fqbn "%KART%" "%TASLAK%"
goto sonuc
:yukle2
"%CLI%" --config-file "%CONF%" compile --upload --port %PORT% --fqbn "%KART%" "%TASLAK%"
:sonuc
if errorlevel 1 goto hata
echo.
echo  TAMAM: ESP32 yuklendi.
echo  Simdi YUKLE_2_NUCLEO.bat dosyasini calistir.
goto son
:hata
echo.
echo  YUKLENEMEDI. Yukaridaki ilk hata satirini oku.
echo  Arduino IDE'de seri monitor aciksa kapat ve yeniden dene.
echo  ESP32'nin USB kablosunu cekip tak, sonra yeniden dene.
:son
echo.
pause
