# Hardware

Board CD is "EOS I/O", drawing PK02161, sheets 19 to 23. EOS is U17, an H8/338. The V50 processor U14 (AUTO, automatic functions) and its chips are a separate system on the same board.

The firmware uses the same addresses and pins as V1.23, plus one new pin, P4.0. *[F: 53D8, 9FB0; E: all]*

## Signal path

```
PC side -- RS485 (CD3) -- U2 -- U17 EOS --+-- CD6 -- CE  lenses, stigmators, gun alignment
                                         +-- CD5 -- CF  scan drive, magnification, image shift
                              U14 V50 ----+-- CD7 -- DH  detectors, contrast, brightness
                                         +-- CD9 -- CH  scan generator
                                         +-- CD8 --     option
```

## U17 pins

| Port (pin) | Signal | Use | Used by firmware |
|---|---|---|---|
| P1.0–P1.2 (78–76) | EXT_A, B, C | Selects the board, 0 to 4 | Yes |
| P1.3 (75) | CS_G2 | Board select, active low | Yes |
| P1.4 (74) | WR_G2 | Data strobe, active low | Yes |
| P1.5 (73) | AL_G2 | Address strobe, active low | Yes |
| P1.6 (72) | V50-ENA | Input from the V50 side | No |
| P1.7 (71) | H8-ENA | 0: EOS drives the bus. 1: V50 does | Yes |
| P3 (79–84, 1, 3) | AD0–AD7 | Address, then data | Yes |
| P2.6, P2.7 (62, 61) | DE, RE | RS485 transceiver U2 | Yes |
| P5.0, P5.1 (22, 21) | TxD, RxD | RS485 data | Yes |
| P6.4 (37) | MONI | LED LD1, green. **0 = lit** | Yes |
| P6.5 (38) | B-BLK | Beam blanking. 0 = blanked | Yes |
| P6.0–P6.3 (33–36) | ACCV, FIL, GB-C, GB-F | Outputs | Never changed after start-up |
| P2.5 (63) | AD-WE | Output | Never changed after start-up |
| **P4.0 (52)** | None on sheet 19 | **New in V1.34.** Probably the chamber camera or its light (I) | Yes, command 79 |
| P8.0, P8.1 (5, 6) | EVAC, FIL-MON | Inputs | **Never read** |

*[S: sheet 19; F: 53D8 sets the directions, 4390 drives the bus, 2B94 blanks]*

**P4.0 is not connected on the drawing** (sheet 19, revision C, 1998-03-30). It is low after start-up, 7901 sets it high and 7900 sets it low. The PC program sends these when the *Specimen Chamber Scope* is switched. If the machine uses it, there must be a wire or a changed board. The photo shows no wire at pin 52 on the component side. Pin 52 is on the lower edge of the socket, second from the right. *[P: CD; F: 616E, 9FB0; S: sheet 19; E: `p40`; W: sem_SetScsMode]*

Clock: X1, 19.6608 MHz. Reset: U1 (PST518) at power-up, or from outside through CD2 and opto-coupler PC1. *[S: sheets 19, 21]*

The CD board blanks the beam from two sources, joined together: P6.5, and an external input on CD1 through opto-coupler PC2. A blanked beam does not have to come from EOS. *[S: sheet 20]*

## Connectors of the CD board

| Connector | Goes to | Purpose |
|---|---|---|
| CD1 | Option | External beam blanking |
| CD2 | Board PK02100, A15 | Reset |
| CD3 | Board PK02181, NM6 | RS485. Pin 3 +, pin 2 −. **Pin 1 is only the shield,** wired to lug TM2. It is not the 0 V of the board, so do not use it as the ground of a recorder ([where to connect](../../../Communication/inter-board-bus/1-wiring.md)) |
| CD4 | Option | RS485, in parallel with CD3 |
| CD5 | CF5 | Scan drive |
| CD6 | CE9 | Lenses, and beam blanking on pin B7 |
| CD7 | DH8 | Video |
| CD8 | Option | Expansion |
| CD9 | CH10 | Scan generator |

