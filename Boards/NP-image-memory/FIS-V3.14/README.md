# FIS CPU V3.14 (Filipe's machine): the board, and how to read the program

**V3.14 has not been dumped, so what this program does is unknown.** This page covers only what the chip labels, the board photo and the drawings show. Nothing here is filled in from V1.32.

The FIS CPU connects the PC to the microscope and is the master of the RS485 bus between the boards. In Filipe's machine it is on the NP board. There is no NM board.

| Page | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Processor, chips, connectors, LEDs, switch S1, checks without a dump |
| This page | Which version is where, what carries over from V1.32, how to read U20 and U21 |

## Two machines, two designs

| | Filipe (FFY00) | terminus |
|---|---|---|
| Board | NP PP02183-1 | NM PP02181-4, together with NP PP02182-3 |
| Program chips | **NP U20 and U21** | NM U28 and U31 |
| Version | **3.14** | 1.32, 1999-07-19 |
| Label | TR0101-001 55/56, V50-FIS | TR0101-001 |
| SCSI chip | NEC uPD72611 (U8) | Fujitsu MB89352A (U2) |
| Working memory | 256 KB static RAM (U63, U64) | 512 KB dynamic RAM (U34) |
| Port and memory selection | Inside the programmable chip U19 | GALs |
| Drawings | Sheets 48–56 | None |
| PC software | 5.26 | unknown |
| Documentation | This folder | [FIS V1.32](../../NM-image-processor/FIS-V1.32/README.md) |

*[P: both board photos; S: 49, 50, 52]*

![Program chips U20 and U21](../../../sem-ffy00-photos/np-u20-u21.jpg)

> **Do not put V1.32 into this board, or V3.14 into an NM board.** V1.32 controls the Fujitsu SCSI chip register by register, and this board has a different one. The PC would not find the microscope. *[F: F26E9 in V1.32; S: 52; the result is I]*

## What of V1.32 can be used here

| Subject | For this machine |
|---|---|
| Bus wiring, speed, connectors NM6 and NM7 | **Yes.** Drawn for this board *[S: 48, 49]* |
| Frame format on the bus | **Yes, very likely.** Filipe's EOS, HT and LV programs use the same one *[F: those programs]* |
| Bus start only after EOS, HT, AUTO and EVAC have answered | **Not known.** Listen on the bus to find out |
| A lost optional board, such as LV, stops the bus until a reset | **Not known** |
| Pump-down starts by itself if the PC is silent; front panel comes back after 2.5 s | **Not known** |
| SCSI commands | **Only partly.** PC software 5.26 sends board commands with `FA`, which V1.32 does not have. That V3.14 accepts it is *[I]* |
| Register numbers | 5.26 has names for them, so its names fit better than V1.32's own list *[D]* |
| Port addresses, 200 for example | **Not known.** They are decided inside U19. Do not write to ports with the PC tools |
| Hang after an interrupted SCSI transfer | **Not known.** The SCSI chip and its driver code differ |
| Routine addresses, variables, listings | **No** |

## Reading U20 and U21

Both are **M27C512** chips (64 KB, 28 pins) in sockets. *[P]* U20 holds the even bytes and U21 the odd ones. *[S: 50, U20 on D0–D7, U21 on D8–D15]*

1. Switch the microscope off and unplug it. Wear a grounded wrist strap.
2. **Take a picture first** that shows both chips, their labels and the notch at one end. The two chips look the same, and swapped chips do not run.
3. Lift one chip evenly from both ends. Do one at a time.
4. **Leave the label on.** There is a window under it, and ultraviolet light erases the chip.
5. In the programmer choose **ST M27C512**. Only read. Never use erase or program.
6. Read each chip twice, and take it out of the programmer between the two reads. Save as:
   - `FIS-NP-U20-V3.14-TR0101-001.bin`
   - `FIS-NP-U21-V3.14-TR0101-001.bin`
7. Check the files before you put the chips back. Run this in `Tools`, with your own paths:

```bash
python3 v50join.py FIS-NP-U20-V3.14-TR0101-001.bin FIS-NP-U21-V3.14-TR0101-001.bin fis314.bin
```

```bash
python3 v50join.py --again first-read-U20.bin second-read-U20.bin
```

A good pair gives `even ok`, `odd ok` and `start ok`. The script finds address and data lines without contact, empty files and swapped chips. The first is the fault that spoiled the EVAC V2.07 dump. It was tested on the V1.32 pair and on copies with these faults built in.

8. Put the chips back with the notch as in your picture. Check that no pin is bent under the chip.

If the programmer is out anyway, also read **CD U22 and U23** (AUTO V2.05) in the same way, with U22 as the even chip.

The other program-like chips on this board hold tables and settings, not the FIS program: U33 to U36, U70, U29 and U65. They are less urgent. If U29 or U65 ever fails, the board cannot work without a copy.

## What the dump will answer

| Question | Why it matters |
|---|---|
| Which boards must answer before the bus starts? | One dead board could stop all communication |
| Does it know `FA`, and what does the second header byte do? | Needed for any own control software |
| What does switch S1 set? | Its positions could then be checked |
| What happens if the PC is silent or crashes? | Safety of the pump-down and the panel |
| Date and version text | Fits it into the history of the other programs |

## Marks

**S: sheet** = drawn on that schematic sheet (PDF page = sheet + 3). **P** = seen in the photo. **F** = read in the named firmware. **D** = read in PC software 5.26. **I** = inferred. Nothing here has been measured.
