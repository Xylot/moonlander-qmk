@echo off
setlocal
cd /d "%SystemRoot%"
set "KEYMAP_ROOT=%~dp0."
set "MSYSTEM=MINGW64"
set "PYTHONHOME="
set "PYTHONPATH="
set "VIRTUAL_ENV="
echo Building the public TEMP template. The password prompt follows the build.
"C:\QMK_MSYS\usr\bin\bash.exe" -lc "cd ~/qmk_firmware && make -j4 zsa/moonlander:main MAIN_KEYMAP_PATH_1=\"$(cygpath -au \"$KEYMAP_ROOT\")\""
if errorlevel 1 goto failed

"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -STA -Command ^
  "$ErrorActionPreference = 'Stop'; Add-Type -Path (Join-Path $env:KEYMAP_ROOT 'PrivateFirmware.cs') -ReferencedAssemblies System.Windows.Forms,System.Drawing,System; [PrivateFirmware]::Run()"
if errorlevel 1 goto failed
exit /b 0

:failed
echo Private build failed. Check the messages above.
pause
exit /b 1
