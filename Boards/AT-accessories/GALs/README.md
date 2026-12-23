# AT board: 4 GALs (ACU option)

The AT board carries an H8/338 (ACU, U44) that controls add-ons. The GALs pass its bus either to the board's own circuits or to an external connector.

Pin names are read from sheets 62–65 (drawing PK02591). Part numbers and positions match the photo, but the board number is not readable there. *[S, P]* Marks are explained in the [index](../../GALs.md#how-far-to-trust-each-statement).

Full equations: [equations.txt](equations.txt). Pin names: [pins.json](pins.json).

| Chip | Part | Sheet | Job |
|---|---|---|---|
| U36 | PA00492 | 62 | Internal or external bus |
| U37 | PA00493 | 62 | Selects one of four internal groups |
| U22 | PA00490 | 63 | Horizontal and vertical D/A converters |
| U23 | PA00491 | 63 | Relays, 24 V outputs, status inputs, DIP switch |

## How the processor reaches a chip

The H8 has no address bus to these parts. It drives them through port pins: port 1 carries address and data in turn, and port 3 carries the control lines. *[S]*

| Port 3 bit | Signal | Meaning |
|---|---|---|
| 7 | EXT | 1 = external connector, 0 = this board |
| 6, 5, 4 | RD, WE, AL | Read, write, address latch. All active low |
| 3–0 | ADD3–ADD0 | Group |

| EXT | ADD | Result |
|---|---|---|
| 0 | 0, 1, 2 | Internal groups CD0, CD1, CD2. LED "INT" on |
| 0 | 3 | Group CD3 (U37 pin 16). Spare, see below |
| 0 | 4–6 | Bus opens, but no group is selected |
| 1 | 7 | External bus opens. LED "EXT" on |
| Other values | | Nothing selected |

RD, WE and AL reach the external side whenever EXT is 1, and the internal side whenever it is 0, whatever ADD is. *[D]*

## Internal addresses

| Group | Address | Direction | Chip, pin | Goes to |
|---|---|---|---|---|
| CD0 | 00 | read | U23-16 | DIP switch S1 |
| CD0 | 80 | write | U23-17 | Latch U20: 24 V outputs AT18 and AT19, through PC1 and PC2 |
| CD1 | 10–13 | write | U22-15 | Horizontal D/A U14. A0 and A1 pick channel and half |
| CD1 | 18–1B | any | U22-17 | Update horizontal outputs |
| CD1 | 20–23 | write | U22-14 | Vertical D/A U9 |
| CD1 | 28–2B | any | U22-16 | Update vertical outputs |
| CD1 | 28–2B | write | U22-13 | Latch U21. The program uses 2A |
| CD2 | 00 | write | U23-14 | Latch U24: ES1, ES0 and relays RY1, RY2 |
| CD2 | 80 | read | U23-15 | Inputs ES_SL0–2, RY3 and RY4 (vent lock), PC3 |

- The D/A converters take 12 bits in two writes. Nothing changes at the output until the update address is used, so both channels move together.
- **Writing 28 does two things at once:** it updates the vertical D/A and loads latch U21. The update pins have no read or write qualifier. *[D]*
- U23 compares A2–A7 only, so addresses repeat for A0 and A1.

### Checked against the ACU program (V1.08)

**The program uses exactly these addresses and no others.**

- **All bus traffic goes through two routines**, 2410 (write) and 25CC (read). Nothing else writes to ports 1 or 3. *[F]*
- **They are called from 40 places.** All use groups CD0, CD1 or CD2 with an address from the table. The external bus and groups 4 to 6 are never used. *[F: every call read]*
- **Every bus state was fed to the equations** in 19 emulator scenarios, about 166,000 states. Each access activated the expected chip select and no other. The nine selects of U22 and U23 were all used. *[E: [check_bus.py](../ACU-V1.08/tools/check_bus.py)]*
- **Each D/A value takes three steps:** high half at 12, 13, 22 or 23, low half at 10, 11, 20 or 21, then the update address, 18 or 28.
- **The double action of 28–2B really happens** at every write to U21. It does no harm, because the vertical D/A then already holds its last complete value.

**Group CD3 is a spare.** The line runs through U33 and optocoupler PC16 to pull-up RB6 and ends there. On the drawing it has no name after RB6, and no chip takes it. The program never selects it. *[S: 62, 63; F]*

## If a chip fails *[I]*

| Chip | Expected effect |
|---|---|
| U36 | No add-on responds. LEDs INT and EXT stay off, or both sides open and data is corrupted |
| U37 | External devices work, everything on this board is dead |
| U22 | Horizontal or vertical D/A stuck at one value. The rest works |
| U23 | Wrong DIP switch reading, relays or 24 V outputs dead, vent lock state wrong |

**Quick test:** the INT LED is lit only about 0.2 % of the time, so look for a very faint glow in the dark, or use a logic probe. It stays dark until the EOS board has sent its start message *[E]*. If the bus works and only one function is dead, check the output pin in the table with a logic probe.

## Open questions

| Question | What settles it |
|---|---|
| Is the handwritten scan amplifier on the solder side? The other changes [are answered](../ACU-V1.08/1-hardware.md#handwritten-changes-on-the-drawing) | Look at the back of the board near U2 and U19 |
