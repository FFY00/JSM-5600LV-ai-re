# EDS, reports and image album

Programs and windows around the microscope control. **None of them is needed to run the microscope.** *[Read from the code. Reports and network control were also run, see their pages]*

## EDS

The main window has menus for spot, line, area and map analysis. **They only pass orders to an EDS maker's software. The JEOL disc has none of it.**

| Needs | How it is switched on | For |
|---|---|---|
| `LibJED.DLL` | `EnableEdsi` in `HKLM\Software\JEOL\EDSI\SETTINGS`, or `EnableWebs` in `HKLM\Software\JEOL\WEBS\SETTINGS`. The file must be there *[Jsm5000 4B0400–4B0613]* | JEOL JED *[I, from the name]* |
| `iXrfEDSObjects.ocx` | `EnableIntegrated` in `HKLM\Software\EdsObjects` *[4B1B37]* | IXRF *[I, from the name]* |
| `EDSI.EXE` | See [network control](11-network-control.md) | Any EDS computer on the network |

**The buttons EDS and SCS in the toolbar need two settings each.** With only one they stay grey: *[E: virtual-sem, all with and without; Jsm5000 4B17F1, 4B44FA]*

| Button | `semmgr.ini` | Registry, `HKLM\Software\JEOL\Jsm5000\Option`, DWORD |
|---|---|---|
| EDS | `[EXT] EDSI=ON` | `Ixrf` = 1 |
| SCS, camera in the specimen chamber | `[SCS] SCS=ON` | `SCS` = 1 |

On 64-bit Windows the key is under `Software\Wow6432Node\JEOL`. *[I]* What the buttons do with real equipment was not tried.

If none is set, the EDS functions stay off. That is the normal state without an EDS, not a fault.

The installer of 5.26 does not install `EDSI.EXE`. **A version that fits is in another folder of the disc,** see [network control](11-network-control.md).

"Integrated image analysis" needs `MPS_GUI.EXE` and `MPS.DLL`. "Stereo Image Viewer" and "Smile View" need their own programs. All are missing too.

## The text file next to every picture

A picture `name.bmp` gets a `name.txt` with one value per line. The names are the same in 4.04 and 5.26, only the version line differs (1.0 and 1.1).

| Line | Name | Contents |
|---|---|---|
| 1 | `$CM_FORMAT` | `JEOL/EO` |
| 2 | `$CM_VERSION` | 1.1 |
| 3 | `$CM_COMMENT` | |
| 4 | `$CM_DATE` | Year-month-day |
| 5 | `$CM_TIME` | |
| 6 | `$CM_OPERATOR` | User name |
| 7 | `$CM_INSTRUMENT` | Model |
| 8 | `$CM_ACCEL_VOLT` | kV |
| 9 | `$CM_MAG` | Magnification |
| 10 | `$CM_SIGNAL` | SEI and so on |
| 11 | `$$SM_MICRON_MARKER` | Scale bar |
| 12 | `$$SM_FILM_NUMBER` | |
| 13 | `$$SM_TITLE` | |
| 14 | `$$SM_WD` | mm |
| 15 | `$$SM_SPOT_SIZE` | |
| 16 | `$$SM_VACUUM` | Pa |
| 17– | `$$SM_PHOTO`, `$$SM_MERGE`, `$$SM_TEXT` | |

**The report program reads this file by line number, not by name.** It skips seven lines, then takes 8, 9, 10, 14, 15 and 16. *[DTP 4.04 40E9DF, 5.26 has the same reader]* If your own software writes such files, keep the order and write empty lines too. The file also names the operator, so remove it before publishing pictures.

*[Order of lines 1 to 16: from the order in the main window's code, and it fits what the report program expects.]*

## Report program, DTP.exe

Makes pages with one or more pictures, a title, text and the values above. It never talks to the microscope.

| | |
|---|---|
| Report files | `.dp1` to `.dp5`, one ending per page layout. [Format](8-file-formats.md#reports-dp1-to-dp5), and a program that gets the pictures out |
| Pictures | BMP, TIFF and, since 1.03, JPEG |
| Settings | `DtpNew.ini`: fonts, margins, folders (`[Path] Dir, ImageDir`), which values are printed (`[PrintCheck]`) |
| Standard text | `\Sem\DtpDef.txt` |
| Menu entry missing | `[Option] DTP=ON` in `sem.ini` |

**The scale value in reports is calculated from the magnification, not taken from the picture:** 20 mm divided by the magnification, in mm up to 200x, in µm up to 200000x, then in nm. *[DTP 4.04 40E9DF]* It is therefore right only if the picture is printed at its nominal size. For measurements use the scale bar in the picture.

## Image album, Image.exe

Shows, sorts, renames, copies and deletes pictures of a folder, together with their text files. It never talks to the microscope either.

| | |
|---|---|
| Will not open | Needs `[Option] IFS=ON` in `sem.ini`. It checks this itself |
| Values are empty | The text file is missing. The message is "SEM information file cannot be found" |
| Settings | `Image.ini`: folder, window, sorting |
| Passing a picture to a report | It writes the file name to `[Paste] Path` in `sem.ini`, and `DTP.exe` reads it there |

## If you replace the software

Any picture program can do the job of both. Keep the text files: they are the only record of voltage, working distance and signal outside the picture itself.
