@echo off
setlocal
cd /d "%~dp0"
if "%~1"=="" (
  echo Vikipedi .zim dosyasini bu BASLAT.bat dosyasinin ustune surukle.
  pause
  exit /b 1
)
if not exist ".wiki-env\Scripts\python.exe" (
  py -3 -m venv .wiki-env
  if errorlevel 1 goto sorun
)
".wiki-env\Scripts\python.exe" -m pip install --only-binary=:all: "libzim>=4.1,<5" "lxml>=5,<8" "Pillow>=10"
if errorlevel 1 goto sorun
".wiki-env\Scripts\python.exe" hazirla.py "%~f1"
if errorlevel 1 goto sorun
echo CIKTI klasorundeki tum BIN dosyalarini microSD kartin ana dizinine kopyala.
pause
exit /b 0
:sorun
echo Islem tamamlanamadi. Yukaridaki hata satirina bak.
pause
exit /b 1
