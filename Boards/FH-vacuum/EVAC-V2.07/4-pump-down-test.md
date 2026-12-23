# Pump-down test on Filipe's machine (S2-1 and S2-7 ON)

What the firmware should do, and the fault each failure gives, for the switch setting on Filipe's board now: **S2-1 and S2-7 ON, the rest OFF**, two-wire V4 and VV1 switches, no airlock fitted, LV hardware present.

**All times and codes here are from the V2.01 emulator.** Filipe's chip runs V2.07, whose matching code is mostly in the missing half, so treat these as close predictions, not proven for V2.07. Where V2.07's readable half shows the same test (0B–0F at rest, 05, 09, 31, 37 numbering), it is noted. Nothing here was run on the machine.

## What a good cold start looks like

| Time from power-on | Event (LEDs) |
|---|---|
| 0 s | LD3 on. RP1, V5, V8 on. Cooling water CW1 already on |
| ~3–4 s | RP2 and VV5 on (LV box timer) |
| ~5 s | Self-test window ends. All valve LEDs that should be off are checked |
| ~10 s | FT1 on |
| ~11 s | VV4 on; VV1 opens within a few seconds |
| after VV1 open, ~8–9 s | V1 on |
| **15 min** | DP warm-up done, then DP BACK LOCK, V1 off |
| +a few s | PRE EVAC: V2, V3, VV3 on |
| at SET-L | PRE EVAC LOCK: VV3, V3, V2 off |
| +a few s | EVAC: V7 on, V4 opens, 8 s, V1 on |
| at SET-H, +10 s | HT READY (LD2) |

**The 15-minute warm-up is real.** If the DP thermostat is unplugged the firmware reads "hot" and skips it, which is a hazard, not a convenience.

## Faults, in the order they can appear

Fault class decides what the board does. Class 1 latches everything off with both panel lamps blinking; class 2 vents; class 3 waits in DP BACK. To read the exact code, listen on RS485 (see [V2.01 troubleshooting](../EVAC-V2.01/3-troubleshooting.md#reading-the-exact-fault-code)).

| Time | Code | Class | Cause | First thing to check |
|---|---|---|---|---|
| <1 s | 01 | 1 | Cooling water thermostat open | TH1, FH3 6/5, water flow |
| <1 s | 09 | 1 | Gauge reads ≥ ~4.96 V (open) | PI1 filament, FH1 plug |
| ~1.6 s | 07 | 1 | RP1 running signal lost | RP1, F3, LV-PS RY5, FH16, A+1 |
| ~1.6 s | 12 / 13 | 1 | V5 / V8 current lost | coil, FH13 |
| ~5 s | 0B | 1 | V1, V2, V3, V6 or V7 on at rest; or V5/V8 off | LEDs, **open V3 coil**, driver U1/U3 |
| ~5 s | 0C | 1 | V4 not closed at rest | V4 stuck open, S2-7, FH3 |
| ~5 s | 0D | 1 | FT1, VV2, **VV3**, VV4 on at rest; or VV5 off | LEDs, driver U5, S2-1 |
| ~5 s | 0E | 1 | VV1 not closed at rest | VV1 stuck open, S2-7, FH12 |
| ~7.6 s | 08 | 1 | RP2 running signal lost | RP2, F1, LV box RY2/RY4, FH17 |
| **~15 min**, PRE EVAC start | **31** | 1 | **VV3 will not switch on** (open coil, cable, driver, or the P2.2 output) | VV3 LED, FH12 8/7, driver U5, chip pin 67 |
| ~15 min, PRE EVAC | 24 | 1 | V3 will not switch on | V3 coil, driver |
| ~3 min into EVAC | 27 | 1 | V4 did not open (V7 on, switch never closed) | V7 coil, manifold vacuum, V4 switch/cable |
| ~3 min | 2D | 1 | VV1 did not open | VV4 coil, manifold vacuum, VV1 switch/cable |
| 7 min in PRE EVAC | 05 | 2 | SET-L not reached, then **vents** | leak, RP1 pumping, DP |

## About VV3 and the dead chip pin

Pin 67 of U16, whose PROM-mode A10 input is dead, is the same pin that drives VV3 when the board runs. The two functions could fail apart, so VV3 may be fine. The dumps say VV3 could switch **off** in 2022 (the self-test ran past 5 s). They do not show it switching on.

- **If VV3 is stuck on:** fault 0D at ~5 s, in the self-test.
- **If VV3 will not switch on:** no fault until PRE EVAC, ~15 min in, then fault 31.

Watch the VV3 LED: it must be **off** through the self-test and the whole warm-up, and come **on** when PRE EVAC starts. If it never comes on at PRE EVAC and the machine stops there, suspect VV3's output, driver U5, coil or cable, and, given the dead input pin, the chip.

## When to switch off

Stop at once, keeping the cooling water on until the DP is cold, if:
- V4 and V6 LEDs are on together (air into a pumped column).
- The cooling water stops.
- A pump stops or smells hot.
