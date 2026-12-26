@echo off
setlocal
cd /d "%~dp0"
title PIXEL OS - Air Duel
if exist ".venv\Scripts\python.exe" goto ready
py -3.12 -m venv .venv
if errorlevel 1 (
 echo Install Python 3.12 x64 with the py launcher. Keep your existing Python too.
 goto done
)
:ready
if exist ".venv\pixel-installed" goto menu
".venv\Scripts\python.exe" -m pip install -r requirements.txt
if errorlevel 1 goto done
".venv\Scripts\python.exe" air_duel.py --self-test
if errorlevel 1 goto done
echo installed>.venv\pixel-installed
:menu
echo.
echo   1   Webcam vs joystick
echo   2   Test joystick against computer
echo   3   Preview without hardware or webcam
choice /c 123 /m "Choose"
if errorlevel 3 goto demo
if errorlevel 2 (set "extra=--demo") else (set "extra=")
".venv\Scripts\python.exe" air_duel.py --list
echo Enter the COM port NUMBER only, for example 10
set "portnum="
set /p portnum=Number:
set portnum | findstr /r /x "portnum=[0-9][0-9]*" >nul || goto done
".venv\Scripts\python.exe" air_duel.py --port COM%portnum% %extra%
goto done
:demo
".venv\Scripts\python.exe" air_duel.py --demo
:done
pause
