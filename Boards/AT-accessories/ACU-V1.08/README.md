# ACU V1.08 knowledge base (JSM-5600 / 5600LV)

The ACU ("attachment CPU") is the interface board for **optional equipment**: external scan systems, EDS or other analysers, the probe current detector, and a vent interlock. It is board AT, "ATT CPU B.", PK02591. This is based on its firmware (U44, V1.08), the four GAL dumps on the board and schematic sheets 61–68 and 72–75, and the drawing of the vent interlock cable.

**The dump is from the "terminus" set, not from Filipe's microscope.** The board photos show the same chip versions as that set, so they are most likely of the same machine *[I]*. Filipe's machine (FFY00) has no AT board. See [what that means](../README.md#a-microscope-without-this-board).

**It can stop the microscope from venting. Problem with venting, external scan or no image? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | MCU pins, internal bus, DIP switches, connectors, test points, LEDs |
| [2-operation.md](2-operation.md) | What the firmware does, option by option |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, checks, what the firmware cannot see |
| [4-firmware.md](4-firmware.md) | Memory map, routines, RS485 messages, unused code |
| [5-interfaces.md](5-interfaces.md) | **Connect or build equipment:** pins, levels, timing, rules, and what works without this board |
| [listings/](listings/) | Disassembly, pseudo-C and emulator timelines |
| [tools/](tools/) | ACU board model and scenarios for the emulator |

## Key findings

1. **The label is right.** The dump reports itself as version 1.08, dated 1998-10-23, in the same record format as EVAC and LV. *[F: 2908–291E; E: `version`]*
2. **DIP switch S1 decides which options exist.** Nothing is detected automatically. An option whose switch is OFF is ignored completely. *[F: 2F5E–305E; E: `messages_ignored_when_switch_off`]*
3. **On the photographed board S1-3 (vent interlock) and S1-4 (external scan) are ON.** The matching cables are plugged in. Check the switches on your own board. *[P: AT.jpg]*
4. **With S1-3 ON, the microscope vents only if both VENT LOCK inputs are pulled to 0 V.** If the external unit is off, unplugged, or uses only one of the two inputs, the ACU sends "inhibit vent" at the first HT READY. EVAC then refuses VENT, and also refuses switching between HV and LV. *[F: 32FA–33AA, 2928–295A; EVAC V2.01 1622, 16FC; E: `vent_lock`]*
5. **The interlock has gaps.** If EVAC restarts alone, it forgets the block and the ACU does not send it again. There is also no block until the PC program has set the kV. *[E: `evac_restarts_alone`, `real_bus`]*
6. **The inhibit can outlast its cause.** The ACU sends a change only while the machine is at HT READY in HV mode. If the external unit releases the lock at any other time, EVAC stays inhibited until the next HT READY. *[F: 292E–2964, 3C1A; E: `vent_lock_lv`]*
7. **The ACU does nothing until the EOS board sends message 6000, at the first kV change.** The PC program causes it during its start. There is no timeout. *[F: 2F3E–2F5C; E: `bus_dead`, `real_bus`]*
8. **⚠ From power-on until that first kV change, the HT READY contacts for external equipment can be closed by chance.** [Do not rely on them alone](5-interfaces.md#ht-ready-at16). *[S: 63; F: 30E4, 3142; E: `ht_relays_before_start`; I: chance]*
9. **An external device that holds its "EXT SCAN ENA" line low takes over the beam at once, even at start-up**, without asking the operator. *[F: 347A–34D8; E: `esitf_active_at_boot`]*
10. **Any change of the scan mode ends external scan silently.** EOS does not tell the ACU, so the PC still shows it as on. *[E: `real_bus`]*
11. **If the board dies while running, the whole bus stops,** and with it every command to the microscope, until it is back. *[E: `real_bus`]*
12. **Where the board is wired as drawn, EVAC gets its power through it.** Sheet 61 routes LV-PS A-10 to AT6, and AT7 on to the EVAC board. A bad contact at AT6 or AT7 looks like a dead EVAC board. In the photo AT7 is empty. *[S: 61, 65; P]*
13. **In the photo AT13 is empty.** That is the video input for external scan. As drawn, an external system could then move the beam but would receive no image. *[P; S: 61, 64]*
14. **Two rare timing faults.** About one output command in 1,000 is lost without notice, so the HT READY contacts can stay closed after the vacuum was lost. Much more rarely the ACU's messages, the vent lock included, are lost or wrong for a while. **In the worst case the ACU stops the whole bus, and HT OFF from the PC does not work: use the key.** [Details](4-firmware.md#two-timing-faults). *[E: `write_race`, `send_queue_race`, `acu_stuck.py`; not seen on a real board]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the ACU firmware at that ROM address (or in the board named) |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3). PK02340 is page 3 of `Documentation/Additional schematics.pdf` |
| **G: chip** | Proven. Logic equation decoded from that GAL dump |
| **E: scenario** | Tested. The real firmware did this in an emulator. The rest of the bus is an invented stand-in |
| **P** | Seen in a board photo |
| **M** | JEOL manual |
| **C** | Calculated from values on the drawing |
| **PC** | Read in the JSM-5610 V5.26 PC software. The 5600 version may differ |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope. The schematics carry handwritten changes, so the board may differ in detail.

## Open questions

| Question | What settles it |
|---|---|
| What unit is connected through AT16 on the terminus machine? | Follow the cable to the round plugs VS1 to VS4. Shorting plugs V-1 and V-2 there mean nothing is connected |
| Is that unit still in use? | If not, S1-3 can be OFF. See [the check](3-troubleshooting.md#vent-is-refused) |
| Is the video cable to AT13 missing, or only unplugged for the photo? | Look for a loose cable from DH11 on the video board |
| What does the DMASW line switch exactly? The drawing (PK02631) is not in the PDF. By the older JSM-5800 circuit, low = holder to the meter, high = holder to ground *[S: 72; I]* | Find board DA, or check AT19 pin 3 while the cup moves |
| Which way do the BCX axes and positions move on screen? | Needs the BCX option. Send 7230 and look |
| Does EVAC clear the inhibit in any other way? | In V2.01 only 7400 and a restart do *[F: 0B4C, 6EA8; E]*. In V2.07 the same two were found, in the readable half |
| Are the scan voltages at CH4, CH5 and the D-sub sockets as calculated? | Measure TP4 and TP3 with an oscilloscope while a device scans a full picture |
| Does PCD pin 3 show the real position of the cup? | Needs the PCD drawing PK02222, or a measurement |
| Which other chips and values does an AT board of a newer revision have? | Only PK02591 is drawn |
| Was the handwritten scan amplifier (R100–R102) fitted? | Not visible on the component side in the photo. [Measure U2 pin 9 to 11](1-hardware.md#handwritten-changes-on-the-drawing), or look at the back |

## How this was checked

- **Disassembly:** all 5,766 instructions match rizin's H8/300 disassembler in operation, registers and branch targets. Apart from vectors and tables, only a few bytes of the arithmetic library are never reached.
- **Pins and addresses:** the MCU ports, the GAL equations and the firmware's bus addresses agree with each other and with the drawing.
- **Behaviour:** 19 emulator scenarios and [147 pass or fail checks](listings/checks.txt), among them every order of the vent lock, external scan and PCD events up to a fixed length. None met an unknown instruction. The emulator follows the GAL equations, but has no analog parts.
- **With the other boards:** [one simulated wire](listings/real-bus.txt) with the real programs of FIS V3.14, AUTO V2.05, EOS V1.34, HT V1.21 and EVAC V2.01.
- **Completeness:** every routine, table and variable has a name and a purpose.
- **Names:** the BCX calibration names come from the PC file `ADJUST.INI`, whose ten entries have values close to the ten firmware defaults.
- **Bus:** all 40 bus calls and every bus state in the scenarios match the [GAL equations](../GALs/README.md#checked-against-the-acu-program-v108).
