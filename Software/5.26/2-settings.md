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
| `C:\SEM\USER\*.usr` | One file per user, for example `General.usr` | the users |

The complete list, with defaults and the program that uses each line, is in [listings/settings.txt](listings/settings.txt).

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
| `semgui.ini` `[Debug] Emulation` | OFF | ON opens the main window without starting `SEMMGR32.EXE`. *[Jsm5000 5D7C5E]* Useful to look at the program without a microscope. Not tried |
| `semgui.ini` `[Debug] Debug` | OFF | ON makes one more item of the main window visible. *[Jsm5000 4743C4]* Which one was not worked out |
| `semgui.ini` `[UserWin] Daily` | OFF | ON shows the user log-in at every start |

## The model name

**The disc installs `Type=JSM-5610`. On a JSM-5600 with gun alignment coils, such as Filipe's, it should probably be `Type=JSM-5600`.** *[I]* What Filipe's PC has is not known yet. The PC of the microscope on the [backup floppy](../JSM-5600-floppies/README.md) had `Type=JSM-5600` in 2002, with [version 4.04](../4.04/README.md).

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
| `[LV]` | Valve positions for 10 to 270 Pa. **Missing in the supplied file, and then zeros are sent to the LV board.** Written by the LV tool. [Example](../JSM-5600-floppies/README.md#lv-table) |
| `[SRT]` | Scan rotation. Missing in the supplied file |
| `[STAGE] Origin_Z, XOFF, YOFF` | Stage reference |
| `[STEP]` | Step sizes of the focus, stigmator, contrast and other controls. Not in the supplied file, built-in values are used |

## Settings that do nothing

These lines are in the supplied files, but no program of 5.26 contains their names: `[LOGFILE]`, `[BACKUPDATA]`, `[ABSCOMM]`, `[TIMER]`, `[ADJUST] SCANMAG`, and all `SAVE` lines in `[GUNBIAS]`, `[AFCALIN]` and `[STIGMA]`. **Setting `[LOGFILE] SAVE=ON` gives no log file.** Use `dbmon.exe` instead.

## Programming mistakes found

- One of the two routines for the auto focus threshold reads the section `[AFDSHRESHOLD]`, the other `[AFDTHRESHOLD]`. Neither is in the supplied file. *[SEM32 `sem_SetAfdThresholdAdj`, `sem_GetAfdThreshold`]*
- The axis chosen for stage initialization is saved under `[SetupWin]` in the user file but read from `[STAGE]`, so the choice is probably forgotten. *[Jsm5000, frmSetup; I]*
