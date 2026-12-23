# The programs

## Overview

```
Jsm5000.exe   main window ----calls----+
OKB.EXE       operation panel ---------+--> SEM32.DLL --> ASPI --> SCSI --> FIS CPU
MS.EXE        motor stage -------------+        |
service tools -------------------------+        |
                                       SEMMGR32.EXE polls FIS every 10 ms
                                       and tells all of them what changed
```

Commands go from any program directly through `SEM32.DLL` to the microscope. Changes come back only through `SEMMGR32.EXE`. **A button in the window therefore changes only after the microscope has answered.** *[SEMMGR32 401375, 40A9F4]*

| Program | Version | What it does |
|---|---|---|
| `Jsm5000.exe` | 3.12, 2005-01-19 | The main window. Visual Basic 6 |
| `SEM32.DLL` | 2.0.9.0, 2004-05-18 | All microscope functions, 694 of them. The settings in use are shared by all programs |
| `SEMMGR32.EXE` | 1.0.1.0, 2002-09-30 | Starts the connection, polls the microscope, starts the helpers. Icon next to the clock |
| `OKB.EXE` | 1.0.1.0, 2002-11-11 | Operation panel on a serial port |
| `MS.EXE` | 1.2.0.0, 2003-08-19 | Motor stage controller on a serial port |
| `941Stage.exe` | 2001-10-19 | Stage window with the holder drawing |
| `DTP.exe` | 1.03, 2002-05-23 | Reports |
| `Image.exe` | 1.01.001, 2001-02-08 | Image album |
| `Option.exe` | 2.03.000E, 2003-02-24 | On the disc. Ticks which options are fitted |
| `ComPort.exe` | 1.00, 1998-06-16 | On the disc. Serial ports of panel and stage |
| `PwrSync2.exe` | 1.00, 2000-04-27 | On the disc. Mains frequency, 50 or 60 Hz |
| `AdjInst.exe` | 1.00, 2000-04-05 | Copies the backup diskette with this microscope's adjustment files to the PC |
| `dbmon.exe` | | Shows the debug text of the programs |

The FIS CPU is on the **NP board** in Filipe's machine and on the NM board in terminus'.

The live picture does not come over SCSI. It has its own cable: NP3 on the NP board to VIDEO 1 on the rear, then to the video capture card in the PC. *[schematic sheet 48]* The card is a FlashPoint 3D or 3Dx, drivers on the disc. **A live picture without control, or control without a picture, tells you which link is broken.**

## What happens at the start

1. `Jsm5000.exe` reads the model from `Sem.ini` and starts `SEMMGR32.EXE`. *[5D6BD7–5D8161]*
2. `SEMMGR32.EXE` opens ASPI, then looks on every SCSI adapter, addresses 0 to 7, for a device whose maker is `JEOL`. It goes through all of them 10 times. *[SEM32 10022B51, 10022BB9]*
3. It asks the microscope for its model number and picks the command set. **An unknown answer is treated as a JSM-5600.** *[SEM32 1002A30E]*
4. It sends the start values: model, beam blanking, step sizes, scan speed, mains frequency, scan rotation, stage, low vacuum, adjustment data, then the default user file. *[SEM32 10029990]*
5. It starts the helpers: `OKB.EXE` if `[OKB] OKB=ON`, `MS.EXE` if `[STAGE] STAGE=ON`. *[SEMMGR32 408122]*
6. The main window waits up to 120 s for "ready". If it does not come, it closes without a message. *[Jsm5000 5D8306]* "Ready" comes only after all start values are sent, so [silent boards can make it too late](3-messages-and-troubleshooting.md#the-start-takes-longer-than-2-minutes).

## What happens at the end

The main window stops external scan and switches HT off. *[Jsm5000 475E90]* It does so in every vacuum state, also when the HT button does nothing. *[E: virtual-sem]* This runs only on a normal exit. **If the main window crashes, HT stays on,** and the switch-off above 150 µA no longer works, although `SEMMGR32.EXE` keeps running. *[E: virtual-sem]* Then start the program again and close it normally. **If the whole PC crashed, that start can [raise the voltage](2-settings.md#which-voltage-is-used-at-the-start).**

## Helpers

**OKB.EXE** sends `FF` up to 16 times, about once a second, and expects `FF` back. Then it reads the panel version. If there is no answer it writes "okb connection error" to the debug output only and **ends. The serial port is then free again.** *[OKB 402C70; E: virtual-sem, panel silent]* With a silent panel or a missing port the main window opens 10 to 12 s later. The panel itself is described in the [OKB pages](../../Boards/HJ-operation-panel/OKB-V1.02/README.md).

**MS.EXE** talks to the stage controller at 19200 baud, 8N1, in plain text lines that end with CR. The speed depends on the magnification. It writes which axes exist (`AXIS_X` and so on) into `semmgr.ini` by itself. *[MS 401010, 40ED70]* How it checks the limits is in the [stage pages](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md). **A refused move gives no message,** and a stop at a limit switch gives none either. *[E: virtual-sem with JV4.01]*

**SEMMGR32.EXE** has a hidden window that shows if the helpers run and can start and stop them. It opens from the menu of its icon next to the clock. *[SEMMGR32 407529]* 

**Panel dead because it was off when the software started?** Switch the panel on, then start `C:\SEM\OKB.EXE` by hand. The panel is found at once. The microscope software can keep running. *[E: virtual-sem with a simulated panel: silent at the start, 16 × `FF`, `OKB.EXE` ended; started again, it found the panel]*

## Version history

The change list on the disc goes from 5.00 (May 2001) to 5.26 (January 2005). Points that matter for support:

| Version | Change |
|---|---|
| 5.04 | Beam blanking and accelerating voltage links |
| 5.08 | EMP mode |
| 5.20 | FlashPoint 3Dx capture card |
| 5.25 | Windows XP |
| 5.26 | Fix for moving the stage during external scan |
