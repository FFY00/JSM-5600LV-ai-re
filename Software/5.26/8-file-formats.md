# File formats

For opening old data without JEOL's software, or writing files it can read. How each is known is in the last column.

| File | What it is | Format | Source |
|---|---|---|---|
| Picture `.bmp` | Saved picture | Windows bitmap, 8 bit grey, 640 × 480 and larger, 5000 pixels per metre | Saved with 5.26 |
| `.txt` next to a picture | Microscope settings | [Lines in a fixed order](6-eds-reports-album.md#the-text-file-next-to-every-picture) | Saved with 5.26 |
| **`.dp1` to `.dp5`** | Report | [Below](#reports-dp1-to-dp5). Contains the full pictures | Written with DTP 1.03 and read back |
| `USER\*.usr` | Settings of one user | [Below](#user-files-and-recipes) | Written by 5.26 |
| `.rec` | Recipe | Like a user file | Written by 5.26 |
| `.stg` | Stage position | `[STAGE]` with `X, Y, T, Z, R`, in screen coordinates | Files on the disc |
| `EDITFILE\*.ed`, `USER\*.ed` | Text for the picture | 24 lines of 36 characters, each with CR LF | Written by 5.26 |
| `ACCV.DAT` | Voltage steps | One number per line: volts for each kV code | Disc |
| `MAG.DAT` | Magnification steps | One number per line, 18 to 300000 | Disc |
| `BarDot.csv`, `BarFont.csv` | Scale bar | Length of the bar in pixels (47 to 123) and its characters, for each magnification step in `MAG.DAT`. **The bar is drawn about 3 pixels longer than the number:** at X35 the file says 85, the picture has 88, and 87.5 is right for 500 µm *[E: virtual-sem]*. In 4.04 they are called `Bar.csv` and `MICRON.CSV`, `Bar.csv` with the same content | Disc |
| `adjust.ini` and others | Settings | [Settings](2-settings.md) | |

## The text in a picture

After line 19, `$$SM_TEXT`, the text file has 24 rows with 36 character codes each: the text of the Text Editor. All zero if there is none.

## Reports, .dp1 to .dp5

**The complete pictures are inside, unchanged, as normal bitmaps.** [dpread.py](../tools/dpread.py) writes them out and shows the texts and values:

```bash
python3 dpread.py REPORT.dp1
```

The number in the ending is the page layout:

| Ending | Pictures | Texts |
|---|---|---|
| `.dp1` | 1 | One set |
| `.dp2` | 2 | Two sets |
| `.dp3` | 1, larger | One set |
| `.dp4` | 1, full page | None |
| `.dp5` | up to 4 | None |

There is no mark at the start, so **the ending must be right.** All numbers have the low byte first. Blocks in the file:

| Order in dp1, dp2, dp3 | Bytes | Contents |
|---|---|---|
| 1 | 50 hex | 13 numbers of 4 bytes, 1 = printed: subject, name, logo, date, magnification, kV, signal, WD, spot, pressure, scale, file name, text. Rest zero |
| 2, for each picture | 1200 hex | Texts, see below |
| 3, for each picture | 13A hex | Picture data, see below |
| 4, for each picture | E4 hex | Seven values of 20 hex characters: magnification, kV, signal, WD, spot, pressure, what 20 mm on paper are. Then the unit of the last: 1 mm, 2 µm, 3 nm |
| 5 | 104 hex | File name of the logo |
| 6 | | The bitmaps, one after the other |

`.dp4` has block 3 once and `.dp5` four times, then the bitmaps. A picture that is missing has 0 at the start of its block 3 and no bitmap. An older `.dp3` has no block 4: its bitmap starts at 148E hex. *[DTP 40859B]*

| Block 2, offset | Contents |
|---|---|
| 0 | Subject, 100 hex characters |
| 102 | Date, 40 hex characters |
| 144 | Name, 40 hex characters |
| 186 | Text, 1000 hex characters |
| 1188, 11C4 | Font of the subject and of the text (Windows LOGFONT) |

| Block 3, offset | Contents |
|---|---|
| 0 | 1 = there is a picture |
| 4, 8 | *[I]* TIFF or other type, and source: 0 = file, 1 or 2 = clipboard |
| 0C | Path of the picture |
| 112 | Size of the file, as an 8 byte floating point number |
| 11A | Year, month, day, hour, minute of the file, 4 bytes each |
| 12E | Width, height, number of colours |

*[DTP 405444, 406D3B, 40859B, 40995C, 40AA55, 40E28F, 40EAE5, 40EBBF. All five kinds were written by the program and read back, and the bitmaps are identical to the originals. Texts were only checked in dp1.]*

**The file holds the full path of each picture and the name typed into the report.** Look at it before you pass a report on.

**DTP.exe crashes when a report is opened on a computer without a printer.** Install any printer first, a "print to file" one is enough. *[E: Wine]*

## User files and recipes

Text with sections, like the `.ini` files.

| Section | Contents |
|---|---|
| `VACUUM` | Mode, pressure |
| `GUN` | Filament, tilt, shift, kV |
| `CL`, `OL` | Spot size for each signal, focus coarse and fine, dynamic focus |
| `AFC`, `SCAN`, `STIGMA` | Alignment, magnification, rotation, shift, stigmator |
| `SEI`, `REF`, `TOPO`, `COMPO` and other signals | Contrast, brightness, suppressor of each |
| `SIGNAL` | Signal in use, one for high and one for low vacuum |
| `SETUP`, `AFD`, `ASD`, `ACCV`, `ACB`, `PHOTO`, `PHOTODATA` | The choices of Fundamental Setup |
| `GUNBIASTABLE`, `STIGMATABLE`, `AFCALINTABLE` | **Copies of the adjustment tables** |
| `STAGE` | Last position |

5.26 adds `Recipe`, `AutoSave`, `SetupWin`, `SpecWin` and `LVSE`. **The program rewrites the file of the current user when it closes.** A user file can restore gun bias and stigmator values if the `.ini` files are lost. *[I]*

**JEOL's own recipes in `JEOL\RECIPE` are shorter.** The library loads and writes this form too (`sem_LoadRecipeFileEx`, `sem_CreateRecipeFile`), so it is the easiest one to write by hand for the [network command `XRFX`](11-network-control.md): *[files on the disc; `Powder.rec` and `MetalEDS.rec` loaded in virtual-sem]*

| Section | Lines |
|---|---|
| `VACUUM` | `MODE` (HV), `LVMODE` (MANU), `PRESS` |
| `GUN` | `ACCV` in volts |
| `LENS` | `SPOTSIZE`, `CL`, `OLC` and `OLF` (focus coarse and fine), `DFCMODE`, `DFC`, `AFC` |
| `SCAN` | `SRTMODE`, `SRTANGLE`, `MAG`, `FINESHIFT-X`, `FINESHIFT-Y` |
| `STIGMA` | `STIG-X`, `STIG-Y` |
| `SED` | `CONTRAST`, `BRIGHTNESS` |
| `SIGNAL` | `SIGNAL` |
