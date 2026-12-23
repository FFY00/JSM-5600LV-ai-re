# LV board firmware V1.07 (JSM-5600LV)

What the low vacuum board (FP) does, how it works with the EVAC board (FH), how it fails and what to measure. Based on its firmware (FP U9, V1.07, 2001-02-09), the readable half of EVAC V2.07, and the [schematics book](../../../Documents/README.md#schematics) of September 2000.

> **This is the version in Filipe's machine (FFY00), and in aToms.** The terminus machine has [V1.04](../LV-V1.04/README.md). Do not mix code addresses between the two. What changed is [listed below](#what-changed-since-v104).

**LV pressure is wrong, will not settle, or the PC reports a valve failure? Go to [3-troubleshooting.md](3-troubleshooting.md).** If the machine will not pump down at all, this board is [an unlikely cause](3-troubleshooting.md#the-machine-will-not-pump-down).

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | MCU pins, connectors, test points, trimmers, LED, motor circuit |
| [2-operation.md](2-operation.md) | Start-up, pressure control, vent option, and how the board works with EVAC |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, failure modes, measurements |
| [../code-reference.md](../code-reference.md) | Every routine, variable, timer and bus state, for both versions |
| [../test-results.txt](../test-results.txt) | Odd input orders and faults, both versions side by side, alone and on the bus |
| [4-firmware.md](4-firmware.md) | Messages, routines, variables, tables, emulator |
| [listings/](listings/) | Disassembly, named pseudo-C, emulator timelines |
| [tools/](tools/) | Board model and scenarios, alone or together with EVAC V2.01 |

## Key findings

1. **The board has one actuator: the motor of needle valve VV6.** It sets the needle to one of 256 positions and reads chamber gauge PI4. It switches no other valve. *[S: 57, 60; F: 2112]*
2. **EVAC shows no sign of detecting this board.** EVAC acts only on its requests about air inlet VV2 (7104, 7185). DIP switch S2-1 on FH is what tells EVAC that LV is fitted. This is proven for EVAC V2.01. For V2.07 it is what the readable half of the dump shows. *[F: LV 1D24, 2C80; EVAC V2.07 8048–8324, 906C]*
3. **The needle is driven to its lowest position at every power-on.** A search for its real position exists but never runs, because of a number that is too large for the timer routine. *[F: 1CC0, 0830; E: `start`, `start_patched`]* This makes power-on a free test: LD1 off in under a second, then TP2 at about 0.25 V.
4. **In automatic, once settled, the display shows the target and not the gauge.** Use manual control to see the real reading. *[F: 2C52–2C70; E: `shows_target`]*
5. **The two boards can disagree about LV mode.** If the PC asks for LV while the machine is already in LV, EVAC V2.01 answers 4402, and this board stops controlling. A status request (63FF) repairs it. *[E: `repeat_lv`]* Whether EVAC V2.07 still does this is unknown.
6. **If this board is dead, EVAC V2.01 still enters LV mode, opens VV2 and raises no fault.** The pressure is then not controlled. *[E: `board_dead`]*
7. **EVAC V2.07 and this board share a new vent option.** The needle opens fully while EVAC draws air through the LV line before a vent. It is off until the PC asks for it, with a [box in the specimen window](2-operation.md). *[F: 3D66; E: `vent_option`; D: Jsm5000 5685CD]*
8. **The gauge cannot read below 7 Pa,** and learned needle positions are lost at every reset. Both as in V1.04. *[F: table 3E44, 0128]* The PC software [saves them and sends them back](2-operation.md#learning-run) when it starts.

9. **One bad gauge reading can stop pressure control until the next change to LV.** The display freezes and the buttons do nothing. *[E: [`vent_blip`](3-troubleshooting.md#display-frozen-and-the-buttons-do-nothing)]*
10. **If this program hangs, it blocks the bus for all boards.** S1 on FP or a restart clears it. *[E: `hung`]*
11. **After a restart of the PC program, valve VV2 can stay closed while this board believes it is open.** It happens if VV2 was closed at that moment (1 Pa setting or manual position 0). The needle moves, the pressure does not. Cure: choose 1 Pa, then the pressure you want. *[E: `lv_pair_fuzz.py`; [details](2-operation.md#where-the-two-can-disagree)]*

## What changed since V1.04

Compared instruction by instruction: about 5,100 of 5,789 are the same once moved addresses are allowed for. The pins, the pressure and position tables, the control rules and the time limit of 315 s are identical.

| Change | V1.04 (terminus) | V1.07 (FFY00, aToms) | On the machine |
|---|---|---|---|
| **Power-on** | Searches for the needle, 6 to 36 s | Search never runs, target 0 after 0.3 s *[F: 1CC0]* | LD1 goes off at once. The needle always closes |
| **Pressure display** | Always the gauge | The target, once settled in automatic *[F: 2C52]* | Looks steadier. Hides small errors |
| **Large disturbance after settling** | Stays "settled", no time limit *[E: same test on V1.04]* | Leaves "settled", time limit counts again *[F: 2392]* | A leak now ends in message 710A instead of nothing |
| **Vent** | Suspends at 6305 | Already at 4304, vent accepted *[F: 3CBA]* | Stops moving the needle earlier |
| **Vent option** | None | 4324, 4322, 4310, 4311 *[F: 3D66]* | Needle fully open during the purge, if switched on |
| **Manual limit with 800 µm** | Always position 140 | 140, or the average of the learned positions for 130 and 140 Pa *[F: 3106]* | The highest manual pressure can shift |
| **HT READY in LV** | Pressure sent when it changes | Also sent at once *[F: 3C28]* | Display updates sooner |
| **7101 other than 1** | No answer | Answers "stopped", but goes on *[F: 3704]* | The PC can be told something wrong |
| **Passing the turn after its own message** | Transmitter not started again | Started again *[F: 1546]* | None expected, it was already running. HT V1.21 and EOS V1.34 have the same change |
| **Bus queue almost full** | Drops bytes | Refuses the message with F9 *[F: 169A, 1780]* | Fewer damaged messages |

**Swapping chips:** LV V1.04 ignores the vent option messages, so it may well work with EVAC V2.07, but half of that program is unread. LV V1.07 also ran with EVAC V2.01 in the emulator. Neither mix has been tried on a machine. *[I; E: `normal`]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware. LV addresses unless marked EVAC |
| **D: address** | Proven. Read in the PC software 5.26 at that address, program `SEM32.DLL` or `Jsm5000.exe`. The software of a given machine can differ |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmware did this in the emulator. Needle speed and chamber behaviour are invented |
| **C** | Calculated from component values on sheet 60. Good to a few percent at best |
| **P** | Seen in a board photo |
| **M** | JEOL manual, section 3.9 |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on the microscope.** The drawing is PK02213 of 1997. Filipe's board and the terminus board both carry the number PP02213-3.

**EVAC V2.07 is only half readable.** Everything at an address with bit 10 set is missing from every read so far. Statements about it come from the other half.

## Firmware sets

As listed by Filipe on 2026-12-23. More detail in [compatibility.md](../../../compatibility.md).

| Set | Software version | EOS (CD U17) | EVAC (FH U16) | HT (BJ U21) | LV (FP U9) | ACU (AT U44) |
|---|---|---|---|---|---|---|
| **aToms** | 5.50 | V1.34 | V2.07 | V1.21 | **V1.07** | not listed |
| **FFY00** | 5.26 | V1.34 | V2.07 | V1.21 | **V1.07** | not listed |
| 55555 | 1.23.0.4 | V1.19 | V1.14 | V1.13 | not listed | not listed |
| terminus | unknown | V1.23 | V2.01 | V1.18 | V1.04 | V1.08 |

Part numbers: EOS PS00011, EVAC PS00009, HT PS00010, LV PS00015, ACU PS00021.

## Open questions

| Question | What settles it |
|---|---|
| Does the needle really go to 0 at every power-on? | Open the needle, note TP2, restart, and look at TP2 and LD1. Expected: LD1 off in under a second, TP2 about 0.25 V. V1.04 would take 6 to 36 s and leave TP2 where it was |
| Does it trip the lower cut-off on the way? | The same test. LD1 coming back on means yes |
| Does EVAC V2.07 detect this board or answer a repeated LV request differently? | Read the EVAC chip again, with address line A10 working |
| Are TP3 and TP2 as calculated? | Record both at several pressures in manual ([table](3-troubleshooting.md#baseline-to-record)) |
| Is TP1 set above 4.7 V? If not, high pressures with the 400 µm orifice trip the motor cut-off | Measure TP1 |

## How this was checked

- **Dump:** one read only. It differs from V1.04 in the ways a new version would, both tables are intact, and all code decodes cleanly. A second read would confirm it.
- **Disassembly:** all 5,789 instructions agree with rizin's H8/300 disassembler in operation, registers and branch targets.
- **Emulation:** 29 scenarios run this firmware alone and 5 beside EVAC V2.01. None hit an unknown instruction.
- **On the simulated bus** with FIS V3.14, AUTO V2.05, EOS V1.34, HT V1.21 and EVAC V2.01: 11 situations, [results](../test-results.txt). EVAC V2.07 cannot run.
- The files in `Debugging/` were not used.
