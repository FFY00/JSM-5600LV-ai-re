# NP U81: image memory line table, low byte

`FIS-B-NP-U81-V1.00-PS00023.bin`, 32 KB EPROM on the FIS B. (frame store) board. SHA-256 `71559eac…4d163089`.

**U81 is the low half of a lookup table, not a program. Its partner [U55](../NP-U55/README.md) holds the high half.** Together they give, for each scan line, the place in image memory where that line is stored. Neither chip means anything without the other, so the table, wiring, scan modes and open questions are on the [U55 page](../NP-U55/README.md). This page covers what is specific to U81.

The marks (D, F, S, P, M, I) are explained [there](../NP-U55/README.md#how-far-to-trust-each-statement).

## Contents

![U81 bytes at the start of mode 1](u81-bytes.png)

The bytes are a sawtooth: they count up in equal steps and wrap at 256. At each wrap U55 goes up by one. *[D]*

| Mode (A14–A12) | ROM addresses used | Starts with | Step per line | Pattern repeats every |
|---|---|---|---|---|
| 0 | 0008–01E7 | 00 05 0A 0F 14 | 5 | 256 lines |
| 1 | 1014–13D3 | 00 0A 14 1E 28 | 10 | 128 lines |
| 3 | 3028–37A7 | 00 14 28 3C 50 | 20 | 64 lines |
| 4 | 4014–43D3 | 00 00 05 05 0A 0A | 5 every second line | 512 lines |
| 7 | 7004–70F3 | 00 05 0A 0F 14 | 5 | does not repeat, only 240 lines |

*[D]* Everything else is FF, except 7F80–7FFF, which is 00 apart from 4D at 7FC8 and 01 at 7FCA. Those two bytes exist only in U81 and are leftovers that no scan reaches *[D; I]*.

One step of U81 is 128 bytes of image memory, so U81 covers a span of 32,768 bytes: 51 rows of 640, 26 rows of 1280 or 13 rows of 2560 *[I]*. The decoded values are in [line-table.csv](../NP-U55/line-table.csv), column `u81`.

## How it is wired

Same address and mode pins as U55. On the redesigned board of sheet 51 the equivalent is U34, whose outputs are S0–S7 *[S: sheet 51; I]*. On the real board it sits directly below U55 *[P]*.

U81 cannot choose the memory chip. That is done by the top half of U55 *[I]*.

## What a fault would look like

U81 faults move lines a short way: at most 51 rows at 640 x 480, 26 at 1280 x 960 and 13 at 2560 x 1920. U55 faults can move them anywhere. *[I]*

| Fault | Effect on the stored image |
|---|---|
| U81 missing or reads all FF | Thin lines with black gaps: about one line in 26 survives at 1280 x 960 |
| Data bit 7 stuck | Narrow bands, about 13 rows at 1280 x 960. Half are missing and the rest is shifted sideways |
| Data bit 0 stuck | At 640 x 480 every second line shifts by 128 pixels. **1280 x 960 and 2560 x 1920 stay perfect if it is stuck low**, because their values are always even |
| Data bit 1 stuck low | 2560 x 1920 stays perfect, because its values are multiples of 4. The other sizes show shifted lines |
| An address or mode pin bad on U81 only | Lines are misplaced within short bands, in a repeating pattern |

The first two are drawn in the [simulated pictures](../NP-U55/README.md#what-a-fault-would-look-like). A damaged picture that gets **better** at high resolution points at U81. One that gets **worse** points at U55 or the memory chips.

To check or replace it, follow the [steps for U55](../NP-U55/README.md#checking-and-replacing-the-chip) with this chip's dump.

## Open questions

The shared ones are on the U55 page. For U81 alone:

| Question | What settles it |
|---|---|
| Do its outputs load the low table bits of the memory address counters? | Power off, continuity from U81 pins 11–13 and 15–19 to the inputs of the 74F163A counters U78–U80 and U85–U87 |

## How this was checked

`python3 ../NP-U55/np_line_table.py check` rebuilds this chip byte for byte from the rules, together with U55.
