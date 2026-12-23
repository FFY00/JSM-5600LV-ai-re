# NP U36: live picture line table, low byte (Filipe's board)

**This page is for Filipe's NP board, PP02183-1.** Terminus' counterpart is [U64](../U64/README.md), with different contents.

U36 is a 32 KB EPROM (ST M27C256B), label "PS00024 5600, FIS B, NP U36, VER 1.01". It is the low byte of the table that says where each scanned line of the live picture is stored. [U35](../U35/README.md) holds the high byte.

**Read the [U35 page](../U35/README.md) first.** It covers the circuit, the banks, the rule, the comparison with terminus, the open questions and the marks used here: **D** dump, **S** schematic, **I** inferred.

**In short:** the dump is complete and good. On its own U36 looks like noise, but every byte follows from the same rule as U35. *[D]*

## Contents

| Bank | File offset | Active lines | First bytes of the active part (hex) | Other lines read |
|---|---|---|---|---|
| 0 | 0000–0FFF | 4–483 | 00 C0 14 D4 28 E8 | 00 |
| 1 | 1000–1FFF | 8–967 | The same, each twice | 00 |
| 2 | 2000–2FFF | 16–1935 | The same, each four times | 00 |
| 3 | 3000–3FFF | 2–241 | B5 75 C9 89 DD 9D | B5 |
| 4 | 4000–4FFF | 2–241 | 00 C0 14 D4 28 E8 | 00 |
| 5 | 5000–5FFF | 2–241 | 60 20 74 34 88 48 | 60 |
| 6 | 6000–6FFF | 2–241 | B0 70 C4 84 D8 98 | B0 |
| 7 | 7000–7FFF | none | – | FF |

*[D]*

**Why it is the low byte:** its outputs are DWALD D0–D7 on the drawing. *[S: 51]* The numbers agree: taken as U35 × 256 + U36, every row is exactly 20 above the previous row of the same half, also where U36 passes 255. *[D]*

### What each bit does

One step is 32 pixels and 20 steps make a row. The movement is what one bit is worth on screen. *[values D, pixels I]*

| Bit | Pin | Moves a line by | In a good chip |
|---|---|---|---|
| D0 | 11 | 32 pixels | 1 everywhere in bank 3, 0 in banks 0–2 and 4–6 |
| D1 | 12 | 64 pixels | Always 0, except in the blank bank 7 |
| D2 | 13 | 128 pixels | Changes |
| D3 | 15 | 256 pixels | Changes |
| D4 | 16 | 512 pixels | Changes |
| D5 | 17 | 2 rows and 384 pixels | Changes |
| D6 | 18 | 6 rows and 128 pixels | Changes |
| D7 | 19 | 12 rows and 256 pixels | Changes |

## What a fault looks like

U36 faults mostly shift lines sideways and leave fine, regular stripes. U35 faults move large blocks. The pictures are **simulated**, for a 640 × 480 scan (bank 0).

![Simulated faults](u36-faults.png)

| Fault in U36 | Effect on the live picture |
|---|---|
| D0 stuck high | Clean picture shifted 32 pixels right. The centred SCAN1 picture looks normal |
| D0 stuck low | Only the centred SCAN1 picture is wrong: 32 pixels too far left |
| D1 stuck high | Clean picture shifted 64 pixels right at every scan speed |
| D2 or D3 stuck low | Two overlapping copies, 128 or 256 pixels apart |
| D4 to D7 stuck low | Copies plus fine black or old stripes |
| Chip missing or reads FF | A few thin lines on black, or on a frozen old picture |
| U35 and U36 swapped | A few broken lines, nothing recognisable |

In a shifted picture, the part that leaves the right edge comes back at the left edge, two rows lower. *[I]*

**A shifted live picture with a correct saved image is worth checking here.** If both are shifted, look at the scan or timing circuits instead. *[I]*

To check the chip, follow [the steps on the U35 page](../U35/README.md#checking-the-chip). A good U36 has SHA-256 `52fe8fa1e667c715151aae6040f4695f002f249286f2a2f9d8ae70a62b5cd753`. A replacement can be programmed from [the dump](../../../Firmware/FFY00/NP/FIS-B-NP-U36-V1.01-PS00024.bin).

## Files

| File | Contents |
|---|---|
| `u36-faults.png` | Plot, drawn by [`line_table.py`](../U35/line_table.py) |
| [`line-table.csv`](../U35/line-table.csv) | Decoded table for both chips |
