# EVAC V2.07: operation

Read from the readable half of the program. **Missing** means the code is in a block the dump does not contain. Addresses are V2.07 ROM addresses. State numbers are hexadecimal.

Each valve move is followed by a check about 0.1 s later. "Check" for V4 and VV1 means the position switch, tried every 0.5 s. The times assume the same timer clock as V2.01, because most of the timer interrupt code is missing.

## States

| HV | LV | Name | HV code | LV code |
|---|---|---|---|---|
| 1 | 9 | DP BACK | missing | missing |
| 2 | A | DP BACK LOCK | end only | missing |
| 3 | B | PRE EVAC | complete | complete |
| 4 | C | PRE EVAC LOCK | complete without LV, start with LV | complete |
| 5 | D | EVAC | end only | complete |
| 6 | E | EVAC LOCK | complete | missing |
| 7 | F | VENT | start without LV | missing |
| 8 | 10 | VENT LOCK | end only | end only |
| **17** | **1F** | **VENT, new option** | complete | complete |
| **18** | **20** | **VENT LOCK, new option** | start | start |

*[Switches at 2030 and 28A4]*

When the machine changes from LV to HV, it goes to the matching HV state, with two exceptions: EVAC goes back to PRE EVAC, and the new vent goes to normal VENT once VV3 has closed (2338–23D0).

## Valve sequences

"On" means the valve is energised. V7 on opens V4, and VV4 on opens VV1.

| State | Steps |
|---|---|
| **2 DP BACK LOCK** | *missing*, V1 off, 2 s |
| **3 PRE EVAC**, no LV | 1 s, V2 on, V3 on, 2 s |
| **3 PRE EVAC**, with LV | 1 s, VV4 on, check VV1 open, V2 on, V3 on, VV3 on, 2 s |
| **4 PRE EVAC LOCK**, no LV | 1 s, V3 off, V2 off, 2 s |
| **4 PRE EVAC LOCK**, with LV | 1 s, VV3 off, V3 off, V2 off, *missing* |
| **5 EVAC** | *missing*, V7 current check, check V4 open, 8 s, V1 on, 2 s |
| **6 EVAC LOCK**, normal | 1 s, V7 off, check V4 closed, V1 off, 2 s |
| **6 EVAC LOCK**, for lock 1 or 0B, or going to LV | 2 s, VV4 off, check VV1 closed, V7 off, check V4 closed, V1 off, 2 s |
| **7 VENT**, no LV | 1 s, V2 on, V6 on, *missing* |
| **8 VENT LOCK** | *missing*, V6 off check, V2 off, V1 off, 2 s |
| **B LV PRE EVAC** | 1 s, V2 on, V3 on, VV3 on, 2 s |
| **C LV PRE EVAC LOCK** | 1 s, V3 off, V2 off, VV3 off, 2 s |
| **D LV EVAC** | 1 s, V1 off, 1 s, VV3 on, VV2 on if the LV board allows it, V7 on, check V4 open, 8 s, V1 on, 2 s |
| **10 LV VENT LOCK** | *missing*, V1 off, 2 s |
| **18** | 1 s, V6 off, *missing* |
| **20** | 1 s, VV4 off, check VV1 closed, V6 off, V2 off, *missing* |

*[3000, 3068, 3280, 3802, 38D4, 3B5A, 4000, 437C, 4802, 490E, 4A1A, 5000, 532E]*

## The new vent option

States 17 (HV) and 1F (LV). *[40B6–436C, 5068–531E]*

| Step | Action | Wait |
|---|---|---|
| 1 | | 1 s |
| 2 | VV4 on | |
| 3 | Check VV1 open | until open |
| 4 | If flag F83C is set, wait first | 8 s |
| | VENT lamp blinks, V2 on | |
| 5 | VV3 on | |
| 6 | **Send 4311, VV2 on** | 5 s |
| 7 | V1 on | 15 s |
| 8 | VV3 off | 20 s |
| 9 | **Send 4310, VV2 off** | |
| 10 | V6 on | 2 s |
| 11 | Done | |

- **What it does:** about 40 s pass between opening VV2 and opening V6. On 4311 the LV board opens its needle valve fully, and on 4310 it moves it back ([LV V1.07](../../FP-low-vacuum/LV-V1.07/2-operation.md)).
- **Why:** *inferred*, a slower and gentler start of the vent.
- **How to switch it:** message 4321 turns it on and 4320 turns it off. PC software 5.26 sends 4321 (`SetVentMode`). It is off after a reset. EVAC answers 4324 (on) or 4322 (off).
- **It needs S2-1 ON.** With S2-1 OFF it is always off. During a vent the setting cannot be changed. *[9058–90CA]*
- **Not known:** how the vent routine chooses this sequence. That code (1E1A) is missing.

