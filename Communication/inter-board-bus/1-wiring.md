# Wiring

## Cables

```
PC ── SCSI ── FIS board ── NM6 ─── CD3  CD board (EOS and AUTO)
               │                   CD4 ─── AT2  AT board (ACU, option)
               │                           AT3  free
               └── NM7 ─── FH6  FH board (EVAC)
                           FH7 ─── BJ12  BJ board (HT)
                                   BJ13 ─── FP6  FP board (LV, option)
                                            FP7  free
```

*[S: 43, 48, 49, 61]* Both arms are one electrical line: NM6 and NM7 are joined on the FIS board, and so are the two connectors on each other board. A board without power does not break the line, an unplugged cable does.

- **The FIS board** is NM in terminus' machine and NP in Filipe's. The connectors are called NM6 and NM7 in both. *[S: 49]*
- **On the CD board** EOS (driver U2) and AUTO (driver U3) share the same pair. *[S: 19, 21]*
- **With a PRD option**, AT2 is fed from LN17 through cable W8 and not from CD4. *[S: 61, note]*
- **On terminus' NM board the socket NM7 is empty in the photo.** FH6 has its cable. It was probably unplugged for the photo. *[P, I]*
- Sheet 44 labels FH6 with another source, "CD4". Sheets 43 and 48 show NM7. *[S]*

## Pins

Every bus connector has 3 pins. Pins 2 and 3 are the same on all boards, **pin 1 is not.** *[S: 15, 19, 21, 44, 49, 59, 62]*

| Pin | Driver chip ADM485 | JEOL's name | At rest | USB adapter |
|---|---|---|---|---|
| 1 | [Depends on the board](#pin-1) | GUARD or GND | 0 V | GND |
| 2 | A (pin 6) | − | higher | A, or D+ |
| 3 | B (pin 7) | + | lower | B, or D− |

**Go by the pin number, not by + and −.** On the adapter go by D+ and D−. Some makers swap the letters A and B, FTDI for one. The wrong way round does no harm, it only shows nonsense. Swap the two wires then.

### Pin 1

| Connectors | Printed name | Joined to, on the board | Sheet |
|---|---|---|---|
| **FP6, FP7** | GND | **0 V** | 59 |
| **FH6, FH7** | GUARD | **0 V** | 44 |
| **AT2, AT3** | none | **0 V** | 62 |
| CD3, CD4 | GUARD | Shield, lug TM2. **Not 0 V** | 21 |
| BJ12, BJ13 | GUARD | Shield. **Not 0 V** | 15 |
| NM6, NM7 on Filipe's NP | none | **Only to each other** | 49 |

*[S]* Terminus' NM is not in the book.

**The cables join all these pins.** So CD4 pin 1 reaches 0 V only through the cables CD3 to NM6 and NM7 to FH6. *[I]* Check it with an ohmmeter before you use it as a ground, against lug TM1 of the CD board.

**⚠ The reset plugs look the same but are no ground.** On FP4 and FP5 pin 1 runs only from plug to plug, not to the 0 V of the FP board. *[S: 60]* On BJ14 and BJ15 it is the shield. *[S: 15]*

Wire colours in terminus' photos: brown, red, black on NM6, CD3 and FH6. Brown, white, black on CD4, AT2, FH7, BJ12 and FP6. *[P]*

## Resistors

| Resistor | Where | Purpose |
|---|---|---|
| R51, R50, 10 kΩ | BJ board | Hold the idle level: A to +5 V, B to 0 V *[S: 15]* |
| R5, R6, 4.7 kΩ | NP board with FIS | The same *[S: 49]*. Terminus' NM has two similar resistors, R8 and R9, beside its driver *[P, I]* |
| R10, 150 Ω | On a plug in BJ13 | Terminator, only without an LV board *[S: 12]* |

- CD, FH, FP and AT have no such resistors. *[S: 19, 21, 44, 59, 62]*
- **With an LV board the cable to FP6 takes the place of the plug.** No terminator was found on the drawings of FP. **None is needed:** TI gives 200 kbit/s as the limit for short lines without one, and this bus has 9.6. *[[source](../../Research/communication.md#the-driver-chip-and-the-line)]*

## Driver chips and LEDs

| Board | Processor | Driver on | Receiver off | Activity LED |
|---|---|---|---|---|
| NM (terminus) | V50 | port 202 | port 202 | LD2 send, LD1 receive *[P, I]* |
| NP with FIS | V50 | port 202, through U15A | port 202, through U13B | LD1, LD2 through dividers U16 and U14 *[S: 49]* |
| CD, AUTO | V50 | port 06 bit 0 | port 06 bit 1 | LD2, orange *[S: 21]* |
| CD, EOS | H8/338 | P2.6 | P2.7 | |
| BJ, HT | H8/338 | P2.6 | P2.7 | |
| FH, EVAC | H8/338 | P2.6 | P2.7 | LD4 *[S: 44]* |
| FP, LV | H8/338 | P9.5 | P9.4 | |
| AT, ACU | H8/338 | P6.0 | P6.1 | |

*[F: the send interrupts, see [2-protocol.md](2-protocol.md#where-it-is-in-the-firmware)]*

**The LEDs are driven by dividers.** They change once per many characters. A steady flicker means traffic, not that the traffic is good. *[S: 21, 44, 49]*

**On the V50 boards the driver switches on at the first falling edge of the data**, through a flip-flop. That is why their transmissions start clean, see [what an adapter sees](2-protocol.md#extra-bytes). *[S: 21, 49]* For terminus' NM this is inferred.
