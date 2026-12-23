# JEOL PC software

One folder per version. Each explains the programs, settings, messages and service tools of that version.

| Version | Date | Source | Documentation |
|---|---|---|---|
| **5.26** | 2005-01-19 | `JSM-5610LV.iso`. Filipe says the microscope runs this version | [5.26](5.26/README.md) |
| **Original JSM-5600 software, version unknown** | about 1998 to 2000 | Floppy disks. **The main program is missing** | [JSM-5600 floppies](JSM-5600-floppies/README.md): real adjustment data, option disks, drivers |

According to Filipe, the JSM-5610 software was the update to Windows XP, and the original JSM-5600 software ran on older Windows. The 5.26 change list names Windows XP at 5.25.

## What is known to differ

| | Original JSM-5600 software | 5.26 |
|---|---|---|
| Settings files | Same names and layout | Same |
| Real adjustment data | **Yes**, of one JSM-5600LV | No, examples only |
| LV table | Yes | Not on the disc |
| Backup of the adjustment files | `SysBack.exe`, saves and restores | `AdjInst.exe`, restores only |
| Scaler and image album | One floppy each | Set in `sem.ini`, no floppy needed |
| Commands (C0 or FA), HT cut-off, messages, start-up | **Unknown, main program missing** | [Documented](5.26/README.md) |

**Do not assume that a statement about 5.26 holds for the older software.**

Two more versions are named in this project, 1.23.0.4 and 5.50. They were not found in the files. The change list on the 5.26 disc starts at 5.00 (May 2001).

## Two disk backups that could not be read

`Backup/EMU-DELL.PQI` (February 2002) and `EMU-DEL2.PQI` (March 2002) on the 5.26 disc are PowerQuest Drive Image files of a 2 GB partition. They may contain an older version. What was found:

- At 10200 hex is a normal zlib block, the map of used sectors: 515802 sectors in the first image.
- The data follows in separate blocks that start with `81 00`. The first file system table and its copy give nearly the same bytes, which confirms the block borders.
- The compression inside the blocks is not a known one. It looks like Huffman coding on 16-bit words. *[I]*

Opening them needs PowerQuest Drive Image or its Image Explorer.

## Files

**No JEOL files are in this repository.** `checksums.txt` in each folder identifies the originals.

`tools` has two readers that work on any version: [vbmeta.py](tools/vbmeta.py) lists the windows, buttons and routines of a Visual Basic program, and [hlp.py](tools/hlp.py) turns an old Windows help file into text. To unpack the `.z` files on the disc, use [isz_extract.py](../Tools/isz_extract.py).
