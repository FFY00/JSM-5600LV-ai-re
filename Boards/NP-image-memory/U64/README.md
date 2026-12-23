# NP U64: display line address table, low byte

`FIS-B-NP-U64-V1.00-PS00024.bin`, a 32 KB EPROM (AM27C256-120) on the FIS board (NP). It is the low byte of the table that says where each scanned line of the live image is stored. [U63](../NP-U63/README.md) holds the high byte.

Read the [U63 page](../NP-U63/README.md) first. It covers the shared parts: the meaning of the table, what selects the bank, the evidence, the marks used here (**D** dump, **S** schematic, **I** inferred), and the warning that the schematic shows a later board on which "U64" is a RAM chip.

**In short:** U64 is a pure data table, with no program code, text or checksum. On its own it looks like noise, but every byte follows from the same rule as U63. *[D]*

## Contents

Same layout as U63: eight banks of 4096 bytes, with the scan line number as the lower 12 address bits.

| Bank | File offset | Active lines | First bytes of the active part (hex) | Other lines read |
|---|---|---|---|---|
| 0 | 0000–0FFF | 8–487 | 00 C0 14 D4 28 E8 | 00 |
| 1 | 1000–1FFF | 20–979 | The same, each twice | 00 |
| 2 | 2000–2FFF | 40–1959 | The same, each four times | 00 |
| 3 | 3000–3FFF | 4–243 | B5 75 C9 89 DD 9D | B5 |
| 4–7 | 4000–7FFF | none | – | 00 |

![U64 bytes](u64-bytes.png)

**Why it is the low byte:** taken as U63 × 256 + U64, every row is exactly 20 above the previous row of the same half, including where U64 wraps past 255. With the chips the other way round, this does not hold. *[D]*

### What each bit does

One table step is 32 pixels and 20 steps make a row. The movement is what one bit is worth on screen. *[values D, pixels I]*

| Bit | Steps | Moves a line by | In a good chip |
|---|---|---|---|
| D0 | 1 | 32 pixels | 0 in banks 0–2, 1 everywhere in bank 3 |
| D1 | 2 | 64 pixels | Always 0 |
| D2 | 4 | 128 pixels | Changes |
| D3 | 8 | 256 pixels | Changes |
| D4 | 16 | 512 pixels | Changes |
| D5 | 32 | 2 rows and 384 pixels | Changes |
| D6 | 64 | 6 rows and 128 pixels | Changes |
| D7 | 128 | 12 rows and 256 pixels | Changes |

## What a fault looks like

U64 faults mostly shift lines sideways and leave fine, regular stripes. U63 faults move large blocks. The pictures are **simulated** from the dump and the model on the U63 page, with SCAN2 or SCAN3 (bank 0).

![Simulated faults](u64-faults.png)

| Fault in U64 | Effect on the live image |
|---|---|
| D0 stuck high | Clean picture shifted 32 pixels right. SCAN1 looks normal |
| D0 stuck low | Only SCAN1 is wrong: shifted 32 pixels left |
| D1 stuck high | Clean picture shifted 64 pixels right at every scan speed |
| D2 or D3 stuck low | Two overlapping copies, 128 or 256 pixels apart |
| D4 to D7 stuck low | Copies plus fine black or stale stripes |
| Chip missing or reads FF | A few thin lines on black, or on a frozen old picture |
| U63 and U64 swapped | A few broken lines, nothing recognisable |

In a shifted picture, the part that leaves the right edge comes back at the left edge, two rows lower. *[I]*

**A shifted live image with a correct saved image is worth checking here.** If both are shifted, look at the scan or timing circuits instead. *[I]*

Reseat the chip first: it is socketed, and U63 and U64 can be swapped by mistake because they look the same. Then read it and compare. A good U64 has SHA-256 `f6028e1a5f16a6334680c6fe6976ec1fb54ccce3e137751d7dad8f567558e464`. To find the wrong bytes, use the check on the [U63 page](../NP-U63/README.md#what-a-fault-looks-like).

## Open questions

The questions on the [U63 page](../NP-U63/README.md#open-questions) apply to both chips. One is specific to U64:

| Question | What settles it |
|---|---|
| Is one table step really 32 pixels? | Scope U64 pin 11 (D0). It should be high all the time in SCAN1 and low in the other scans. With the power off, also check that this pin goes to the fifth-lowest bit of counters U45–U49, which leaves four bits below it |

## Files

| File | Contents |
|---|---|
| `u64-bytes.png`, `u64-faults.png` | Plots, drawn by [`line_table.py`](../NP-U63/line_table.py) |
| [`line-table.csv`](../NP-U63/line-table.csv) | Decoded table for both chips |
