# CD U75: auto-function scan pattern, horizontal axis

`8-SCAN-CD-U75-V1.00-TR0101-004.bin`, 32 KB EPROM on the EOS I/O B. SHA-256 `4a8d81b6…564b7a8`.

Filipe's chip (FFY00, `8-SCAN-CD-U75-V1.00-TR0101-004-5600.bin`) is identical, byte for byte, so this page applies to both microscopes. See [the U65 page](../U65/README.md#which-microscopes-this-covers).

**U75 is a table of cosine waves, not a program. It supplies the left-and-right half of the curve that the beam traces during auto focus, auto stigmator and auto contrast/brightness.** Its partner [U65](../U65/README.md) supplies the up-and-down half.

The circuit, the six patterns, how the V50-AUTO program uses them and the open questions are on the [U65 page](../U65/README.md). The marks (D, F, G, S, T, P, I) are explained [there](../U65/README.md#how-far-to-trust-each-statement). Nothing has been measured on the microscope.

## Contents

![U75 bytes](u75-bytes.png)

| Addresses | Port 00 | Points | Cycles | Points per cycle |
|---|---|---|---|---|
| 000–07F | 00 | 128 | 1 | 128 |
| 080–17F | 21 | 256 | 1 | 256 |
| 180–2FF | 53 | 384 | 1 | 384 |
| 300–4FF | 96 | 512 | 1 | 512 |
| 500–5FF | BA | 256 | 3 | 85 |
| 600–7FF | FC | 512 | 3 | 171 |

`U75 = 127.5 + 128 × cos(360° × i / P + 1°)`, rounded and limited to 0–255, where `i` is the point and `P` the points per cycle. **It matches 2,018 of the 2,048 bytes exactly.** The other 30 are all in 600–7FF and differ by 1. *[D]*

In the last two patterns, three cycles do not divide evenly into 256 or 512. The chip uses the nearest whole number, 85 or 171, so the curve is off by about one point at the end. That is in the original data, not damage *[D; I]*.

From 0800 up everything is FF, except 0805 and 0806, which are 00. U65 has the same two bytes, and the program never selects them *[D; F]*.

## How it is wired

- Address pins and data bus are shared with U65. Only chip enable differs: U75 is on while ADDCLK is low. *[S: sheet 23]*
- At that moment DAC A of U74 is selected. It feeds U73 pin 1, then R37 and U72 pin 7, then **TP11 and AUTO H, CD13 pin 10**. *[S: sheet 23]*
- H changes first in each point, and V follows half a point later. *[G: U38, U19; T]*
- **U75 also sets where the beam waits.** Between passes the logic keeps reading address 000, which holds FF, so H rests at its maximum. *[D; T]*

## What a fault would look like

![Simulated U75 faults](u75-faults.png)

**Normal pictures stay perfect in every case**, because the scan generator ignores AUTO H outside auto functions *[S: sheet 37]*. The shapes are calculated from the dump. The effects on the microscope are inferred from tests of the real program in the emulator, with an invented sample. *[E: `faults` in [conditions](../V50-AUTO-V2.05/listings/emulator-conditions.txt); I]*

| Fault | At TP11 | On the machine |
|---|---|---|
| U75 erased, or reads all FF | Flat at the FF level, about +1.2 to +1.4 V | The beam runs along one vertical line at the edge. On a sample with detail in all directions everything still works. On vertical lines contrast goes too high, focus and stigmator are wrong |
| U75 missing or not driving | Unpredictable, the bus floats | As above, or a diagonal line. The waiting position is also undefined |
| Upper data bit stuck | Large jumps, half the width | Poor or inconsistent auto results |
| Lower data bit stuck | Small steps on the curve | Probably not noticeable |
| Address pin stuck | Repeated or missing parts of the curve | Depends on the pin |

**TP11 wrong and TP13 good** points to U75 or the H half of U74, U73 and U72. To tell them apart, compare the chip with the dump. The [frequencies to expect](../U65/README.md#what-an-oscilloscope-should-show) are on the U65 page. The [full fault table](../U65/README.md#what-a-fault-would-look-like) covers faults that affect both axes.

To check or replace it, follow the [steps for U65](../U65/README.md#checking-and-replacing-the-chip) with this chip's dump.

## How this was checked

```bash
python3 ../U65/scan_pattern.py
```

It compares both dumps with the formulas and simulates the address logic. Result: PASS.
