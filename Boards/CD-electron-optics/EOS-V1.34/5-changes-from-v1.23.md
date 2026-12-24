# Changes from V1.23 to V1.34

V1.23 is dated 1999-07-19 and V1.34 is dated 2001-10-26. About 94 % of the code is the same once moved addresses are allowed for. All data tables are identical: kV, magnification, working distance and contrast. Commands are hexadecimal, and code addresses are V1.34.

Both versions were run in the emulator with the same commands. Effects marked I are what the change should mean on the machine. None has been seen on one. The list was also checked by sending the same 6,000 random commands to both versions and comparing every output and reply.

## What you may notice

| Change | V1.23 | V1.34 | On the machine |
|---|---|---|---|
| **Start magnification** | Code 12, ×70 | Code 09, ×35 *[F: 6476; E: `boot`]* | Different first image until the PC sets it. V1.34 already knows a working distance when it applies the lowest limit |
| **Working distance at power-on** | Sent after 1 s | Not sent *[F: 254C; E: `startup_reports`]* | PC may show none until the first focus or kV change |
| **Working distance after an autofocus coil change** | Sent | Calculated, not sent *[F: 254C; E: `startup_reports`]*. A coil change within 0.75 s of a focus change also cancels the report of that focus change *[E: tested]* | Fewer messages. The display does not follow the coil |
| **Focus change** | Image size and stigmators corrected after 0.75 s | Corrected at once, reported after 0.75 s *[F: 6C20, 8D68, 8F52; E: `ol`]* | No late jump of the image after focusing (I) |
| **Mains frequency, 57** | Answered, ignored | Stored and used for the scan ramp in SLOW3 and photo modes *[F: 8D20, 7524; E: `mains`]* | The PC setting now matters. A wrong one can disturb the scan (I) |
| **LVSE detector, 4F0C and 4F17** | Wrote undefined brightness and gain | Works *[F: 50C6, 5210; E: `newsig`]* | Needed for low vacuum secondary electron images |
| **Chamber scope, 79** | Unknown command | Switches pin P4.0 *[F: 9FB0; E: `p40`]* | Needed for the chamber camera, if it is wired there (I) |
| **EMP mode, 77D1** | Only wrote lens address 14 | Also gives scan modes 0 and 1 their own timing, size and position *[F: 7444, 7986; E: `geometry`]* | Needed to align a LaB6 gun. No use with a tungsten filament |
| **CL1 step, 28** | Ignored | Works *[F: 3080; E: `cl1`]* | Probe current can be stepped |
| **CL1 relative, 0801** | Ignored | Adds a signed value *[F: 3190; E: `cl1`]* | The PC's fine probe current control works *[W: sem_SetCLFineRel]* |
| **kV change after 3E01, reset 4811** | Beam stays on | Beam blanked for 3.0 s *[F: 1E28, 6D58; E: `kv_noblank`, `reset`]* | Always a dark screen for 3 s |

## What matters on the bus or for repairs

| Change | V1.23 | V1.34 |
|---|---|---|
| **EMP bit of CH address 80** | Always 0 | 1 in normal scanning, 0 in EMP mode *[F: 7436–74B2]* |
| **Scan modes 08 and 09** | Act like 04 | EMP1 and EMP2 *[F: 74C0–74D6]* |
| **Scan modes 06, 07, 0A** | Act like 04 | Undefined values, see [firmware faults](4-firmware.md#firmware-faults) |
| **Raster calibration, 1E08 to 1E0B** | No reply | Replies 1E88 to 1E8B. New targets 6 and 7 for EMP *[F: 77B6; E: `calraster`]* |
| **Calibration sent during start-up** | Lost | 1E00 to 1E03 and 1E09 to 1E0B kept, 1E08 lost *[F: 970E; E: `startup_cal`]* |
| **4700 while blanking is locked** | Undefined answer | 4704, still blanked *[F: 2C0E; E: `blank`]* |
| **Large focus step down** (2900 or 2910) that would end below zero | Focus jumps to the **highest** value, 4095 | Focus stops at the lowest value, 1638 *[F: 6BBA, V1.23 6594; E: tested]*. It takes more than 1638 DAC steps down in one command, so at least 82 of the largest 2900 steps. Not expected in normal use (I) |
| **47 with a second byte of 02 or more** | Undefined answer | No answer *[E: tested]* |
| **4701 while blanking is locked** | Undefined answer | No answer *[E: tested]* |
| **Dynamic focus amount, 0C** | No reply | Replies 8C and the amount *[E: tested]* |
| **89 and 90 from the V50** | Sends 1F00, 8A and 8B | Sends only 1F00 *[E: tested]* |
| **4D00 with no sweep running** | No reply | 4D02 |
| **Signals 14 to 16** | Set default contrast or brightness | Keep the stored values |
| **kV change with the bus blocked** | Waits for ever | Gives up after about 7 tries *[F: 1E5C]* |
| **No bus at power-on** | Stops before the magnification is set | Stops later, at message 8901 *[F: 6D16; E: `nobus`]* |
| **1F09, set working distance** | Reports after 0.75 s | Reports after 0.28 s *[F: 9388; E: `cal`]* |
| **Objective zero 1E04, and autofocus coil 10** | Reports the new working distance and image size after 0.75 s (1F00, 6800, 8A, 8B) | Calculates and uses them at once, but **sends no report** *[F: 715A, 254C start 8D68, V1.23 6B34, 2542 start 81D6; E: tested]*. The PC keeps the old distance until the next focus or kV change |
| **Receive queue full** | Can lose a message | Asks for a repeat *[F: 16FC, flag F881]* |
| **Passing the turn after its own message** (driver state F0, then FC) | Transmitter not started again. It is still running, so no harm expected | Started again *[F: 19AC]*. HT V1.21 and LV V1.07 have the same change |

## Still the same

- EOS reports no faults and reads no sensor.
- It cannot finish starting without the bus.
- The video gain fault after leaving an option detector signal is **not fixed**.
- Signals 05, 06, 08 and 0D to 0F still write undefined values.

## Swapping the chips

Both versions use the same pins and the same addresses on the other boards. No swap has been tried.

- **V1.23 in a machine made for V1.34 (I):** no LVSE detector, chamber scope or 60 Hz scan timing. If the CH board has the EMP line, it stays in the EMP setting all the time, because V1.23 never sets that bit. Expect a horizontal ramp that is too slow in SLOW1 and SLOW2, and at the wrong level in every mode.
- **V1.34 in a machine made for V1.23 (I):** basic functions should work. The PC software must be able to handle the extra replies. The extra outputs do nothing on older boards.
