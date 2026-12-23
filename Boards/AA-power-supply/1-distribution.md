# AA: mains and distribution

From the mains terminal to every output plug. Sheets 1 and 2 unless noted.

> **⚠ Live mains.** See the [warning](README.md).

## Mains path

```
TM1 (60 A terminal: L black, N white, E green)
 └ NB1 30 A earth leakage breaker (EG32A)
    ├ NF1 noise filter, 20 A ── VACUUM HALF
    │   ├ AB3: PS CTRL board (always live while plugged in)
    │   │    └ PS5 12 V, switched on the PS CTRL board
    │   └ RY2 (12 V coil, from AB4)
    │       ├ PS1 24 V 4.3 A, PS2 5 V 2 A ─ AF ─ A-10 ─ FH vacuum board
    │       ├ F4  3 A ─ A-4  low vacuum unit, remote on
    │       └ RY1 (24 V coil, from FH)
    │           ├ F2  8 A ─ A-2  diffusion pump heater
    │           └ F3 10 A ─ A-3  rotary pump RP1
    └ NF2 noise filter, 20 A ── THE REST
        ├ RY3 (12 V coil, from AB5)
        │   ├ PS3 5 V 10 A, PS4 −5 V 2 A
        │   ├ F7 3 A ─ A-7 ─ T1
        │   ├ F8 5 A ─ A-8 ─ T2
        │   └ F9 2 A ─ A-9  photo recorder (option)
        └ RY4 (12 V coil, from AB5, with RY3)
            ├ A-5  outlet for options (no fuse here)
            └ A-6  outlets on the FIS panel for PC and monitor (no fuse here)
```

