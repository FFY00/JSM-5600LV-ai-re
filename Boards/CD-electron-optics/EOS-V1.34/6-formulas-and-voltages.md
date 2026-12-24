# Formulas and expected voltages

From a command, to the number in the DAC, to the voltage at a test point. **Use this page to compare your machine with what the drawings and the program say.** It is valid for V1.34 and for [V1.23](../EOS-V1.23/README.md): both use the same tables and the same arithmetic.

> **⚠ Before you switch the machine on:** fit the [three missing ground wires](../../../sem-ffy00.md#three-ground-wires-are-missing) and check the ground of the column. [Why](3-troubleshooting.md#before-power-on)

**How sure is this?**

| Part | Status |
|---|---|
| Command to DAC number | **Proven.** A copy of the program's arithmetic gave the same results as the real program for more than 17,000 random settings in each of the two versions, after one correction of a single DAC step. That includes the stigmator and coil alignment tables. *[E: `tools/check_calc.py`]* |
| DAC number to voltage | **Calculated** from the resistors on the sheets, with ideal parts. Expect a few percent, and up to about 10 % where there is a trimmer. The 2002 settings of Filipe's machine [support the scan part](#check-against-2002) |
| Objective current to working distance | From the tables in the program. Two settings of [another 5600LV column](../../../Research/lens-and-scan.md#first-check-of-our-focus-formulas-against-a-real-column), at 4 and 8 kV, fit. Read from videos, not measured by us |
| Measured on a microscope | **Nothing yet** |

All numbers on this page are decimal, except commands. Voltages are against the board's own 0 V.

## Work it out for any setting

Run from the `Output` folder. Leave out what you do not need.

```bash
python3 Boards/CD-electron-optics/EOS-V1.34/tools/eos_calc.py Firmware/FFY00/CD/EOS-CD-U17-V1.34-PS00011.bin kv=15 ol=2430 mag=1000 cont=2127
```

`tables` in place of the settings prints the two large tables below.

## Fixed voltages, check these first

If one of these is wrong, everything after it is wrong too.

| Board | Point | Expected | If wrong |
|---|---|---|---|
| CE | TP5 | -2.5 V | Reference of all lens DACs |
| CE | TP2 | +2.5 V | The same, inverted |
| CE | TP16 | See the kV table. +2.50 V at 30 kV | ACC reference, U8 |
| CF | TP10 | +1.25 V | Reference for shift and AFC alignment |
| DH | TP10 | +0.34 V with the PMT, at any contrast | Video gain U22 A |

## Lenses, board CE

ACC is the DAC number for the kV (table below). A is the voltage at TP16. *[S: sheets 28–31; C]*

| What | Command | Formula |
|---|---|---|
| ACC reference | 00 | **TP16 = A = 2.5 × ACC / 4096** |
| Objective | 0900 coarse, 0901 fine | **TP4 = 0.9 × (A × coarse / 5857 + A × fine / 24,084,000 - 0.0013)**. Current = TP4 / 1.65 Ω |
| CL1 | 08 | **TP3 = A × (CL1 / 9626 + 0.1348) - 0.0009**. Current = TP3 / 3.3 Ω |
| CL2 | None, follows the kV | **TP1 = 0.486 × A**. Current = TP1 / 3.3 Ω |
| Autofocus coil | 10 | **TP14 = 14.3 × A × (AFC / 20439 - 0.1)**. Current = TP14 / 24 Ω |

- The fine objective DAC changes TP4 by less than 0.4 mV over its full range. That is too little to see on a multimeter.
- CL1 never reaches zero. With code 0, 24 % of its full current is left.

### Table for each kV

| kV | Code (hex) | ACC | TP16, V | TP1 CL2, V | TP3 CL1 at 0 / 2048 / 4095, V | TP14 at AFC 0 / 4095, V |
|---|---|---|---|---|---|---|
| 30 | 00 | 4095 | **2.50** | 1.22 | 0.34 / 0.87 / 1.40 | -3.57 / +3.59 |
| 25 | 05 | 3712 | 2.27 | 1.10 | 0.30 / 0.79 / 1.27 | -3.24 / +3.25 |
| 20 | 0A | 3298 | 2.01 | 0.98 | 0.27 / 0.70 / 1.13 | -2.88 / +2.89 |
| 15 | 0F | 2841 | **1.73** | 0.84 | 0.23 / 0.60 / 0.97 | -2.48 / +2.49 |
| 10 | 14 | 2308 | 1.41 | 0.69 | 0.19 / 0.49 / 0.79 | -2.01 / +2.02 |
| 5 | 19 | 1621 | **0.99** | 0.48 | 0.13 / 0.34 / 0.55 | -1.42 / +1.42 |
| 3 | 1B | 1252 | 0.76 | 0.37 | 0.10 / 0.27 / 0.43 | -1.09 / +1.10 |
| 1 | 2F | 697 | 0.43 | 0.21 | 0.06 / 0.15 / 0.24 | -0.61 / +0.61 |
| 0.5 | 34 | 466 | 0.28 | 0.14 | 0.04 / 0.10 / 0.16 | -0.41 / +0.41 |
| 0.3 | 36 | 352 | 0.22 | 0.11 | 0.03 / 0.07 / 0.12 | -0.31 / +0.31 |

ACC follows √(kV × (1 + kV / 1022)) closely. That is the momentum of the electrons, corrected for relativity, so the lenses keep their strength when the kV changes. *[I, from the numbers in table A13C]*

### Objective: focus code and TP4 for each working distance

Each cell is the coarse code, then TP4. AFC in the middle, objective zero 0.

| kV | 8 mm | 10 mm | 15 mm | 20 mm | 30 mm | 48 mm |
|---|---|---|---|---|---|---|
| 30 | 3242, 1.24 V | 3007, 1.15 V | 2666, 1.02 V | 2422, 0.93 V | 2082, 0.80 V | 1778, 0.68 V |
| 25 | 3165, 1.10 V | 2986, 1.04 V | 2657, 0.92 V | 2422, 0.84 V | 2082, 0.72 V | 1778, 0.62 V |
| 20 | 3141, 0.97 V | 2967, 0.92 V | 2649, 0.82 V | 2422, 0.75 V | 2082, 0.64 V | 1778, 0.55 V |
| 15 | 3141, 0.84 V | 2967, 0.79 V | 2649, 0.71 V | 2422, 0.64 V | 2082, 0.55 V | 1778, 0.47 V |
| 10 | 3141, 0.68 V | 2967, 0.64 V | 2649, 0.57 V | 2422, 0.52 V | 2082, 0.45 V | 1778, 0.38 V |
| 5 | 3141, 0.48 V | 2967, 0.45 V | 2649, 0.40 V | 2422, 0.37 V | 2082, 0.32 V | 1778, 0.27 V |
| 3 | 3141, 0.37 V | 2967, 0.35 V | 2649, 0.31 V | 2422, 0.28 V | 2068, 0.24 V | 1752, 0.21 V |
| 1 | 3166, 0.21 V | 2986, 0.19 V | 2657, 0.17 V | 2422, 0.16 V | 2054, 0.13 V | 1724, 0.11 V |

**This is also a test of the whole column.** Focus on a specimen at a known distance and read TP4. If TP4 fits the table but the focus is at another distance, suspect the lens coil, its current, or the real kV. If TP4 is wrong for the code, suspect the CE board. *[I]*

**After power-on, before the PC changes anything:** TP16 2.50 V, TP4 0.93 V, TP3 0.87 V, TP1 1.22 V, all others in this group near 0.

## Working distance

EOS calculates it in four steps. *[F: 1E88, 8D68]*

1. **c = coarse - zero + (AFC - 2048) / 24.** The fine DAC is not used.
2. EOS chooses one of 13 straight lines from kV and c.
3. **Strength = slope × c - offset,** from tables A218 and A232.
4. It searches table A31C for that strength. The place in the table, plus 30, is the distance in 0.1 mm.

Message 6800 carries strength × 10,000.

**A lens that is nearly off shows 3.1 mm, not a long distance.** Below the coarse codes in this table the strength is negative, and the program takes it for a very large number. 6800 then means nothing. The codes are for the autofocus coil in the middle. *[E: tested in both versions]*

| kV | Shows 3.1 mm up to code | Shows 54.1 mm from code |
|---|---|---|
| 5 to 30 | 1124 | 1125 |
| 1.5 to 4 | 1072 | 1073 |
| 0.3 to 1.4 | 1016 | 1017 |

If the autofocus coil makes c itself negative (coarse code below 86), the result can be either limit.

### The lines

**Strength = (slope × c - 100 × offset) / 10,000,000.** Each cell is slope, offset. *[F: tables A218, A232; the choice is in `calc_ol_strength`]*

| kV | Focus below 2416 | 2416 to 3129 | 3130 and up |
|---|---|---|---|
| 30 | 7743, 87,064 | 8041, 94,258 | 4974, -1,311 |
| 29 | 7743, 87,064 | 8041, 94,258 | 5492, 14,907 |
| 28 | 7743, 87,064 | 8041, 94,258 | 6014, 31,124 |
| 27 | 7743, 87,064 | 8041, 94,258 | 6529, 47,342 |
| 26 | 7743, 87,064 | 8041, 94,258 | 7047, 63,560 |
| 25, 24 | 7743, 87,064 | 8338, 101,450 | 7254, 67,047 |
| 23 to 21 | 7743, 87,064 | 8338, 101,450 | 7772, 83,264 |
| 20 to 5 | 7743, 87,064 | 8636, 108,650 | 8636, 108,650 |
| 4 to 1.5 | 7445, 79,869 | 8636, 108,650 | 8636, 108,650 |
| 1.4 to 0.9 | 7147, 72,674 | 8338, 101,450 | 8338, 101,450 |
| 0.8 to 0.6 | 7147, 72,674 | 8041, 94,258 | 8041, 94,258 |
| 0.5 to 0.3 | 7147, 72,674 | 7743, 87,064 | 7743, 87,064 |

The choice uses the focus number itself. The line uses c, which includes the zero point and the autofocus coil. **At 30 kV above code 3130 the line changes with each kV,** because the iron of the lens begins to saturate there *(I)*. Its slope is lower, so more current is needed for the same change.

**Example:** 30 kV, focus 2430, zero 0, coil centred. Slope 8041, offset 94,258. Strength = (8041 × 2430 - 9,425,800) / 10,000,000 = 1.0114. Message 6800 then carries 10113 (hexadecimal 2781), and the table gives 20.1 mm.

### The zero point comes from the PC

**Zero = OFFSET - 141,** where OFFSET is the number under `[OLWD]` in ADJUST.INI. At every start the PC sets the focus to 1638 + OFFSET and sends 1E04. EOS then subtracts 1779, which is 48.1 mm at 30 kV. *[F: 70FE; PC start-up lists: OFFSET 133 gives 0900 06EB, and 151 gives 0900 06FD]*

| OFFSET | Effect |
|---|---|
| 141 | Zero is 0, as in the tables on this page |
| **151**, Filipe's machine in 2002 | Zero is +10. All focus codes for a distance are 10 higher. TP4 is 0.004 V higher at 30 kV |
| Below 82 or above 206 | EOS ignores 1E04 without a message, and keeps the old zero |

One step of OFFSET changes the displayed distance by about 0.02 mm at 10 mm, 0.03 mm at 20 mm and 0.08 mm at 48 mm. So 151 in place of 141 adds 0.2 mm at 10 mm. EOS V1.34 does not report the new distance after 1E04, so the PC shows it only after the next focus or kV change. PC software 5.26 sends the focus again later in its start-up, which cures this. If the display is wrong by several millimetres, OFFSET is not the reason.

## Gun alignment, board CE (PK02132)

n is the value 0 to 255. **b(n) = A × (n / 128 - 1)**, so 128 is zero, and the voltages scale with the kV. *[S: sheet 29; C]*

| Point | Formula |
|---|---|
| TP7 | -b(tilt X) - 0.5 × b(shift X) |
| TP6 | -0.635 × b(tilt X) - 0.5 × b(shift X) |
| TP13, TP12 | The same for Y |
| **TP11, TP8, TP9, TP10** (coils) | -0.442 × TP7, TP6, TP13, TP12. Current = voltage / 2.2 Ω |

At 30 kV, with the other value at 128:

| Value | TP11 for tilt X | TP8 for tilt X | TP11 and TP8 for shift X |
|---|---|---|---|
| 0 | -1.11 V | -0.70 V | -0.55 V |
| 64 | -0.55 V | -0.35 V | -0.28 V |
| 128 | 0 | 0 | 0 |
| 192 | +0.55 V | +0.35 V | +0.28 V |
| 255 | +1.10 V | +0.70 V | +0.55 V |

**While the beam is blanked, the four points show fixed values:** TP11 and TP9 **-1.11 V**, TP8 and TP10 **+0.72 V**, at any kV. This is a quick test of blanking and of all four coil drivers. Send 4701, measure, send 4700.

## Stigmators, board CE

**TP17 (command 0A, X) and TP15 (command 0B, Y) = 2.5 × (1 - n / 2048).** They do not depend on the kV. *[S: sheet 31; C]*

| n | 0 | 1024 | 2048 | 3072 | 4095 |
|---|---|---|---|---|---|
| Volts | +2.50 | +1.25 | 0 | -1.25 | -2.50 |

Trimmers VR1 to VR4 then change the coil current by about 10 %. Sheet 31 has a note for the adjustment: if the image still moves with a trimmer at MAX, change R83, R84, R89 and R90 from 75 kΩ to 150 kΩ. If it still moves at MIN, suspect a bad axis.

### Automatic stigmator

EOS works out a basic value from the table of `stigma.ini` whenever the kV or focus changes. *[F: 7EE4; checked with random tables and with Filipe's table, 896 settings for each version, no differences]*

1. **Table entries:** 30, 25, 20, 15, 10, 5, 1 and 0.5 kV, at 6, 8, 15, 20, 30, 38 and 48 mm.
2. **Between entries** EOS draws a straight line, first over the kV and then over the distance. Below 6 mm and above 48 mm it extends the line.
3. **Correction by hand:** new value = new basic value + (old value - old basic value). So a correction made with the knobs stays when kV or focus changes. It is lost when the result is cut off at 0 or 4095.

`stig_table()` in [eos_calc.py](tools/eos_calc.py) does the same sum. For **Filipe's table of March 2002**, without a correction by hand, X, Y and the voltages at TP17 and TP15 are:

| kV | 8 mm | 10 mm | 15 mm | 20 mm | 30 mm |
|---|---|---|---|---|---|
| 30 | 1946, 2271 (+0.12, -0.27 V) | 1916, 2240 (+0.16, -0.23 V) | 1841, 2162 (+0.25, -0.14 V) | 1761, 2176 (+0.35, -0.16 V) | 1761, 2216 (+0.35, -0.21 V) |
| 20 | 1863, 2128 (+0.23, -0.10 V) | 1847, 2128 (+0.25, -0.10 V) | 1804, 2127 (+0.30, -0.10 V) | 1809, 2160 (+0.29, -0.14 V) | 1812, 2197 (+0.29, -0.18 V) |
| 15 | 1881, 2134 (+0.20, -0.10 V) | 1876, 2133 (+0.21, -0.10 V) | 1861, 2130 (+0.23, -0.10 V) | 1848, 2144 (+0.24, -0.12 V) | 1847, 2185 (+0.25, -0.17 V) |
| 10 | 1916, 2116 (+0.16, -0.08 V) | 1913, 2113 (+0.16, -0.08 V) | 1903, 2104 (+0.18, -0.07 V) | 1881, 2136 (+0.20, -0.11 V) | 1885, 2176 (+0.20, -0.16 V) |
| 5 | 1950, 2079 (+0.12, -0.04 V) | 1952, 2083 (+0.12, -0.04 V) | 1957, 2093 (+0.11, -0.05 V) | 1930, 2121 (+0.14, -0.09 V) | 1935, 2169 (+0.14, -0.15 V) |
| 3 | 1996, 2074 (+0.06, -0.03 V) | 1996, 2074 (+0.06, -0.03 V) | 1999, 2076 (+0.06, -0.03 V) | 1984, 2107 (+0.08, -0.07 V) | 1989, 2172 (+0.07, -0.15 V) |
| 1 | 2043, 2068 (+0.01, -0.02 V) | 2043, 2066 (+0.01, -0.02 V) | 2042, 2059 (+0.01, -0.01 V) | 2039, 2093 (+0.01, -0.05 V) | 2044, 2175 (+0.00, -0.16 V) |

### Autofocus coil alignment

The coil alignment (commands 11 and 12) comes from a 3 × 3 table, `afcalin.ini`. EOS takes the nearest group and does not draw a line. *[F: 23D0; same check]*

| | Below 10 mm | 10 to 25.9 mm | 26 mm and more |
|---|---|---|---|
| 10 kV and higher | Entry 30 kV, 6 mm | 30 kV, 20 mm | 30 kV, 48 mm |
| 4 to 9 kV | 5 kV, 6 mm | 5 kV, 20 mm | 5 kV, 48 mm |
| 3 kV and lower | 1.0 kV, 6 mm | 1.0 kV, 20 mm | 1.0 kV, 48 mm |

In Filipe's file only the entry for 30 kV and 6 mm is different (179, 57). All others are 161, 15. So the image may jump a little when the working distance passes 10 mm at 10 kV or higher, if the coil is not centred. *[I]*

## Scan and magnification, board CF

*[F: 6476, 65FC–66E0; S: sheets 32–34; C]*

1. **Magnification DAC = 55296 / step,** where step is the entry in the table 18 to 170. The range goes up while the result is below 409.
2. **Correction DAC (CH) = 1.95 × 1000 × √(kV / 30) × strength.** It keeps the picture size the same when kV or focus changes.
3. EOS moves the range by one if the correction would be below 192 or above 4095, or if magnification DAC × correction is above 9,242,331.

| Point | Formula |
|---|---|
| TP6 (H), TP8 (V) | -TP5 or -TP7 × magnification DAC / 4096 |
| TP3 (H), TP4 (V) | 15 × TP6 × (0.0826 + gain / 4045) + 37.5 × (offset / 59392 - 1 / 464) |
| TP1 (H), TP2 (V) | TP3 or TP4 × (1 + Rf / 7500) |
| Coil current | TP1 / Rs + TP1 / (7500 + Rf). The second part is the current of the feedback resistors. It adds 15 % in ×1000, 1.4 % in ×100 and almost nothing below |

| Range | Rf | Rs | Coil current for 1 V at TP6, gain 128 |
|---|---|---|---|
| ×1 | 219 Ω | 1.10 Ω | 1.61 A |
| ×10 | 735 Ω | 10.9 Ω | 0.173 A |
| ×100 | 2210 Ω | 136 Ω | 0.0166 A |
| ×1000 | 2210 Ω | 1430 Ω | 0.0018 A |

**×100, ×1,000, ×10,000 and ×100,000 use the same DAC numbers,** only the range changes. So compare these four: the voltages before the relays must be equal, and any difference in the picture comes from the range switches, Rs or the gain values. The magnification DAC is 552 in all four. The correction DAC is:

| Working distance | 30 kV | 20 kV | 15 kV | 10 kV | 5 kV |
|---|---|---|---|---|---|
| 10 mm | 2876 | 2347 | 2033 | 1660 | 1173 |
| 20 mm | 1959 | 1599 | 1385 | 1130 | 799 |

**TP1 and TP2 are in the ±48 V circuit. Take care.**

### Check against 2002

Four settings in the 2002 files confirm the formulas for CF. If the picture is the right size in all ranges, the current for 1 V must fall by exactly 10 from range to range. With the gains that were adjusted then:

| Step | H gains | H ratio | V gains | V ratio |
|---|---|---|---|---|
| ×1 to ×10 | 133, 81 | 10.46 | 135, 79 | 10.56 |
| ×10 to ×100 | 81, 95 | 10.08 | 79, 93 | 10.07 |
| ×100 to ×1000 | 95, 64 | 10.03 | 93, 65 | 9.96 |

The first step is 5 % off. About 0.05 Ω more in the ×1 range would explain it. The likely source is the solid state relays PC1 and PC2, which switch the sense resistors of that range. *[C, I; values from [2002](../../../sem-ffy00-adjustment-2002.md)]* JEOL's own scan calibration confirms the absolute values too: with 1.2 V DC at CF1, magnification DAC 552 and these gains, the formulas give 262, 25.1, 2.49 and 0.248 mA (H). JEOL's goals are 250, 25.0, 2.50 and 0.25 mA ([CF ranges](../../CF-scan-drive/README.md#jeols-test-of-the-ranges)). **These gains are what a healthy scan board needs. If the picture size today needs very different gains in one range, suspect the solid state relay (PC1 to PC6) or Rs of that range.** The [table of the CF board](../../CF-scan-drive/README.md#ranges) tells which one.

## Raster, board CH

**TP9 (V-SCAN) = 6.01 × position / 4096 + 5.92 × (ramp / 2.5 V) × size / 4096 - 4.97 V,** with a ramp from 0 to 2.5 V. *[S: sheet 36; C]* The exact form is `v_pos` in the calculator.

The ramp is 2.5 V × line count / 4096. On Filipe's board the count runs from 0 to 3903 ([logic chips U34, U35](../../CH-scan-generator/GALs/README.md#vertical-position-u34-u35)). With the 2002 values TP9 then runs from about -2.5 V to +2.6 V, and half of that in SLOW1. **A test on the machine:** with S1-3 ON the count stays at 1948 and TP9 must be 0 V. The 2002 values give 0.00 to 0.02 V in SLOW1 to SLOW3, PHOTO1 and PHOTO2. The beam then draws a single line, so keep the test short, and set S1 back to all OFF afterwards. The horizontal ramp is not calculated: its height at the DAC is not on the sheets.

## Image shift, board CF

**TP9 (H) and TP11 (V) = -4.56 × (n / 2048 - 1),** plus a small part from the autofocus coil alignment, which is 0 when the coil is centred. Current through 806 Ω. *[S: sheet 32; C]*

| n | 0 | 1024 | 2048 | 3072 | 4095 |
|---|---|---|---|---|---|
| Volts | +4.56 | +2.28 | 0 | -2.28 | -4.56 |

## Dynamic focus and wobbler

*[F: 3DDA, 9190; E: `check_calc.py`]*

- **Dynamic focus DAC = ACC × k / step × amount / 255.** k is 70, 50, 35, 25 or 18 for a distance below 11, 18, 30, 45 mm, or above. Below 255 it is multiplied by 10 and the range goes up. Above 4095 it is divided by 10.
- **Wobbler DAC = ACC** up to ×1,400 or so (code 4E). Above that it is ACC × 50 / step, divided by 10 for each further power of ten.

## Detectors, board DH

*[S: sheets 40–42; C]*

| Point | Command | Formula |
|---|---|---|
| **TP2,** PMT control | 15 with signal 00 or 01 | 6.07 × contrast / 4096 |
| **TP9,** brightness | 16 | 4.91 × brightness / 4096 - 2.46 |
| **TP10,** video gain | 15 with backscatter signals | 1.35 × contrast / 4096. Fixed at 0.34 with the PMT |
| TP8, shadow contrast | 17 | -2.7 × n / 4096 |
| TP6, COMPO brightness | 18 | -2.7 × n / 4096 |

| Contrast | 400 | 1024 | 2127 | 3152 | 4095 |
|---|---|---|---|---|---|
| TP2, V | 0.59 | 1.52 | **3.15** | **4.67** | 6.07 |

TP2 is 0 while the HT is off.

### Contrast follows CL1

With signal 00 or an option signal, EOS starts from a built-in contrast for each CL1 value, and keeps the difference that the user has set, scaled. *[F: 321A]*

| CL1 | 0 | 512 | 1024 | 2048 | 3072 | 4095 |
|---|---|---|---|---|---|---|
| Built-in contrast | 925 | 1228 | 1496 | 1825 | 2074 | 2285 |

## What Filipe's machine should show

Calculated for the settings that were stored when the machine worked. CL1 and focus are not in those files.

| Point | 3 kV, 16 February 2002 | 15 kV, 6 March 2002 |
|---|---|---|
| CE TP16 | 0.76 V | 1.73 V |
| CE TP1 (CL2) | 0.37 V | 0.84 V |
| CE TP11, TP8 (gun X) | +0.02, +0.02 V | **+0.18, +0.13 V** |
| CE TP9, TP10 (gun Y) | -0.01, -0.01 V | -0.07, -0.06 V |
| CE TP17 (stigmator X) | **+0.33 V** | +0.13 V |
| CE TP15 (stigmator Y) | +0.01 V | -0.16 V |
| DH TP2 (PMT) | **4.67 V** | **3.15 V** |
| DH TP9 (brightness) | -0.17 V | -0.26 V |

**If TP2 must be much higher than this for the same picture, the detector is weaker than in 2002:** scintillator, PMT or its high voltage. *[I]*

## What cannot be calculated

- The currents in the real coils, if a trimmer or part was changed.
- Lens field, spot size and beam current. They depend on the column.
- The horizontal ramp height, and with it TP10 on CH and the absolute picture width.
- Magnification in the sense of the picture on the screen. EOS only knows the ratio, and the gains make it right.
