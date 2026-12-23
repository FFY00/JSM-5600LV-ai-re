# The JSM-5600 floppy disks

Copies of floppy disks for the original JSM-5600 software, added by Filipe on 2026-12-23.

**The main program is not on them.** There is no `Jsm5000.exe`, `SEM32.DLL` or `SEMMGR32.EXE`, so the version of the original software cannot be told from these files. **The most useful disk is the system backup: it holds real adjustment data of a JSM-5600LV.**

| Disk | Contents | Date |
|---|---|---|
| **System Backup Data** (TR0101-016) | Adjustment files of one microscope, and the program that saves and restores them | December 2000, one file December 2005 |
| SCL install disk, 1.20 (TR0101-025, MP-65180) | Switches on the scaler option | March 1998 |
| IFS install disk, 1.00 (TR0101-043, MP-65300) | Switches on the image album option | December 1999 |
| Adaptec EZ-SCSI 5.0, four disks | SCSI drivers with ASPI for Windows 3.1, 95, 98 and NT. Two are for PC-AT, two for the Japanese NEC PC-9800 | December 1998 |
| Adaptec SCSI-Select 1.0 for the AHA-2910 | Setup program for that SCSI card, for DOS only | October 1997 |
| Adaptec SCSI-Select 98 for the AHA-2910C | **The folder is empty** | |

The drivers show that the PC probably had an Adaptec AHA-2910 or 2910C card. *[I]*

## What the disks say about the original software

- It ran on Windows. `SysBack.exe` (February 2000) names the JSM-5500, 5500LV, 5600 and 5600LV, and uses the Windows folder and `C:\SEM`. *[its version text and strings]*
- It used the same settings files as 5.26: `adjust.ini`, `afcalin.ini`, `gunbias.ini`, `stigma.ini`, `Lbg.ini`, `General.usr`, `sem.ini`, `semmgr.ini`.
- Whether it sends commands with C0 or FA, and whether it switches HT off at 150 µA, **is not known**. That needs the main program.

**Still wanted: the installation disk or CD of the original software, or the folders `C:\SEM` and `C:\WINDOWS` of an old PC.**

## The backup data

The names and layout of all settings match 5.26, so 5.26 can read these files. *[compared line by line]*

| File | Settings | Different from the examples on the 5.26 disc |
|---|---|---|
| `ADJUST.INI` | 241 | Nearly all, plus the LV table that the disc does not have |
| `STIGMA.INI` | 112 | 110 |
| `GUNBIAS.INI` | 22 | 19 |
| `AFCALIN.INI` | 18 | All. Only 30 kV at 6 mm differs from the others, so probably only that point was adjusted *[I]* |
| `Lbg.ini` | 22 | None. Never adjusted, or not used |
| `GENERAL.USR` | 256 | User settings, titled JSM-5600LV |

**This shows that the files really differ from microscope to microscope.** Do not use the examples from the disc on a working machine.

**There is no `sem.ini` on the disk,** and the backup program does not save it. So the disk does not tell which [model name](../5.26/2-settings.md#the-model-name) the PC used. The title "JSM-5600LV" in `GENERAL.USR` is only the text for photos.

Which microscope the disk belongs to is not written in the files. The disk label has a number that looks like a serial number. It is left out here on purpose. *[I]* **Compare it with the type plate before restoring anything.**

`ADJUST.INI` is five years newer than the rest (13 December 2005). So the machine was adjusted again after the other files were saved. **If a newer copy exists on the microscope's PC, that one is better.**

### LV table

The software sends this table to the LV board at every start: 0 for every missing line. *[SEM32 5.26 1001404B]* The disc of 5.26 has no table. **After a new installation without a restore, the LV board gets zeros,** and low vacuum control is probably wrong until the table is back. *[I]*

Some points of this microscope, to compare with:

| Pressure, Pa | 10 | 20 | 30 | 50 | 70 | 100 | 130 | 150 | 200 | 270 |
|---|---|---|---|---|---|---|---|---|---|---|
| `Data` | 17 | 45 | 65 | 99 | 125 | 153 | 177 | 188 | 215 | 253 |
| `Pos` | 9 | 26 | 36 | 55 | 76 | 103 | 130 | 144 | 182 | 255 |

`Data` is probably the pressure reading and `Pos` the valve position. *[I, from the names]* What the board does with them is in the [LV pages](../../Boards/FP-low-vacuum/README.md).

### Gun bias

| kV | 30 | 25 | 20 | 15 | 10 | 5 | 3 | 2.5 | 2 | 1.5 | 1 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| VR1 | 125 | 100 | 95 | 80 | 53 | 30 | 25 | 17 | 84 | 60 | 35 |
| VR2 | 99 | 85 | 75 | 55 | 40 | 24 | 15 | 12 | 0 | 0 | 0 |

## Using the disks

**Save the present files first.** `SysBack.exe` has two buttons, Backup and Install, and works with drive A. It takes the Windows folder from Windows and the user folder from `[System] Path` in `sem.ini`. The two `.bat` files do the same for the fixed folders `C:\WINDOWS` and `C:\SEM`. **Both directions overwrite the six files.** The batch files ask first.

The same six files can be copied by hand. That is the easiest way today.

`Option.exe` on the SCL and IFS disks reads which option to set from `A:\Option.ini` and writes `SCL=ON` or `IFS=ON` under `[Option]` in `sem.ini`. *[Option.exe 4012D1]* It first checks that the software is installed. 5.26 reads the same lines, so adding them by hand should have the same effect. *[I, not tried]*

## Identification

SHA-256 values are in [checksums.txt](checksums.txt). No original files are in this repository.
