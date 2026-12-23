# Settings

All settings are plain text files in the Windows folder. **Copy them before you change anything**, and close the software first.

| File | Contents | Belongs to |
|---|---|---|
| `adjust.ini` | Adjustment values, mains frequency | **this microscope** |
| `gunbias.ini`, `Lbg.ini` | Gun bias for each kV | **this microscope** |
| `stigma.ini`, `afcalin.ini` | Stigmator and focus alignment for each kV and working distance | **this microscope** |
| `semmgr.ini` | Options fitted, serial ports, stage | this installation |
| `sem.ini` | Model, version, optional functions | this installation |
| `semgui.ini` | Window positions, last user, stage program | this installation |
| `seminfo.ini` | The last state of the microscope. Written all the time | nothing to keep |
| `fis-opt.ini` | Last values of the windows in the menu Image | nothing to keep |
| `C:\SEM\USER\*.usr` | One file per user, for example `General.usr` | the users |

**All 420 settings, with default, supplied value, effect and the difference to 4.04,** are in [listings/settings.tsv](listings/settings.tsv).

## Settings that solve problems

| Setting | Default if missing | Effect |
|---|---|---|
| `semmgr.ini` `[OKB] OKB` | OFF | **ON starts the operation panel program.** Not in the supplied file |
| `semmgr.ini` `[OKB] PORT` | COM2 | Port of the panel. Supplied file: COM1 |
| `semmgr.ini` `[OKB] BAUDRATE, BYTESIZE, PARITY, STOPBITS` | 9600, 8, 0, 0 | Leave them out |
| `semmgr.ini` `[STAGE] STAGE` | OFF | ON starts the motor stage program |
| `semmgr.ini` `[STAGE] PORT` | COM3 | Port of the stage. Supplied file: COM2 |
| `semmgr.ini` `[HT] OVERCURRENT` | ON | **Leave it ON.** Any other value removes the 150 µA switch-off |
| `adjust.ini` `[POWERSYNC] FEQ` | 50 | 50 or 60, the mains frequency. Any other number sends an undefined value. *[SEM32 1000DEE0]* |
| `sem.ini` `[System] Type` | JSM-5600 in the driver | **Model name. Decides how automatic gun alignment works,** see [below](#the-model-name). Also selects which functions the window shows |
| `semgui.ini` `[Debug] Emulation` | OFF | ON opens the main window without starting `SEMMGR32.EXE`. *[Jsm5000 5D7C5E]* Works. *[E: virtual-sem]* To look at the program without a microscope, use the [simulated microscope](../tools/virtual-sem/README.md) |
| `semgui.ini` `[Debug] Debug` | OFF | ON shows the menu Debug with "Setup Video...". *[Jsm5000 4743C4; E: virtual-sem]* |
| `semgui.ini` `[UserWin] Daily` | OFF | ON shows the user log-in at every start |

## The model name

**The disc installs `Type=JSM-5610`. On a JSM-5600 with gun alignment coils, such as Filipe's, it should probably be `Type=JSM-5600`.** *[I]* What Filipe's PC has is not known yet. In 2002 it had `Type=JSM-5600`, with [version 4.04](../4.04/README.md).

`SEM32.DLL` sends one message at every start that depends on this line: *[SEM32 1002A157]*

| `Type` | Sent | Automatic gun alignment with AUTO V2.05 | kV change in EOS |
|---|---|---|---|
| **JSM-5600**, or no line | 3E00 | Filament, tilt and shift | ACC reference ramps |
| JSM-5500, 5510, **5610** | 3E01 | **Filament only.** Tilt and shift are skipped, and it still reports "finished" | Objective lens ramps |
| Any other text | An undefined value | Not known | Not known |

Read in the code and run in an emulator, **not tested on a microscope**. Details: [AUTO V2.05](../../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-model-name-in-the-pc-decides), [EOS V1.34](../../Boards/CD-electron-optics/EOS-V1.34/2-operation.md#changing-kv).

To change it:

1. Note the present line and keep a copy of `sem.ini`.
2. Close the software, change the line, start it again. The message is sent only at the start.
3. Write the name exactly as above, without `LV`. Do not delete the line: the main window would then take the machine for a JSM-5500. *[Jsm5000 5D761F]*

No other difference between JSM-5600 and JSM-5610 was found in `Jsm5000.exe` or `SEM32.DLL`, apart from the name shown. *[comparisons with the model number, Jsm5000 5F7034 and SEM32 10058F10]*

## Options fitted

`Option.exe` writes these. In `semmgr.ini` unless noted. ON or OFF, all OFF by default.

| Setting | Equipment |
|---|---|
| `[OKB] OKB` | Operation panel |
| `[STAGE] STAGE` | Motor stage |
| `[SRT] SRT` | Scan rotation |
| `[PRD] PRD` | Photo recording device |
| `[SSU] SSU` | Signal switching unit |
| `[DETECTOR] BEIW` | JEOL backscatter detector |
| `[DETECTOR] BEIC`, `BEIR`, `BEIY` | Centaurus, Robinson and YAG backscatter detectors |
| `[DETECTOR] CLD`, `CLDIR`, `EMF`, `LVSE` | Cathodoluminescence, the same in infrared, EMF, low vacuum secondary electrons |
| `[CRU] CRU`, `[TSLD] TSLD`, `[HS] HS`, `[SHIC] SHIC` | Cryo unit, tensile stage, heating stage, IC holder |
| `sem.ini` `[Option] VGP`, `SMV` | Video printer, Smile View |

The low vacuum system is **not** in this list. The program asks the microscope for it at every start. *[SEM32 1000B1EA]* `[DETECTOR] SED` and `REF` are ON by default and hide the detector when OFF.

More keys in `sem.ini` `[Option]` that `Option.exe` does not show, all OFF by default: `DTP` (reports, ON in the supplied file), `IFS` (image album), `DFC` (dynamic focus), `IPS` (look-up table and image tools, *I*), `DMG` (dual magnification, *I*), `SCL` (scaler, *I*), `EIM` (2560 x 1920 pictures. It adds this size to the lists for scan 4 and photo. JEOL sold it as MP-65270, "Expanding Image Memory Soft"). `DFC`, `IPS` and one more group are needed only on the JSM-5500, 5510 and 6060. *[Jsm5000 4B2C20, 4B2F56, 4B3AC7; EIM: 4B3997, 5451C2]*

## Adjustment values in adjust.ini

Every one of these has a tool, see [service tools](4-service-tools.md).

| Section | What it adjusts |
|---|---|
| `[MAG]` | Picture size and position on the screen, four magnification ranges (1, 10, 100, 1000), scan 1 and 2 |
| `[SLOW1]` to `[SLOW3]` | The same for slow scans |
| `[PHOTO1]` to `[PHOTO3]` | The same for photo scans |
| `[FINESHIFT] XWIDTH, YWIDTH, ANGLE` | How far the fine shift moves the picture. `SEMMGR32.EXE` rewrites the widths. *[409459]* |
| `[OLWD]`, `[ZSENSOR]` | Working distance measurement |
| `[AUTOVIDEO]` | Signal offset and gain for the automatic functions |
| `[ACBADJ]` | Target contrast and brightness of ACB for SEI, TOPO and COMPO |
| `[EXP]` | Exposure marker |
| `[BEIW1]` to `[BEIW3]` | Offset and level of the backscatter detector, sent at every start |
| `[BCX]` | Spot and line position for analysis |
| `[VIDEO]` | Capture card picture settings |
| `[LV]` | Valve positions for 10 to 270 Pa. **Missing in the supplied file.** Then zeros are sent, and the LV board uses its built-in table. Written by the LV tool. [Example](../JSM-5600-floppies/README.md#lv-table) |
| `[SRT]` | Scan rotation. Missing in the supplied file |
| `[STAGE] Origin_Z, XOFF, YOFF` | Stage reference |
| `[STEP]` | Step sizes of the focus, stigmator, contrast and other controls. Not in the supplied file, built-in values are used |

## Which voltage is used at the start

**⚠ After a crash the restarted software can raise the voltage while HT is on.**

| | |
|---|---|
| Voltage sent at the start | The one of the **last normal exit**, from `GENERAL.USR`. Not the last one used *[SEM32 1002AEB4, 1002AA50]* |
| After a crash of the PC, or if `SEMMGR32.EXE` ended too | HT stays on, the start does not switch it off, and the stored voltage is sent. Seen: HT on at 7 kV, all killed, restarted: **30 kV with HT on** *[E: virtual-sem]* |
| If only the main window crashed | Nothing is sent. Voltage and HT stay as they were *[E: virtual-sem]* |
| Version 4.04 | The same. From 14 kV to the stored 12 kV *[E; SEM32 10023B52, 10023750]* |
| Filament type | From `seminfo.ini` |
| **Filament heating** | The last setting, from `FILAMENT` in `seminfo.ini`. **It can be the maximum:** [check it before HT ON](15-first-ht-on.md) |

**So after a PC crash, expect the voltage of the last normal exit, and switch HT off as soon as the window opens.** If your sample or detector cannot stand that voltage, do not start the software with HT on. Without the software only the hardware ends HT: VENT takes HT READY away, and so does the main switch *[I, from the EVAC firmware and the drawings]*. The operation panel does not help, because it works through the PC.

## Settings that do nothing

These lines are in the supplied files, but no program of 5.26 contains their names: `[LOGFILE]`, `[BACKUPDATA]`, `[ABSCOMM]`, `[TIMER]`, `[ADJUST] SCANMAG`, and all `SAVE` lines in `[GUNBIAS]`, `[AFCALIN]` and `[STIGMA]`. **Setting `[LOGFILE] SAVE=ON` gives no log file.** Use `dbmon.exe` instead.

## Hidden settings that do something

No window of the program shows these. *[SEM32 or SEMMGR32]*

| Setting | Effect |
|---|---|
| `seminfo.ini` `[INTEGRATION] VIEW`, `SCAN1` to `SCAN3` = ON | **Adds the pictures up instead of averaging them,** for very weak signals. Only with the CL signal. `THRESHOLD` (0 to 255) leaves darker points out. Not in 4.04 *[10019B06, 1000FCB4]* |
| `semmgr.ini` `[PositionControl] Threshold` = 5000 | When you point at a place in the picture: below this magnification the motor stage moves there, above it the image shift. Without a stage, always the image shift |
| `semmgr.ini` `[PositionControl] ZoomStep` = 15 | Number of steps when the picture zooms to a point |
| `semmgr.ini` `[GUNBIAS]`, `[STIGMA]`, `[AFCALIN]` `LOAD` = OFF | The table of this microscope is not used |
| `semmgr.ini` `[FINESHIFT] ACCVLINK` | Only read for JSM-6060, 6360 and 6460. On all others the fine shift always follows the voltage *[10012F85]* |
| `semmgr.ini` `[WEBSEM]` | Picture request of the [network control server](11-network-control.md) |

## Programming mistakes found

- One of the two routines for the auto focus threshold reads the section `[AFDSHRESHOLD]`, the other `[AFDTHRESHOLD]`. Neither is in the supplied file. *[SEM32 `sem_SetAfdThresholdAdj`, `sem_GetAfdThreshold`]*
- The axis chosen for stage initialization is saved under `[SetupWin]` in the user file but read from `[STAGE]`, so the choice is probably forgotten. *[Jsm5000, frmSetup; I]*