## Lock procedures

The variable F826 says why the machine is in a lock state.

| Lock | HV, LV routine | What it does |
|---|---|---|
| 0 | 1B56 or 1E1A, 245A or 269A | Normal pumping or venting. Mostly missing |
| 1, 0B | 209E, 2912 | Lock the current state |
| 2 | 1F26, 27AA | Finish the lock state, then normal pumping. End only |
| **15**, new | 2248, 2ABE | HT off, call 8D3C (missing), close the current state, go to DP BACK and stay there |
| **16**, new | 2158, 29CE | From DP BACK, close V1, then go to PRE EVAC or EVAC depending on the vacuum, then normal pumping |

15 and 16 look like a pair: hold the machine in DP BACK, then release it. What sets them is not in the readable half. With S2-3 ON, the EVAC switch sends 42FF in lock 15 and 4280 otherwise (11AA–11C0).

## Pump-down rules

| Rule | Value | Address |
|---|---|---|
| DP hot at power-on | Ready at once | 79C8 |
| DP warm-up | Hot and 15 min | 7A3C |
| DP never hot | 30 min, fault 03 | 7ACE |
| DP cooled | Fault 02, then 15 min to recover, else 04 | 7A70, 7B2C |
| SET-L not reached | 7 min, fault 05. Counts only after the PRE EVAC valves have finished | 795C, 73DE |
| Vacuum below SET-L in EVAC | Fault 06, only if HT had been ready and fell | 797A–7994 |
| Gauge at FE or more | Fault 09 | 79A2 |
| HT ready | Normal mode, no vent request, and the permission flag F849 set | 71F8 |

## Faults

| Code | Class | Sent as | Cause |
|---|---|---|---|
| 01 | 1 | 6401 | Water. *Test missing* |
| 02 | 3 | 6402 | DP was hot, now cold |
| 03, 04 | 3 | 6403 | DP not hot, did not recover |
| 05, 06 | 2 | 6404 | No SET-L in time, vacuum lost |
| 07, 08 | 1 | 6405 | RP1, RP2. *Tests missing* |
| 09 | 1 | 6489 | Gauge |
| 0B to 0F | 1 | 648B to 648F | A valve is not at rest: 0B V1, V2, V3, V6, V7, V5, V8; 0C V4; 0D FT1, VV2, VV3, VV4, VV5; 0E VV1; 0F VS1, VS2 |
| 13 | 1 | 6493 | V8 current lost, more than 3 bad checks |
| 15, 16 | 2 | 6407 | Airlock. *Tests missing* |
| 17 | 4 | 6407 | Airlock contact reads 0 during pumping (582A–5856) |
| 18 | 4 | 6408 | Airlock. *Test missing* |
| 19 | 5 | 6407 | Airlock. *Test missing* |
| 20, 21 | 1 | 64A0, 64A1 | V1 does not close, open |
| 22, 23 | 1 | 64A2, 64A3 | V2 |
| 24 | 1 | 64A4 | V3 does not close |
| 2B | 1 | 64AB | V7 does not open |
| 2C, 2D | 1 | 64AC, 64AD | VV1 does not close, open. 360 tries, about 3 min |
| 2E, 2F | 1 | 64AE, 64AF | VV2 |
| 30 | 1 | 64B0 | VV3 does not close |
| 37 | 1 | 64B7 | VS2 does not open |
| 41 | **6** | 6409 | Message 77F1 |
| 42 | **6** | 6409 | Message 77F1 with S2-2 ON, or with S2-4 ON and stage type 1 |

- Simple valves fail on the third bad check.
- Codes 0A, 12, 14, 25 to 2A, 31 to 36 and 40 exist in V2.01. Their tests would be in missing blocks, so they are not confirmed here.
- **What each class does to the machine is missing** (fault handler 7E38). Do not assume it is the same as in V2.01, above all for class 6.

*[Sending: 8802–894C. Tests: 6110–6B72, 687A, 68D4, 697C, 7002, 7260–7368, 7800–7B62, 827C–82A0]*

## Airlock

Only runs with S2-2, S2-4 or S2-5 ON, so not on Filipe's machine as it is set now.

- The airlock contact counts as changed after 10 equal readings in a row. V2.01 uses 5. *[70B6, 70F2, 711E]*
- The contact check is off for stage type 2, and for type 0 unless S2-2 is ON. *[7054–7076]*
- Two new steps, 0B and 0C, call routines that are mostly missing (8E3C, 8F58).
- Venting the airlock turns HT off first when the stage type is 1 and flag F84D is set. *[1938–1948]*