*[S: sheets 20, 21]*. U17 and the V50 share the same two RS485 wires. *[S: sheets 19, 21]*

## How EOS writes to a board

Each write puts an address on AD0–AD7 with AL, then data with WR. A 12-bit value needs the high byte (address + 2), the low byte, then a write to an update address, which makes the DAC output change. *[F: 4390; E: all]*

All addresses and values below are hexadecimal.

### Lenses, board CE (group 0), sheets 28–31 or 24–27

| Address / update | Chip | Sets | Test point |
|---|---|---|---|
| 01 / 20 | U8 B | ACC reference. Scales every lens with kV | TP16 |
| 04 / 24 | U7 A | Objective lens, coarse | TP4 |
| 00 / 20 | U8 A | Objective lens, fine | |
| 05 / 24 | U7 B | Condenser lens CL1 (probe current) | TP3 |
| 08 / 28 | U42 A | Autofocus coil (AFC), output CE7 | TP14 |
| 09 / 28 | U42 B | Focus wobbler or dynamic focus amplitude | |
| 0C, 0D / 2C | U32 A, B | Stigmators | TP15, TP17 |
| 10 | U22 | Bit 0: 0 wobbler, 1 dynamic focus, 1 EMP, 2–4 dynamic focus range | The wobbler reaches only the objective lens. *[S: sheets 28, 29]* |
| 30, 34 | U15 A, U21 A | Gun shift X, Y. **PK02132 only** | |
| 31, 35 | U15 B, U21 B | Gun tilt X, Y. **PK02132 only** | |
| 14 | None found | Bit 7 is 1 while EMP mode is on (77D1). The address decodes to U34 pin 10, which is not connected on sheet 28. The photo shows nothing added there | |

The second condenser, CL2, has no DAC. It follows the ACC reference alone.

**Two versions of the lens board exist, with the same number PP02132-2.** PK02132 (sheets 28–31, JSM-5600) has gun alignment. PK02137 (sheets 24–27, JSM-5500) has not. Look for plug CE4 and the four 2.2 Ω resistors R20, R30, R40 and R50. Filipe's board has them ([photo of all boards](../../../sem-ffy00-photos.md#boards)). *[S: sheet 24; P]* On PK02137, EOS still accepts gun alignment commands and answers as if they worked, and it cannot blank the beam with 4701, because the switches for it are not connected. *[S: sheet 25]*

### Scan drive, board CF (group 1), PK02133, sheets 32–34

| Address / update | Chip | Sets |
|---|---|---|
| 40, 41 / 60 | U11 A, B | Magnification, both axes. Always equal |
| 50 | U20 | Scan range relays, bits 0 and 1 |
| 44, 45 / 78 | U24 A, B | Image shift. Output CF4, TP11 (V) and TP9 (H) |
| 54, 55 | U8 A, B | V offset, V gain |
| 58, 59 | U4 A, B | H offset, H gain |
| 74, 75 | U16 A, B | Alignment of the autofocus coil |

| Range bits | Relays | Sense resistor switch, H / V | Range | Magnification, 30 kV, WD about 26 mm |
|---|---|---|---|---|
| 1 | RY4, RY6 | PC1 / PC2 | ×1 | Below 140 |
| 2 | RY3, RY5 | PC5 / PC6 | ×10 | 140 to 1,300 |
| 3 | RY2 | PC3 / PC4 | ×100 | 1,400 to 13,000 |
| 0 | RY1 | None | ×1000 | 14,000 and above |

*[S: sheet 34; E: `mag`]*. The change points move with working distance: at 9.5 mm they are ×180, ×1,800 and ×18,000. *[E]*

The power amplifiers are U1 (horizontal) and U2 (vertical), both PA45 on ±48 V. They drive the scan coils through CF9. Fuses F1 and F2 (H) and F3 and F4 (V) are 2 A. TP1 is H and TP2 is V. *[S: sheet 34]*

### Video, board DH (group 2), PK02143, sheets 40–42

