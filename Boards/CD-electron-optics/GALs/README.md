# CD board: 7 GALs (EOS and V50-AUTO)

The CD board has two processors: the H8/338 that runs the electron optics (EOS, U17), and an NEC V50 that samples the image for automatic focus, stigmator, brightness and scan work (V50-AUTO, U22/U23). All seven GALs serve the V50 side and the sampling hardware.

Pin names are read from sheets 19–23. The photo shows PP02161-2, the same board number as the sheets. *[S, P]* Three fitted chips are one revision later than drawn: 424A, 427A and 428A. The equations below are from the fitted chips. Marks are explained in the [index](../../GALs.md#how-far-to-trust-each-statement).

Full equations: [equations.txt](equations.txt). Pin names: [pins.json](pins.json).

| Chip | Part | Sheet | Job |
|---|---|---|---|
| U7 | PA00423 | 21 | V50 memory map and write strobes |
| U53 | PA00429 | 21 | V50 I/O map |
| U34 | PA00426 | 21 | Decides whether the H8 or the V50 drives the shared control bus |
| U38 | PA00427A | 22 | Scan and A/D clocks, for normal sampling and for slow photo scan (LSP) |
| U19 | PA00424A | 22 | Requests the memory bus and writes samples into RAM |
| U49 | PA00428A | 23 | Start and end of each 128-point line |
| U31 | PA00425 | 23 | Stops sampling after the last line |

## V50 memory map (U7)

| Address | Pin | Contents |
|---|---|---|
| 00000–0FFFF | 13 | RAM U28, U29 |
| E0000–FFFFF | 18 | ROM U22, U23 |

- Write strobes are split by byte: pin 17 for even addresses (A0), pin 16 for odd (UBE).
- While the V50 has given up its bus (HLDAK high), all four memory outputs float, so the sampling hardware can drive the same lines through U16. *[D, S]*
- Pin 19 is an unrelated inverter: TXD clocks U5, which turns on the RS485 driver.

## V50 I/O map (U53)

| Port | Direction | Pin | Effect |
|---|---|---|---|
| 00 | write | 13 | SC_SET: low digit = first line, high digit = last line, each of 128 points. BA means lines A and B, 256 points |
| 02 | read | 18 | Read the sample address counter IM0–IM13 |
| 04 | write | 17 | Mode latch U26. D7–D0 = SM3, SM2, SM1, SM0, DC-ON, MULTI, Z_SENCE, LSP |
| 06 | write | 16 | RS485. D0 = transmit on, D1 = receive off |
| 08 | write | 15 | Data latch U63, towards the shared control bus |
| 0A | write | 19 | Control latch U52: board select and strobes for the shared bus, through U34 |
| 0C | write | 12 | SMPL_ON: start sampling |
| 10–13 | write | 14 | Dual D/A converter U59 (TLC7528) |

A0 and A8–A15 are ignored. HLDAK blocks everything. The V50-AUTO program uses exactly these ports and no others. *[D, S, F]*

## Shared control bus (U34)

The lens, scan, video and option boards hang on one 8-bit bus. Either processor can drive it, and H8_ENA decides:

| H8_ENA | Bus owner | U34 outputs |
|---|---|---|
| Low | H8 (through U12, U13) | Floating |
| High | V50 | EXT_A, EXT_B, EXT_C, CS_G2, WR_G2, AL_G2 follow latch U52 |

Pin 19 is V50_ENA, the inverse. It opens the V50's data latch, and the H8 reads it back on port 1, bit 6. *[D, S]*

## Sampling (U38, U19, U49, U31)

| Signal | Normal sampling | Slow photo scan (LSP high) |
|---|---|---|
| ADDCLK, steps the pattern address | S_CLK ÷ 2 | S_CLK ÷ 4096 |
| AD_CLK, A/D converter | Low half of each S_CLK | S_CLK ÷ 2048 |
| HLDRQ, asks the V50 for its bus | Before each write | When SUB1 and SUB2 are both high |
| WE, writes a sample into RAM | HALF_CLK high inside the write window | Same, but only until WE_ENA goes high |

1. Port 0C sets U48, SAMPLING goes high, and U38 starts the clocks.
2. The address IM0–IM6 drives the scan pattern ROMs U65 and U75. Their enable inputs are active when low, and U65 gets the inverse from U49 pin 15. So **ADDCLK low selects U75 (H), high selects U65 (V)**. *[D, S: 23]*
3. At IM = 0, U49 pin 18 pulses. R18 and C59 delay it before it clocks the start counter.
4. At IM = 127, U49 pin 13 goes high. If the line counter STA0–3 equals END0–3 and LSP is off, U31 pin 17 clears U48 and sampling stops.
5. In LSP mode U31 never stops the scan. The program or the photo system does.

**Each point gives two samples, stored together as one 16-bit word.** U27 keeps the first one when ADDCLK rises (low byte), and U35 passes the second one directly (high byte). The write happens while ADDCLK is high. *[D, S: 22]*

**The last word is not lost.** U49 waits for WE_ENA, which the write itself sets, before it signals the end of the line. *[D, S: 22, 23; I for the purpose]* If U55 fails, sampling never stops.

U31 compares the counters with its output on pin 16, wired back into pin 1. *[S]*

Unused logic: U38 pin 18 is always low and not connected. Inputs Z_SENCE and MULTI reach U38 but its equations ignore them. *[D, S]*

### How long a scan takes

Calculated from the [V50-AUTO V2.05 settings](../V50-AUTO-V2.05/1-hardware.md#scan-pattern-sheet-23), not measured:

| Pattern | Points | Time |
|---|---|---|
| Focus, contrast, brightness (BA) | 256 | 16.7 or 8.3 ms |
| Stigmator (FC) | 512 | 54 ms |
| Average brightness, gun alignment, Z sensor (00) | 128 | 6.3 or 4.2 ms |

## If a chip fails *[I]*

| Chip | Expected effect |
|---|---|
| U7 | V50 does not run. Automatic functions fail or time out. Lenses and scanning under the H8 still work, unless U34 is held by the V50 |
| U53 | V50 runs but nothing reacts: no sampling, no RS485 reply |
| U34 stuck driving | Both processors fight over the control bus. Lens, scan and video settings go wrong at random |
| U34 not driving | Manual settings work, automatic functions do nothing |
| U38 | Sampling never starts or the image signal reads garbage. V50 waits for the end of the scan |
| U19 | Samples are never written, or HLDRQ sticks and freezes the V50 |
| U49, U31 | Sampling does not stop (automatic functions hang) or stops after one line |

**Where to probe during an automatic focus run:**

| Point | Healthy |
|---|---|
| U7 pin 18 | Constant activity from power on |
| U34 pin 8 | High for the periods when the V50 sets lenses or scan |
| U38 pin 19 | Bursts of clock |
| U19 pin 19 | Pulses during the bursts. Permanently high means the V50 is frozen |
| U31 pin 17 | One low pulse at the end of each scan |

## Open questions

| Question | What settles it |
|---|---|
| What changed from PA00424, 427 and 428 to the A versions? | Only a dump of an older chip can tell |
| Is a normal scan as long as calculated? | Scope U38 pin 5: high for the whole scan. The program sets [4 to 54 ms](#how-long-a-scan-takes) |
| Are Filipe's seven chips the same inside? They have the same labels *[P; U7 read on the chip by Filipe]* | Dump them. None of terminus' is read-protected |
