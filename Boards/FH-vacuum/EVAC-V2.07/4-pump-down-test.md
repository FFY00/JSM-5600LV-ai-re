# Pump-down test on Filipe's machine (S2-1 and S2-7 ON)

What the firmware should do, and the fault each failure gives, for the switch setting on Filipe's board now: **S2-1 and S2-7 ON, the rest OFF**, two-wire V4 and VV1 switches, no airlock fitted, LV hardware present.

**All times and codes here are from the V2.01 emulator.** Filipe's chip runs V2.07, whose matching code is mostly in the missing half, so treat these as close predictions, not proven for V2.07. Where V2.07's readable half shows the same test (0B–0F at rest, 05, 09, 31, 37 numbering), it is noted. Nothing here was run on the machine.

**Which times are fixed and which are assumed.** Some come straight from firmware constants and are solid: the **5 s** valve self-test, the **10 s** point where FT1 comes on (which also matches the 2022 video), the **15-minute** warm-up (constant at 6718), and the **7-minute** SET-L limit before it vents (constant at 6642). Others — how long V4 and VV1 take to move, and how fast the vacuum falls to each set point — depend on piston and pumping speeds that are assumed in the model, so the ~3-minute figures for faults 27 and 2D, and the exact moment SET-L or SET-H is reached, are rougher. All of them are V2.01's, as predictions for V2.07.

## Before power: refit the missing ground wires

Three thick green ground wires to the desk's ground bar TM2 are off in the 2026 photos and must go back before the machine is switched on: BJ TM2 "GND(+5V)" (W189), CE TM2 (W188) and CE TM3 (W254), on sheet 3. Also check the column grounds TM10 → TM9 (W184, W185). Without them these boards return current through thin 0 V wires, which can give wrong readings, noise or damage. See [the missing ground wires](../../../sem-ffy00.md#three-ground-wires-are-missing). FH itself has no such wire, so this does not explain the 2022 failure, but refit them regardless.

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

## Reference pump-down times from other machines

The phase times above come from the V2.01 emulator's assumed pumping speeds, so they are rough. Two real machines — both a different, unknown EVAC/FIS version, marked **M** — give better yardsticks:

| Phase | This firmware's own limit | Real 5600LV (Aug 2017) | Real recording (FIS V1.21) | V2.01 sim |
|---|---|---|---|---|
| PRE EVAC (roughing, to SET-L) | **7 min**, then vents (fault 05) | ~2 min, normal | **96 s** (vacuum state 2 → 3) | ~14 s (model) |
| EVAC (to SET-H → HT READY) | no limit — waits for ever | ~2 min, normal | **> 125 s**, no READY before the log ended | ~14 s (model) |

So on a healthy cold machine expect **roughly 1.5–2 minutes per phase**, not the sim's seconds: the firmware just waits for the Pirani to cross SET-L then SET-H, and real pumping is that slow. The sim's short times are an artefact of its assumed pumping speed, not a firmware constant — the only hard firmware time here is the 7-minute SET-L limit.

