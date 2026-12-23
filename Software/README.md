# JEOL PC software

One folder per version. Each explains the programs, settings, messages and service tools of that version.

| Version | Date | Source | Documentation |
|---|---|---|---|
| **5.26** | 2005-01-19 | `JSM-5610LV.iso`. Filipe says the microscope runs this version | [5.26](5.26/README.md) |
| **4.04**, the original JSM-5600 version | 2000 | Two disk backups from 2002 of the PC of [Filipe's microscope](../sem-ffy00.md), found on the 5.26 disc | [4.04](4.04/README.md): programs, differences from 5.26, network control |
| Floppy disks for the JSM-5600 | 1997 to 2005 | Added by Filipe | [JSM-5600 floppies](JSM-5600-floppies/README.md): real adjustment data, option disks, drivers |

According to Filipe, the JSM-5610 software was the update to Windows XP, and the original JSM-5600 software ran on older Windows. The 5.26 change list names Windows XP at 5.25.

## What is known to differ

| | 4.04 | 5.26 |
|---|---|---|
| Commands | SCSI command FA. Of 396 compared functions, 339 send the same bytes | FA, about 60 functions more |
| HT cut-off at 150 µA | **Only after OK is pressed** | At once |
| Status on port 22301, 120 s start limit | Yes | Yes |
| Search for the operation panel | **One try** | Up to 16 tries |
| Extra HT collector command | No | Yes |
| Network control for EDS (`EDSI.EXE`) | **Included** | A [newer version](5.26/11-network-control.md) is on the same disc, in another folder. It works *[simulated]* |
| Settings files | Same names and layout | The same and a few more lines |
| Backup of the adjustment files | `AdjInst.exe`, restores only. `SysBack.exe` on the floppy also saves | `AdjInst.exe`, restores only |
| Windows | NT 4 | 98 to XP |

The full list is in the [4.04 pages](4.04/README.md#differences-that-matter). **Other versions can still differ,** such as [2.05](../Research/software.md#versions-of-the-software), known only from another owner's CD. So check before relying on a detail.

Two more versions are named in this project, 1.23.0.4 and 5.50. They were not found in the files. The change list on the 5.26 disc starts at 5.00 (May 2001).

## Disk backups

`Backup/EMU-DELL.PQI` and `EMU-DEL2.PQI` on the 5.26 disc are PowerQuest Drive Image backups of a 2 GB disk (February and March 2002). **They can be opened without Drive Image:** [pqi2img.c](tools/pqi2img.c) turns one into a normal disk image.

```bash
gcc -O2 -o pqi2img pqi2img.c -lz
```

```bash
./pqi2img EMU-DELL.PQI disk.img
```

The result is a FAT16 disk that 7-Zip or Linux can read. Both backups were rebuilt, and the number of sectors matches their headers. The format is described at the top of the program. It was made for these two files and may not open others.

**They hold personal files of the people who used that PC.** Take only the folders `SEM` and `WINNT` from them, and leave the user folders alone.

## Files

**No JEOL files are in this repository.** `checksums.txt` in each folder identifies the originals.

`tools` has [pqi2img.c](tools/pqi2img.c) for the disk backups and two readers that work on any version: [vbmeta.py](tools/vbmeta.py) lists the windows, buttons and routines of a Visual Basic program, and [hlp.py](tools/hlp.py) turns an old Windows help file into text. [dpread.py](tools/dpread.py) takes pictures and texts out of old [reports](5.26/8-file-formats.md#reports-dp1-to-dp5). To unpack the `.z` files on the disc, use [isz_extract.py](../Tools/isz_extract.py).
