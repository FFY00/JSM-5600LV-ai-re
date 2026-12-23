# Versions

The bus itself is the same in all versions that could be read. **Old and new boards of these versions can be mixed on the bus.** Mixing them was simulated: EOS V1.34, HT V1.21 and LV V1.07 log in and run with EVAC V2.01, FIS V1.32 and AUTO V1.24. *[E: `start_filipe`]* Whether they also understand each other's messages is a different question, see below.

## The two known sets

| Board | terminus | Filipe (FFY00) |
|---|---|---|
| FIS, master | V1.32, on NM (PP02181-4) | **V3.14, on NP (PP02183-1), not dumped** |
| AUTO | V1.24 | **V2.05, not dumped** |
| EOS | V1.23 | V1.34 |
| HT | V1.18 | V1.21 |
| EVAC | V2.01 | V2.07, [half of the dump is missing](#evac-v207) |
| LV | V1.04 | V1.07 |
| ACU (AT board) | V1.08 | No AT board |
| Boards on the bus | 7 | 6 |
| Quiet round | 38 ms | 32 ms, if FIS and AUTO behave like the old versions *[I]* |

Filipe's machine has no NM board. Its NP board does both jobs. Sheets 48 to 56 of the schematics show this kind of board: the FIS processor (U1), its bus driver (U17) and the connectors NM6 and NM7 are all on it. *[S: 49, 50; the labels were read on photos of the board]*

**What this means for Filipe's machine:**

- Everything about EOS, HT and LV here holds.
- Log-in order, search times, the 5.6 s start and the endless repeats are **inferred** from FIS V1.32 and AUTO V1.24. The programs of the other boards fit this master, so large differences are unlikely. *[I]*
- A recording at power-on would show it at once: [how to listen](5-troubleshooting.md#listen-to-the-bus).

## Bus program

| | Older: HT V1.18, EOS V1.23, EVAC V2.01, LV V1.04, ACU V1.08 | Newer: HT V1.21, EOS V1.34, LV V1.07 |
|---|---|---|
| Message arrives while the waiting room is nearly full | Could be accepted although a `00` byte was dropped | Always refused *[F: HT V1.21 1728–1756, 1810]* |
| Transmitter after a sent message | Not started again in one case. No effect found | Started again *[F: HT V1.21 15D4]* |
| Garbled refusal | Ignored, message lost | **The same, not fixed** *[E: `repeats_ht`, `repeats_eos`]*. EVAC V2.07 has the same code there *[F: 9A0C–9A72]* |

## Messages

| Message | Old | New |
|---|---|---|
| 0801, change the condenser | Ignored by EOS V1.23 | Works in V1.34 |
| 1E08–1E0B, scan calibration | No answer | EOS V1.34 answers 1E88–1E8B |
| 4B08, 4B09, scan modes | Unknown | EOS V1.34 |
| 5700, 5701, mains frequency | EOS V1.23 only answers | EOS V1.34 uses it |
| 7900, 7901, chamber scope | Unknown | EOS V1.34 |
| 6190, 61A0, 61B0, filament tests | Unknown | HT V1.21 answers 4191, 41A1, 41B1 |
| 6900, 6901, collector voltage | Unknown | HT V1.21 answers 6902, 6904 |
| 4304, 4310, 4311, 4322, 4324, venting | Ignored by LV V1.04 | LV V1.07 acts on them, answers 4312, 4314 |
| 4320, 4321, vent option | Unknown to EVAC V2.01 | EVAC V2.07 |

*[E: [probe results](listings/probe), all 65,536 first words sent to each H8 program. EVAC V2.07 from its [own page](../../Boards/FH-vacuum/EVAC-V2.07/README.md)]*

**Mixed sets:** LV V1.07 waits for venting messages that EVAC V2.01 never sends. Its vent functions then do nothing. An old LV with a new EVAC never answers 4310 and 4311. How EVAC V2.07 reacts to that is in the missing half of the dump.

## EVAC V2.07

In every second block of 1 KB the dump holds no usable program. For the bus this means:

| Part | State |
|---|---|
| Receive interrupt, 99F0–9BFF | Good. The same as in HT V1.21 |
| Second half of the send interrupt, 9800–99EF | Good. The same as in HT V1.21, except for the 16-byte waiting room (9880) *[F: bytes compared]* |
| 9400–97FF, first half of the send interrupt | **Missing.** Only its start, 95D2, is known from the vector table |
| 9C00–9FFF, longest message, end of the receive interrupt | **Missing.** Probably 4 bytes as in V2.01 *[I]* |
| Messages it acts on | Incomplete list |

A new read of the chip settles all of it.
