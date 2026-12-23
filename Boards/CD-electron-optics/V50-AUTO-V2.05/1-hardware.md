# Hardware

The V50 is on board CD (EOS I/O B., PK02161), sheets 19 to 23. Filipe's board is marked PP02161-2. The program uses the hardware in the same way as V1.24. New are the two outputs for the low vacuum detector, below. EOS (U17) is on the same board. The two share the outputs to the lens, scan and video boards, but only one can use them at a time.

```mermaid
flowchart LR
  FIS[FIS CPU, bus master] <-->|RS485| V50[V50, U14]
  EOS[EOS, U17] <-->|RS485| FIS
  DH[Video board DH] -->|CD11| ADC[A/D, U58]
  Z[Z sensor] -->|CD12| ADC
  ADC -->|samples| RAM[RAM U28, U29]
  RAM --- V50
  V50 --> PAT[Scan pattern U65, U75, U74]
  PAT -->|CD13| CH[Scan generator CH]
  V50 --> BUS{Shared bus, U34}
  EOS --> BUS
  BUS --> CE[Lens CE] & CF[Scan drive CF] & DH & CH
```

## Processor

| Part | What | Source |
|---|---|---|
| U14 | NEC V50HL, µPD70216. Runs 8086 code | S: sheet 21 |
| X2 | 19.6608 MHz. Processor 9.83 MHz, timers 4.9152 MHz | S: sheet 21; F: E035A |
| U22, U23 | Program, 2 × 64 KB, at E0000–FFFFF | S: sheet 21; G: U7 |
| U28, U29 | RAM, 2 × 32 KB, at 00000–0FFFF. Samples go to 08000–0FFFF | S: sheets 21, 22 |
| U76 | Reset and supply supervisor PST518 | S: sheet 21 |
| CD2, CD14 | External reset through PC1 | S: sheet 21 |
| U3 | RS485 driver ADM485. CD3 and CD4: pin 3 is +, 2 is −, 1 is shield | S: sheet 21 |
| LD2 (orange) | Changes after a number of pulses on the serial output (U79) | S: sheet 21 |

There is no battery and no watchdog. All settings are lost at power-off, and a hung program stays hung until reset. *[S: sheet 21; F: E035A]*

### Interrupts

| Input | Use | Routine |
|---|---|---|
| Timer 0 | Every 10.17 ms, time limits and calibration report | E06FA, E0604 |
| Serial unit | Sending on RS485 | F916E |
| Timer 1 | Every 10.17 ms, contrast and brightness report | E0640 |
| **INTP5** | **AUTO_OFF, sampling finished** | E0680 |
| INTP6 | SRDY, byte received on RS485 | F94E0 |

*[S: sheet 21; F: E035A, F9BA2]*

## Ports

| Port | Name on sheet | What it does |
|---|---|---|
| 00 write | SC_SET | First and last page of the scan pattern |
| 02 read | ADD_CS | Number of samples so far |
| 04 write | MOD_CS | Bit 0 line scan, 1 Z sensor, 2 multi, 3 DC-ON, 4–7 pattern group |
| 06 write | RS_CS | RS485 direction, 1 = send |
| 08 write | U63 | Data to the shared bus |
| 0A write | U52 | Control of the shared bus |
| 0C write | SMPL_ON | Start one sampling pass |
| 10, 12 write | DA_CS | Video A/D gain, offset (U59) |

*[S: sheets 21–23; G: U53; F: all port uses listed by `v50dis.py --ports`]*

## Video input, sheet 22

DH13 → CD11 → filter → **U64** (selects video or Z sensor, AC or DC) → U61 → **U58** (8-bit A/D) → RAM. Two samples are stored for each point of the scan pattern, without the processor's help.

