# ACU: optional equipment interface (board AT, chip U44)

One folder per firmware version. Start with the version on your chip label.

| Version | Date in firmware | Dumped from | Documentation |
|---|---|---|---|
| 1.08 | 1998-10-23 | terminus | [V1.08](ACU-V1.08/README.md) |

**Looking for something else?** [Connect or build equipment](ACU-V1.08/5-interfaces.md) · [What Filipe's machine would need](#what-it-takes-to-add-the-board) · [Logic chips](GALs/README.md)

This is the only ACU dump. The board is optional. Filipe's microscope does not have it, and the aToms and 55555 sets list no ACU chip.

## A microscope without this board

Filipe's microscope (FFY00) has no AT board. **That is a normal configuration. Nothing has to be bridged, and it does not explain the failed pump-down.**

Marks: **S** = drawn on that schematic sheet, **F** = read in firmware, **E** = tested in the emulator, **P** = seen in a photo, **V** = Filipe's 2022 video, **I** = inferred.

### Why nothing is missing

The board belongs to an add-on kit, "5600-ACU" (PK02590), with its own cables W1 to W8 *[S: 61]*. The standard drawings show the machine complete without it:

| Function | Without AT | With AT |
|---|---|---|
| **EVAC power and pump relay** | **Cable W110: A-10 straight to FH9** *[S: 1, 43]* | W3 and W4: A-10 to AT6, AT7 to FH9 |
| EVAC RS485 | From the FIS board, NM7 to FH6 *[S: 43]* | The same. AT is not in this path |
| RS485 at EOS | CD3 to NM6. CD4 is a parallel option socket, left empty *[S: 21]* | AT2 plugs into CD4 |
| Reset | EOS and EVAC each have their own cable from the LV-PS. EVAC passes it on to the high voltage board (FH15 to BJ15), and that to the LV board (BJ14 to FP4). **CD14 is a free socket for options** *[S: 1, 12, 21, 57; P]* | One cable, AT4 to CD14. AT5 stays empty *[S: 61; P]* |
| Scan | Made and switched inside the CH board. CH5 and CH14 are option sockets, left empty *[S: 37]* | AT15 to CH5, AT14 to CH14 |
| Video to EOS (automatic functions) | DH13 straight to CD11 *[S: 39]* | The same, or AT12 to CD11 with the X-ray option |
| Regulator output AC10 | Empty *[S: 2]* | AT20 or AT8 |

### Does anything wait for the ACU?

**No, in everything that could be read.**

| Program | Finding |
|---|---|
| EVAC V2.07 | Vent inhibit is cleared at start (0B64) and set only by message 7401 (821C), which the ACU sends. Without an ACU it stays clear. *[F: good half of the dump. The missing half cannot be checked]* |
| EVAC V2.01 | The same *[F: 0B4C, 6EC0]* |
| EOS V1.34 | Listens for 72xx messages (42D4), but does not wait for them *[F]* |
| HT V1.21, LV V1.07 | No use of ACU messages found *[F: search for 72xx to 76xx]* |
| FIS V1.32 (terminus) | The ACU's address, 32, is optional. The bus starts without it. [Details](../NM-image-processor/FIS-V1.32/README.md) *[F]* |
| FIS V3.14 (Filipe) | The same *[F, E: [FIS V3.14](../NP-image-memory/FIS-V3.14/4-firmware.md)]* |
| PC software 5.26 | Asks address 32 for its version and goes on without an answer. The option menus depend on the announcements of the ACU *[PC: run with a simulated microscope]* |

### Could it cause the failed pump-down?

**No, going by the video.** The board or its cables would have to break FH9, and every group of wires there was working:

| FH9 pins | Seen working *[V]* |
|---|---|
| 10 and 9: +5 V | The firmware ran its sequence for about 10 s |
| 6 to 8: +24 V | V5 and V8 were driven and their LEDs, which show coil current, were on |
| 5 and 4: pump relay | RP1 ran |

It stopped in an ordered way at 10.46 s, which fits [fault 37](../FH-vacuum/EVAC-V2.01/3-troubleshooting.md#case-the-2022-failed-pump-down), not a loss of power. A poor contact at FH9 that fails only sometimes remains possible, but it would not explain that timing. *[I]*

### If the board was removed

The only two places where a removed ACU could leave a gap are the ones it was plugged *into*. **Switch off and unplug the mains before looking.**

| Check | Should be | If not |
|---|---|---|
| **FH9** on the EVAC board | One 10-wire cable, straight to A-10 on the power supply, firmly seated | A joint in the cable, or a cable from A-10 labelled W3, means the ACU was once fitted. W3 has the same plug and pin order as W110, so it can go straight into FH9 *[S: 1, 61]* |
| Continuity, both plugs disconnected | A-10 pin 1 to FH9 pin 1, and so on up to 10. A-10 pins 11 and 12 are unused | Repair the cable |
| **CD11** on the EOS board | Cable to the round socket DH13 on the video board | Automatic focus, contrast and brightness get no picture signal *[S: 39; I: effect]* |
| CD4, CD14, CH5, CH14, AC10 | Empty, or used by another option | A loose cable end from these can short out. AC10 carries +15 V and ±5 V. Unplug it at the live end *[S: 7, 21, 37]* |

**Photos of 2026-12-23:** CD4, CH5 and CH14 are empty and CD11 has its cable. The socket CD14 is mostly hidden behind cables, and no wire can be seen going into it. BJ14 and BJ15 have the cables of a normal LV machine. The place of the AT board, above the CH board, is empty. FH9's cable marking and AC10 cannot be seen. So far nothing points to a removed ACU.

If all standard cables are original and no option socket has a cable, the ACU was most likely never fitted. *[I]*

### What the microscope cannot do without it

- External scan, X-ray analyser control, automatic Faraday cup, and vent interlock or HT READY contacts for external equipment.
- **Do not send `5A 01`** (external scan) with nothing connected to CH5. Input CH5 is tied to 0 V through 1 kΩ, so the beam would stop at one point of the specimen. *[S: 37; I]*
- **A detector that needs the vent interlock is not protected.**

You can still [record images with your own digitiser](ACU-V1.08/5-interfaces.md#record-images-without-an-at-board), and with some work [drive the beam](ACU-V1.08/5-interfaces.md#drive-the-beam-without-an-at-board).

## What it takes to add the board

**Electrically and in software Filipe's machine is ready for it.** ACU V1.08 was run on one simulated bus with FIS V3.14, AUTO V2.05, EOS V1.34, HT V1.21 and EVAC V2.01. It starts, blocks venting and takes over the scan. *[E: [real-bus.txt](ACU-V1.08/listings/real-bus.txt)]* EVAC V2.07 handles the same two messages, but only half of its program could be read. *[F: 8200–8224]*

| Part | What to look for |
|---|---|
| Board | "ATT CPU B.", PK02591. Label on terminus' machine: MP-66230 |
| Chips on it | U44 labelled PS00021 (ACU), the GALs U22, U23, U36, U37. All are dumped, so a board with missing chips can be repaired |
| Cables, kit PK02590 | See the table below. W3 and W4 are not strictly needed: AT6 only needs power, and FH9 can keep its cable if the board gets +5 V and +24 V in another way *[I]*. **W5 is always needed:** without it the ACU finds no option *[S: 63, 65]* |
| For external scan | The ES board PK02321 with its rear panel (kit PK02320), and cables AT10–ES5, AT17–ES4, AT21–ES6 |
| For the vent interlock | Cable 5600-VSITF, PK02340, with its **two shorting plugs** |
| Mounting | terminus' board sits above the CH board and to the right of the CD board. In Filipe's photo this place is empty and has four holes that seem to fit *[P; I]* |

| Cable | From | To | Pins |
|---|---|---|---|
| W1 | AT2 | CD4 (RS485) | 3, 2, 1 shield |
| W2 | AT4 | CD14 (reset). [Nothing else moves](#reset) | 3, 2, 1 shield |
| W3 | AT6 | A-10 on the power supply | 10-way, straight |
| W4 | AT7 | FH9 on the EVAC board | 10-way, straight |
| W5 | AT20 | AC10 (±5 V) | 5-way, straight |
| W6 | AT13 | DH11 on the video board | 3 signal, 1 shield |
| W7 | AT15 | CH5 on the scan board | 5, 4, 3, 2, 1 |
| W8 | AT2 | LN17. Only with the photo option | |

*[S: 61]*

### Reset

**Plug W2 between AT4 and CD14, and leave every other reset cable where it is.** terminus' machine, also an LV with an AT board, is wired exactly so: grey cable from CD14 to AT4, AT5 empty, FH15's coloured cable on BJ15, a grey cable on BJ14. *[P: AT, CD, BJ]*

```
START ─ LV-PS ─┬─ A-15 ─ CD2 ═ CD14 ─ W2 ─ AT4 ═ AT5 (free)
               ├─ A-16 ─ image memory
               └─ A-17 ─ FH5 ═ FH15 ─ BJ15 ═ BJ14 ─ FP4      unchanged
```

- `═` means joined on the board, so START then resets the ACU together with the others. *[S: 6, 10, 21, 62]*
- Sheets 15 and 18 name CD14 on BJ14. That does not fit an LV machine, where BJ14 goes to FP4. *[S: 57]*
- **Home-made cable:** 3 to 3 (+5 V), 2 to 2 (reset), shield on pin 1. **Do not reverse it:** diode D16 would then short the +5 V of PS3 for as long as START is held. *[S: 6, 10, 62]*
- **Test, power off, mains unplugged:** CD2 pin 2 to AT4 pin 2 and CD2 pin 3 to AT4 pin 3 read about 0 Ω. Pin 2 to pin 3 is not shorted.
- **Without W2** the ACU still starts at power-on, through U41. But START no longer resets it. The image memory restarts and the ACU does not, so the options are probably missing in the PC until the power goes off and on. *[S: 62; E: `real_bus`; I: PC]*
- While START is held, the lamp of optocoupler PC17 gets about 80 mA through R67, 47 Ω *[C; P: R67]*. That is a lot for this small part, so do not hold START for longer than needed. *[I]*

**Steps:**

1. Photograph every plug, then switch off and unplug the mains.
2. **Set S1 before the first start:** ON only for what is really connected. S1-3 (vent interlock) ON without the cable and both shorting plugs blocks venting from the first HT READY.
3. Before plugging AT6, check that +5 V is not shorted to TM4 (its 0 V), and +24 V not to TM1. All lugs are printed GRD ([which is which](../../Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield)).
4. Connect W1, W2, power and W5 first, with S1 all OFF. Start the machine and the PC program. Ask for the version of address 32. The answer is 1.08. PC software 4.04 asks too early after a cold start: close and start it once more. A missing answer only leaves the version empty in the program *[PC]*.
5. Then switch on one option after another.

**Two things to accept:** once the board has been found on the bus, the bus stops if the board fails or is unplugged. And the vent block has [gaps](ACU-V1.08/5-interfaces.md#vent-lock-at16).

**No setting is needed in the PC software.** It reads once, about 5 s after its start-up kV, which options are there, and makes their menus active. *[PC: 5.26 run with a simulated microscope]*

## Firmware sets and PC software

Supplied by Filipe on 2026-12-23. All chips carry the part number shown in the heading.

| Set | PC software | EOS<br/>CD-U17, PS00011 | EVAC<br/>FH-U16, PS00009 | HT<br/>BJ-U21, PS00010 | LV<br/>FP-U9, PS00015 | ACU<br/>AT-U44, PS00021 |
|---|---|---|---|---|---|---|
| aToms | 5.50 | 1.34 | 2.07 | 1.21 | 1.07 | not listed |
| FFY00 | 5.26 | 1.34 | 2.07 | 1.21 | 1.07 | not listed |
| 55555 | 1.23.0.4 | 1.19 | 1.14 | 1.13 | not listed | not listed |
| **terminus** | unknown | 1.23 | 2.01 | 1.18 | 1.04 | **1.08** |

The analysis of ACU V1.08 uses the terminus versions of EVAC and EOS for the other end of the bus. Its behaviour with Filipe's newer versions was checked in the simulation above.
