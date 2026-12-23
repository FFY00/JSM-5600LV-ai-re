# Open questions across the project

Every question still marked open in the `Output/` pages, in one list, with how each one can be answered. Collated by the independent-review thread on 2026-12-23 from the 32 pages that carry an *Open questions* (or *Unknowns*) section; the *How to settle it* text is the page author's own. Each question is tagged by what would answer it:

| Tag | Meaning |
|---|---|
| **data** | Answerable now from data already in the repo (a dump, decompile or drawing in hand) — no new hardware access |
| **acquire/web** | Needs a PC-software version or an older chip that is not in the repo; find it (web, JEOL, another machine) |
| **dump** | Needs a new read of a chip on Filipe's machine |
| **PC file** | Needs a file opened on the microscope PC (e.g. `sem.ini`) — no instrument |
| **inspect** | Needs a look at the board, a cable or a photo — no instrument |
| **measure** | Needs a measurement by Filipe at the machine (meter, scope, logic probe, bus recording, timing) |

## Summary

| Tag | Count |
|---|---|
| Answerable now | 1 |
| Needs PC software or an older chip we do not have | 4 |
| Needs a new chip dump | 16 |
| Needs a file opened on the microscope PC | 6 |
| Needs a look at the board, cable or photo | 16 |
| Needs a measurement by Filipe at the machine | 107 |
| **Total** | **150** |

Most open questions (about three in four) need Filipe at the machine with an instrument; these are the baseline recordings on a healthy machine that the pages keep asking for. Only a handful can be closed from the repo as it stands, and a few need a PC-software version that is not in the backups.

## Answerable now — from data already in the repo (1)

**U35** — `Boards/NP-image-memory/U35`

| Question | How to settle it |
|---|---|
| What uses banks 4, 5 and 6? | The contents of U65, or the same three pins in SCAN1 with EMP mode off and on. Expected on a JSM-5600: always 0 1 1, because its program and software have no other request. 1 0 0, 1 0 1 or 1 1 0 means one of them is in use |

## Needs PC software or an older chip we do not have (acquire / web) (4)

**HT-V1.21** — `Boards/BJ-high-voltage/HT-V1.21`

| Question | How to settle it |
|---|---|
| Does software 1.23.0.4 know the collector message? | Look for `sem_SetCollectorMode` in its `SEM32.DLL` |

**GALs** — `Boards/CD-electron-optics/GALs`

| Question | How to settle it |
|---|---|
| What changed from PA00424, 427 and 428 to the A versions? | Only a dump of an older chip can tell |

**FIS-V1.32** — `Boards/NM-image-processor/FIS-V1.32`

| Question | How to settle it |
|---|---|
| Which PC software belongs to V1.32? **Not 5.26 and not [4.04](../../../Software/4.04/README.md)** (2000): with both, no message reaches the boards *[tested in an [emulator](../../../Communication/pc-to-hardware/listings/start-4.04-with-fis.txt)]*. Probably an older one *[I]* | Look in its SEM32.DLL for commands C0 (used by V1.32) or FA (not known to V1.32) |

**pc-to-hardware** — `Communication/pc-to-hardware`

| Question | How to settle it |
|---|---|
| What does software 5.50 or 1.23 send? Which version belongs to FIS V1.32, which needs `C0`? 4.04 and 5.26 do not | Their `SEM32.DLL` |

## Needs a new chip dump (16)

**GALs** — `Boards/CD-electron-optics/GALs`

| Question | How to settle it |
|---|---|
| Are Filipe's seven chips the same inside? They have the same labels *[P; U7 read on the chip by Filipe]* | Dump them. None of terminus' is read-protected |

**STAGE-JV4.01** — `Boards/EF-motor-stage/STAGE-JV4.01`