- **AC mode** (bit 3 of port 04 off) removes the average level. It is used for focus, stigmator and contrast. **DC mode** is used for brightness and gun alignment. *[F: E21B8, E3D70]*
- U59 sets the gain and offset of the A/D converter. The PC sends both values, or the program finds the offset. *[F: EDFC0, F2970]*
- The program works as if **a brighter picture gives a lower number**. *[I: contrast is raised until the average falls to a target (E69E7), gun alignment looks for the lowest average (E86C4), and the higher brightness levels have lower targets (E4216)]*

| Test point (board CD) | Signal |
|---|---|
| TP1 | Video from DH |
| TP2 | Input of the A/D converter U58 |
| TP3 | Z sensor |
| TP4, TP5 | Offset and gain from U59 |
| TP11, TP13 | Scan pattern H, V. See [CD-U65](../U65/README.md#expected-signals) |

*[S: sheets 22, 23]*

## Scan pattern, sheet 23

U65 (V) and U75 (H) hold curves that replace the normal scan during sampling. Their contents, circuit and faults are described in [CD-U65](../U65/README.md). One pass lasts 4 × points × N / 4.9152 MHz, where N is the timer 2 count. This program uses:

| Pattern | Points | N (hex) | Used for |
|---|---|---|---|
| BA | 256 | 50, 28 | Focus, contrast, brightness |
| FC | 512 | 82 | Stigmator |
| 00 | 128 | 3C, 28 | Average brightness, gun alignment, Z sensor |

*[F: E0412 and its callers. Points: E2238, Boards/CD-electron-optics/U65]*. Fine focus also uses a 512-point pattern below ×2000. *[F: EB6E8, EB826]*

## The shared bus to the other boards, sheets 20 and 21

| Group | Cable | Board | The V50 sets there |
|---|---|---|---|
| 0 | CD6 → CE9 | Lens CE | Objective coarse 04 and fine 00, condenser 05, fast focus coil 08, dynamic focus 09, stigmators 0C and 0D, gun shift 30 and 34, gun tilt 31 and 35 |
| 1 | CD5 → CF5 | Scan drive CF | Nothing during the normal functions |
| 2 | CD7 → DH8 | Video DH | PMT voltage A4 and A8, gain AC, brightness AD, backscatter gain B0, option detector B4 and B8. **New: low vacuum detector, contrast BC and brightness BD (inverted), relay bit 6 of A0** |
| 3 | CD9 → CH10 | Scan generator CH | 84: bit 5 AUTO. 88: dynamic focus |
| 4 | CD8 | Option | |

*[F: F8F30 and its callers, F6B8C; S: sheets 28–42]*. The addresses, chips and test points are the same as for EOS, so use the tables in [EOS 1-hardware](../EOS-V1.34/1-hardware.md#how-eos-writes-to-a-board).

**EOS has priority in hardware.** U34 lets the V50 drive the bus only while H8-ENA_ is high. The V50 asks for the bus with message 5D01, and gives it back with 5D00. *[S: sheet 21; G: U34; F: E08D8, E0942]* **U17 pin 71 is high while the V50 has the bus.** *[S: sheet 19; [EOS](../EOS-V1.34/3-troubleshooting.md)]*

Filipe's lens board is PP02132-2, which has the gun alignment circuit. The other one, PK02137, has none: with it, gun alignment runs but cannot change anything. *[S: sheets 24–31; I: effect]*

**The low vacuum detector follows the HT.** With signal 0C or 17 the relay bit goes on when HT reports 4004 and off at 4002. *[F: F6B8C]* The 1997 drawing of board DH shows nothing on that bit, see [EOS](../EOS-V1.34/README.md#open-questions).

## Connectors on CD that matter here

| Connector | To | Carries |
|---|---|---|
| CD3, CD4 | NM6 on the NP board, and other boards | RS485 |
| CD5–CD9 | CF, CE, DH, option, CH | Shared bus |
| CD10 | Power | 1: −5 V, 2: analog ground, 3: digital ground, 4: +5 V |
| CD11 | DH13 | Video |
| CD12 | Z sensor | 3: signal, 5: 2 V |
| CD13 | CH11 | Scan pattern H and V |

*[S: sheets 19–23]*
