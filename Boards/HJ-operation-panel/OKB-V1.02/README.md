# OKB firmware V1.02 (operation keyboard)

What the operation panel does, how it talks to the PC, how it fails and what to measure. Based on its firmware (HJ U6, V1.02, 1997-12-02), the [schematics book](../../../Documents/README.md#schematics) of September 2000, and JEOL's PC program `OKB.EXE` from software 5.26 and 4.04.

**The panel is dead or a key does nothing? Go to [3-troubleshooting.md](3-troubleshooting.md).** A PC with a serial terminal is enough to test the whole panel.

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | MCU pins, key matrix, LEDs, knobs, joystick, connectors, supply |
| [2-operation.md](2-operation.md) | What happens on a key, knob or joystick movement, and what the PC does with it |
| [3-troubleshooting.md](3-troubleshooting.md) | Terminal test, symptoms, failure modes, open questions |
| [4-firmware.md](4-firmware.md) | Routines, variables, firmware faults, PC program versions, emulator |
| [5-protocol.md](5-protocol.md) | RS-232 protocol. How to build your own panel or use this one with other software |
| [listings/](listings/) | Disassembly, pseudo-C, results of the emulator and of the PC program |
| [tools/](tools/) | Board model, test scenarios, terminal program for a real panel |

JEOL sells this panel as option 65150 (OKB), also MP-65150. Used ones, relatives, spare parts and data sheets: [what the web knows](../../../Research/operation-panel.md).

Which firmware versions and PC software go together: [firmware sets](../README.md#firmware-sets-and-pc-software).

## Key findings

1. **The panel makes no decisions.** A key sends one byte to the PC. An LED changes only when the PC says so. *[F: 0CF8, 0F12]* If a key's code arrives but its LED stays off, the panel's input side is fine.
2. **It is not on the internal RS485 bus.** Its only link is RS-232 to the PC, 9600 baud, 8N1, one byte per event. *[S: 78–80; F: 0B26, 0846]*
3. **`OKB.EXE` looks for the panel only when it starts.** If the panel is off or unplugged then, it stays dead until that program is restarted. *[D: 402C70]* Software 5.26 tries 16 times, [the older 4.04](../../../Software/4.04/README.md) only once.
4. **The PC starts it only if `semmgr.ini` has `[OKB] OKB=ON`.** The port is set in the same section. *[D]*
5. **Joystick movement runs until a stop byte (40) arrives.** If the cable or panel supply fails while the joystick is held over, the stop is lost and the PC goes on moving the image or the stage. *[F: 0DE0; D: 401630]*
6. **While the joystick is off centre, the PC ignores the PHOTO, ACB, auto, FINE SHIFT and stage keys.** A joystick that does not return to centre looks like several dead keys. *[D]*
   A joystick that rests just at the edge of the centre zone is worse: most keys and knob steps get lost at random. *[E: `edge`]*
7. **The firmware drives two pins that the RS-232 chip also drives** (DSR and CTS). It appears harmless, but the two chips push against each other. *[S: 80; F: 0AE2]*
8. **The firmware can send up to ten old codes again.** The cause is known exactly: the send interrupt allows other interrupts before it has moved its read position. *[F: 096E; E: `cause`]* How often it happens on a real chip is unknown. A [four-byte change](4-firmware.md#1-old-codes-are-sent-again-replay) cures it in the emulator.
9. **A second key pressed while one is held can send the first key again**, in about 7 % of tries. *[E: `rollover`]* A worn contact makes one press count twice. *[E: `bounce`]*
10. **`OKB.EXE` throws away keys and knob steps for 100 ms after every joystick byte.** *[D: 401630; E: `lostkeys`]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| F: 0CF8 | Read in the firmware at that address |
| S: 80 | Read on that schematic sheet. PDF page = sheet + 3 |
| E: `keys` | Seen when running the firmware, or `OKB.EXE` against it, in the emulator, scenario `keys` |
| D | Read in JEOL's PC program `OKB.EXE` of software 5.26, with address where given. `SEMMGR32.EXE` where named. The routines used are the same in 4.04 unless stated |
| M | JEOL manual, pages 2-24 to 2-28 and 3-47 |
| C | Calculated |
| I | Inferred, not proven |

**Nothing here has been measured on a real panel, and there is no photo of the board.** The schematics book is from September 2000. [The H8/330 manual](../../../Research/operation-panel.md#processor-h8330) confirms interrupt 30, but it does not give the exact serial timing.

## The dump

[`OKB-HJ-U6-V1.02-PS00014.bin`](../../../Firmware/FFY00/HJ/OKB-HJ-U6-V1.02-PS00014.bin), from FFY00.

- The version is confirmed by the chip itself: it answers `102` and `971202`, and `OKB.EXE` shows these as "Ver1.02 97/12/02". *[F: 103A–1076; D]*
- The file is one 32 KB block repeated four times. The program is 0000–1201, the rest is empty (FF).
- It looks like a good read. All four copies are equal, the code decodes without gaps, and address lines A0–A12 all work. A13 and A14 cannot be checked, because there is nothing above the program.
