# LV board firmware V1.04 (JSM-5600LV)

What the low vacuum board (FP) does, how it works with the EVAC board (FH), how it fails and what to measure. Based on its firmware (FP U9, V1.04, 1999-08-18), the EVAC firmware V2.01 from the same machine and the [schematics book](../../../Documents/README.md#schematics) of September 2000.

> **This is the terminus version.** The FFY00 and aToms machines have LV V1.07, documented separately in `Output/Boards/FP-low-vacuum/LV-V1.07`. The two ROMs differ, so do not use code addresses, timings or limits from here for V1.07 without checking them there. See [firmware sets](#firmware-sets).

**LV pressure is wrong, will not settle, or the PC reports a valve failure? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | MCU pins, connectors, test points, trimmers, LED, motor circuit |
| [2-operation.md](2-operation.md) | Start-up, pressure control, learning run, and how the board works with EVAC |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, failure modes, measurements |
| [../code-reference.md](../code-reference.md) | Every routine, variable, timer and bus state, for both versions |
| [../test-results.txt](../test-results.txt) | Odd input orders and faults, both versions side by side, alone and on the bus |
| [4-firmware.md](4-firmware.md) | Messages, routines, variables, tables, emulator |
| [listings/](listings/) | Disassembly, named pseudo-C, emulator timelines |
| [tools/](tools/) | Board model and scenarios, alone or together with the EVAC firmware |

For valves, pumps and pump-down, see [EVAC V2.01](../../FH-vacuum/EVAC-V2.01/README.md).

## Key findings

1. **The board has one actuator: the motor of needle valve VV6.** It sets the needle to one of 256 positions and reads chamber gauge PI4. It switches no other valve. *[S: 57, 60; F: 23D8]*
2. **EVAC does not detect this board, and this side confirms it.** At start-up the board sends one message, 7186 (needle position), besides pressure readings. EVAC has no code for either. DIP switch S2-1 on FH is what enables LV. *[F: LV 1FE2, 2ED4; EVAC 6C74–7106]*
3. **The link is only RS485 messages.** EVAC announces LV mode (4404) or HV mode (4402). The LV board can ask EVAC to close or open air inlet VV2 (7104). *[F: LV 1AA6, 1AD8, 2202; EVAC 70BC]*
4. **If this board is dead, EVAC still enters LV mode, opens VV2 and raises no fault.** The needle stays where it was, so the pressure is not controlled. *[E: `board_dead`]*
5. **The two boards can disagree about LV mode.** If the PC asks for LV while the machine is already in LV, EVAC answers 4402. This board takes that as "HV" and stops controlling, while the machine stays in LV. A status request (63FF) to EVAC repairs it. *[F: EVAC 1712–172C, LV 1AD8; E: `repeat_lv`]* PC software 5.26 always asks for the opposite of the mode it sees, but it [can repeat a request](../../../Communication/pc-to-hardware/3-running.md#low-vacuum-requests). *[D]* The software of this machine may differ.
6. **The gauge cannot read below 7 Pa.** A display of "1 Pa" only means VV2 is closed and the gauge is at its lower end. *[F: table 3ADE, 2EA2–2EB6]*
7. **LD1 on means the motor is disconnected.** That is normal for the first 6 to 36 s after power-on. Later, it is a fault. *[S: 60; F: 1EFA, 200A; E: `start`, `start_between`]*
8. **Learned needle positions are kept in RAM only.** They are lost at every reset unless the PC writes them back. *[F: 0132–013A, 342A]*

9. **One bad gauge reading can stop pressure control until the next change to LV.** The display freezes and the buttons do nothing. *[E: [`vent_blip`](3-troubleshooting.md#display-frozen-and-the-buttons-do-nothing)]*
10. **If this program hangs, it blocks the bus for all boards.** S1 on FP or a restart clears it. *[E: `hung`]*
11. **After a restart of the PC program, valve VV2 can stay closed while this board believes it is open.** It happens if VV2 was closed at that moment (1 Pa setting or manual position 0). The needle moves, the pressure does not. Cure: choose 1 Pa, then the pressure you want. *[E: `lv_pair_fuzz.py`; [details](2-operation.md#where-the-two-can-disagree)]*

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

**Nothing here has been measured on the microscope.** The drawing is PK02213 of 1997 and the board is PP02213-3.

## Firmware sets

The sets known so far, as listed by Filipe. This document covers the LV chip of the terminus set.

| Set | Software version | EOS (CD U17) | EVAC (FH U16) | HT (BJ U21) | LV (FP U9) | ACU (AT U44) |
|---|---|---|---|---|---|---|
| aToms | 5.50 | V1.34 | V2.07 | V1.21 | V1.07 | not listed |
| FFY00 | 5.26 | V1.34 | V2.07 | V1.21 | V1.07 | not listed |
| 55555 | 1.23.0.4 | V1.19 | V1.14 | V1.13 | not listed | not listed |
| **terminus** | unknown | V1.23 | V2.01 | V1.18 | **V1.04** | V1.08 |

Part numbers: EOS PS00011, EVAC PS00009, HT PS00010, LV PS00015, ACU PS00021.

## Open questions

| Question | What settles it |
|---|---|
| Does a second LV request happen in practice? Software 5.26 can repeat one, but sends no status request during the change ([details](../../../Communication/pc-to-hardware/3-running.md#low-vacuum-requests)). Both upset this board | Record RS485 while switching to LV. Look for 4402 from EVAC while the machine goes to, or is in, LV |
| Are TP3 and TP2 as calculated? | Record both at several displayed pressures ([table](3-troubleshooting.md#baseline-to-record)) |
| How far is the ROM pressure table from the truth? | Compare the display with a reference gauge on the chamber |
| Is TP1 set above 4.7 V? If not, high pressures with the 400 µm orifice trip the motor cut-off | Measure TP1 |
| Does start-up sometimes miss the needle and drive it to 0? By calculation about 1 position in 8 can be missed | Note how long LD1 stays on at each power-on. About 35 s, with the needle not near 255, means a miss |
| What happens mechanically with the FP1 plug off? By calculation the motor is driven with no cut-off | Do not test. The potentiometer has an end stop that holds only [about 0.35 N·m](../../../Research/low-vacuum.md#parts-on-fp-and-in-the-lv-power-box). Check by eye whether VV6 has a slip clutch |

## How this was checked

- **Disassembly:** all 5,480 instructions agree with rizin's H8/300 disassembler in operation, registers and branch targets.
- **Emulation:** 23 scenarios run this firmware alone. Five more run it beside the real EVAC firmware, with each receiving the other's messages. None hit an unknown instruction.
- **Not emulated:** the RS485 wire and its token passing. Messages are moved between the firmware's own queues.
- **Timer rates** follow the settings the firmware writes. The clock is 19.6608 MHz, halved internally.
- The files in `Debugging/` were not used.
