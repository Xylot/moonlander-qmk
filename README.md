# QMK Moonlander Firmware

## Build privately on Windows

Double-click **Build Private Firmware.cmd**. The builder uses Windows
PowerShell and .NET Framework, both included with Windows. Only fresh builds need
QMK MSYS in `C:\QMK_MSYS` and the ZSA QMK checkout in
`%USERPROFILE%\qmk_firmware`. QMK uses its bundled Python during compilation.
You do not need a separate Python installation or Tkinter.

1. Enter and confirm the password in the masked fields.
2. Choose **Use existing .bin...** to select a trusted public Moonlander
   build with this keymap's `TEMP` slot. This skips QMK and leaves the
   selected file unchanged. Choose **Build new firmware** to compile
   the current source instead. Both paths check the DFU checksum and
   require exactly one public slot. Previously personalized images won't work.
3. Explorer opens `%LOCALAPPDATA%\Moonlander\Private`. Select
   `moonlander-private.bin` in Keymapp to flash it. Each successful run replaces
   this file. The builder never flashes the keyboard automatically.
4. From the Mac layout, open layer 6 and press the existing `TEMP` key.
   It types the text without pressing Enter. Use a US keyboard layout with
   Caps Lock off and modifiers released. The limit is 128 printable ASCII
   characters, including spaces.

**Treat the private firmware and keyboard like a written password.** Anyone
with the keyboard can type the password, and the binary contains it in
plain text. Only use the key in a trusted password field. Keep the private
file out of sync folders, attachments and releases. Git ignores binary
firmware in this repo, but a forced add can bypass that rule.

The builder inserts the password into the finished image in memory and
updates the DFU checksum. The source, compiler inputs and ordinary builds
retain `TEMP`. Flash an ordinary build to restore that behavior.

## Build and flash on Windows

In QMK MSYS, point the build at this repository. A plain build of
`main` can select the separate keymap inside the QMK checkout.
Adjust the repository path if you cloned it elsewhere.

```bash
repo="/c/Users/$USERNAME/Documents/GitHub/moonlander-qmk"
cd ~/qmk_firmware && make zsa/moonlander:main MAIN_KEYMAP_PATH_1="$repo" &&
    cp zsa_moonlander_main.bin "$repo/moonlander-monitor-rgb.bin"
```

Select `moonlander-monitor-rgb.bin` from this repository in Keymapp.
Press the physical reset button once when prompted and wait for completion.
For a read-only check while the keyboard is in bootloader mode, run

```bash
dfu-util -d 0483:df11 -l
```

This filters out unrelated USB devices. An empty list is expected in
normal keyboard mode.

## Monitor hotkeys on PC 1

On layer 6 each right-hand column selects inputs for one display.
Each entry lists the key and the input it selects.

| Row | U2717D (DEL40EA) | U2718Q (DELA0EC) | LG (GSM5C33) | S2719DGF (DELD0E6) |
| --- | --- | --- | --- | --- |
| Top | Y DP | U DP | I DP | O DP |
| Home | | | K HDMI 1 | L HDMI 2 |
| Lower | N HDMI | M HDMI | Comma HDMI 2 | Period HDMI 1 |
| Windows hotkeys in order | F17, F19 | F20, F22 | F23, F24, Shift+F23 | F13-F15 |

All four monitors must be connected to an NVIDIA GPU on PC 1 with the
64-bit NVIDIA driver installed. The listener checks the connected displays
on each press and sends the command only when one monitor matches the ID.
It uses standard DDC/CI input selection for the Dells and the LG-specific
command for the 27GR95QE. Down passes through on updated firmware.

H and J pass through to the underlying layout. The two UltraSharps lose
contact with Windows when switched to Mini DisplayPort.

The keyboard temporarily selects PC 1, sends the hotkey, restores
the last tracked input and exits the KVM layer. On PC 1 it skips both switches.

1. In an x64 Visual Studio Developer Command Prompt run `daemon\build.cmd`
   from this repository. This creates the standalone listener and initializes
   `daemon\monitor.ini` only if missing.
2. On PC 1 keep the executable and INI together. When upgrading, back up
   your old INI and copy `monitor.example.ini` to `monitor.ini`. Each command
   pairs the monitor ID with an input, for example `F14=DELD0E6 HDMI2`.
   Use `HDMI1` for a monitor with one HDMI port. The listener reads the
   mapping on every press. The old executable path and command syntax
   are no longer used.
3. Run `moonlander-hotkeys.exe` in the signed-in Windows session. It requests
   only configured global hotkeys. If Windows rejects one, the listener
   skips it, lists it in the tray menu, and keeps the others working.
   Choose **Reload and retry hotkeys** after freeing a shortcut or adding
   or clearing an entry. A blank entry releases the listener's registration
   on reload. Global hotkeys apply to every keyboard. Windows cannot detect
   shortcuts local to an application, so leave those entries blank.
   To start at login, put a shortcut in `shell:startup`. Click the Moonlander
   Hotkeys computer icon in the notification area to open `monitor.ini` or
   choose Exit. Running with `/check` tests registration and exits
   (0 success, 1 configuration missing, 2 hotkey unavailable). Exit the
   running listener before checking or its own shortcuts will appear busy.
4. Build and flash the updated keymap above. Select the current PC once
   with a KVM key. The keyboard saves the last explicit selection in user
   EEPROM across restarts. With no valid selection, USB and monitor routing
   are skipped. Select again after changing inputs outside the keyboard.

On Windows and Mac, layer 6 opens as soon as you press the switch key.
It stays open after release. Press again to cancel. On Windows, tap
then hold the switch key to enter Mac mode. Ordinary
keys close the layer and use the underlying Windows or Mac layout.
Z/X/C/V now pass through to the underlying layout. F16 is unused.

The keyboard must follow the KVM switch and PC 1 must have DDC/CI access.
Release all keys, including the selection key, to run a switch. Another
press or a two-second wait cancels the pending action (`KVM_RELEASE_TIMEOUT_MS`).
When switching from another PC, the keyboard waits 500 ms for PC 1,
holds the hotkey for 20 ms, then waits 100 ms before switching back.
The 200 ms reconnection delay brings the total to about 820 ms.
Temporary routing discards input until that delay has passed and all
keys are up again. Increase
`MONITOR_CONNECT_MS` if Windows misses a key or `MONITOR_RESTORE_MS` if the
KVM switches back too early. There is no acknowledgment or automatic retry.
