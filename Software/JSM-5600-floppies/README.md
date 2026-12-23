# The JSM-5600 floppy disks

Copies of floppy disks for the original JSM-5600 software, added by Filipe on 2026-12-23.

**The main program is not on them,** but it was found in a disk backup of the same microscope, which is **[Filipe's](../../sem-ffy00.md)**: [version 4.04](../4.04/README.md). **The most useful disk is the system backup: it holds the original adjustment data of Filipe's microscope.** [What the values mean](../../sem-ffy00-adjustment-2002.md)

| Disk | Contents | Date |
|---|---|---|
| **System Backup Data** (TR0101-016) | Adjustment files of Filipe's microscope, and the program that saves and restores them | December 2000, one file December 2005 |
| SCL install disk, 1.20 (TR0101-025, MP-65180) | Switches on the scaler option | March 1998 |
| IFS install disk, 1.00 (TR0101-043, MP-65300) | Switches on the image album option | December 1999 |
| Adaptec EZ-SCSI 5.0, four disks | SCSI drivers with ASPI for Windows 3.1, 95, 98 and NT. Two are for PC-AT, two for the Japanese NEC PC-9800 | December 1998 |
| Adaptec SCSI-Select 1.0 for the AHA-2910 | Setup program for that SCSI card, for DOS only | October 1997 |
| Adaptec SCSI-Select 98 for the AHA-2910C | **The folder is empty** | |

The drivers show that the PC probably had an Adaptec AHA-2910 or 2910C card. *[I]*

## What the disks say about the original software

- It ran on Windows. `SysBack.exe` (February 2000) names the JSM-5500, 5500LV, 5600 and 5600LV, and uses the Windows folder and `C:\SEM`. *[its version text and strings]*
- It used the same settings files as 5.26: `adjust.ini`, `afcalin.ini`, `gunbias.ini`, `stigma.ini`, `Lbg.ini`, `General.usr`, `sem.ini`, `semmgr.ini`.
- The rest is known from the [4.04 pages](../4.04/README.md).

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

**There is no `sem.ini` on the disk,** and the backup program does not save it. The PC of this microscope had `Type=JSM-5600` in 2002, see [the model name](../5.26/2-settings.md#the-model-name).

**The disk belongs to Filipe's microscope.** The number on its label is the one on JEOL's label on the console. It is left out here on purpose.

`ADJUST.INI` is dated 13 December 2005, five years after the rest. **Its contents are older:** they are from before February 2002, see [why](../../sem-ffy00-adjustment-2002.md#the-four-sets). **If a newer copy exists on the microscope's PC, that one is better.**

### LV table

The software sends this table to the LV board at every start: 0 for every missing line. *[SEM32 5.26 1001404B]* The disc of 5.26 has no table. **After a new installation without a restore, the LV board gets zeros.** That does no harm: the board takes 0 as "not learned" and uses its built-in table. *[tested in the simulator of the [LV pages](../../Boards/FP-low-vacuum/README.md)]* The pressure search may only take longer until the board has learned its own values. *[I]*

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

`Option.exe` on the SCL and IFS disks reads which option to set from `A:\Option.ini` and writes `SCL=ON` or `IFS=ON` under `[Option]` in `sem.ini`. *[Option.exe 4012D1]* It first checks that the software is installed. **5.26 reads the same lines, and writing them by hand is enough:** with `SCL=ON` the menu Image offers Scalar and Multi Point Measurement, with `IFS=ON` the menu File offers Image Album. With OFF they are grey. The disks are not needed. *[E: virtual-sem]*

## Identification

SHA-256 values are in [checksums.txt](checksums.txt). No original files are in this repository.
