# NM board: 7 GALs (FIS CPU)

The NM board carries the NEC V50 processor that runs the image system. Its GALs choose which chip the processor talks to, and time the 512 KB of working memory.

> **Only terminus' machine has this board.** On Filipe's machine the same work is done by U19 on the [NP board](../../NP-image-memory/GALs/README.md#what-this-means-for-filipes-board).

**There is no schematic of this board.** The photo shows PP02181-4. Sheets 49 and 50 draw a later redesign. Pin names here come from the logic itself, from the ports the CPU program uses, and from signal names on those later sheets where the function is the same. Marks (D, F, P, S, I) are explained in the [index](../../GALs.md#how-far-to-trust-each-statement).

Full equations: [equations.txt](equations.txt). Pin names: [pins.json](pins.json).

| Chip | Part | Job | Confidence |
|---|---|---|---|
| U25 | PA00435 | Splits I/O into the 100 and 200 blocks | High |
| U22 | PA00434A | I/O decoder for this board (block 100) | High |
| U10 | PA00430 | Ports 200 and 202, and read direction towards the NP board | High for the ports, medium for the rest |
| U26 | PA00436 | Memory map, and byte steering for SCSI | High for the map, medium for the steering |
| U14 | PA00431 | Column strobes for the DRAM | Medium |
| U18 | PA00433 | Row strobes and read/write timing for the DRAM | Medium |
| U17 | PA00432 | Two small gates, probably a request or wait signal | Low |

## I/O map

Every port the program uses falls inside a decoded address, and no decoded port is unused. *[D, F]*

| Port | Direction | Chip, pin | Goes to |
|---|---|---|---|
| 100 | write | U22-16 | Mode latch that selects what the video memory window shows. Values 00–13 (memory chip), 1E, 1F (look-up tables), 9D (text), 80 (off) *[F]*. [What each selects](../../NP-image-memory/GALs/README.md#which-chip-number-is-which-memory-chip) |
| 120–13E | read, write | U22-18 | SCSI controller MB89352. 13F is left out |
| 140–142 | read, write | U22-13 | Serial port µPD71051 |
| 150 | read | U22-17 | Status. Bit 7 is polled before each video memory access *[F]*, bit 0 is probably printer busy *[I]* |
| 160 | write | U22-15 | Values 0 and 1. Probably the printer clock (PRN_CK) *[I]* |
| 170 | write | U22-14 | Probably the magnification latch (MAG_CS, to connector NM11) *[I]* |
| 200 | read | U10-15 | Switch with the SCSI ID. The program inverts it before loading the SCSI chip *[F]* |
| 202 | write | U10-17 | Serial line direction (COM_CTRL) *[I for the name]* |
| 210–22F | both | On the [NP board](../../NP-image-memory/GALs/README.md) | Image system registers and display DACs |

- U25 needs A10–A15 low, so the map does not repeat above 3FF.
- U22 does not look at A7. Ports 100–17F therefore also answer at 180–1FF. The program does not use the copies.
- U10 has only six address inputs besides A1, one short of the seven it would need to tell every address apart. One address bit is therefore ignored. It cannot be A4 or A5, because writes to 212 and 222 would then also reach port 202. **A7 is most likely,** as in U22 beside it. *[D, F; I]*
- U22 pin 1 must be high for every port except SCSI. It is taken to be DMAAK, the processor's DMA acknowledge: during DMA the address bus carries a memory address that must not look like a port. SCSI is the exception because it is the device doing the DMA. *[I, strong]*

## Memory map

| Address | Chip, pin | Contents |
|---|---|---|
| 00000–7FFFF | A19 low | DRAM, 512 KB |
| 80000–BFFFF | U26-12 | Window into video and image memory on the NP board |
| C0000–EFFFF | none | Not decoded by these chips |
| F0000–FFFFF | U26-13 | Program ROMs U28 and U31 |

The program uses segments 8000, 9000, A000 and B000 for the window, which matches. *[F]*

## Byte steering for SCSI (U26)

The SCSI chip has 8 data lines and the processor has 16. U26 opens one of two buffers:

| Output | Active when | Meaning |
|---|---|---|
| Pin 15 | SCSI selected by the program, or DMA with pins 5/9 = 0/1 | Direct path, low byte |
| Pin 18 | DMA with pins 5/9 = 1/0 | Crossed path, high byte |

Pins 5 and 9 are A0 and UBE in some order. *[I]*

## DRAM timing (U14, U18)

- U18 pins 14 and 19 are the row strobe, twice for drive strength. They go low for a memory cycle (pin 3) or for refresh (pin 4). Pin 12 is the inverse.
- U14 pins 14 and 19 are the two column strobes, one per byte. Pin 8 low pulls both down whatever the byte selection, which is how a "CAS before RAS" refresh works.
- U18 pin 18 switches the address from row to column. Pins 15 and 16 are read and write, passed only during a memory cycle.
- U18 pin 13 is the only flip-flop among these seven chips. It synchronises pin 7 to the clock on pin 1.

The logic fits standard DRAM timing. Which refresh and memory signals feed the pins is inferred.

## If a chip fails

| Chip | Expected effect *[I]* |
|---|---|
| U26, U14, U18 | The CPU cannot run at all: no ROM or no working memory. No image, no SCSI device on the PC |
| U25 | CPU runs, but no port answers. No SCSI device on the PC |
| U22 | Program hangs waiting for port 150 bit 7, or the PC cannot find the SCSI device. Serial link silent |
| U10 | Wrong SCSI ID, or the PC image program cannot control NP (all reads from the image system wrong) |
| U17 | Unclear, see below |

**Quick test:** a logic probe on U26 pin 13 should show activity right after power on. If it stays high, the CPU is not fetching its program. If it pulses once and stops, suspect the DRAM side.

## Open questions

| Question | What settles it |
|---|---|
| Is pin 1 of U22 and U26 DMAAK? | Power off, continuity to the V50's DMAAK pins |
| Is U10 pin 12 DMAAK or memory read? **DMAAK is more likely:** ports 200 and 202 need the pin high, exactly as U22 needs its pin 1. Pin 14 then goes low for a read from the image system by a port, or by DMA. In the emulator the program never read image memory itself, only the SCSI DMA did *[E, V1.32]* | Continuity from U10 pins 12 and 13 to U26 pins 1 and 12 |
| Does U10 invert its own select (pin 19 in, pin 16 out, back to pin 18)? | Continuity between U10 pins 16 and 18 |
| What does U17 do? Pin 15 goes low for (pin 2 low, 5 high, 8 high) or (pin 6 high, 9 low) | Continuity to the V50's READY, HLDRQ and interrupt pins |
| Is A7 the address bit that U10 ignores? | Continuity from U10 pins 1–5 and 7 to the address bus |
