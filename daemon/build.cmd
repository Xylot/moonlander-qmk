@echo off
setlocal
pushd "%~dp0"
cl /nologo /W4 /WX /O2 /MT main.c monitor.c user32.lib shell32.lib /Fe:moonlander-hotkeys.exe /link /SUBSYSTEM:WINDOWS
if errorlevel 1 exit /b 1
if not exist monitor.ini copy monitor.example.ini monitor.ini
popd
