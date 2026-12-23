# ACU V1.08 knowledge base (JSM-5600 / 5600LV)

The ACU ("attachment CPU") is the interface board for **optional equipment**: external scan systems, EDS or other analysers, the probe current detector, and a vent interlock. It is board AT, "ATT CPU B.", PK02591. This is based on its firmware (U44, V1.08), the four GAL dumps on the board and schematic sheets 61–65.

**The dump is from the "terminus" set, not from Filipe's microscope.** The board photos show the same chip versions as that set, so they are most likely of the same machine *[I]*. Filipe's own dumps (FFY00) contain no ACU chip, so it is not known whether that machine has this board. The other versions are listed in [the ACU index](../README.md).

**It can stop the microscope from venting. Problem with venting, external scan or no image? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | MCU pins, internal bus, DIP switches, connectors, test points, LEDs |
| [2-operation.md](2-operation.md) | What the firmware does, option by option |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, checks, what the firmware cannot see |
| [4-firmware.md](4-firmware.md) | Memory map, routines, RS485 messages, unused code |
| [listings/](listings/) | Disassembly, pseudo-C and emulator timelines |
| [tools/](tools/) | ACU board model and scenarios for the emulator |

## Key findings

1. **The label is right.** The dump reports itself as version 1.08, dated 1998-10-23, in the same record format as EVAC and LV. *[F: 2908–291E; E: `version`]*
2. **DIP switch S1 decides which options exist.** Nothing is detected automatically. An option whose switch is OFF is ignored completely. *[F: 2F5E–305E; E: `messages_ignored_when_switch_off`]*
3. **On the photographed board S1-3 (vent interlock) and S1-4 (external scan) are ON.** The matching cables are plugged in. Check the switches on your own board. *[P: AT.jpg]*
4. **With S1-3 ON, the microscope vents only if both VENT LOCK inputs are pulled to 0 V.** If the external unit is off, unplugged, or uses only one of the two inputs, the ACU sends "inhibit vent" at the first HT READY. EVAC then refuses VENT, and also refuses switching between HV and LV. *[F: 32FA–33AA, 2928–295A; EVAC V2.01 1622, 16FC; E: `vent_lock`]*
5. **The inhibit can outlast its cause.** The ACU sends a change only while the machine is at HT READY in HV mode. If the external unit releases the lock at any other time, EVAC stays inhibited until the next HT READY. *[F: 292E–2964, 3C1A; E: `vent_lock_lv`]*
6. **The ACU does nothing until the EOS board sends message 6000.** There is no timeout. If the RS485 link is dead at start-up, every option stays dead. *[F: 2F3E–2F5C, EOS 1E2C; E: `bus_dead`]*
7. **An external device that holds its "EXT SCAN ENA" line low takes over the beam at once, even at start-up**, without asking the operator. *[F: 347A–34D8; E: `esitf_active_at_boot`]*
8. **EVAC gets its power through this board.** Sheet 61 routes LV-PS A-10 to AT6, and AT7 on to the EVAC board. A bad contact at AT6 or AT7 looks like a dead EVAC board. *[S: 61, 65]*
9. **In the photo AT13 is empty.** That is the video input for external scan. As drawn, an external system could then move the beam but would receive no image. *[P; S: 61, 64]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the ACU firmware at that ROM address (or in the board named) |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **G: chip** | Proven. Logic equation decoded from that GAL dump |
| **E: scenario** | Tested. The real firmware did this in an emulator. The rest of the bus is an invented stand-in |
| **P** | Seen in a board photo |
| **M** | JEOL manual |
| **PC** | Read in the JSM-5610 V5.26 PC software. The 5600 version may differ |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope. The schematics carry handwritten changes, so the board may differ in detail.

## Open questions

| Question | What settles it |
|---|---|
| Does Filipe's microscope have an ACU board (AT)? | Look for a board marked AT with chip U44, and note its version label and S1 setting |
| What is connected to AT16? | Follow the cable. Then, with the unit on and off, measure AT16 pins 2 and 4 against pin 1. 0 V on both means vent allowed |
| Is that unit still in use? | If not, S1-3 can be OFF. See [the check](3-troubleshooting.md#vent-does-nothing) |
| Is the video cable to AT13 missing, or only unplugged for the photo? | Look for a loose cable from DH11 on the video board |
| What do the DMASW lines do? The drawing (PK02631) is not in the PDF | Find board DA, or check AT19 pin 3 while the cup moves |
| Which way do the BCX axes and positions move on screen? | Needs the BCX option. Send 7230 and look |
| Does EVAC clear the inhibit in any other way? | In its firmware only 7400 and a restart do *[F: EVAC V2.01 0B4C, 6EA8]*. Other EVAC versions were not checked for this. Test: lock, release in LV mode, press VENT |
| Was the handwritten scan amplifier (R100–R102) fitted? | Look for the three resistors near U19, or on the back |

## How this was checked

- **Disassembly:** all 5,766 instructions match rizin's H8/300 disassembler in operation, registers and branch targets. Apart from vectors and tables, only a few bytes of the arithmetic library are never reached.
- **Pins and addresses:** the MCU ports, the GAL equations and the firmware's bus addresses agree with each other and with the drawing.
- **Behaviour:** 19 emulator scenarios, none with an unknown instruction. The emulator follows the GAL equations, but has no analog parts.
- **Names:** the BCX calibration names come from the PC file `ADJUST.INI`, whose ten entries have values close to the ten firmware defaults.
- The four GALs were decoded here only as far as needed for this board.
