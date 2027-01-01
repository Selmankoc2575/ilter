@echo off
if "%~1"=="" (echo WIKI.BIN dosyasini bu BAT dosyasina surukle.) else (py -3 "%~dp0kontrol.py" "%~f1")
pause