| Address / update | Chip | Sets | Test point |
|---|---|---|---|
| A0 | U9 | Bits 0–1 signal input, 2–3 noise filter, 7 invert relay RY1. Bit 6 is new: 1 while the LVSE detector is on. It is U9 pin 18, not connected on the drawing, and the photo shows no added wire | |
| A4, A8 | U1 | PMT high voltage control, low and high byte, inverted. 0–6 V on DH2 | TP2 |
| AC / C0 | U22 A | Video gain (contrast) | TP10 |
| AD / C0 | U22 B | Brightness | TP9 |
| B0 | U13 | Backscatter detector: gain 0–2, segments 3–7 (bit 7 = shadow) | |
| B4, B8 | U11 | Second detector high voltage, option, DH1 | TP4 |
| BC, BD / C4 | U19 A, B | Shadow contrast, COMPO brightness. With LVSE: contrast, and brightness inverted | |
| C8 | | Option connector DH21 | |

Signal input: 0 PMT, 1 AUX, 2 backscatter TOPO, 3 backscatter COMPO.

**DH16 (AUX) has no cable in the photo.** LVSE and the other AUX signals then give no image, whatever EOS does. DH15 (PMT), DH17 and DH18 (backscatter) have cables. *[P: DH]*

The PMT control voltage also needs *PMT_ON from the HT board, on DH20 from BJ11. **EOS cannot switch the PMT on by itself.** *[S: sheets 40–42]*

### Scan generator, board CH (group 3), PK02134, sheets 35–38

| Address / update | Chip | Sets |
|---|---|---|
| 80 | U49 | Bit 2 and 3: H-SM0, H-SM1. Bit 4: 50/60 Hz. Bit 7: EMP |
| 84 | U46 | Bit 0 H-SPOT, 1 V-SPOT, 2 CROSS, 3 EX-SCAN, 4 LSP, 5 AUTO |
| 88 | U41 | Bit 0 EXOUT-ON, 1 WOB-ON, 2 WOB-SET, 3 WOB-SNGL, 4 WOB-STRT, 5 DFU-ON |
| 8C, 8D / AC | U28 | H size, H position |
| 90, 91 / B0 | U24 | V size, V position |
| 94, 95 / A0 | U14 | Scan size correction for kV and lens current |
| 98, 99 / A4 and 9C, 9D / A8 | CH12 | Scan rotation, option SRT |

**V1.34 uses bits 4 and 7 of address 80. V1.23 never did.**

- **Bit 4** is 1 for 60 Hz and 0 for 50 Hz. It selects the resistors for the horizontal ramp (multiplexer U44) in SLOW3 and the photo modes. SLOW1 and SLOW2 use the same resistors for both.
- **Bit 7** is 1 for normal scanning and 0 for EMP mode. At 0 it does two things:
  - U45 opens a switch in U48, which puts R74 (78.7 kΩ) in series with R75 (23.2 kΩ). The ramp of SLOW1 and SLOW2 gets slower. Other modes do not use these resistors.
  - GAL U29 pin 18 (SCAN12) goes high, and U48 connects R56 to amplifier U26. This changes the level of the horizontal ramp in every mode.
- **Bits 2 and 3 together** switch relay RY1, and with it the ramp capacitors, through U29 pin 19. EMP has no part in that.

The EMP line was added to the drawing in revision G, 2000-05-12. An older CH board may not have it.

**Filipe's board almost certainly has it.** *[P: CH; S: sheet 36; the conclusion is I]*

- Two resistors stand upright, in series, in the place of R71. The drawing has R102 added in series with R71 in revision I, 2000-08-11, which is later than the EMP change.
- The colours of R74 and R75 fit the new values, 78.7 kΩ and 23.2 kΩ. The terminus board has other values there, and R71 is one flat resistor.
- U29 is PA00422B, the version with the EMP function.
- R97 itself is not visible. The board has no printed place for it, so it is probably on the solder side.

*[F: 741C, 6228; S: sheets 35, 36; U29: decoded from Filipe's own chip, PA00422B, see the [CH logic chips](../../CH-scan-generator/GALs/README.md)]*
