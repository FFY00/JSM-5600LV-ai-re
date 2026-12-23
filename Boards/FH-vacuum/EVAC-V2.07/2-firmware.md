# EVAC V2.07: firmware reference

Addresses are ROM addresses in `Output/Firmware/FFY00/FH/EVAC-FH-U16-V2.07-PS00009.bin`. The processor and board are described in [V2.01](../EVAC-V2.01/4-firmware.md#processor). **Missing** means the code is in a block the dump does not contain.

## Messages received

| Message | Effect | Address |
|---|---|---|
| 40F4 | Host gives HT permission. *Start missing* | 8000 |
| 4201 | EVAC | 8014–802C |
| 42F2, 42F4 | Host refuses, permits pump-down | 8034–806A |
| 4301, 43F4 | VENT, host permits VENT | 8070–80CC |
| **4320, 4321** | **Vent option off, on.** Answer 4322 or 4324 | 808E–80B6, 9058 |
| 4400, 4401, 44F2, 44F4 | HV, LV, host answers | 80D4–8146 |
| 4501, 45F4 | Pump the airlock, host permits | 814E–8180 |
| 4601, 46F4 | Vent the airlock, host permits | 8188–81B0 |
| 63FF, 64FF, 65FF, 6F25 | Report status, fault, DIP switches, version | 81B8–81F4 |
| 7400, 7401 | Vent allowed, inhibited. Answer 7402, 7404 | 8200–8224 |
| 773F | Answer 7731 if SET-H is passed, else 7730 | 8230–8248 |
| 77E0, 77E1 | Front panel off, on | 8254–8268 |
| 77F1 | Force fault 41 or 42, now class 6 | 8274–82A0 |
| 780x | Stage type request. Answer 7880 + type in use | 82AA–82C6, 90CC |
| 7104 0000 / 0001 | LV board: open, close VV2 | 82DA–82FE |
| 7185 | LV board: 0001 stops VV2 from opening, any other value allows it | 830A–8320 |

**77F2 is not handled any more.** V2.01 used it for an airlock step.

**Stage types** are taken only while the airlock is idle and its contact reads 1. Types 0, 2 and 4 are always accepted, type 1 needs S2-4, type 3 needs S2-5. A refused request is answered with the old type.

**With S2-3 ON**, requests are answered with a question to the host first: 42FF, 43FF, 44FF, 45FF or 46FF.

## Messages sent

| Message | Meaning | Address |
|---|---|---|
| 4310, 4311 | VV2 is about to close, open | 42E4, 41E2, also in 5068 |
| 4402, 4404 | HV, LV mode | 8388, 8392, 182E, 1838 |
| 6301, 6302, 6303 | DP BACK, PRE EVAC, EVAC | 83A4–83F8 |
| 6300, 6306 | In EVAC, airlock contact reads 0 with flag F84D set. 6306 if F847 is also set | 83CA–83E6 |
| 6304, 6305 | *Missing* | |
| 6401–6409, 6480 + code | Faults, see [the table](1-operation.md#faults) | 8802–894C |
| 7104 0004 / 0002 | VV2 closed, open, after each check | 6A74, 6B18 |
| 7730, 7731 | SET-H lost, passed (S2-3 ON) | 780E, 783A, 7904 |
| EF25 record | Version 2.07, 2001-04-10 | 895C |

**Repeated HV or LV requests:** V2.01 can answer with the opposite word. The start of this routine (1736) is missing here, so it is unknown whether V2.07 still does it.

**A 63FF status reply can mislead the LV board about VV2.** When EVAC answers the LV board's 63FF status poll with the **4404 (LV-mode)** word while VV2 is in fact **closed**, the LV board reads VV2 as **open**. This is a cross-board mismatch between what EVAC reports and VV2's real state, not a fault EVAC raises. The LV side of it is worked through in [FP-low-vacuum/code-reference.md](../../FP-low-vacuum/code-reference.md). *[From the LV thread; not measured.]*

**Transmitter restart:** LV V1.07, HT V1.21 and EOS V1.34 start the transmitter again when they pass the turn after a message (driver state F0, then FC). V2.07 sends F0 after F1 (99A4), but the FC part is in a missing block.

## Variables

Unchanged from V2.01: F81A state, F81B step, F817 finished, F826 lock, F820 vacuum, F821 HT, F824 LV mode, F838 S2, F832 and F833 fault. See the [V2.01 list](../EVAC-V2.01/4-firmware.md#main-variables).

| RAM | Meaning |
|---|---|
| F840 | Airlock contact: 1 = P3.3 low, FF = P3.2 high, 0 = neither |
| F846 | Stage type |
| F848 | LV board allows VV2 |
| **F84D** | New. Used by the airlock and status code. What sets it is missing |
| **F84E** | New. Vent option, 1 = on |
| **F84F** | New. Second counter for the vent option |
| **F850** | New. Set when VV3 closes in the vent option |

The serial buffers moved up by 4 bytes. Names used in the listings are in [tools/symbols.txt](tools/symbols.txt).

## Timers

| Routine | Timer | Count |
|---|---|---|
| 048C | TMR1 | 10.1 ms. 100 counts are 1.01 s |
| 02E6 | TMR0 | 25.1 ms |
| 736A | free-running timer | 100 ms counters |

*Inferred:* the timer set-up is the same as in V2.01, but the interrupt code is mostly missing.

**Send-queue race (expected, not confirmable here).** In V2.01 the transmit enqueue is not interrupt-safe, and the per-state software-timer callbacks send messages from interrupt context during a vent and an LV-mode switch, which can corrupt the send queue — the same hazard as the EOS board (see [V2.01 4-firmware](../EVAC-V2.01/4-firmware.md) and its [test](../EVAC-V2.01/tools/send_race_test.py)). V2.07 uses the same architecture and the same enqueue (9312 → the queue manager), so the fault is expected here too, but the vent and LV-mode callbacks that trigger it (V2.01 addresses 15CE, 1678, 1726, 1760) fall in V2.07's **missing** A10=1 blocks, so it cannot be reproduced from this partial dump.

**Output writes are safe from interrupts (same as V2.01).** The ACU-style fault, where an interrupt corrupts an output write, does not apply: EVAC's outputs are plain port bits written with single atomic `bset`/`bclr` instructions, and no interrupt touches the valve/pump bits (only P2DR bit 6, the RS485 driver enable). The readable half of V2.07 shows the same port-write style and the same serial handler, so the conclusion carries over. See [V2.01 4-firmware](../EVAC-V2.01/4-firmware.md) and its [output-write test](../EVAC-V2.01/tools/output_write_test.py).

## Routine map

| Address | Purpose | Readable |
|---|---|---|
| 07B8–0936 | Main program and loop | from 0802 |
| 0A04, 0BC8, 7260 | RAM set-up, self-test, valves at rest | yes, start only, yes |
| 0EAA | Reads S2 | **missing** |
| 1000–13FE | Front panel switches | most |
| 1546, 1672, 1736 | EVAC, VENT, HV or LV request | **missing**, end of 1736 |
| 196E | Lamps | yes |
| 1B56, 1E1A | HV pump-down, vent | start only, **missing** |
| 245A, 269A | LV pump-down, vent | **missing** |
| 2338, 2BAE | LV to HV, HV to LV | start only |
| 2158, 2248 (HV); 29CE, 2ABE (LV) | Lock 16 (release) and lock 15 (hold) handlers | yes |
| 2CD2–437C, 4692–532E | States | [see the table](1-operation.md#states) |
| 54DA, 57E2, 599A, 5ABA, 5BAC | Airlock | about half |
| 6110–6F26 | Valve checks | about half |
| 71F8, 736A | HT ready, 100 ms counters | yes, start only |
| 7540, 79C8 | Safety monitor and vacuum level, DP temperature | end only, yes |
| 7E38, 872A | Fault handler, fault sending | **missing**, from 8802 |
| 7F38, 8364 | Receive messages, send status | from 8000, start only |
| 8D3C, 8DB8, 8E3C, 8F58 | New routines | **missing** |
| 9312, 9414, 946C | Send word, send word with value, serial driver | yes, missing, about half |

The full routine by routine result is in [compare-v201.txt](listings/compare-v201.txt).

**The lock-15/16 handlers are readable, only their trigger is not.** The main loop (07B8) runs them when `lock` is non-zero, picking by mode: in HV, `lock` = 0x15 → 2248 and 0x16 → 2158; in LV, 0x15 → 2ABE and 0x16 → 29CE. These four have no counterpart in V2.01. Lock **15 (hold)** calls `ht_off` and 8D3C, zeroes the F808/F80A accumulators, steps the state and sets flag F815 — it holds the machine in DP BACK. Lock **16 (release)** advances a short sub-sequence, branches on `vacuum`, and clears `lock` at the end. So the "hold then release" pair that [1-operation.md](1-operation.md#the-new-vent-option) describes is these routines; what is still missing is only the code that *sets* `lock` to 15 or 16 (it is in an unreadable block). *[From the readable V2.07 dispatch; the handlers call into missing blocks, so some steps are not visible.]*

## Open questions

These need a good dump:

1. What does each fault class do, above all class 6? (7E38)
2. How is the new vent option started? (1E1A, 269A)
3. What *sets* lock 15 and 16? (The handlers 2248/2158/2ABE/29CE are readable — see above — but the code that writes `lock` = 15 or 16 is in a missing block.) And what does 8D3C do?
4. Does S2 still map to the same settings? (0EAA)
5. Are faults 0A and 37 raised at the same moments after power-on? (0C00–0FFF)
6. Does a repeated LV request still get the wrong answer? (1736)
7. What sets the "HT fell" value, and can a fast vacuum loss still be missed? (7400–77FF)
8. Is there any test for the LV board? (any missing block)