**Rating plates of other machines** ([photos](../../Research/parts-and-drawings.md#photos-in-sale-listings)): JSM-5600LV at most 30 A, 70 A at start, 3.0 kVA. JSM-5600 without low vacuum 25 A, 70 A at start, 2.5 kVA.

- NB1 (30 A) fits. The low vacuum box is taken off before NB1, so NB1 carries only the rest, at most about 25 A. *[S: 1; I]*
- The plate counts the whole machine at 30 A, although 25 A and the box's 10 A make 35 A: the highest loads do not come together. *[I]*
- Behind a 230 V to 100 V transformer this is about 13 A running and 30 A at start on the 230 V side, without the transformer's own surge. *[C]*

**NF1 and NF2 are noise filters, not breakers.** The [data sheet](../../Research/parts-and-drawings.md#mains-filter-gt-22001v) of GT-22001V says so. Sheet 1 draws them with inputs 1 and 2, outputs 3 and 4, and a terminal E wired to earth. A breaker needs no earth. The real breakers are called NB1, here and in the low vacuum box, and on the photo recorder JEOL gives the names NF1 and NF2 to ferrite rings against noise. *[S: 1, 58, 81]* So **NB1 with its 30 A is the only breaker in this unit.** It is also all that protects the wiring before the fuses, the feeds of PS1 to PS5, and outlet A-5. If only one half is dead, there is no breaker to reset.

All mains relays are type HE2. RY5 is one too: its 100 V coil sits on plug A-1. The rotary pump cable has a second plug that goes there, so RY5 closes only when the pump really gets power. Its contact goes through A-18 to FH16. *[S: 1, 43]* What the program does with it is on the [vacuum page](../FH-vacuum/README.md).

**Three things follow from this:** *[I]*

- RP1 and the diffusion pump need both RY2 and RY1 (the vacuum board). RY2 follows the key only with [S1](2-control-board.md#s1-service-switch) at NOR. At SVC it is on whenever the mains is there. RP2 of the low vacuum unit has its own feed. RY1 needs the cooling water thermostat TH1 closed and the SYS ON latch. No sheet shows a flow switch. *[S: 43, 45]* See [the chain on the FH page](../FH-vacuum/EVAC-V2.01/1-hardware.md).
- RY5 sits after fuse F3, so a blown F3 also shows as "RP1 does not run".
- A-4 comes up with RY2, together with the vacuum board, and does not wait for the pumps. It only tells the low vacuum unit to start. That unit has [its own mains feed and breaker](../FP-low-vacuum/unit-wiring.md).

## Fuses in the unit

> **⚠ The drawing and the manuals disagree on four values, and it is not settled which is right.** Read the fuse that is fitted. Until this is settled, do not go above the lower of the two values.

All in F240A panel holders. The names are printed next to them, but not the values. *[P: board mapping]*

| Fuse | Sheet 1, rev D | Manual p. 5-17 | Feeds | If it blows |
|---|---|---|---|---|
| F2 | 8 A | **10 A** | DP heater (A-2) | No high vacuum. Rotary pump runs |
| F3 | 10 A | **8 A** | RP1 (A-3) | No pumping at all, RP1 return missing |
| F4 | 3 A | 3 A | LV unit remote (A-4) | Low vacuum unit stays off |
| F7 | 3 A | **8 A** | T1: lens board, lens currents, gun alignment ±6 V, detector ±20 and ±10 V, mains sync *[S: 2]* | See [regulators](3-regulators.md) |
| F8 | 5 A | 5 A | T2: HT (+43, +35, ±20 V), scan ±48 V, image shift ±15 V, scan logic *[S: 2]* | See [regulators](3-regulators.md) |
| F9 | 2 A | **3 A** | Photo recorder (option) | Only that |

There is no F1, F5 or F6 on this drawing. The other fuses are on the [regulator boards](3-regulators.md), on [PS CTRL](2-control-board.md), and on the [FIS panel](../../Hardware/fuses-and-wear.md).

## Switching supplies

| Supply | Type | Output | Feeds |
|---|---|---|---|
| PS1 | LDA100-24 | +24 V 4.3 A | FH. Also the [accessory unit](../AT-accessories/README.md), if fitted *[S: 61, 65]* |
| PS2 | LDA10-05 | +5 V 2 A | FH. Also the processor of the accessory unit, if fitted *[S: 61, 65]* |
| PS3 | LDA50-05 | +5 V 10 A | CD, BJ, NP, operation panel, reset lines |
| PS4 | LDA10-05, connected in reverse | −5 V 2 A | CD, NP |
| PS5 | LDA10-12 | +12 V 0.9 A | PS CTRL and the coils of RY2, RY3, RY4 |

Mains input plug of each: 1 live (black), 3 neutral (white), 5 earth (green). The LDA series is made by Cosel, is adjustable and ended in November 2022. [Cosel names successors](../../Research/parts-and-drawings.md#switching-supplies). A replacement needs the same voltage, at least the same current, and an isolated output. PS4 must be isolated, because its plus is tied to 0 V. *[I]*

**If one of them dies:** *[S: 1, 10, 23, 44, 45, 53; I]*

| Dead | Stops | Goes on |
|---|---|---|
| PS1 | All valves, RP1, RP2, DP heater. The HT READY relay itself runs on +5 V, so HT READY goes only when the program or the gauge sees the fault | FH processor, everything on NF2 |
| PS2 | FH processor and all its relays: the same loads as PS1, and HT READY at once. The accessory unit too, if fitted | Everything on NF2 |
| PS3 | Bus, EOS, AUTO, HT, image board, operation panel, reset by key | **The vacuum system.** The lens board keeps its own supplies, so its currents probably stay as they were |
| PS4 | The automatic functions (scan outputs and references on CD, sheet 23) and the video input of NP. The live picture has no detail | Everything else |
| PS5 | Everything. RY2, RY3 and RY4 drop | PS CTRL board, live mains up to NF1 and NF2 |

## Outlet plugs, mains side

A-1 to A-9 are 3-pin plugs: **3 live (black), 2 earth (green), 1 neutral (white)**. The one exception is the heater cable, with two white wires.

| Plug | To |
|---|---|
| A-1 | RP1 cable, return plug |
| A-2 | DP1 heater |
| A-3 | RP1 |
| A-4 | Low vacuum unit, F∓11 |
| A-5 | Option outlet, for example the motor stage supply *[S: 76]* |
| A-6 | FIS panel, outlets Q1 and Q2 |
| A-7, A-8 | T1 (W100), T2 (W101) |
| A-9 | Photo recorder |

## Outlet plugs, low voltage

Left number is the pin at the supply. Where the far end differs, it is given.

| Plug | Cable | To | Pins |
|---|---|---|---|
| A-10 | W110 | FH9 (through AT6 and AT7 when an ACU is fitted *[S: 61]*) | 10 BK and 9 WE: +5 V and 0 V. 8 GY, 7 VT, 6 BE: +24 V. 5 GN, 4 YW: coil of RY1. 3 OE, 2 RD, 1 BN: 24 V return |
| A-11 | | Operation panel (HH) | 7, 6, 5: +5 V. 3, 2, 1: 0 V. Also feeds the motor stage board EF6 when fitted *[S: 76]* |
| A-12 | W103 | BJ10 | RD: +5 V, pin 4 → 2. BN: 0 V, pin 3 → 1 |
| A-13 | W104 | CD10 | 4 YW +5 V, 3 OE 0 V, 2 RD 0 V, 1 BN −5 V |
| A-14 | W105 | NP8 | YW +5 V, 4 → 3. RD 0 V, 3 and 2 → 2. BN −5 V, 1 → 1 |
| A-15 | W106 | CD2, reset | 3 WE +5 V, 2 BK reset |
| A-16 | W107 | NM8 on NP, reset | same |
| A-17 | W108 | FH5, reset | same |
| A-18 | W109 | FH16 | Contact of RY5, RP1 return |
| A-27 | W315 | TM1 on NP | 4 RD +5 V, 3 BK 0 V |

NP gets its +5 V twice: the main current through the screw terminal TM1, and a smaller feed through NP8.

A-20 to A-26 are the transformer outputs. The windings are in the [regulator table](3-regulators.md#transformers).

| Plug | From | To | Rails |
|---|---|---|---|
| A-20 | T2 | AC2 | +15, ±5 V scan boards |
| A-21 | T2 | AD2, AD4 | ±15 V image shift, ±48 V vertical |
| A-22 | T2 | AC5, AD10 | ±20 V HT, ±48 V horizontal |
| A-23 | T2 | AC5, AD8 | +43 and +35 V HT, option regulator D |
| A-24 (12 pins) | T1 | AC3 | ±20, ±10 V detector, mains sync |
| A-25 | T1 | AE2, AE6 | ±15, ±5 V lens electronics |
| A-26 | T1 | AD6, AD12, AE4 | ±6 V gun alignment, +24 and +15 V lenses |

*[S: 2, 8, 9]* **All except A-24 are the same 8-pin type.** Label them before unplugging. A swapped plug can put up to 42 V AC into a 5 V regulator.

## Not on the drawing

- AB6 and AB8 of the PS CTRL board. They [have no job here](2-control-board.md#ab6-and-the-board-relay-ry3-are-not-used-here).
- The mains plug, the cable and any step-down transformer.
- The cooling water valve. No drawing in the book shows an electric one.
