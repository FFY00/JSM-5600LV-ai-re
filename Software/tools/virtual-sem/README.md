# A simulated microscope for the PC software

**JEOL's software 5.26 runs on a present-day Linux computer without a microscope.** The main window opens, all values show, buttons work, simulated faults bring up JEOL's own messages, and a frozen picture arrives and can be saved. *[Tested 2026-12-23 with Wine 11.23]*

Use it to:

- learn the software before the microscope runs again
- see what a message means and what causes it
- see which command a button sends (`--log`)
- test your own software without any risk

**Nothing real is connected.** The model shows what a healthy microscope reports. It does not model vacuum, heat or electron optics, so it proves nothing about the real machine.

## How it works

```
Jsm5000.exe, SEMMGR32.EXE, SEM32.DLL      JEOL's programs, unchanged, in Wine
        |  ASPI
wnaspi32.dll   (stand-in)                 sends each SCSI command to TCP port 5600 of this computer
        |
virtual_sem.py                            answers like FIS V3.14, with simple models of EVAC, HT, EOS, AUTO, LV and PANEL
```

`fp3d32.dll` stands in for the library of the video card. Its functions do nothing, so the live picture stays empty. Frozen pictures come over SCSI and work.

To connect a different simulator, see [interface](interface.md).

## Start

Needs Wine with 32-bit support, clang, lld and Python 3. The JEOL files are not included. Use your own disc.

```bash
sh install.sh "/path/to/JSM-5610LV-software/5610E_Ver526" ~/virtual-sem
```

First terminal:

```bash
python3 virtual_sem.py --log sem.log
```

When it says `ready`, in a second terminal:

```bash
cd ~/virtual-sem/drive_c/SEM && WINEPREFIX=~/virtual-sem WINEDLLOVERRIDES='mscoree,mshtml=;wnaspi32,msvcrt40,mfc40,mfc42,msvbvm60=n,b' wine Jsm5000.exe
```

The start takes about 30 s.

## Playing faults

Type into the first terminal while it runs. Each line is a message from a board, as in the [bus description](../../../Communication/inter-board-bus/3-messages.md).

| Line | Effect |
|---|---|
| `send EVAC 6401` | Cooling water fault |
| `send EVAC 64B7` | Fault 37 of EVAC. JEOL's window shows it as **183** |
| `send EVAC 6303`, `send EVAC 6304` | Vacuum not ready, ready |
| `send EVAC 73FF`, `send EVAC 75FF` **before** JEOL's software starts | The accessory unit reports probe current detector, external scan. Their menus become active. Later they stay grey |
| `send HT 61FF` | Filament burnt out |
| `send HT 62C5` with HT on | Load current 153 µA. The software switches HT off |
| `regs` | Shows all values that are not 0 |

| Option | Effect |
|---|---|
| `--no LV,EOS` | These boards are missing |
| `--highvac` | EVAC reports a machine without low vacuum |
| `--vacuum 5` | Starts vented |
| `--firmware` | Uses the [real FIS V3.14 program](../../../Boards/NP-image-memory/FIS-V3.14/README.md) in its emulator instead of the model. Slow: on a busy computer the software gave up after its 120 s |

## Limits

- **The load current is invented** (0.55 per filament step), and so is every time.
- The values that FIS stores for each message were taken from the real V3.14 program, by sending it all messages in the emulator.
- The picture is a test pattern: discs of 10, 20, 30 and 40 pixels at 640 x 480.
- **Do not point `wnaspi32.dll` at a real microscope.** It has no safety functions of its own.
