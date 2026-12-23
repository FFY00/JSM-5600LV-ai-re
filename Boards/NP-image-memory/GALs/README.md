# NP board: 38 GALs (image system)

The NP board digitises the image, stores it, and produces the live picture. The CPU on the [NM board](../../NM-image-processor/GALs/README.md) controls it.

**There is no schematic of this board.** The photo shows PP02182-3. Sheets 49–56 are a redesign from May 2000 with different parts and numbers. Filipe's machine has that redesign, which has [no GALs](../README.md#two-different-np-boards). *[P, S]* Pin names are therefore used only where the logic, the CPU program or known timing standards identify them. All other pins keep their numbers (`p7`). Marks are explained in the [index](../../GALs.md#how-far-to-trust-each-statement).

Full equations: [equations.txt](equations.txt). Pin names: [pins.json](pins.json).

| Group | Chips | Confidence in the role |
|---|---|---|
| [CPU port decoders](#cpu-ports) | U74, U75 | High, matches the CPU program |
| [Image memory select](#image-memory) | U83, V4, V32, V15, V24, V30 | High for the logic, medium for the wiring |
| [TV timing](#tv-timing) | V14, V21, V23, V27, V29 | High, the numbers match TV timing exactly |
| [Scan mode](#scan-mode-v35) | V35 | Medium |
| [Other sequencers and gates](#other-chips) | the remaining 24 | Low: logic known, purpose mostly a guess |

## CPU ports

| Port | Direction | Chip, pin | Use |
|---|---|---|---|
| 210 | write | U74-18 | Low 4 bits and bit 7 set by separate routines *[F: F6A2F, F6A50]* |
| 212, 214 | write | U74-13, U74-14 | Registers |
| 216 | write | U74-17 | Scan timing, one value per scan command *[F: F68DA]* |
| 218 | write | U74-19 | Bits 7–5 = image memory mode. The rest are single switches *[F: F6843–F6A16]* |
| 21A | write | U74-12 | Register |
| 21C, 21E | write | U75-14, U75-13 | Registers |
| 220–22F | write, read | U75-17, U75-18 | Display DAC. The program uses 220, 222, 224, 228 and 22A |

U74 and U75 also need two select inputs high (pins 8 and 11), and U75 needs pin 19 low. Their source is not known. A dead U74 gives a live CPU with an image system that ignores every setting.

## Image memory

The board has ten DRAM chips of 512 KB. Six GALs turn a 4-bit chip number into strobes. I calculated every code. *[D]*

| Chip number | Column strobes (two per chip) | Row strobes (two per chip) |
|---|---|---|
| 0 | U83-18, U83-15 | V15-18, V15-19 |
| 1 | U83-19, U83-14 | V15-16, V15-17 |
| 2 | U83-12, U83-13 | V15-14, V15-15 |
| 3 | U83-17, U83-16 | V15-12, V15-13 |
| 4 | V4-12, V4-13 | V24-12, V24-13 |
| 5 | V4-17, V4-16 | V24-14, V24-15 |
| 6 | V4-18, V4-19 | V24-18, V24-19 |
| 7 | V32-17, V32-16 | V24-16, V24-17 |
| 8 | V32-19, V32-18 | V30-14, V30-15 |
| 9 | V32-14, V32-15 | V30-12, V30-13 |
| 10–14 | none. V4-15 goes low | none |
| 15 | none. V4-14 and V32-12 go low if pin 9 is low | none |

- The number enters on pins 4–7 (pin 4 lowest) of U83, V4 and V32, and on pins 5–8 (pin 5 lowest) of V15, V24 and V30.
- The two column strobes of a chip follow pins 1 and 2: the two bytes of the 16-bit memory. *[I]*
- Pin 8 low on the column chips, or pin 9 low on the row chips, activates all ten chips together. That is a refresh. *[I]*
- Pins 1–3 of the row chips are a step counter. All rows are off at step 000, and at 111 during refresh.
- The number fits the top 4 bits of the [U55/U81 line table](../U55/README.md), which also run from 0 to 9. *[I]*
- The row and column decoders use the same code, so a fault in one shows which chip number is affected in the other.

**These outputs drive chips one to one, so they help to locate a fault.** If one horizontal band of a stored image is bad, take its chip number, then probe the four pins in that row before replacing the DRAM.

## TV timing

These chips are fed by binary counters. I found which pin carries which counter bit by requiring that the outputs form unbroken ranges, then compared the ranges with TV timing. [`ranges.py`](ranges.py) prints them again. *[D; bit order I]*

**The 24.192 MHz crystal gives a 525-line, 60 Hz picture:**

| Quantity | Calculation | Result |
|---|---|---|
| Line | 24.192 MHz ÷ 1536 | 15.75 kHz, 63.5 µs |
| Frame | 15.75 kHz ÷ 525 | 30.0 Hz, two interlaced fields at 60.0 Hz |

This fixed timing does not depend on the local mains frequency.

**Along a line** (V29 and V23 count 0–1535 at 24.192 MHz, V14 counts 0–383 at a quarter of that):

| Output | Active counts | Meaning |
|---|---|---|
| V29-16, inverse on V29-15 | 1320–1535 and 0–39 | Horizontal blanking, 10.6 µs. V29-15 opens 4 counts earlier at the start of a line |
| V29-14 | 32–39, then every 256, five times | Starts each block of 256 counts in the visible 1280. Probably reloads the video memory's output register *[I]* |
| V23-15 | 192–255 of each block | Prepares the next block *[I]* |
| V29-18 | low at 1535 | End of line, resets the counter |
| V29-17 | 0–33 and 768–801 | Twice per line, at each half line |
| V14-17 | 340–368 | Horizontal sync, 4.8 µs |
| V14-15, V14-16 | 152–167, 344–359 | Equalising pulses, 2.6 µs, half a line apart |
| V14-13, V14-14 | 120–151, 312–343 | Gaps in the vertical sync, 5.3 µs, half a line apart |
| V23-17 | 1376–1535 | From inside blanking to the end of the line |

The two counters agree: blanking starts at 330 on V14's scale, sync follows at 340, a gap of 1.7 µs. The TV standard asks for about 1.5 µs. This check does not depend on how I ordered the bits, so I trust the result.

**Down a frame** (V21 and V27 count quarter lines, 2100 per frame):

| Output | Active counts | Meaning |
|---|---|---|
| V27-17 | 960–1051 | Vertical blanking, first field, 23 lines |
| V27-16 | 2010–2099 | Vertical blanking, second field, 22.5 lines. Pin 18 can force it on |
| V21-15, V21-16 | 969–1004, 2019–2054 | The 9 lines with equalising and sync pulses |
| V21-13, V21-14 | 981–992, 2031–2042 | Vertical sync, 3 lines |
| V27-14 | low at 1, 2098 and 2099 | Around the restart of the frame |

The two fields are exactly 1050 counts (262.5 lines) apart, and 240 lines per field are visible: 480 in total, as the display needs.

**What to measure with a scope:**

| Point | Healthy | If not |
|---|---|---|
| V29 pin 16 | 15.75 kHz, high about 17% of the time | No signal: crystal or line counter |
| V14 pin 17 | 15.75 kHz, 4.8 µs pulses | Picture torn or slanted |
| V21 pin 13 | 30 Hz, 190 µs pulse | Picture rolls |
| V27 pin 17 | 30 Hz, 1.46 ms pulse | Missing or shifted picture area |

## Scan mode (V35)

V35 pins 15 and 16 are the best candidate for the bank select (A13, A12) of the [U63/U64 display line table](../U63/README.md):

| Output | Logic |
|---|---|
| Pin 15 | p4, or p9 and p1 |
| Pin 16 | p4, or p9 and not p1 |

| Lines | p4 | p9 | p1 | Pins 15, 16 | Bank needed |
|---|---|---|---|---|---|
| 240 | 1 | – | – | 1 1 | 3 |
| 480 | 0 | 0 | – | 0 0 | 0 |
| 960 | 0 | 1 | 0 | 0 1 | 1 |
| 1920 | 0 | 1 | 1 | 1 0 | 2 |

p9 and p1 would be bits 1 and 0 of port 216. Those bits fit for every scan command in the program. *[F, I]* **This is not proven:** other GALs can be made to fit with more complicated wiring, p1 could also be bit 6 of port 218, and the source of p4 is unknown.

The other outputs support the idea. With p9 low, pins 14, 17 and 18 pass p5 without looking at p2, p3 or p8. With p9 high they pass it only at certain counts, and those differ with p1. That is what is needed to show every second or fourth line of a finer scan.

## Other chips

The logic is certain, the purpose is not. Neighbours are from the photo. *[D, P; purpose I]*

| Chip | Part | Neighbours | What the logic does | Likely purpose |
|---|---|---|---|---|
| U1 | PA00438 | Counters and selectors above U63–U66 | Four outputs decode p2–p5, p8, p11 while p1 is high. Pins 12 and 19 choose between p1 and p6 or p7, using p9. Pin 14 is always high | Sequencer for display or text memory |
| U2 | PA00441 | Same | Four small gates | Its control gates |
| U22 | PA00457 | Video memory U38, display DAC | Two pairs of active-low strobes, enabled by p1. Pins 17 and 18 = p6 and p7 | Video memory write strobes, one per byte |
| U32 | PA00458 | Video memory U38 | All six outputs recognise one state of p2–p7. Pins 13 and 16 also need p9 or p8 low. Pin 17 ignores p2, so it lasts twice as long | Video memory cycle |
| U29 | PA00442 | HC574 latches, HC541 buffers | AND gates and inverters on p1–p3 | Data path strobes |
| U31 | PA00447 | Printer buffers at NP6, SRAM U41 | Pins 14 and 17 = p1 and p7 | Printer or SRAM strobes |
| U84 | PA00437 | A/D converter U62, HC74, four RC delays | Three gated selectors, two buffers | A/D and averaging clocks |
| U96 | PA00450 | U81, HC541, 74F541 | Two state decodes with p8 and p9. Pin 15 is always low | Image memory arbitration |
| U99 | PA00451 | Same | Four gates, and three outputs that p9 switches off | Same |
| V1, V2 | PA00459, 460 | Memory address selectors | Outputs that p8 (V1) or p11 (V2) switches off. V1 uses the same 3-step pattern as V15 | Image memory timing |
| V13 | PA00452 | U99 | OR and AND-OR gates | Request combining |
| V25 | PA00439 | V26, crystal side | Two flip-flops clocked by p1. Pins 16 and 18 invert p2 and p3 when p7 is high | Synchroniser and polarity |
| V26 | PA00443 | V25 | Gates enabled while p1 and p2 are low | Clock gating |
| V37 | PA00455 | V27, V46 | A selector and two state decodes | TV timing glue |
| V39 | PA00467 | Counters V48, V54, V61 | Pin 18 high when p1–p6 are all high | Counter carry |
| V40 | PA00468A | V49, V55 | Six outputs. Low p11 and p12 force pins 14, 15 and 18 high, and pins 13, 16 and 17 depending on p6 or p7 | Image memory cycle |
| V42 | PA00440 | Comparators V7–V10, connector NP7 | p12, p13 and p19 choose which three neighbouring bits of p1–p8 must all be high | Selectable divider for the scan clock |
| V44 | PA00445 | Counters V43, V45, V50, V52, V59 | Each output recognises up to six single counts of a 12-bit input | Line sequence for the scan |
| V46 | PA00456 | Counters V28, V38, V47 | Same, with other counts | Frame sequence |
| V49, V55, V62 | PA00469, 470A, 471 | V40, DRAM | State decodes. V62 pin 16 is high when p1–p6 are all high, pin 15 when only p3 is low | Image memory cycle and end of burst |
| V51 | PA00446 | V44, V35, counters | Six mode inputs choose which of p3–p8 reach five outputs | Clock choice per scan mode |

For V44 and V46 I could not fix the order of the counter bits, so I give no count values.

## If a chip fails *[I]*

| Symptom | Look at |
|---|---|
| No live picture and no sync | V29, V14, V21, then the crystal |
| Picture present but rolling or torn | V21, V27, or V14, V29 |
| Vertical stripes or repeats every fifth of the picture width | V29-14, V23-15 |
| Bad horizontal bands in stored images, live picture good | The strobe table above |
| Everything stored is unstable and decays in seconds | Refresh: pin 8 of U83, V4, V32 and pin 9 of V15, V24, V30 |
| One scan speed bad, others good | V35, V42, V44, V51 |
| Settings from the PC ignored | U74, U75 |
| Noise or a wrong picture only on new images | U84 and the A/D converter |

All 38 chips are in sockets *[P]*. A contact problem is more likely than a failed GAL, so reseat them with the power off before anything else.

## Open questions

| Question | What settles it |
|---|---|
| Do V35 pins 15 and 16 select the U63/U64 bank? | Power off, continuity from V35 pins 16 and 15 to U63 pins 2 and 26 |
| Does the chip number come from U55? | Continuity from U55 pins 16–19 through the counters to pins 4–7 of U83 |
| How does the text from U50 reach the display DAC? The fuse maps alone do not show it. No GAL is recognisable as the text path | Continuity from the serial output of U50 to a GAL or to the DAC's overlay inputs. U1 and U2 are the closest |
| Is the TV timing right? | Scope the four points above. This also proves the bit order |
| What are V44 and V46 counting? | Continuity from their inputs to the counters next to them |
| Which line enables U74 and U75? | Continuity from pins 8 and 11 to connector NP1 |
