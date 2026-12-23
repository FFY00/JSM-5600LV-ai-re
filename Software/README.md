# JEOL PC software

One folder per version. Each explains the programs, settings, messages and service tools of that version.

| Version | Date | Source | Documentation |
|---|---|---|---|
| **5.26** | 2005-01-19 | `JSM-5610LV.iso`, the version on Filipe's microscope | [5.26](5.26/README.md) |

Other versions named in this project (1.23.0.4 and 5.50) were not found in the files. The change list on the 5.26 disc starts at 5.00 (May 2001).

**The disc also holds two old hard disk backups that could not be read:** `Backup/EMU-DELL.PQI` (February 2002) and `EMU-DEL2.PQI` (March 2002). They are PowerQuest Drive Image files with their own compression. They may contain an older version of the software. Opening them needs Drive Image itself.

**No JEOL files are in this repository.** [checksums.txt](5.26/checksums.txt) identifies the originals.

`tools` has two readers that work on any version: [vbmeta.py](tools/vbmeta.py) lists the windows, buttons and routines of a Visual Basic program, and [hlp.py](tools/hlp.py) turns an old Windows help file into text. To unpack the `.z` files on the disc, use [isz_extract.py](../Tools/isz_extract.py).
