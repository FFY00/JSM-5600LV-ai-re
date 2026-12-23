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
- **A brighter picture gives a lower number.** [Why](#direction-of-the-video-signal)

| Test point (board CD) | Signal |
|---|---|
| TP1 | Video from DH |
| TP2 | Input of the A/D converter U58 |
| TP3 | Z sensor: 1.0 V − voltage at CD12 pin 3. [Expected values](2-auto-functions.md#the-height-sensor-is-a-potentiometer) |
| TP4, TP5 | Offset and gain from U59 |
| TP11, TP13 | Scan pattern H, V. See [CD-U65](../U65/README.md#expected-signals) |

*[S: sheets 22, 23]*

### Direction of the video signal

**The drawings and the program agree: brighter means a lower number.** Nothing was measured.

| Step | Turns the signal over? | Sheet |
|---|---|---|
| Higher brightness code, DH TP9 goes up | | 41 |
| DH13, the output to CD11, goes up | Twice, so no | 41 |
| CD TP1, filters and U64 | No | 22 |
| **U61, CD TP2 goes down** | **Yes, once** | 22 |
| U58, the number goes down | No | 22 |

- U61 gives about: TP2 = 2.5 V − video − 0.5 × TP4. *[S: sheet 22, R22 to R26]*
- The program raises the brightness code while the number is too high. *[F: E61B0]* Its gun alignment takes the lowest number as the brightest. *[F: E86C4]*
- The image board gets the same signal from DH12, twice as large. It does not turn it over before its own A/D converter. *[S: sheets 41 and 53]* So a bright picture is a high number there and a low number here.

**An inverted picture (5C00) turns the signal over on the DH board,** at relay RY1. *[S: sheet 41]* The program takes care of this only for the brightness of COMPO and SHADOW. *[F: E4EB6, F1602, F1790]*

| Signal | What PC software 5.26 sends | If the picture is inverted |
|---|---|---|
| SEI, REF | 5C01, always normal | Brightness runs to its end, focus and gun alignment fail *[E: `inverted`]* |
| TOPO, COMPO, SHADOW | The stored setting | Contrast, brightness and focus work. **Gun alignment goes to a dark corner** *[E: `inverted_backscatter`]* |
| LVSE | **5C00, always inverted.** This is normal here | All functions work, if the detector signal is opposite to the PMT (I) *[E: `lvse`, `gun_lvse`]* |

*[F: `SEM32.DLL` 100117BA]*

**Check the polarity before a full gun alignment.** It takes the lowest number as the brightest, for every signal. With an inverted backscatter picture it finds the darkest place instead, sets the filament to its lowest value and still reports "finished". Neither AUTO nor the PC checks this. Select SEI first. No button for the inverted picture was found in 5.26, so this needs an old stored setting, a test tool or other software.

## Scan pattern, sheet 23

U65 (V) and U75 (H) hold curves that replace the normal scan during sampling. Their contents, circuit and faults are described in [CD-U65](../U65/README.md). One pass lasts 4 × points × N / 4.9152 MHz, where N is the timer 2 count. This program uses:

| Pattern | Points (decimal) | N (hex) | Used for |
|---|---|---|---|
| BA | 256 | 28, 3C, 50, 64, 78, C8, 140 (LVSE focus: 113) | Contrast, brightness, wide and fine focus |
| FC | 512 | 82, C8, FA, 46, 78 | Stigmator, finest focus |
| 00 | 128 | 28, 3C, 50 (LVSE focus: 113) | Height sensor, gun alignment, medium and full focus |
| 96 | 512 | 46, 78, B4, E6 | Focus below ×2000 |

*[F: E0412 and its callers. Points: E2238, Boards/CD-electron-optics/U65]*. Each combination with its length and frequencies: [CD-U65](../U65/README.md#what-an-oscilloscope-should-show). While no function runs, three passes repeat all the time: [between functions](6-algorithms.md#between-functions).

## The shared bus to the other boards, sheets 20 and 21

| Group | Cable | Board | The V50 sets there |
|---|---|---|---|
| 0 | CD6 → CE9 | Lens CE | Objective coarse 04 and fine 00, condenser 05, fast focus coil 08, dynamic focus 09, stigmators 0C and 0D, gun shift 30 and 34, gun tilt 31 and 35 |
| 1 | CD5 → CF5 | Scan drive CF | **In every pass:** size 40 and 41, range 50, offset and gain 54, 55, 58, 59, focus coil alignment 74 and 75 |
| 2 | CD7 → DH8 | Video DH | PMT voltage A4 and A8, gain AC, brightness AD, backscatter gain B0, option detector B4 and B8, COMPO brightness BD. **In every pass:** A0, signal input, noise filter and inversion. **New: low vacuum detector, contrast BC and brightness BD (inverted), bit 6 of A0,** which [goes nowhere on the drawing](../EOS-V1.34/1-hardware.md) |
| 3 | CD9 → CH10 | Scan generator CH | 84: bit 5 AUTO. 88: dynamic focus. **In every pass:** scan mode 80, size and position 8C, 8D, 90, 91, size correction 94, 95 |
| 4 | CD8 | Option | |

*[F: F8F30 and its callers, F6B8C; S: sheets 28–42]*. The addresses, chips and test points are the same as for EOS, so use the tables in [EOS 1-hardware](../EOS-V1.34/1-hardware.md#how-eos-writes-to-a-board).

**The V50 sets the raster itself.** Before each sampling pass, and at each step of the objective, it writes size, range, offset and alignment again. It does not read them from EOS. It calculates them with its own copy of the EOS routines, from what the PC and EOS sent on the bus: *[F: F64B8, E1C7E, F8874; E: `raster`]*

| Registers | Come from |
|---|---|
| CF 40, 41, 50 and CH 94, 95 | Magnification 8Dxx, kV 80xx, objective 8900 |
| CF 54, 55, 58, 59 | Tables 1E00 to 1E03 |
| CH 8C, 8D, 90, 91 | Tables 1E08 to 1E0B |
| CF 74, 75 | Table 1F03 |

- **Image shift (CF 44, 45) and scan rotation (CH 98 to 9D) are not touched.** They stay as EOS left them.
- **All these tables are 0 until the PC sends them.** The V50 then writes 00 for offset, gain and position. **The beam still scans:** with gain 00 the field is 72% of the field with 80, so the magnification is 1.4 times too high, and offset 00 moves the scan by −81 mV at TP3 and TP4 of CF. *[S: sheet 33; C; [CF](../../CF-scan-drive/README.md)]*
- EOS writes its own values again after the function, when it gets 8900.

**EOS has priority in hardware.** U34 lets the V50 drive the bus only while H8-ENA_ is high. The V50 asks for the bus with message 5D01, and gives it back with 5D00. *[S: sheet 21; G: U34; F: E08D8, E0942]* **U17 pin 71 is high while the V50 has the bus.** *[S: sheet 19; [EOS](../EOS-V1.34/3-troubleshooting.md)]*

**Some lens boards have no gun alignment circuit.** The JSM-5500 drawing (PK02137, sheets 24–27) leaves it out, the JSM-5600 drawing (PK02132, sheets 28–31) has it. Without it, gun alignment runs but cannot change anything (I). **The number on the board does not tell them apart:** sheet 24 gives PP02132-2 for the JSM-5500 too. Look for plug CE4 and the four 2.2 Ω resistors R20, R30, R40 and R50. *[S: 24, 29]* Filipe's board has them. *[P: `CE.jpg`]*

**The low vacuum detector follows the HT.** With signal 0C or 17 the relay bit goes on when HT reports 4004 and off at 4002. *[F: F6B8C]* The 1997 drawing of board DH shows nothing on that bit, see [EOS](../EOS-V1.34/README.md#open-questions).

### X and Y of the stigmator and gun

**The names agree in this program, in EOS and on the drawings.** Which way the picture moves is not known.

| Name | Address on CE | Message | DAC | Test point | Connector |
|---|---|---|---|---|---|
| Stigmator X | 0D | 8A00 | U32 B | TP17 | CE5 |
| Stigmator Y | 0C | 8B00 | U32 A | TP15 | CE5 |
| Gun tilt X | 31 | 84 | U15 B | TP7, output TP11 | CE4 pins 1, 2 |
| Gun tilt Y | 35 | 86 | U21 B | TP13, output TP9 | CE4 pins 5, 6 |
| Gun shift X | 30 | 85 | U15 A | TP6, output TP8 | CE4 pins 3, 4 |
| Gun shift Y | 34 | 87 | U21 A | TP12, output TP10 | CE4 pins 7, 8 |

*[S: sheets 29 and 31. The gun names are handwritten beside CE4. F: EOS commands 04 to 07, 0A and 0B]*. **X is at the higher address for the stigmator,** so do not assume A = X. Sheet 29 belongs to PK02132.

## Connectors on CD that matter here

| Connector | To | Carries |
|---|---|---|
| CD3, CD4 | NM6 on the NP board, and other boards | RS485 |
| CD5–CD9 | CF, CE, DH, option, CH | Shared bus |
| CD10 | Power | 1: −5 V, 2: analog ground, 3: digital ground, 4: +5 V |
| CD11 | DH13 | Video on pin 2, shield on pin 1. [A cable from before revision A of sheet 39 (1998-02-05) has it on pin 3](../../../Hardware/cables.md#signals), which is not connected here: no picture for the automatic functions *[S: 22, 39; effect I]* |
| CD12 | Z sensor, [a potentiometer](2-auto-functions.md#the-height-sensor-is-a-potentiometer) | 5: 2 V out, 3: signal, 1 and 2: ground. 1 MΩ from 3 to ground |
| CD13 | CH11 | Scan pattern H and V |

*[S: sheets 19–23]*
