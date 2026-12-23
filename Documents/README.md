# Documents, photos and video: what we have

Every source file that is not firmware, software or the main schematics, what it holds and what it was used for. The files are in `Documentation` and `Debugging`, outside this repository.

- [What the manuals say](manuals.md): limits, times, settings, maintenance, and where they disagree with the firmware or the drawings.
- [Parts and date codes](../sem-ffy00-parts.md) read from the photos of both microscopes.
- [History of Filipe's microscope](../sem-ffy00-history.md).

## Manuals and leaflets

| File | What it is | Pages | Notes |
|---|---|---|---|
| `JEOL JSM-5600LV Manual.pdf` | **Instruction manual of the JSM-5600LV**, No. ISM5600LV-6, © 1999, Windows 98 | 234 | Complete. The one to use for Filipe's machine |
| `JEOL-5600-manual-incomplete.pdf` | **A different book:** the plain JSM-5600, No. ISM5600-4, Windows 95 | 194 | Nearly complete. Page 3-63 is missing, 3-61 is there twice. The last 9 PDF pages are the start of the BEIW detector manual |
| `jeol jsm-5600lv brochure.pdf` | Page 15 of a brochure for both models: specifications, options, room plan | 1 | |
| `jeol 5600lv advertisement.pdf` | US advertisement: under $80,000 | 1 | Nothing technical |
| `MP-60050 (SRT) Scan Rotation.pdf` | Scan rotation option | 5 | |
| `MP-65270 (EIM) Expanding Image Memory Soft.pdf` | Unlocks 2560 × 1920 images | 5 | Software on a floppy, no hardware |
| `MP-64070 (BEIW) Backscattered Electron Detector.pdf` | Backscatter detector. Standard on the LV | 13 | |
| `MP-65180 (SCL) Scaler.pdf`, `MP-65180-SCL-Scaler-manual-IMP65180-1.pdf` | Measuring on the image. **Two scans of the same manual**, IMP65180-1 | 11 each | |
| `T330-LGSHL Large Specimen Holder.pdf` | 51 and 76 mm holders | 4 | Swap X and Y on a JSM-5600LV. Not with an airlock |
| `common-jeol-pump-down-diagram.png` | Flow chart of a pump-down | 1 | Agrees with the valve tables, [details](manuals.md#pump-down) |

**Handwriting and stamps:** none in the manuals. The rough circles around the image size button are printed, because they are the same in both books. The only stamps are the issue dates on the extra schematics and JEOL's approval stamps on the drawings.

The JEOL **service manual** ("SVC manual") is mentioned in the user manual and is **not** among the files. It would hold the adjustment procedures.

## Schematics

| File | Notes |
|---|---|
| `JSM-5500-…-schematics-….pdf` | 96 pages. Used on all board pages. **Not a 1998 book, although its file name says so:** JEOL changed the sheets until **2000-09-07** (sheets 35 and 84), so it was printed after that *[inferred]*. **The small plot date under a title block can be two years too early.** Sheet 35 has a change of 2000-08-11 but says "Aug 11 1998", and sheet 49 was drawn on 2000-05-30 but says "May 29 1998". The plotter's clock was probably set back in 2000 *[inferred]*. Trust the dates in the title block and its stamps, not the plot date. That is after terminus' machine and shortly before Filipe's. The handwritten notes beside the title blocks are JEOL's own changes. The cover says TS248021, the file name TS248031. Someone traced the **VV3** valve circuit by hand in colour on PDF pages 49 and 60, the only such marks in the book. Whoever did it was looking for a VV3 fault |
| `Additional schematics.pdf` | Three option sheets of 1997, stamped as issued on 1999-11-04 and 1999-11-19: scan rotation PK02600 and PK02601 (MP-60050), and the vent interlock VSITF PK02340 (MP-Z2456) |

**Changes in the drawings that fall between the two machines.** A machine built before the date may be wired the older way.

| Date | Sheet | Change |
|---|---|---|
| 1999-12-27 | 1 and 43 | Connector A+1 / A-1, which carries the running signal of rotary pump 1. What it was before is not shown |
| 2000-04-11 | 44 | The SYS-ON transistor on FH is TR17. The sheet said another number before |
| 2000-05-30 | 49 to 56 | The larger NP board of Filipe's machine |
| 2000-04-07 to 2000-09-07 | 35 and 36 | Six changes on CH. Those of 2000-08-11 are R102 added, R78 from 2.87 to 2.67 kΩ, and logic chip U35 in version C. The rest is on the [CH page](../Boards/CH-scan-generator/circuits.md#revisions) |

## Photos and pictures

| Folder or file | Shows | Used in |
|---|---|---|
| `Board Close-ups (FFY00)` | Filipe's boards, 13 photos, 2026-12-23 | [Photo page](../sem-ffy00-photos.md), [parts](../sem-ffy00-parts.md) |
| `Board Close-ups (terminus)` | AT, BJ, CD, CH, ES, FH, FP, NM, NP of terminus' microscope | [Parts](../sem-ffy00-parts.md), board pages |
| `Board Mapping` | Where each board sits, **terminus' microscope**. Also the only pictures of its CE, CF, DH, BH, CJ and power supply boards | [Which boards are where](#where-the-boards-are) |
| `JSM-5600LV-Connections-guide.png` | List of cables between desk, column and pumps, 2022-10-14. **It fits Filipe's machine, not terminus':** NP5, NM7, CD11 and CD12 have cables only on Filipe's | [Missing ground wires](../sem-ffy00.md#three-ground-wires-are-missing) |
| `Debugging/JSM-5600LV-failed-evac.mp4` | FH board during the failed pump-down of 2022-12-11, 14.6 s | [Video](../sem-ffy00-history.md#the-video-of-2022-12-11) |

## Where the boards are

| Place | Boards |
|---|---|
| Column, behind the front cover | BJ top left, FP top right, DH, CE, FH below from left to right |
| Column, side, on the high voltage tank | BH |
| Desk, back wall | CD top left. Below it NP and NM (terminus) or one larger NP (Filipe). AT top right and CJ on top of CH (terminus only). CH bottom right |
| Desk, hinged plate | CF between two heat sinks. On Filipe's machine also EF and EH, the motor stage boards |
| Desk, power supply side | AC on the power unit, six AD and three AE boards beside it, ES at the top (terminus) |

## The cable list

| Column in the list | Cables |
|---|---|
| Desk to microscope | AC7, AB1, A2, A6, A10, A12, A17, A18, TM2 (ground) three times, CD6, CD7, CF4, CD11, CD12, CF9, NP5, NM7 |
| Microscope to desk | CE3, CE6, CE8 |
| Rotary pump | F18, F10 |
| Desk side | A4 |
| Differential pump unit | F10, F18, F+11, F9 (big connector), G31 |
| Microscope | F9 (big connector), TM10 |

These are the connectors to check after a move. The three TM2 wires are missing in the photos of 2026.
