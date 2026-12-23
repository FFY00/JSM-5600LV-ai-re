# NP U34 (Filipe's board): image memory line table, low byte

`FIS-B-NP-U34-V1.01-PS00023.bin`, 32 KB EPROM (M27C256B) on Filipe's NP board **PP02183-1**. SHA-256 `61aa5079…db47b7210`.

**U34 is the low half of a lookup table, not a program. Its partner [U33](../U33/README.md) holds the high half.** Together they say where in image memory each scan line is stored. The table, wiring, scan modes, checks and open questions are on the [U33 page](../U33/README.md). This page covers only what is specific to U34.

**Only for Filipe's board.** The counterpart on terminus' board is [U81](../U81/README.md), with different contents.

## Contents

The bytes count up in equal steps and start again after 255. Each time, U33 goes up by one. *[D]*

| Mode (A14–A12) | Row 0 up to line | Step per line | Pattern repeats every |
|---|---|---|---|
| 7 | 2 | 5 | 256 lines |
| 0 | 4 | 5 | 256 lines |
| 4 | 9 | 5 every second line | 512 lines |
| 1 | 8 | 10 | 128 lines |
| 3 | 16 | 20 | 64 lines |

*[D]* Everything else is FF. The outputs D0–D7 are S0–S7 and go to U32 pins 184–191. *[S: 51]*

## What a fault would look like

U34 faults move lines only a short way: at most 51 rows at 640 x 480, 26 at 1280 x 960 and 13 at 2560 x 1920. *[I]*

| Fault | Effect on the stored image |
|---|---|
| U34 missing or reads all FF | Thin lines with black gaps, about one line in 26 at 1280 x 960 |
| D7 (S7) stuck | Bands of about 13 rows at 1280 x 960. Half are missing, the rest is shifted sideways |
| D0 (S0) stuck low | 640 x 480: every second line is shifted by 128 pixels. **1280 x 960 and 2560 x 1920 stay perfect** |
| D1 (S1) stuck low | Only 2560 x 1920 stays perfect |
| D0 (S0) stuck high | 1280 x 960 and 2560 x 1920: the whole picture moves sideways by 128 pixels |

*[Calculated from the table. The effect on the picture is I.]*

**A damaged picture that gets better at high resolution points to U34. One that gets worse points to U33.** *[I]*
