# PC software 4.04, the original JSM-5600 version

What was found of the software a JSM-5600LV ran in 2002, and how it differs from [5.26](../5.26/README.md). **Read from the program code, and tried with a [simulated microscope](../tools/virtual-sem/README.md) on 23 December 2026. Nothing was tried on a real one.**

| Page | Contents |
|---|---|
| This page | What it is, differences from 5.26, adjustment data |
| [1-network-control.md](1-network-control.md) | `EDSI.EXE`: how another computer can control the microscope. **Useful for new software too** |
| [checksums.txt](checksums.txt) | Identifies the original files |

## Where it comes from

Two disk backups on the 5.26 disc, `EMU-DELL.PQI` (18 February 2002) and `EMU-DEL2.PQI` (6 March 2002), hold the whole disk of a microscope PC with Windows NT 4. The software was installed on 12 February 2002. Both have the same programs, only settings differ. How to open the backups is in [Disk backups](../README.md#disk-backups).

**The backups also hold other people's personal folders and measurements. Those were not opened. Do not publish the backups.**

**It is the same microscope as the one of the [backup floppy](../JSM-5600-floppies/README.md#the-backup-data).** `AFCALIN.INI`, `GUNBIAS.INI`, `STIGMA.INI` and `Lbg.ini` on the first disk are identical to the floppy, byte for byte. **It is [Filipe's microscope](../../sem-ffy00.md):** the number on the floppy matches JEOL's label.

`Sem.ini` says `Type=JSM-5600`, `Version=4.04`. So this microscope used the model name that gives [full gun alignment](../5.26/2-settings.md#the-model-name).

## The programs

| Program | Version, date | 5.26 has |
|---|---|---|
| `JSM5000.exe` | 1.02, 2000-09-05 | 3.12, 2005 |
| `SEM32.DLL` | 2.0.0.2, 2000-10-31, 634 functions | 2.0.9.0, 2004, 694 functions |
| `SEMMGR32.EXE` | 1.0.0.4, 2000-10-18 | 1.0.1.0, 2002 |
| `OKB.EXE` | 2000-01-28 | 1.0.1.0, 2002 |
| `MS.EXE` | 2000-01-28 | 1.2.0.0, 2003 |
| `EDSI.EXE` | 1.0.0.1, 2000-01-28 | **Not on the disc** |
| `DTP.exe` | 1.01, 2000-10-30 | 1.03, 2002 |
| `Image.exe` | 1.00, 1999-07-13 | 1.01, 2001 |

They work together in the [same way as in 5.26](../5.26/1-programs.md#overview). There is no folder for the service tools (`Adjust`) on the disks.

## Differences that matter

| | 4.04 | 5.26 |
|---|---|---|
| **Search for the operation panel** | **Once: one `FF`, half a second wait.** *[OKB 402CC0]* | Up to 16 tries |
| **HT OFF above 150 µA** | **Sent only when you press OK in the message.** Nobody at the screen means no switch-off by the PC. *[E: virtual-sem, 15 s without OK; JSM5000 5485F1]* | Sent at once, before the OK |
| Panel port | One try to open it. DTR and RTS stay as Windows sets them | 16 tries, 1 s apart. DTR and RTS off |
| Start with holder SHX saved | Sends nothing | Sends a [wrong Z](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#holder-3-shifts-z-by-10-mm) |
| `Origin_Z` for the stage origin | Read from `semmgr.ini` *[MS, code only]* | Read from `adjust.ini` |
| Screen | Fits 800 × 600 | Needs 1024 × 768 |
| Extra HT collector command `69` | Never sent | At start, signal change and from the menu |
| Automatic functions | Focus, stigmator, contrast, gun control | The same, plus filament saturation and gun alignment as separate commands (`61 A0`, `61 B0`) |
| Board versions | Asked first, before any start value. Answers are not fetched yet | Asked last, and fetched |
| Manual pressure 0 | Sent to the LV board (`71 16 00 00`). **Do not use it:** the needle goes to an [arbitrary position](../../Boards/FP-low-vacuum/LV-V1.07/4-firmware.md) | Not sent. *[SEM32 10013E48]* |
| Models it knows | JSM-5600, 5500, 5900 | Also 5510, 5610, 6060, 6360 |
| Messages missing in 4.04 | "Insufficient Filament Heating", "Turbo pump rotation speed low" | Present |
| Starts `EDSI.EXE` | `[EXT] EDSI=ON` in `semmgr.ini` | Registry value, see [EDS](../5.26/6-eds-reports-album.md#eds) |
| Windows | NT 4 | 98 to XP |

**Before the first HT ON with a new or restored PC,** do the [filament check](../5.26/15-first-ht-on.md). 4.04 also sends the stored filament setting at every start. *[E: virtual-sem]*

**If the panel stays dead with 4.04, switch it on before the software starts.** One missed answer is enough: with a silent panel `OKB.EXE` sent one `FF` and ended. *[E: virtual-sem]*

## Its windows

*[E: virtual-sem]*

| Window | Notes |
|---|---|
| Menu | User Login, Specimen Exchange, Filament Exchange, Gun Alignment, Exit. JEOL's warning for the filament: the wehnelt is very hot, let it cool for 1 hour |
| Gun Alignment | One Auto button (`61 80`), Full or Semi Auto. The bias window opens only with HT on |
| **High load current during automatic alignment** | **No HT OFF and no message while it runs,** as in 5.26. The message comes after the end, and HT OFF only after its OK |
| Freeze | View, Scan 2: the picture is fetched. **Scan 1: the screen stays empty,** as in 5.26 |
| Setup, Low Vacuum Mode | Choosing the orifice sends `71 02` at once, before OK (400 µm: `71 02 00 01`), also in high vacuum |
| Image, after a freeze | Look-up Table, Dual Split Screen, Digital Zoom (x2, x4), Scaler (X, Y, R) and Multi Point Measurement (Line, Circle) open. Both split screens ask for picture files at once. Quad fills clockwise from the top left with four pictures at half size. The Scaler uses the same rule as 5.26: pixels × 200 µm ÷ magnification |
| Video Print | **Does not exist in 4.04** |
| Setup, others | Auto Functions, Frame Store and Photo Data have the same settings as the tabs of 5.26. Opening them sends nothing |

## What is the same

| | |
|---|---|
| Bus messages use the SCSI command **FA**, not C0 | *[SEM32 1001D680]* So 4.04 fits FIS V3.14 and not V1.32: with V3.14 all 336 start messages reach the bus, with V1.32 none. *[Both FIS programs run in an emulator]* |
| 8 tries per message, 5 s limit, 0.1 s pause when the bus is full or a board does not answer | *[SEM32 1001D34E; 5.26: 10021AEE]* |
| The check for more than 150 µA, 5 s after HT on or 0.5 s after a change | *[SEMMGR32 405F60]* **What happens next differs,** see above |
| HT button: only with vacuum state 4. Vent: only `43 01`, HT is not switched off first. Closing the program: HT OFF in any vacuum state | *[E: virtual-sem]* |
| An origin search with holder SHX leaves Z 10 mm wrong | *[E: virtual-sem with the real stage program]* |
| Start fails without a message after 120 s | *[JSM5000 44A049]* |
| Vacuum error numbers 1 to 0A and 80 and above, with the same headings | *[JSM5000 54C3B3, 4E8081]* |
| Status for anyone on TCP port 22301 | *[SEMMGR32 409AB0]* |
| `MS.EXE` announces a backlash correction, but its move routine does not wait for it | *[MS 406620]* The main window ignores it. *[JSM5000 53F5F8]* [Danger with a motor stage](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#the-lost-letter) |
| All settings names | 5.26 reads the files of 4.04 and has a few more settings |

**Commands compared one by one:** both libraries ran in the [emulator](../../Communication/pc-to-hardware/tools) with the settings of this microscope. Of 396 functions, **339 send exactly the same bytes**. Most of the other 57 do not exist in 4.04. In the rest, the main differences are the ones above, a different code for the backscatter gain (`51 01` in 4.04, `51 03` in 5.26 with these settings) and another order of the same messages.

Settings that only 5.26 reads: `adjust.ini` `[FINESHIFT] ANGLE`, `[STAGE] MAGXOFF, MAGYOFF`, `[STEP] CLFINE`; `semmgr.ini` `[AFCALIN]`, `[GUNBIAS]` and `[STIGMA] LOAD`, `[DETECTOR] LVSE`, `[FINESHIFT] ACCVLINK`, `[STAGE] RBACKLASH`, `[MPL]`, `[SHIC]`, `[EPSON]`; `seminfo.ini` `[INTEGRATION]`, `[MPL]`, `[SCAN] SCAN3SPEED`. *[library and helpers compared, the main window not]*

## Adjustment data

All values, their meaning and how they changed are on their own page: [adjustment values of Filipe's SEM](../../sem-ffy00-adjustment-2002.md).

Between the two disks only the gun bias at 15 and 3 kV and the low vacuum table changed. Equipment that was switched on: operation panel at COM1, JEOL backscatter detector. No motor stage. Mains 50 Hz.

The backups hold no firmware versions and no log. 4.04 shows the versions on a page but does not save them, and `[LOGFILE]` was OFF.

## Not known

- Whether 4.04 runs on newer Windows. It runs under Wine, see [other computers](../5.26/9-other-computers.md).
- What the installation disks looked like. The backups hold an installed copy, not the installer.
- Whether the saved holder number means the same holder as in 5.26. Both draw the same holder for 3.
