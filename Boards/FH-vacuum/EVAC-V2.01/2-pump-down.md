# Pump-down procedure

Read from the firmware (V2.01) and run in the emulator. Source marks are explained in the [README](README.md#how-far-to-trust-each-statement). Times given in seconds are firmware delays. Pumping and piston times depend on the real machine.

## Overview

```mermaid
flowchart TD
  A[Power on or RESET<br/>self-test, 10 s] --> B{DP already hot?}
  B -- no --> C[1 DP BACK<br/>V1 open, wait]
  C -->|DP hot AND 15 min since power-on| D[2 DP BACK LOCK<br/>V1 closed]
  B -- yes --> G{SET-L passed?}
  D --> G
  G -- no --> E[3 PRE EVAC<br/>V2, V3 open]
  E -->|SET-L passed| F[4 PRE EVAC LOCK<br/>V3, V2 closed]
  G -- yes --> H
  F --> H[5 EVAC<br/>V1 closed, V7 opens V4, 8 s, V1 open]
  H -->|SET-H passed, then 10 s| R[HT READY]
  E -->|more than 7 min| X[Fault 05, automatic vent]
```

SET-L and SET-H are two levels on the Pirani gauge PI1. The usual JEOL diagram gives them as 26 Pa and 0.013 Pa. On this board they are set by VR2 and VR1.

## Step by step

Valves open or close about 0.1 s apart. Every valve is checked after it moves. V4 and VV1 must confirm by their position switch before the sequence goes on, for up to 3 minutes.

| State | Without LV | With LV, in HV mode |
|---|---|---|
| **Self-test**, 10 s | Water, RP1, V5, V8, gauge and DP checked from the start. All valves must be off at 5 s | Same, plus LV valves at 5 s and RP2, VV5 from 6 s. FT1 on at 10 s |
| **1 DP BACK** (26E0) | V1 open | VV4 on, wait for VV1 open, 8 s, V1 open |
| **2 DP BACK LOCK** (28A4) | V1 closed | V1 closed |
| **3 PRE EVAC** (2A76) | V2, V3 open | VV4 on, VV1 checked, then V2, V3, VV3 open |
| **4 PRE EVAC LOCK** (2C8E) | V3, V2 closed | VV3, V3, V2 closed |
| **5 EVAC** (2FB4) | V1 closed, 1 s, V7 on, wait for V4 open, 8 s, V1 open | V1 closed, 1 s, VV4 on, VV1 checked, V7 on, wait for V4 open, 8 s, V1 open |
| **HT READY** (5EEC) | SET-H passed, then ten counts of 1.01 s | Same |

*[F at each address; E: `cold_nolv`, `cold_lv`, `photo_cold`]*

V1 closes before V7 or VV4 moves, because the pistons need the manifold vacuum. *[I: from sheets 43 and 57]*

### DP ready rule

| Situation | Firmware decision (66A4) |
|---|---|
| Thermostat hot at power-on | Ready at once, no warm-up |
| Cold at power-on | Ready when hot **and** 15 min have passed |
| Still not hot after 30 min | Fault 03 |
| Was hot, then cold | Fault 02, V4 closes, back to DP BACK. Ready again when hot and 15 min have passed |
| Still cold 15 min later | Fault 04 |

Because an open thermostat contact means "hot", an **unplugged DP thermostat makes the firmware skip the warm-up**.

### Normal timing, for comparison

This is the emulator run with the DIP setting from the photo (LV fitted). The pressures are invented, but the delays between valve moves are the firmware's own.

| Event | Firmware delay |
|---|---|
| Power-on to FT1 on | 10 s |
| Then VV4 on | 1 s |
| VV1 open to V1 open | 8 to 9 s |
| DP ready to V1 closed | 1 s |
| DP ready to V2, V3, VV3 open | 5 s |
| SET-L passed to V3, V2 closed | 1 to 2 s |
| SET-L passed to V7 on | 6 to 7 s |
| V4 open to V1 open | 8 to 9 s |
| SET-H passed to HT READY | 10 to 11 s |

## Vent

Hold VENT for about 1 s. The firmware goes through the matching lock state first, so V4 is closed before air enters.

1. HT READY off. V7 off, V4 confirmed closed, V1 closed.
2. V2 and V6 open, and air enters. With LV, VV4 and VV1 are opened first if needed.
3. After 5 s V1 opens again to keep the DP backed.
4. The VENT lamp blinks for 40 s, then stays on. *[F: 60EC–6116]*

Hold EVAC to pump down again: V6, V2, V1 close, then PRE EVAC. *[F: 355A, 383C; E: `vent_*`]*

Vent is refused, with message 6406 to the PC, while the host has inhibited it. *[F: 1626–1686]*

## LV mode (S2-1 ON only)

**HV to LV:** HT off, VV4 off and VV1 closed, V7 off, V1 closed. FT1 off, "10K OFF" solenoid on. Then:

| State | Action |
|---|---|
| 11 LV PRE EVAC (3C26) | V2, V3, VV3 open until SET-L |
| 12 LV PRE EVAC LOCK (3D32) | V3, V2, VV3 closed |
| 13 LV EVAC (3E3E) | V1 closed, VV3 open, VV2 open if FP allows it, V7 on, V4 open, 8 s, V1 open |

VV1 stays closed, so the DP pumps the column and RP2 pumps the chamber. FP holds the chamber pressure with needle valve VV6. At the lowest pressure setting FP asks for VV2 to be closed. *[F: 70BC–7102, 6C08]*

**LV to HV:** the reverse, then a normal PRE EVAC and EVAC. *[E: `lvmode`, `photo_lvmode`]*

States 9, 10 and 14 to 16 are the LV versions of DP BACK, DP BACK LOCK, EVAC LOCK, VENT and VENT LOCK.

## Differences from the common JEOL diagram

The diagram (`Documentation/common-jeol-pump-down-diagram.png`) matches the LV path in order and in its 10 s, 8 s and 10 s waits. These details differ:

| Diagram | This firmware |
|---|---|
| Shows only the LV version | Skips all VV steps when S2-1 is OFF |
| DP at 60 °C is enough | Also needs 15 minutes since power-on after a cold start |
| V7 opens straight away in EVAC | V1 closes first, then V7 opens |
| VV1 is opened only in DP BACK | VV4 is switched on and VV1 checked again in PRE EVAC and EVAC |
| PRE EVAC opens V3, then V2 | Opens V2, then V3. The gap is only 0.1 s |
| PRE EVAC LOCK closes VV3, V2, V3 | Closes VV3, V3, V2 |
| Loops forever waiting for 26 Pa | Fault 05 after 7 minutes, then vents |
| Loops forever waiting for 0.013 Pa | **Same: there is no timeout** |
