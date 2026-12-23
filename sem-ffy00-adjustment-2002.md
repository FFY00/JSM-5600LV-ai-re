# Adjustment values of Filipe's SEM, 2000 to 2002

What the settings files say about [this microscope](sem-ffy00.md) when it worked. **Use them to compare, not to restore.** All values are in [sem-ffy00-adjustment-2002.tsv](sem-ffy00-adjustment-2002.tsv).

> **⚠ Do not write these values back yet.** They were made before later changes: [what no longer applies](#what-may-no-longer-apply). First save the files that are on the microscope's PC now. If they are complete, they are better than these.

*[I] = inferred. [C] = calculated. The files are read directly, the meaning comes from the PC program and the board firmware. Nothing was measured.*

## The four sets

| Set | Source | What it is |
|---|---|---|
| **Original** | [Backup floppy](Software/JSM-5600-floppies/README.md) | Files of 15 to 19 December 2000, about when the machine was built. `ADJUST.INI` is dated December 2005, **but its contents are older than February 2002**, see below |
| **February 2002** | [Disk backup 1](Software/4.04/README.md) | Differs only in the low vacuum table and the capture card settings |
| **March 2002** | Disk backup 2 | Gun bias changed at 15 and 3 kV on 28 February. More low vacuum points learned |
| 5.26 | JEOL's installation disc | Examples from another machine |

**Why the 2005 date is misleading:** wherever the low vacuum table was learned again between February and March 2002, except at 30 and 35 Pa, the floppy has exactly the February value. It also lacks the extra points `USER1` to `USER9`. A table learned later could not return to those numbers. So in 2005 the old file was probably only saved again, for example after a restore. *[I]* **Nothing shows that the machine was adjusted in 2005.**

## Most useful for repair

### Low vacuum

`Data` is the gauge reading, `Pos` the position of the needle valve, both 0 to 255. The voltages are for the test points on the [LV board](Boards/FP-low-vacuum/LV-V1.07/1-hardware.md). *[C: TP3 = Data x 5 / 256 / 3, TP2 = 0.25 V + Pos x 0.0173 V]*

| Pressure, Pa | Data original | Data March 2002 | Data in the V1.07 chip | TP3, V | Pos original | Pos March 2002 | Pos in the V1.07 chip | TP2, V, March 2002 |
|---|---|---|---|---|---|---|---|---|
| 10 | 17 | 13 | 14 | 0.08 | 9 | 3 | 5 | 0.30 |
| 20 | 45 | 46 | 45 | 0.30 | 26 | 18 | 18 | 0.56 |
| 30 | 65 | 73 | 67 | 0.48 | 36 | 32 | 31 | 0.80 |
| 50 | 99 | 102 | 100 | 0.66 | 55 | 51 | 53 | 1.13 |
| 70 | 125 | 124 | 125 | 0.81 | 76 | 71 | 73 | 1.48 |
| 100 | 153 | 155 | 154 | 1.01 | 103 | 100 | 103 | 1.98 |
| 130 | 177 | 177 | 179 | 1.15 | 130 | 130 | 135 | 2.50 |
| 150 | 188 | 188 | 190 | 1.22 | 144 | 144 | 150 | 2.74 |
| 200 | 215 | 215 | 217 | 1.40 | 182 | 182 | 187 | 3.40 |
| 250 | 240 | 240 | 241 | 1.56 | 228 | 228 | 235 | 4.19 |
| 270 | 253 | 253 | 250 | 1.65 | 255 | 255 | 254 | 4.66 |

**In 2002 the low vacuum system was close to normal:** gauge and needle were within a few steps of the table in the chip.

How to use it, once the machine runs in low vacuum with the 800 µm orifice (the one set in 2002):

| Today, at the same pressure | Points to |
|---|---|
| Needle position about the same | Pumping and leaks as in 2002 |
| **Needle clearly lower** | More air from elsewhere (leak), or RP2 pumps less |
| Needle clearly higher | Inlet or its filter partly blocked |
| TP3 differs at the same displayed pressure | Trimmers VR3, VR4 or the board. The display is calculated from this voltage |

*[I. The chip values are from the table of V1.07. Which LV version was fitted in 2002 is not known.]*

### Gun bias

Positions of the two bias motors, 0 to 255. `VR2` is coarse, `VR1` is fine: the PC sends VR2 first, in the place of the coarse value. *[start-up list, message `1F 01`]*

| kV | 30 | 25 | 20 | 15 | 10 | 5 | 3 | 2.5 | 2 | 1.5 | 1 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Coarse, VR2 | 99 | 85 | 75 | 55, **47 from 28 Feb 2002** | 40 | 24 | 15, **14 from 28 Feb 2002** | 12 | 0 | 0 | 0 |
| Fine, VR1 | 125 | 100 | 95 | 80 | 53 | 30 | 25 | 17 | 84 | 60 | 35 |
| 5.26 coarse | 120 | 105 | 77 | 60 | 29 | 5 | 0 | 0 | 0 | 0 | 0 |
| 5.26 fine | 190 | 146 | 163 | 163 | 185 | 177 | 117 | 95 | 82 | 65 | 43 |

**With wrong bias the emission current is wrong and the picture is dark or the filament wears fast.** *[I]* On BJ, TP5 (real coarse position) should move in step with TP6, and TP2 (fine) with TP3. **They are not equal,** because trimmers VR1 to VR4 on BJ scale them: [expected values](Boards/BJ-high-voltage/HT-V1.21/5-expected-voltages.md). [More](Boards/BJ-high-voltage/HT-V1.21/3-troubleshooting.md)

### Last used gun and signal settings

These are what was set when the software was closed, not adjustments. They show what a working picture needed.

| Setting (0 to 255 unless noted) | 16 February 2002 | 6 March 2002 |
|---|---|---|
| kV | 3 | 15 |
| Filament | 128 | 156 |
| Gun tilt X, Y | 124, 131 | 150, 125 |
| Gun shift X, Y | 149, 116 | 144, 112 |
| SEI contrast (steps) | 3152 | 2127 |
| SEI brightness (steps) | 1909 | 1829 |
| Stigmator X, Y (0 to 4095, middle 2048) | 1777, 2037 | 1944, 2177 |

**Gun tilt and shift do not prove that the gun was well centred.** Automatic gun alignment only searches shift from 112 to 159. **112 is the end of that range**, so on 6 March the right shift Y may have been lower. *[F: [gun alignment](Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md#gun-alignment); whether these values came from the automatic function is not known]* If the values are at an end today, look at the filament centring first.

## Other adjustments

The columns are the same in all three sets of this machine unless noted.

| Setting | Meaning | Unit | This machine | 5.26 |
|---|---|---|---|---|
| `[OLWD] OFFSET` | Working distance from the lens current, zero point | 0 to 255 | 151 | 133 |
| `[ZSENSOR] OFFSET, GAIN` | Height sensor on the chamber | 0 to 255 | 130, 153 | 133, 153 |
| `[AUTOVIDEO] OFFSET, GAIN` | Signal level for automatic focus and stigmator | 0 to 255 | 151, 128 | 154, 128 |
| `[ACBADJ] SEICONT, SEIBRT` | Target contrast and brightness of ACB | 0 to 255 | 53, 133 | 48, 128 |
| `[ACBADJ] TOPO..., COMPO...` | The same for backscatter | 0 to 255 | 52, 130 | 48, 128 |
| `[EXP] CONTRAST, BRIGHTNESS` | Exposure marker | steps | -1, 2 | 0, 0 |
| `[BEIW2] FILTER2H, 4H, 2L, 4L` | Backscatter detector offsets | steps, with sign | -1173, -1177, -284, -284 | -1181, -1184, -272, -272 |
| `[BEIW3] LEVEL1` to `LEVEL10` | Shadow level offsets | steps, with sign | -7, -7, -7, -10, -14, -15, -15, -17, -16, -14 | -4, -4, -6, -8, -9, -6, -2, -5, -4, -3 |
| `[FINESHIFT] XWIDTH, YWIDTH` | How far the fine shift moves | mm | 0.0292, 0.0288 | 0.0304, 0.0274 |
| `[MAG]` | Live picture size and position, 4 ranges | 0 to 255 | Offsets 137 and 130 | 132 and 120 |
| `[SLOW1]` to `[PHOTO3]` | The same for slow and photo scans | 0 to 4095 | See the table file | |
| `[BCX]` | Spot and line position for analysis | 0 to 4095 | See the table file | |
| `stigma.ini` | Stigmator for each kV and working distance | 0 to 4095, 2048 = no correction | X 1760 to 2053, Y 2059 to 2380 | 2048, never adjusted |
| `afcalin.ini` | Focus coil alignment | 0 to 255, 128 = middle | X 161, Y 15. At 30 kV and 6 mm 179, 57 | 128, never adjusted |
| `Lbg.ini` | LaB6 gun | | Same as 5.26. Not used, this gun has a tungsten filament *[I]* | |
| `[STAGE] ORIGIN_Z` | Stage height reference | mm | 48.75 | 48.75 |
| `[POWERSYNC] FEQ` | Mains frequency | Hz | 50 | 50 |
| `[VIDEO]` | Capture card, brightness and contrast | | Original 32 and 32, in 2002 120 and 120 | 120 and 120 |

- **⚠ The 5.26 disc installs 2048 for every stigmator setting.** The automatic stigmator only searches 160 steps around the table value, so 27 of the 56 settings of 2002 are out of its reach. **Put the old `stigma.ini` back.** *[C: [table of 2002](Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-table-of-2002)]*
- **The stigmator was more than 300 steps off the middle at 30 kV and 6 mm (Y 2380).** Much larger corrections today point to a dirty aperture or column. *[I]*
- **Y 15 in `afcalin.ini` is near the end of the range.** It was so from the beginning, so it is not a new fault.

## Equipment in 2002

| | 2002 | Today |
|---|---|---|
| Software | 4.04, `Type=JSM-5600` | 5.26. **Its `Type` line is not known** |
| Operation panel | ON, COM1 | Board fitted |
| **Motor stage** | **OFF** | Deben boards fitted. Chips on them carry date codes of 2004, so they are from 2004 or later |
| Backscatter detector (JEOL) | ON | Not checked |
| Other detectors, scan rotation, photo unit, cryo and heating stage | OFF | Not checked |
| Orifice | 800 µm | Not checked |

## Firmware in 2002

**The backups do not say which firmware was fitted.** 4.04 shows the versions on a page but never saves them, and JEOL's log was OFF. The Windows logs were not opened.

The dates still say something. The label says the machine was built about January 2001:

| Chip today | Date inside |
|---|---|
| LV V1.07 | 2001-02-09 |
| HT V1.21 | 2001-02-20 |
| EVAC V2.07 | 2001-04-10 |
| EOS V1.34 | 2001-10-26 |
| FIS V3.14 | 2001-11-28 |
| **AUTO V2.05** | **2002-08-05, after the last backup** |

- **So all six were fitted after the machine was built,** if the label is right. AUTO was certainly changed after March 2002. *[I]*
- They may have come together with software 5.26 (January 2005). *[I]*
- The FIS of 2002 already knew the command `FA`, because 4.04 uses nothing else. So it was not V1.32. *[I]*

## What may no longer apply

| If this was changed | These values are only a rough guide |
|---|---|
| Scan or lens board (CD, CE, CF), or its trimmers | `[MAG]`, `[SLOW]`, `[PHOTO]`, `[BCX]`, `[OLWD]`, `[FINESHIFT]`, `stigma.ini`, `afcalin.ini` |
| Image board NP | `[MAG]`, `[AUTOVIDEO]`, `[ACBADJ]` |
| AUTO firmware. **Changed after 2002** | `[AUTOVIDEO]`, `[ACBADJ]`, `[ZSENSOR]`, `[EXP]`. V1.24 and V2.05 scale them the same way *[F, from the [AUTO pages](Boards/CD-electron-optics/V50-AUTO-V2.05/README.md)]*, so the old values stay valid for the new version |
| HT tank, gun, filament type or bias motors | Gun bias, gun tilt and shift |
| Backscatter detector or its amplifier | `[BEIW1]` to `[BEIW3]`, `[ACBADJ]` for TOPO and COMPO |
| Gauge PI4, needle valve, RP2, orifice, or trimmers on FP | Low vacuum table |
| Column cleaned or taken apart, new aperture | `stigma.ini`, `afcalin.ini`, gun tilt and shift |
| Stage. **The Deben motor stage was added after 2002** | `[STAGE]`, `[ZSENSOR]` |
| Capture card or PC | `[VIDEO]`, `[MAG]` |

The replaced valve drivers on the FH board do not affect any of these values. **The files hold nothing about the main vacuum system:** no gauge readings, times or fault records.