**The case closest to Filipe's board:** a 5600LV that **stuck in EVAC with no error message**, where PRE EVAC had taken its normal ~2 min — the cause was **dust fibres on the chamber O-ring**, not the electronics ([owners-and-repairs](../../../Research/owners-and-repairs.md#vacuum)). If Filipe's machine reaches EVAC and hangs with no fault and the EVAC lamp blinking, that is the [never-reaches-READY](../EVAC-V2.01/3-troubleshooting.md#never-reaches-ht-ready) path: suspect a small chamber leak or the O-ring before the board. The state numbers and sources are in [the real recording](../../../Communication/pc-to-hardware/6-real-recording.md). *[M: two other machines, unknown EVAC version.]*

## Faults, in the order they can appear

Fault class decides what the board does. Class 1 latches everything off with both panel lamps blinking; class 2 vents; class 3 waits in DP BACK. To read the exact code, listen on RS485 (see [V2.01 troubleshooting](../EVAC-V2.01/3-troubleshooting.md#reading-the-exact-fault-code)).

| Time | Code | Class | Cause | First thing to check |
|---|---|---|---|---|
| <1 s | 01 | 1 | Cooling water thermostat open | TH1, FH3 6/5, water flow |
| <1 s | 09 | 1 | Gauge reads ≥ ~4.96 V (open) | PI1 filament, FH1 plug |
| ~1.6 s | 07 | 1 | RP1 running signal lost | **RP1 motor-protector reset button**, then RP1, F3, LV-PS RY5, FH16, A+1 |
| ~1.6 s | 12 / 13 | 1 | V5 / V8 current lost | coil, FH13 |
| ~5 s | 0B | 1 | V1, V2, V3, V6 or V7 on at rest; or V5/V8 off | LEDs, **open V3 coil**, driver U1/U3 |
| ~5 s | 0C | 1 | V4 not closed at rest | V4 stuck open, S2-7, FH3 |
| ~5 s | 0D | 1 | FT1, VV2, **VV3**, VV4 on at rest; or VV5 off | LEDs, driver U5, S2-1 |
| ~5 s | 0E | 1 | VV1 not closed at rest | VV1 stuck open, S2-7, FH12 |
| ~7.6 s | 08 | 1 | RP2 running signal lost | **RP2 motor-protector reset button**, then RP2, F1, LV box RY2/RY4, FH17 |
| **~15 min**, PRE EVAC start | **31** | 1 | **VV3 will not switch on** (open coil, cable, driver, or the P2.2 output) | VV3 LED, FH12 8/7, driver U5, chip pin 67 |
| ~15 min, PRE EVAC | 24 | 1 | V3 will not switch on | V3 coil, driver |
| ~3 min into EVAC | 27 | 1 | V4 did not open (V7 on, switch never closed) | V7 coil, manifold vacuum, V4 switch/cable |
| ~3 min | 2D | 1 | VV1 did not open | VV4 coil, manifold vacuum, VV1 switch/cable |
| 7 min in PRE EVAC | 05 | 2 | SET-L not reached, then **vents** | leak, RP1 pumping, DP |

> **Fault 08 (and anything in the LV power box):** the box stays live with the main breaker NB1 off — it is fed from TM1 ahead of NB1, and its own 15 A NB1 leaves its input live. **Pull the mains plug**, then discharge C1 (10,000 µF) and C2 (6,800 µF) and check with a meter before opening it.

## About VV3 and the dead chip pin

Pin 67 of U16, whose PROM-mode A10 input is dead, is the same pin that drives VV3 when the board runs. The two functions could fail apart, so VV3 may be fine. The dumps say VV3 could switch **off** in 2022 (the self-test ran past 5 s). They do not show it switching on.

- **If VV3 is stuck on:** fault 0D at ~5 s, in the self-test.
- **If VV3 will not switch on:** no fault until PRE EVAC, ~15 min in, then fault 31.

Watch the VV3 LED: it must be **off** through the self-test and the whole warm-up, and come **on** when PRE EVAC starts. If it never comes on at PRE EVAC and the machine stops there, suspect VV3's output, driver U5, coil or cable, and, given the dead input pin, the chip.

### The VV3 drive test

The circuit, confirmed from the firmware and the hardware page: P2.2 = chip pin 67 → **low-side** driver U5 → FH12-7 → coil; the coil's other end is +24V-CTRL, and R37 sits on FH12-8. The firmware reads the valve back through U8 → P3.2. The drive is **active low**:

- P2.2 **low** → U5 sinks FH12-7 to ~0 V → coil energised → VV3 **on**. The firmware drives this at the start of PRE EVAC (`bclr #2,@P2DR` at 2C26), so after the warm-up. *[Proven: reset sets P2DR = FF, all valves off, 0A00; VV3 is turned on only by clearing bit 2.]*
- P2.2 **high** → U5 off → FH12-7 floats to ~+24 V through the coil → VV3 **off**. This is the rest state (bit 2 set, as at power-on).

So the direction in doubt is whether pin 67 can still pull **low**. If it cannot, VV3 never energises and the machine stops at fault 31 in PRE EVAC. A pin stuck **low** would instead leave VV3 on at rest and stop at fault 0D in the ~5 s self-test. The two levels are reached at very different times (off at rest, on only at PRE EVAC), and there is no low-risk way to force the on level earlier: driving pin 67 or U5's input fights the chip output.

**Test A — power OFF, passive (rules the chip in or out):**
1. VV3 coil resistance at FH12 8/7: expect a defined solenoid value, tens to low-hundreds of ohms. Open = coil or cable fault, not the chip. (For the exact plug, pins and wire colours — and to read the coil apart from its capacitor — follow the [driver checks](../EVAC-V2.01/1-hardware.md#checks-for-the-overheating-power-off-first); the LV box has mains inside, so pull the mains plug first.)
2. Continuity U5 output pin → FH12-7, and R37 to FH12-8; check R37 against the board.
3. U5 supply present; look for brown residue or reflow damage around U5.

Any open or wrong value here is the fault, downstream of the chip. Fix it first. This test is the same whether U16 is in its socket or out, so there is no reason to pull the chip for it.

**Test B — power ON, cold, in DP BACK, before the warm-up (proves the pin can go high, the off level):**
Measure DC with the VV3 LED dark: chip pin 67 ≈ +5 V (high), U5 input ≈ high, FH12-7 ≈ +24 V (coil de-energised). Passing the ~5 s self-test already proves this end to end, because a pin stuck low would leave VV3 on and stop at fault 0D. Probe at FH12 and the U5 legs, not the PLCC legs, to avoid shorting pin 67 to 66 (VV4) or 68 (VV2).

**The low (energise) level** is first and safely exercised at PRE EVAC. When VV3 should light, pin 67 ≈ 0 V and FH12-7 ≈ 0 V means it works, both levels proven. If VV3 stays dark, pin 67 stays high and FH12-7 stays at +24 V, that is fault 31: pin 67 cannot pull low, or U5 is dead. One shortcut only: if the DP is already warm from a recent run, a restart reaches PRE EVAC within seconds, so the energise level shows quickly then.

**Why not pull U16 and drive the valve directly?** It will not work and is not worth the risk. +24V-CTRL, which feeds every valve coil, is held on by relay RY3 only while the MCU asserts SYS ON (through RY5) and the cooling-water contact is closed (RY4). With U16 out, SYS ON is never asserted, so +24V-CTRL is absent and no coil, pump or DP heater can be powered at all — the board is inert and, incidentally, safe. Energising VV3 with U16 out would mean feeding the coil from an outside supply or forcing the +24V-CTRL interlock, and forcing that interlock could open other valves. So test the driver and coil passively (Test A) with the chip in place, and test the drive live with U16 in and the firmware running. *[+24V-CTRL chain: hardware page, power and safety chain. Whether U5's inputs have pull-downs that hold it off when pin 67 floats is unconfirmed; with U16 out it does not matter, because there is no coil supply.]*

## When to switch off

Stop at once, keeping the cooling water on until the DP is cold, if:
- V4 and V6 LEDs are on together (air into a pumped column).
- The cooling water stops.
- A pump stops or smells hot.
