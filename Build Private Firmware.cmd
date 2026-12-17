@echo off
setlocal
cd /d "%SystemRoot%"
set "KEYMAP_ROOT=%~dp0."
set "MSYSTEM=MINGW64"
set "PYTHONHOME="
set "PYTHONPATH="
set "VIRTUAL_ENV="
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -STA -Command ^
  "$ErrorActionPreference = 'Stop'; Add-Type -Path (Join-Path $env:KEYMAP_ROOT 'PrivateFirmware.cs') -ReferencedAssemblies System.Windows.Forms,System.Drawing,System; [PrivateFirmware]::Run()"
if errorlevel 1 goto failed
exit /b 0

:failed
echo Private build failed. Check the messages above.
pause
exit /b 1
