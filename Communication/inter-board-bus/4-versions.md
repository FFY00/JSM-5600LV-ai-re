# Versions

Addresses, speed and message format are the same in all versions that could be read. **Old and new boards of these versions can be mixed on the bus.** Mixing them was simulated: EOS V1.34, HT V1.21 and LV V1.07 log in and run with EVAC V2.01, both with FIS V1.32 and AUTO V1.24 and with FIS V3.14 and AUTO V2.05. *[E: `start_filipe`, `start_ffy00`]* Whether they also understand each other's messages is a different question, see below.

## The two known sets

| Board | terminus | Filipe (FFY00) |
|---|---|---|
| FIS, master | V1.32, on NM (PP02181-4) | V3.14, on NP (PP02183-1) |
| AUTO | V1.24 | **V2.05** |
| EOS | V1.23 | V1.34 |
| HT | V1.18 | V1.21 |
| EVAC | V2.01 | V2.07, [half of the dump is missing](#evac-v207) |
| LV | V1.04 | V1.07 |
| ACU (AT board) | V1.08 | No AT board |
| Boards on the bus | 7 | 6 |
| Quiet round | 38 ms | 33 ms *[E: `start_ffy00`, with EVAC V2.01]* |

Filipe's machine has no NM board. Its NP board does both jobs. Sheets 48 to 56 of the schematics show this kind of board: the FIS processor (U1), its bus driver (U17) and the connectors NM6 and NM7 are all on it. *[S: 49, 50; the labels were read on photos of the board]*

## FIS V1.32 and V3.14

Both were run with the other boards. For V3.14 these were AUTO V2.05, EOS V1.34, HT V1.21, LV V1.07, and EVAC V2.01 in place of Filipe's V2.07. *[E: `ffy00_*`, `start_ffy00`]*

| | V1.32 (terminus) | V3.14 (Filipe) |
|---|---|---|
| Boards that must answer | EOS, HT, AUTO, EVAC | The same *[F: F0011]* |
| Search order | 22, 24, 21, 25 | **21, 22, 24, 25** |
| Turn order | 25, 21, 24, 22, 20 | **25, 24, 22, 21, 20** |
| `00` after `F1` | Yes | **No** |
| After one `F9` | Repeats at once | **Repeats at its next turn** |
| After garbled refusals | Repeats | **Message lost** *[F: FA4A7–FA4BC; E: `repeats_fis`, 12 of 12]* |
| No reaction to the turn | 3 tries | 10 tries |
| AUTO hangs | Only the repeats are on the bus | The other boards still get turns, but AUTO refuses every message |
| Optional board dies | Bus stops until it returns or FIS is reset | The same. It runs again about 2 s after the board returns |
| Room for short messages | | About 42 |
| 4280 from EVAC without a PC, only with S2-3 ON | FIS sends 4201 after 0.5 s | The same |
| PC silent for 2.5 s | FIS sends 77E1 | The same |
| How the PC sends a message | SCSI command C0 | FA, with a board number. It can wait for the report of that board. See the [PC link](../pc-to-hardware/README.md) |

*[The last five rows are from the separate study of V3.14, F and E]*

**V3.14 also fits other microscope models.** Switches 1 to 4 of S1 on the NP board choose the model. For models 5900, 5901 and 5950 it needs only AUTO on this bus. The column is then reached through connector NM12. **Filipe's S1 is set to 5600.** Set to one of those three by mistake, FIS would not wait for EOS, HT and EVAC. *[F: F003F, port 302, F0011; P]*

## AUTO V1.24 and V2.05

The bus program changed in the same way as in FIS: no `00` after `F1`, 10 tries for the next board, a repeat only at its next turn, and a message is lost after garbled refusals. *[F: F916E, F94E0; E: `repeats_auto`, 12 of 12]* **V2.05 can also block the bus.** If its main program hangs, it refuses every message after about 42. *[E: `ffy00_hung_auto`]*

**Still inferred for Filipe's machine:** the missing half of EVAC V2.07. V2.01 took its place in the simulation. *[I]*

## Bus program of the H8 boards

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
| 4191, 41A1, 41B1, gun alignment | AUTO V1.24 runs the full alignment for all, answers 4104, 4102 | AUTO V2.05: full, filament only, tilt and shift only. Each has its own answers |
| 6A00, 6A01, full alignment below 5 kV | Unknown | AUTO V2.05: at 30 kV or at 5 kV |
| 4002, 4004, HT off and on | AUTO V1.24 only notes it | AUTO V2.05 also switches the LVSE relay |
| 6E08, 6E09, 6E0A with 0001, search curves | AUTO V1.24 has 6E01 instead | AUTO V2.05 |
| 7804, stage type | Not known to AUTO V1.24 | AUTO V2.05 takes 12.5 mm off the Z sensor |
| 4320, 4321, vent option | Unknown to EVAC V2.01 | EVAC V2.07 |

*[E: [probe results](listings/probe), all 65,536 first words sent to each H8 program. AUTO from the [V2.05 study](../../Boards/CD-electron-optics/V50-AUTO-V2.05/5-changes-from-v1.24.md); 6A0x, 4192, 41A2 and 6E08 also seen on the simulated bus here. EVAC V2.07 from its [own page](../../Boards/FH-vacuum/EVAC-V2.07/README.md)]*

**EVAC V2.01 reports VV2 in two ways, and the LV board hears only one.** When the LV board asks for VV2, EVAC answers 7104 with 0004 (closed) or 0002 (open) *[F: V2.01 6C30, 6C54]*. When EVAC moves VV2 in its own pump or vent sequence, it sends 0084 or 0082 *[F: 5764, 5808; E: LV V1.07 [timeline](../../Boards/FP-low-vacuum/LV-V1.07/listings/emulator-timelines.txt)]*. LV V1.04 and V1.07 both ignore 0084 and 0082 *[F: V1.04 33E0–33F8, V1.07 3226–323E; E: `vv2_reports`]*. EVAC V2.07 sends 0004 or 0002 there. **This should do little harm:** the LV board marks VV2 as open when LV mode starts, and it is suspended during venting. *[I]*

**Mixed sets:** AUTO V1.24 with FIS V3.14 answers every gun alignment with 4102, but FIS waits for 41A2 and 41B2. The PC would not see the partial alignments end *[I]*. LV V1.07 waits for venting messages that EVAC V2.01 never sends. Its vent functions then do nothing. An old LV with a new EVAC never answers 4310 and 4311. EVAC V2.07 ignores these answers. *[F: 8048–8324]*

## FIS V3.14 on a JSM-5900: it also sends for the column controller

**Not on a JSM-5600.** On models of the 5900 family FIS V3.14 also talks to the column controller on plug NM12. What this controller reports, FIS passes on to the bus under its own address 20. On a recording these look like messages from the PC. *[F 3.14: read in the program, not run]*

| FIS sends | When | At |
|---|---|---|
| `5201` `5301` `5401` `4101`, `4100` at the end | The controller starts an automatic function | F18F6 to F199F |
| `4310` `4311` `4322` `4324` | Events of low vacuum operation and of the vent setting, only while the controller reports HT ready | F105F |
| `7104 0002`, `7104 0004` | Events 0444 of the controller | F0FA2 |
| `5A00` `5A01` | External scan by an EDS system | F1786 |
| `630x` `4402` `4404` `80xx` `4F8x` `8Dxx` `88xx` `1F00` `7202` | A changed value, so that the other boards see it as if EVAC, HT or EOS had sent it | F97C9 to F9CE6 |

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