| Question | How to settle it |
|---|---|
| What is in the 28-pin chip and the GALs of EH, and what is hidden under EH? | Read the chips, photograph the boards apart |
| What is in IC5 at 11E0? A 7, 8 or 10 there would [change the program](6-reference.md#stage-types-the-program-knows) | Read IC5 |

**EVAC-V2.01** — `Boards/FH-vacuum/EVAC-V2.01`

| Question | How to settle it |
|---|---|
| Does V2.07 use the S2 switches and fault 37 the same way? | A good dump of Filipe's U16. Both existing dumps miss half of the program ([details](../README.md)) |

**LV-V1.07** — `Boards/FP-low-vacuum/LV-V1.07`

| Question | How to settle it |
|---|---|
| Does EVAC V2.07 detect this board or answer a repeated LV request differently? | Read the EVAC chip again, with address line A10 working |

**GALs** — `Boards/GALs`

| Question | How to settle it |
|---|---|
| What is in Filipe's undumped chips? | Copy NP U29 and U65. The soldered GALs on EF and EH stay as they are |

**U55** — `Boards/NP-image-memory/U55`

| Question | How to settle it |
|---|---|
| Scan1 is 320 pixels wide, but its rows are 640 bytes apart. What is in the other half? V1.32 does not erase the memory before Scan1, so probably remains of the last picture *[F: F397E; I]* | Dump image memory after a Scan1 freeze |

**pc-to-hardware** — `Communication/pc-to-hardware`

| Question | How to settle it |
|---|---|
| Does EVAC act on the valve command `63 80`? It is not in the table of V2.01 | Read the service part of a complete V2.07 dump. **Do not try it on a running microscope** |

**EVAC-V2.07** — `Boards/FH-vacuum/EVAC-V2.07`

| Question | How to settle it |
|---|---|
| What does each fault class do, above all class 6? (7E38) | A complete V2.07 dump of Filipe's U16 with address line A10 working (both existing dumps miss half the program) |
| How is the new vent option started? (1E1A, 269A) | A complete V2.07 dump of Filipe's U16 with address line A10 working (both existing dumps miss half the program) |
| What *sets* lock 15 and 16? The handlers are readable but the code that writes lock=15/16 is in a missing block. And what does 8D3C do? | A complete V2.07 dump of Filipe's U16 with address line A10 working (both existing dumps miss half the program) |
| Does S2 still map to the same settings? (0EAA) | A complete V2.07 dump of Filipe's U16 with address line A10 working (both existing dumps miss half the program) |
| Are faults 0A and 37 raised at the same moments after power-on? (0C00–0FFF) | A complete V2.07 dump of Filipe's U16 with address line A10 working (both existing dumps miss half the program) |
| Does a repeated LV request still get the wrong answer? (1736) | A complete V2.07 dump of Filipe's U16 with address line A10 working (both existing dumps miss half the program) |
| What sets the "HT fell" value, and can a fast vacuum loss still be missed? (7400–77FF) | A complete V2.07 dump of Filipe's U16 with address line A10 working (both existing dumps miss half the program) |
| Is there any test for the LV board? (any missing block) | A complete V2.07 dump of Filipe's U16 with address line A10 working (both existing dumps miss half the program) |

## Needs a file opened on the microscope PC (6)

**HT-V1.21** — `Boards/BJ-high-voltage/HT-V1.21`

| Question | How to settle it |
|---|---|
| Is overcurrent protection enabled? | Look in `semmgr.ini`, section `[HT]`, for `OVERCURRENT`. Missing or `ON` means enabled *[D]* |

**EOS-V1.34** — `Boards/CD-electron-optics/EOS-V1.34`

| Question | How to settle it |
|---|---|
| What does U17 pin 52 (P4.0) drive? | The photo shows no wire on the component side, so look at the solder side. Or measure the pin while switching the *Specimen Chamber Scope* on the PC. It should go high |
| Is `FEQ` in ADJUST.INI right for the local mains? | Open the file on the microscope PC |

**V50-AUTO-V2.05** — `Boards/CD-electron-optics/V50-AUTO-V2.05`

| Question | How to settle it |
|---|---|
| **Which model does Filipe's PC name?** It decides whether gun alignment works | Open `sem.ini` in the Windows folder, section `[System]`, line `Type` |
| Does `stigma.ini` on Filipe's PC still hold the values of 2002? | Open the file. 2048 everywhere means that it was replaced |

**U63** — `Boards/NP-image-memory/U63`

| Question | How to settle it |
|---|---|
| Is bank 2 used on this machine? | Only with the MP-65270 option, a software release. Look for 2560 x 1920 in the list for scan 4 (Setup, Frame Store). In software 5.26 it is the line `EIM=ON` in `sem.ini` |

## Needs a look at the board, cable or photo (no instrument) (16)

**ACU-V1.08** — `Boards/AT-accessories/ACU-V1.08`

| Question | How to settle it |
|---|---|
| What unit is connected through AT16 on the terminus machine? | Follow the cable to the round plugs VS1 to VS4. Shorting plugs V-1 and V-2 there mean nothing is connected |
| Is the video cable to AT13 missing, or only unplugged for the photo? | Look for a loose cable from DH11 on the video board |

**GALs** — `Boards/AT-accessories/GALs`

| Question | How to settle it |
|---|---|
| Is the handwritten scan amplifier on the solder side? The other changes [are answered](../ACU-V1.08/1-hardware.md#handwritten-changes-on-the-drawing) | Look at the back of the board near U2 and U19 |

**HT-V1.18** — `Boards/BJ-high-voltage/HT-V1.18`

| Question | How to settle it |
|---|---|
| Does the filament really stay heated after the fault? | See whether LD3 on BJ stays lit after HT OFF, if it is visible without removing a cover. **Do not provoke the fault with a filament you want to keep** |

**HT-V1.21** — `Boards/BJ-high-voltage/HT-V1.21`

| Question | How to settle it |
|---|---|
| Does the low collector setting do anything on this machine? | With the machine isolated and discharged by someone equipped for it, see whether R102 is fitted on BH. Without that, compare images at low kV with both settings |

**EOS-V1.23** — `Boards/CD-electron-optics/EOS-V1.23`

| Question | How to settle it |
|---|---|
| What does lens board address 14 do? Commands 77D0 and 77D1 write it. The PC uses them for the emission pattern (EMP), a view for aligning a LaB6 gun *[D: SEM32 10011436, 100114F5]*. Neither drawing connects it | Look for a chip or wire on decoder output 14 on board CE |

**EOS-V1.34** — `Boards/CD-electron-optics/EOS-V1.34`

| Question | How to settle it |
|---|---|
| Does this machine's CH board have the EMP line (U49 bit 7, added in 2000)? **Almost certainly yes**, see [the photo](1-hardware.md#scan-generator-board-ch-group-3-pk02134-sheets-3538) | R97 and the wires are not visible from the front. Look at the solder side around U44, U45 and U48 |
| What does lens board address 14 do? EOS writes it only for EMP, and EMP is only for LaB6 guns | The photo shows nothing added at U34 pin 10 on board CE. Look at the solder side. **Not important with a tungsten filament** |
| Is DH latch bit 6 wired, for the LVSE detector? | The 1997 drawing shows nothing at U9 pin 18, and the photo shows no added wire. Look at the solder side of board DH |
| Is an LVSE detector fitted? Its signal comes in at AUX, and **DH16 (AUX) had no cable** in the photo | Look for a cable marked for DH16, or for the detector on the column |

**V50-AUTO-V1.24** — `Boards/CD-electron-optics/V50-AUTO-V1.24`

| Question | How to settle it |
|---|---|
| What does the Z sensor give? On Filipe's board CD12 has a cable, so it is probably fitted | CD TP3, or CD12 pin 3. Compare 3Fxx on the bus with the real distance |

**V50-AUTO-V2.05** — `Boards/CD-electron-optics/V50-AUTO-V2.05`

| Question | How to settle it |
|---|---|
| What does the Z sensor give? On Filipe's board CD12 has a cable, so it is probably fitted | CD TP3, or CD12 pin 3. Compare 3Fxx on the bus with the real distance |

**STAGE-JV4.01** — `Boards/EF-motor-stage/STAGE-JV4.01`

| Question | How to settle it |
|---|---|
| Do the limit switches also stop the drive directly, without the program? The drawings and photos do not show it, see [limit switches](1-hardware.md#limit-switches) | [Test with a switch pressed by hand](3-troubleshooting.md#do-the-switches-also-work-without-the-program) |

**GALs** — `Boards/ES-external-scan/GALs`

| Question | How to settle it |
|---|---|
| Is this option used on Filipe's machine? | Look for cables on ES1 to ES3 |

**EVAC-V2.01** — `Boards/FH-vacuum/EVAC-V2.01`

| Question | How to settle it |
|---|---|
| Is an airlock fitted to Filipe's machine? Probably not: FH11 had no plug in the 2022 video | Check with the power off that FH11 is still empty. If a cable goes to valves VS1 and VS2, S2-5 may be right and the fault is in VS2 or its wiring |

**LV-V1.07** — `Boards/FP-low-vacuum/LV-V1.07`

| Question | How to settle it |
|---|---|
| Does the needle really go to 0 at every power-on? | Open the needle, note TP2, restart, and look at TP2 and LD1. Expected: LD1 off in under a second, TP2 about 0.25 V. V1.04 would take 6 to 36 s and leave TP2 where it was |

## Needs a measurement by Filipe at the machine (107)

**ACU-V1.08** — `Boards/AT-accessories/ACU-V1.08`

| Question | How to settle it |
|---|---|
| Is that unit still in use? | If not, S1-3 can be OFF. See [the check](3-troubleshooting.md#vent-is-refused) |
| What does the DMASW line switch exactly? The drawing (PK02631) is not in the PDF. By the older JSM-5800 circuit, high = specimen to the meter | Find board DA, or check AT19 pin 3 while the cup moves |
| Which way do the BCX axes and positions move on screen? | Needs the BCX option. Send 7230 and look |
| Does EVAC clear the inhibit in any other way? | In V2.01 only 7400 and a restart do *[F: 0B4C, 6EA8; E]*. In V2.07 the same two were found, in the readable half |
| Are the scan voltages at CH4, CH5 and the D-sub sockets as calculated? | Measure TP4 and TP3 with an oscilloscope while a device scans a full picture |
| Does PCD pin 3 show the real position of the cup? | Needs the PCD drawing PK02222, or a measurement |
| Which other chips and values does an AT board of a newer revision have? | Only PK02591 is drawn |
| Was the handwritten scan amplifier (R100–R102) fitted? | Not visible on the component side in the photo. [Measure U2 pin 9 to 11](1-hardware.md#handwritten-changes-on-the-drawing), or look at the back |

**HT-V1.18** — `Boards/BJ-high-voltage/HT-V1.18`

| Question | How to settle it |
|---|---|
| Does the PC software of this machine also send the kV before the first HT ON? 5.26 does, but it does not fit this machine's FIS V1.32 | Record the bus from power-on to the first HT ON |
| Are the [calculated values for TP1 to TP7](../HT-V1.21/5-expected-voltages.md) right? | Record them on a healthy machine at a few kV settings, on the BJ board only |
| Does the filament monitor work at low filament settings? | Note the setting at which LD3 lights |
| Do the bias motors reach their position in the 2 s a kV change takes? | On BJ, watch whether TP5 and TP2 still move 2 s after a kV change |

**HT-V1.21** — `Boards/BJ-high-voltage/HT-V1.21`

| Question | How to settle it |
|---|---|
| Does the filament really stay heated after the fault? | Compare LD3 or TP4 on BJ, as in [the fault's section](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off). **Do not provoke the fault for this with a filament you want to keep** |

**EOS-V1.23** — `Boards/CD-electron-optics/EOS-V1.23`

| Question | How to settle it |
|---|---|
| Are the [calculated test point voltages](../EOS-V1.34/6-formulas-and-voltages.md) right? | Record CE TP3, TP4 and TP16 at 5, 15 and 30 kV on a healthy machine. This is the most useful baseline |
| Which way do X and Y, and A and B, move the image? | Send one command and watch the screen |
| Does the ramp at each kV change really demagnetise the lenses? | Compare focus after a kV change with and without it (command 3E01 replaces the blanked ACC ramp with an objective ramp) |

**EOS-V1.34** — `Boards/CD-electron-optics/EOS-V1.34`

| Question | How to settle it |
|---|---|
| Are the [calculated test point voltages](6-formulas-and-voltages.md) right? | Record CE TP3, TP4 and TP16 at 5, 15 and 30 kV on a healthy machine. **This is the most useful baseline** |
| Which way do X and Y, and A and B, move the image? | Send one command and watch the screen |

**GALs** — `Boards/CD-electron-optics/GALs`

| Question | How to settle it |
|---|---|
| Is a normal scan as long as calculated? | Scope U38 pin 5: high for the whole scan. The program sets [4 to 54 ms](#how-long-a-scan-takes) |

**U65** — `Boards/CD-electron-optics/U65`

| Question | How to settle it |
|---|---|
| Do the real voltages match the table, including the V offset? | Scope TP11 and TP13 during auto focus |
| Is timer 2 clocked at 4.9152 MHz? | Time one pass at TP13. With BA and N = 80 it should last 16.7 ms and show 4 cycles |

**V50-AUTO-V1.24** — `Boards/CD-electron-optics/V50-AUTO-V1.24`

| Question | How to settle it |
|---|---|
| What is a normal video reference? | Watch for the 1E87 01xx message during start-up, on a healthy machine |
| How long does each function really take? | Time from 5304 to 5302 on the RS485 bus. The emulator gives 7 to 12 s for the first focus and 1.6 to 4 s for later ones |

**V50-AUTO-V2.05** — `Boards/CD-electron-optics/V50-AUTO-V2.05`

| Question | How to settle it |
|---|---|
| What is a normal video reference? | Watch for the 1E87 01xx message during start-up, on a healthy machine |
| How long does each function really take? | Time from 5304 to 5302 on the RS485 bus. The emulator gives 6 to 12 s for the first focus and 1.6 to 4 s for later ones |
| What are search curves on a healthy machine like? | Send 6E08 0001 after a good focus and keep the answer |

**GALs** — `Boards/CH-scan-generator/GALs`

| Question | How to settle it |
|---|---|
| Does Filipe's board really count to about 4000? | Scope U40 pin 1 (the highest bit). It should go high halfway through every frame, in all scans |
| Is it 16, 8, 4 and 2 steps per line? | Count the pulses on CH8 pin 9 (V_CLK) between two pulses on pin 8 (H-SYNC) |
| Are the S1 positions top, middle and bottom? | Measure TP9 (V-SCAN) with S1 at each setting and the beam off |
| What does SCAN12 do to the picture? | Measure U48 pin 6 and TP10 (H-SCAN) with EMP off and on |

**STAGE-JV4.01** — `Boards/EF-motor-stage/STAGE-JV4.01`

| Question | How to settle it |
|---|---|
| Is a motor stage really attached to Filipe's machine, and is it XYZ? The link on EH says Z | Send `C`. Expected answer: `2` |
| What is the processor clock, and how fast is Z really? They decide whether Z can [move to and fro](3-troubleshooting.md#z-moves-to-and-fro-around-the-target) at the end of a move | Time a slow and a fast Z move. Read the crystals |
| Are the [calculated speeds](2-operation.md#expected-speeds) right? | Watch the position while the stage runs far from everything |

**EVAC-V2.01** — `Boards/FH-vacuum/EVAC-V2.01`

| Question | How to settle it |
|---|---|
| Does Filipe's machine pump down with only S2-1 and S2-7 ON? | Set S2 with the power off, then watch the LEDs. VV4 should light at 11 s |
| What do SET-H and SET-L mean in Pa on this machine? The diagram says 0.013 Pa and 26 Pa | Record TP1 and TP2, then TP3 against a reference gauge |
| What are normal TP3 voltages? | Record TP3 when vented, at PRE EVAC and at HT READY while the machine is healthy. This is the most useful baseline to have |
| At what temperature does the DP thermostat switch? The diagram says 60 °C | Thermocouple on the DP while watching the DP1 LED |
| Are the V4 and VV1 switches two-wire? | Check whether FH3 pin 10 and FH12 pin 13 are populated |
| Can the real gauge fall fast enough for finding 5? | Log TP3 during a normal vent. Do not test it with HT on |
| Does the "10K OFF" solenoid limit HT to 10 kV in LV mode? | Listen for or measure SL1 (FH12 pins 6 and 5) when switching to LV |

**LV-V1.04** — `Boards/FP-low-vacuum/LV-V1.04`

| Question | How to settle it |
|---|---|
| Does a second LV request happen in practice? Software 5.26 can repeat one, but sends no status request during the change ([details](../../../Communication/pc-to-hardware/3-running.md#low-vacuum-requests)). Both upset this board | Record RS485 while switching to LV. Look for 4402 from EVAC while the machine goes to, or is in, LV |
| Are TP3 and TP2 as calculated? | Record both at several displayed pressures ([table](3-troubleshooting.md#baseline-to-record)) |
| How far is the ROM pressure table from the truth? | Compare the display with a reference gauge on the chamber |
| Is TP1 set above 4.7 V? If not, high pressures with the 400 µm orifice trip the motor cut-off | Measure TP1 |
| Does start-up sometimes miss the needle and drive it to 0? By calculation about 1 position in 8 can be missed | Note how long LD1 stays on at each power-on. About 35 s, with the needle not near 255, means a miss |
| What happens mechanically with the FP1 plug off? By calculation the motor is driven with no cut-off | Do not test. Check the end stops or a slip clutch on VV6 by eye |

**LV-V1.07** — `Boards/FP-low-vacuum/LV-V1.07`

| Question | How to settle it |
|---|---|
| Does it trip the lower cut-off on the way? | The same test. LD1 coming back on means yes |
| Are TP3 and TP2 as calculated? | Record both at several pressures in manual ([table](3-troubleshooting.md#baseline-to-record)) |
| Is TP1 set above 4.7 V? If not, high pressures with the 400 µm orifice trip the motor cut-off | Measure TP1 |

**GALs** — `Boards/GALs`

| Question | How to settle it |
|---|---|
| Is the NP bank select in V35? | Continuity from V35 pins 16 and 15 to U63 pins 2 and 26 |
| Is the NP TV timing as calculated? | Scope V29 pin 16: 15.75 kHz |
| Are the NM names right? | Continuity from U22 and U26 pin 1 to the V50's DMAAK pins |
| How does text reach the display DAC? | Continuity from the output of NP-U50 |

**3-troubleshooting** — `Boards/HJ-operation-panel/OKB-V1.02/3-troubleshooting`

| Question | How to settle it |
|---|---|
| 1 | Is AN0 really left/right, and is right the low side? |
| 2 | Do U6 and U9 push against each other on DSR and CTS? |
| 3 | How often does the replay fault happen on real hardware? |
| 4 | Is clockwise the even code? |
| 5 | Is the chip an H8/330, and what is on its label? |
| 6 | Are the encoders electronic, and can they only pull low? |
| 7 | Which bytes arrive when a second key is pressed while one is held? |
| 8 | Are the [expected voltages](1-hardware.md#expected-voltages) right? |

**FIS-V1.32** — `Boards/NM-image-processor/FIS-V1.32`

| Question | How to settle it |
|---|---|
| Does the bus really start in this order, and stop without a board? | Record NM6 pins 2 and 3 with an RS485 adapter at 9600 baud, 8N1, during power-on |
| Do a stopped bus and a running bus look different on LD1 and LD2? | Watch both LEDs in normal operation, then record what they do when the bus is down |
| What drives port 150 bit 7? | On the newer NP board this bit is the signal CPUENA from the image logic *[S: 49]*. For this board, trace pin 17 of U22 and the data bus buffer next to it. See the [GAL notes](../GALs/README.md) |
| Does the real SCSI chip also leave the program hanging after an abort? | Send a bus reset during a transfer from a test PC, then ask for the version |
| What does the RS-232C connector NM2 do? | The program never uses it. Trace the USART (U12). The newer NP board has the same connector |

**GALs** — `Boards/NM-image-processor/GALs`

| Question | How to settle it |
|---|---|
| Is pin 1 of U22 and U26 DMAAK? | Power off, continuity to the V50's DMAAK pins |
| Is U10 pin 12 DMAAK or memory read? **DMAAK is more likely:** ports 200 and 202 need the pin high, exactly as U22 needs its pin 1. Pin 14 then goes low for a read from the image system by a port, or by DMA. In the emulator the program never read image memory itself, only the SCSI DMA did *[E, V1.32]* | Continuity from U10 pins 12 and 13 to U26 pins 1 and 12 |
| Does U10 invert its own select (pin 19 in, pin 16 out, back to pin 18)? | Continuity between U10 pins 16 and 18 |
| What does U17 do? Pin 15 goes low for (pin 2 low, 5 high, 8 high) or (pin 6 high, 9 low) | Continuity to the V50's READY, HLDRQ and interrupt pins |
| Is A7 the address bit that U10 ignores? | Continuity from U10 pins 1–5 and 7 to the address bus |

**FIS-V3.14** — `Boards/NP-image-memory/FIS-V3.14`

| Question | How to settle it |
|---|---|
| Does the real bus behave like this? | Record NM6 pins 2 and 3 with an RS485 adapter at 9600 baud, 8N1, during power-on |
| Does a SCSI bus reset free the real board too? | Break off a transfer from a test PC, reset the SCSI bus, then ask for the version |
| Does the debug text really appear on NM2? | Set S1 switch 8 OFF with the power off, connect a serial adapter, switch on. See [debug text](3-troubleshooting.md#debug-text-on-nm2) |

**GALs** — `Boards/NP-image-memory/GALs`

| Question | How to settle it |
|---|---|
| Do groups A and B share the same 20 lines? | Power off, continuity from U83-18 to V15-18 or V15-19, and U83-15 to the other one |
| Do V35 pins 15 and 16 select the U63/U64 bank? | Power off, continuity from V35 pins 16 and 15 to U63 pins 2 and 26, and V35-1 to V44-1, V35-9 to V44-9 |
| Is the order of V44's inputs right? | Continuity from V44 pin 5 to U63 pin 7 (line bit 3) and pin 12 to U63 pin 23 (bit 11) |
| Does U2-15 or U96-18 make the sync? | Continuity from V13 pins 14, 15, 16 and 18 to U2 pins 3, 4, 5 and 9 |
| Which mark of V46 belongs to which scan? | Scope V46 pins 14 to 17 in each scan mode |
| How does the text from U50 reach the display DAC? The fuse maps do not show it | Continuity from the serial output of U50 to a GAL or to the DAC's overlay inputs |
| Which line enables U74 and U75? One of pins 8 and 11 is probably IO_2xx from NM-U25, the other blocks DMA | Continuity from pins 8 and 11 to connector NP1 |
| Is the TV timing right? | Scope the points above |

**U33** — `Boards/NP-image-memory/U33`

| Question | How to settle it |
|---|---|
| Final proof that bits 7–5 of port 0218 drive A14–A12 | Logic probe on U33 pins 27, 26, 2 while changing the scan. Expected: 1 1 1 in Scan1, 0 0 0 in Scan2, 0 0 1 at 1280 x 960 |
| Are the lines before and after the image really written? | Scope the write signal of U37 (pin 13) during those lines |
| Does averaging take the old value from U37 or from U58? | Set averaging above 1 with U33 and U34 removed (power off to pull them), and see whether the live picture still averages |
| Why does the table run to twice the height? | Unknown. It may only be a safety margin |

**U35** — `Boards/NP-image-memory/U35`

| Question | How to settle it |
|---|---|
| Final proof of the bank for each scan | Logic probe on U35 pins 27, 26 and 2 (MD2, MD1, MD0). Expected: SCAN1 = 0 1 1, SCAN2 and SCAN3 = 0 0 0, SCAN4 = 0 0 1 |
| Does the table value start at DWA4? | With the power off this cannot be seen, because U32 is in between. In SCAN1, compare U36 pin 11 with DWA4 on U74 pin 18 at the start of a line: both should be high |
| Are the lines that share a row averaged, skipped, or does the last one win? The manual says averaged, but on terminus' board a logic chip [looks like it skips](../GALs/README.md#live-picture-format-v35). The simulation keeps the last one | Compare the live and saved picture of a fine horizontal pattern in SCAN4 |

**U55** — `Boards/NP-image-memory/U55`

| Question | How to settle it |
|---|---|
| Final proof that bits 7–5 of port 0218 drive A14–A12 | Logic probe on U55 pins 27, 26 and 2 while changing scan mode. Expect low-low-low in Scan2, low-low-high at 1280 x 960 and all high in Scan1 |
| Is this the S pair of sheet 51? | Power off, continuity from U55 and U81 data pins to the inputs of U78–U80 and U85–U87 |
| Do the top 4 bits reach GALs V15, V24 and V30? | Power off, continuity from U55 pins 16–19 towards the counters, and from the counters to pins 5–8 of those GALs |
| Does anything get stored on FFFF lines? At the start of the line nothing: FFFF is chip number 15, and V15, V24 and V30 have no output for it *[D]*. But the counters could carry over from FFFF to 0000 during the line, and then chip 0 would be selected | Scope V15 pins 18 and 19 during the blank lines. They should stay high, apart from refresh |
| Does the live picture pass through image memory? On Filipe's newer board there is a [path without it](../U33/README.md#does-the-live-picture-need-u37), at least without averaging | Pull U55 with power off, then see whether the live picture survives |

**U63** — `Boards/NP-image-memory/U63`

| Question | How to settle it |
|---|---|
| Do A12–A14 carry the bank, as on the newer board? | Scope U63 pins 2, 26 and 27 while changing scan speed. Expected (A13, A12): SCAN1 = 1 1, SCAN2 and SCAN3 = 0 0, SCAN4 = 0 1, with A14 low |
| Do A0–A11 carry the scan line? | Scope pin 10 (A0). It should change once per scanned line, every 0.256 ms in SCAN2 |
| Do the outputs load U45–U49? | Power off, check continuity from U63 and U64 pins 11–13 and 15–19 to pins 3–6 of those counters |
| Does GAL V35 select the bank? | Power off, continuity from V35 pin 16 to U63 pin 2 (A12), and V35 pin 15 to U63 pin 26 (A13). If not, try U1 and V37 |
| Are the lines that share a row averaged, or does the last one win? The MP-65270 manual says averaged. V35 pins 14, 17 and 18 look like a gate that passes 1 of 2 × 2 pixels at 960 lines and 1 of 4 × 4 at 1920, which would mean skipped *[[GALs](../GALs/README.md#live-picture-format-v35)]*. The simulation keeps the last one | Compare the live and saved image of a fine horizontal pattern in SCAN4 |
| Is the memory written outside the active lines? Those entries point to the first row | Scope the video memory write pulse during vertical blanking |

**U64** — `Boards/NP-image-memory/U64`

| Question | How to settle it |
|---|---|
| Is one table step really 32 pixels? | Scope U64 pin 11 (D0). It should be high all the time in SCAN1 and low in the other scans. With the power off, also check that this pin goes to the fifth-lowest bit of counters U45–U49, which leaves four bits below it |

**U66** — `Boards/NP-image-memory/U66`

| Question | How to settle it |
|---|---|
| Is PP02182-3 wired like sheet 55? | Power off, continuity: U66 pins 23, 2, 26, 27, 20 and 22 to ground; U66 pin 21 to U65 pin 19; U66 pins 11–13 and 15–19 to U50 |
| How does the inverted half become a black background? The DAC palette allows white text, a black layer or the plain image *[F: F5DF8, 0040:00E8; S: sheet 54]*, but the logic between is not traced. The GAL fuse maps do not settle it: none is recognisable as the text path | Power off, continuity from U50's serial output (pin 9, or its inverse on pin 7, if it is an HC165; pin 13 if an HC166). Try the nearest GALs, U1 and U2, first. Or watch that output with both background settings |
| Is the text in saved image files drawn by this ROM? | Compare the letter shapes in a saved file with the chart |

**U81** — `Boards/NP-image-memory/U81`

| Question | How to settle it |
|---|---|
| Do its outputs load the low table bits of the memory address counters? | Power off, continuity from U81 pins 11–13 and 15–19 to the inputs of the 74F163A counters U78–U80 and U85–U87 |

**inter-board-bus** — `Communication/inter-board-bus`

| Question | How to settle it |
|---|---|
| Where is the terminator when an LV board is fitted? | Look for a resistor on the plugs of FP6 and FP7. Power off, measure pin 2 to pin 3 |
| How often are messages refused in practice? | Count `F9` in a long recording |

