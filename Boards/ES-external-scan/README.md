# ES board: external scan

The ES board lets external equipment, such as an EDS or lithography system, take over the scan. It carries the sockets at the rear, chooses one of three devices and passes its signals to the [AT board](../AT-accessories/README.md). It is board PP02321-0, PK02321, part of the kit ESITF, PK02320. JEOL sold it as option MP-65250, and for the JSM-5900LV as MP-95250 *[[web, with photos of a unit for sale](../../Research/accessories-and-detectors.md#jeol-options)]*. It has no program, only [one logic chip](GALs/README.md), U11.

**Filipe's microscope has neither this board nor the AT board.** This page is based on sheets 74 and 75 and on the terminus photos. Nothing was measured.

- **Connect a device:** [pins, levels, timing and rules](../AT-accessories/ACU-V1.08/5-interfaces.md#external-scan)
- **It does not work:** [measurement table](../AT-accessories/ACU-V1.08/3-troubleshooting.md#external-scan-does-not-work)

Marks: **S** = drawn on that sheet, **P** = photo, **I** = inferred, **C** = calculated from the drawing.

## Position

In terminus' machine it sits high up at the left in the power supply side of the console, near the rear panel. *[P]*

## Connectors

| Connector | Goes to | Pins |
|---|---|---|
| CH1, CH2, CH3 at the rear (15-pin D-sub sockets) | The external device | 1 HOR, 2 VERT, 9 shields, 6 EXT SCAN ENA, 10 its ground |
| CH1 to CH3 VIDEO OUT (BNC) | The external device | 75 Ω |
| ES1, ES2, ES3 | The three rear sockets | 10 video, 9 ground, 8 EXT SCAN ENA, 7 ground, 5 and 4 horizontal + and −, 3 and 2 vertical + and −, 1 guard |
| ES4 | AT17, control and power | 10 +5 V, 9 and 1 ground, 8 −5 V, 7 and 6 channel (ES1, ES0), 4, 3, 2 requests of CH3, CH2, CH1 |
| ES5 | AT10, chosen scan | 5 horizontal, 3 vertical, 4 and 2 ground, 1 guard |
| ES6 | AT21, video in | 3 signal, 1 ground |

*[S: 74, 75]*

## How it works

```mermaid
flowchart LR
  D[Device CH1 to CH3] -- HOR, VERT --> A[Difference amplifier<br/>gain 0.5]
  A --> M[Switch U6<br/>one of three]
  M -- ES5 --> AT[AT board] --> CH[Scan board CH5]
  D -- EXT SCAN ENA low --> AT
  AT -- channel ES0, ES1 --> M
  V[Video board DH11] --> AT2[AT board] -- ES6 --> B[Three video buffers] --> D
```

| Block | Detail |
|---|---|
| Scan input | One difference amplifier per signal (TL082), 10 kΩ, with clamping diodes to ±5 V behind the resistors. Gain 0.499 (4.99 kΩ / 10 kΩ). First drawn as 1.0, changed by note A, 1997-09-24 |
| Channel switch U6 (4052) | ES1 ES0 = 00: CH1. ES1 high: CH2. ES0 high: CH3 |
| Request | 10 kΩ to +5 V, then an inverter (U10, HC04), U11 and the buffer U12 (HC541). Low = the device asks |
| Video | 75 Ω input, × −2, then × −1 for each channel through 75 Ω. Into 75 Ω a device gets the level of DH11, not inverted. All three outputs always carry the picture |

*[S: 74, 75]*

## Test points

Measure against G1 or lug TM2, the 0 V of the board. Lug TM1 is only the shield, although both are printed GRD. *[S: 75]* [Lugs of all boards](../../Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield)

| Point | Expected |
|---|---|
| TP1 | Horizontal voltage of the chosen device × 0.5. Full picture about ±2.2 V *[C]* |
| TP2 | Vertical voltage × 0.5. Full picture about ±2.5 V *[C]* |
| ES4 pin 10 to 9, pin 8 to 9 | +5 V, −5 V. They come from the AT board |
| ES4 pins 2, 3, 4 | 5 V without a request, near 0 V when CH1, CH2, CH3 asks |

## Faults of this board

| Symptom | Suspect |
|---|---|
| One channel does not ask, the others do | Its D-sub contact, cable ES1 to ES3, U10, U11, U12 |
| Asks, but the beam stands still. TP1 and TP2 stay at 0 V | Amplifier of that channel, or U6 |
| The wrong device moves the beam | Channel lines ES4 pins 6 and 7, U12, U6 |
| All channels dead | ES4 cable, ±5 V |
| No picture at one BNC | Its buffer and 75 Ω resistor |
| No picture at all three | First buffer, ES6 cable, or **AT13 without a cable** |

The board has no protection against wrong use except the clamps. **Do not apply more than ±10 V to HOR and VERT *[C]*, or anything outside 0 to 5 V to EXT SCAN ENA.**
