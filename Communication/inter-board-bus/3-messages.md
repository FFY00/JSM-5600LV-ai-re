# Messages

Every message known on the bus. This page is made from [messages.tsv](messages.tsv), the same table that the [decoder](../../Tools/busdecode.py) uses. Change it there, then run [make_messages.py](tools/make_messages.py).

- **Code:** the first two bytes. `x` or `nn` = any digit, `vvvv` = a second word. Messages have 2 data bytes, or 4 if there is a second word, unless another length is given.
- **PC** means the PC program. Its commands are put on the bus by FIS, which does not change them. With FIS V3.14 it can also wait for the board's report, see the [PC link](../pc-to-hardware/README.md).
- **FIS stores nearly every report** and passes it to the PC, so it is not named each time. See its [register table](../../Boards/NM-image-processor/FIS-V1.32/4-firmware.md#registers).
- **No sender** means that none was found. **(I)** means inferred.

**How this was checked:** all 65,536 first words were sent to the real programs of EOS, HT, EVAC V2.01, LV and ACU, once with 2 bytes and once with 4. The reactions fit this table ([results](listings/probe)). FIS and AUTO were not tested that way. Their entries, and the meaning of each message, come from the pages of the single boards, which give the addresses. *[F, E]*

**The boards take any value. Your own software must keep the limits.** EOS and HT V1.21 accepted and confirmed everything they were sent, up to FFFF, except the magnification code. JEOL's PC library passes values on without a check as well, only the objective has a maximum there. The limits are in the buttons and sliders of the main window. The lens and detector outputs have 12 bits, so 1000 probably acts like 0000 *[I]*. *[E: values sent through FIS V3.14 to EOS V1.34 and HT V1.21, 2026-12-23]*

**Dangerous on a real machine:** 4001 switches on up to 30 kV. 4301 vents. 77F1 forces a vacuum fault. 7116 0000 drives the needle valve to an unpredictable place. The PC checks many things before it sends these. The boards do not check all of them. See the [dangerous commands](../pc-to-hardware/2-commands.md#dangerous-commands).

### Wrong messages from the HT board

If a load current report falls into the 45 µs in which HT queues its answer to a filament setting `01 nn`, the two mix. *[F, E: [HT V1.21](../../Boards/BJ-high-voltage/HT-V1.21/4-firmware.md#garbled-messages-from-two-reports-at-once)]* About 1 in 7000 filament changes while the current changes *[C]*. Every board then hears **`nn 02`**, with a correct checksum, and sometimes 131 bytes of old data. The long message disturbs no other board. *[E: all six boards, HT V1.21]*

| Filament setting | Wrong message | Taken as |
|---|---|---|
| **40** | `40 02` | **"HT is off", while HT is on.** The PC then shows it off *[E]* |
| 44 | `44 02` | High vacuum. The LV board stops its control *[C]* |
| 4B, 4F, 51 | `4B 02` ... | EOS changes scan mode, signal or detector gain *[C]* |
| 63, 64 | `63 02`, `64 02` | Vacuum "PRE EVAC", "vacuum fault 2" *[C]* |
| 80 | `80 02` | "28 kV" on the screen *[E]* |

**So never trust a single "HT is off". Look at the load current too, and send HT OFF again.**

**EOS answers nonsense to values it does not know.** For example 5A02 gives 0302. Probably it reads past the end of a table *[I]*. HT understands 03xx as a bias setting. Another reason not to send test messages. *[E: [EOS123-2.txt](listings/probe/EOS123-2.txt)]*

## Requests to EOS (column, scan, detectors)

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 00xx | set kV code | PC, AUTO | EOS, HT | nn = kV code: 00-1A = 30 to 4 kV (30 - nn), 1B-34 = 3.0 to 0.5 kV ((57 - nn) / 10), nn decimal | EOS: 4704, 6000, then lens reset | HT only stores it and changes at 6000. With FIS V3.14 PC software 5.26 sends it twice, 1.1 s apart: it waits 1 s for 80nn and HT needs 1.5 s |
| 04xx | gun tilt X | PC | EOS | nn = 00-FF, 80 = middle | 84nn | |
| 05xx | gun shift X | PC | EOS | nn = 00-FF, 80 = middle | 85nn | |
| 06xx | gun tilt Y | PC | EOS | nn = 00-FF, 80 = middle | 86nn | |
| 07xx | gun shift Y | PC | EOS | nn = 00-FF, 80 = middle | 87nn | |
| 0800 | condenser CL1 | PC | EOS | vvvv = 0-0FFF | 8800 | |
| 0801 | condenser CL1, relative | PC | EOS | vvvv signed | 8800 | only V1.34 acts |
| 0900 | objective, coarse | PC | EOS | vvvv = 0-0FFF | 8900 | |
| 0901 | objective, fine | PC | EOS | vvvv = 0-0FFF | 8901 | |
| 0A00 | stigmator X | PC, AUTO | EOS | vvvv = 0-0FFF, 0800 = middle | 8A00 | |
| 0B00 | stigmator Y | PC, AUTO | EOS | vvvv = 0-0FFF, 0800 = middle | 8B00 | |
| 0Cxx | dynamic focus amount | PC | EOS | nn = 00-FF | | |
| 0Dxx | magnification code | PC | EOS | nn = 00-87 (table of steps, 35 x to 300,000 x) | 8Dnn | EOS limits it: at most 87, and at least the smallest value for this focus setting |
| 0E00 | image shift X | PC | EOS | vvvv = 0-0FFF, 0800 = middle | 8E00 | |
| 0E01 | image shift X and Y | PC | EOS | two words | 8E00, 8F00 | 6 bytes |
| 0F00 | image shift Y | PC | EOS | vvvv = 0-0FFF, 0800 = middle | 8F00 | |
| 1000 | fast focus coil | PC | EOS | vvvv = 0-0FFF, 0800 = middle | 9000 | |
| 11xx | focus coil alignment X | PC | EOS | nn = 00-FF, 80 = middle | 91nn | |
| 12xx | focus coil alignment Y | PC | EOS | nn = 00-FF, 80 = middle | 92nn | |
| 1400 | scan rotation, all values | PC | EOS | four words | 9400 | 10 bytes |
| 140x | scan rotation, one value | PC | EOS | vvvv | 940x | 1401-1404 |
| 15xx | contrast | PC | EOS | vvvv = 0-0FFF | 9500 | |
| 16xx | brightness | PC | EOS | vvvv = 0-0FFF | 9600 | |
| 17xx | shadow contrast | PC | EOS | vvvv = 0-0FFF | 9700 | |
| 18xx | COMPO brightness | PC | EOS | vvvv = 0-0FFF | 9800 | |
| 1Cxx | backscatter brightness table | PC | AUTO | xx = 00-15, vvvv = value, signed | | [BEIW1] to [BEIW3] of adjust.ini. AUTO corrects the brightness for COMPO and SHADOW with it. EOS V1.23 and V1.34 ignore them |
| 20xx | kV code, change by steps | PC | EOS | nn signed | 4704, 6000, as for 00nn | HT does not know it: EOS sends 6000 and HT sets its old kV again |
| 21xx | filament, change by steps | PC | | nn signed | | sent by the PC library, no program reacts |
| 24xx | gun tilt X, change by steps | PC | EOS | nn signed | 84nn | |
| 25xx | gun shift X, change by steps | PC | EOS | nn signed | 85nn | |
| 26xx | gun tilt Y, change by steps | PC | EOS | nn signed | 86nn | |
| 27xx | gun shift Y, change by steps | PC | EOS | nn signed | 87nn | |
| 28xx | condenser CL1, change by steps | PC | EOS | nn signed | 8800, 9500 | |
| 29xx | objective, change by steps | PC | EOS | nn signed | 8900, 8901 | 4 bytes from the PC: 2910 vvvv |
| 2Axx | stigmator X, change by steps | PC | EOS | nn signed | 8A00 | 4 bytes from the PC: 2A02 vvvv |
| 2Bxx | stigmator Y, change by steps | PC | EOS | nn signed | 8B00 | 4 bytes from the PC: 2B02 vvvv |
| 2Cxx | dynamic focus amount, change by steps | PC | EOS | nn signed | 8Cnn | |
| 2Dxx | magnification, change by steps | PC | EOS | nn signed | 8Dnn | |
| 2Exx | image shift X, change by steps | PC | EOS | nn signed | 8E00 | |
| 2Fxx | image shift Y, change by steps | PC | EOS | nn signed | 8F00 | |
| 30xx | change by a step, 10 | PC | EOS | nn signed | 90vvvv | first digit 1 + 2 |
| 31xx | change by a step, 11 | PC | EOS | nn signed | 91 | |
| 32xx | change by a step, 12 | PC | EOS | nn signed | 92 | |
| 35xx | change by a step, 15 | PC | EOS | nn signed | 95 | |
| 36xx | change by a step, 16 | PC | EOS | nn signed | 96 | |
| 37xx | change by a step, 17 | PC | EOS | nn signed | 97 | not found in PC software 5.26 |
| 38xx | change by a step, 18 | PC | EOS | nn signed | 98 | not found in PC software 5.26 |
| 22xx | bias coarse, one step | PC | HT | 00 down, 01 up | 82nn | |
| 23xx | bias fine, one step | PC | HT | 00 down, 01 up | 83nn | |
| 3Dxx | move the image at an angle | PC | EOS | vvvv = degrees | 8E00, 8F00, 3DFF | |
| 3DFF | image move ended | EOS | | | | |
| 3Exx | how to change kV | PC | EOS, AUTO | 00 or 01 | 3E80, 3E81 | after 3E01 AUTO's gun commands align only the filament |
| 3E8x | kV change method set | EOS | | | | |
| 47xx | blank the beam | PC | EOS | 00 unblank, 01 blank | 4702, 4704 | |
| 4702 | beam on, not blanked | EOS | AUTO | | | |
| 4704 | beam blanked | EOS | AUTO | | | |
| 4801 | reset all lenses | PC | EOS | | 4804, 4802, 4702 | |
| 4811 | reset the objective | PC | EOS | | 4814, 4812 | V1.34 also 4702 |
| 4802 | lens reset finished | EOS | | | | |
| 4804 | lens reset started | EOS | | | | |
| 4812 | objective reset finished | EOS | | | | |
| 4814 | objective reset started | EOS | | | | |
| 4900 | focus wobbler off | PC | EOS | | 4902 after 2 s | |
| 4901 | focus wobbler on | PC | EOS | | 4904 | |
| 4902 | focus wobbler is off | EOS | | | | |
| 4904 | focus wobbler is on | EOS | | | | |
| 4A0x | dynamic focus | PC | EOS | 0 off, 1 on | 4A02, 4A04 | |
| 4A02 | dynamic focus is off | EOS | | | | |
| 4A04 | dynamic focus is on | EOS | | | | |
| 4B0x | scan mode | PC, AUTO | EOS, AUTO, OPTION | 0-5 | 4B80 + mode | V1.34 also 8 and 9. Also ends external scan, without a message to the ACU |
| 4B8x | scan mode set | EOS | AUTO | low digit = mode | | |
| 4Cxx | move the image | PC | EOS | direction, speed. 00 = stop | 8E00, 8F00, 4CFF | |
| 4CFF | image move ended | EOS | | | | |
| 4D0x | focus coil sweep | PC | EOS | 0 off, 1 on | 4D02, 4D04 | |
| 4D02 | focus coil sweep is off | EOS | | | | |
| 4D04 | focus coil sweep is on | EOS | | | | |
| 4F0x | choose the signal | PC | EOS | 0 SEI, 1 REF, 2 TOPO, 3 COMPO, 4 SHADOW, 5 XR1, 6 XR2, 7 CLI, 8 EMF, A AUX, B BEI, C LVSE | 4F80 + signal | 5.26 never sends 9, D, E, F |
| 4E04 | no meaning known, name Rrd | no known board | FIS | | | FIS V1.32 stores it in register 53. V3.14 accepts it without effect |
| 4F1x | choose an option signal | PC | EOS | 0 BEIC, 1 BEIR, 2 BEIY, 3 CLI, 4 EMF, 5 or 6 AUX, 7 LVSE | 4F80 + signal | only with the optional signal switch (SSU) |
| 4F8x | signal chosen | EOS | HT, AUTO | low digit = signal | | 4F80 = secondary electrons |
| 4F9x | option signal chosen | EOS | HT, AUTO | | | |
| 500x | backscatter shadow | PC | EOS | 0 off, 1 on | 5002, 5004 | |
| 5002 | backscatter shadow is off | EOS | | | | |
| 5004 | backscatter shadow is on | EOS | | | | |
| 510x | backscatter segments and gain | PC | EOS | 0-7 | 5180 + value | |
| 518x | backscatter gain set | EOS, AUTO | EOS | | | EOS stores it only while AUTO has the outputs |
| 570x | mains frequency | PC | EOS | 0 = 50 Hz, 1 = 60 Hz | 5702, 5704 | V1.23 only answers |
| 5702 | mains 50 Hz set | EOS | FIS | | | |
| 5704 | mains 60 Hz set | EOS | FIS | | | |
| 5801 | stigmators to the table value | PC | EOS | | 5804 | |
| 5804 | stigmators reset | EOS | | | | |
| 5A00 | external scan off | OPTION | EOS | | 5A02 | not found in PC software 5.26 |
| 5A01 | external scan on | OPTION | EOS | | 5A04 | not found in PC software 5.26 |
| 5A02 | external scan is off | EOS | OPTION | | | |
| 5A04 | external scan is on | EOS | OPTION | | | |
| 5C0x | picture polarity | PC | EOS, AUTO | 0 inverted, 1 normal | 5C02, 5C04 | |
| 5C02 | polarity inverted | EOS | AUTO | | | |
| 5C04 | polarity normal | EOS | AUTO | | | |
| 5F0x | automatic functions after a kV change | AUTO | FIS | 04 started, 02 finished | | FIS register 95, ACCV_AUTO. V3.14 only on models outside the 5900 family. V2.05 sends 5F02 alone if the beam was still blanked |
| 6000 | kV change: start | EOS | HT, OPTION | | HT: 80nn, 82nn, 83nn | EOS sends it only after a kV command, not at power-on. The ACU starts its options at the first one |
| 6800 | raw value behind the working distance | EOS | | vvvv | | |
| 7202 | X-ray input | PC, EOS | OPTION | vvvv = 0, 1. EOS sends it for signal 05 or 06 | 7202 | |
| 7204 | line scan variant | PC | EOS, AUTO, OPTION | vvvv: AUTO takes the high byte as number of lines (0 = endless) and the low byte as speed (0, 1) | | |
| 772F | asks for the gun valve VT3, at the start | EOS | LBG? | | 7720 to 7722 | without an LBG nobody answers. A sign that EOS has started |
| 7720 | gun valve VT3: state 0. EOS blanks and locks | LBG? | EOS, FIS | | 4704 | FIS register EA |
| 7721 | gun valve VT3: state 1. EOS unlocks the blanking | LBG? | EOS, FIS | | | FIS register EA. Probably open |
| 7722 | gun valve VT3: state 2. EOS blanks and locks | LBG? | EOS, FIS | | 4704 | FIS register EA |
| 77D0 | EMP mode off | PC | EOS | | 77D2 | |
| 77D1 | EMP mode on | PC | EOS | | 77D4 | |
| 77D2 | EMP mode is off | EOS | | | | |
| 77D4 | EMP mode is on | EOS | | | | |
| 790x | chamber scope | PC | EOS | 0 off, 1 on | 7902, 7904 | only V1.34. PC software 4.04 never sends it |
| 7902 | chamber scope is off | EOS | | | | only V1.34 |
| 7904 | chamber scope is on | EOS | | | | only V1.34 |

## Reports of the column values

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 84xx | gun tilt X now | EOS, AUTO | EOS | nn | | |
| 85xx | gun shift X now | EOS, AUTO | EOS | nn | | |
| 86xx | gun tilt Y now | EOS, AUTO | EOS | nn | | |
| 87xx | gun shift Y now | EOS, AUTO | EOS | nn | | |
| 8800 | condenser now | EOS, AUTO | AUTO | vvvv | | |
| 8900 | objective coarse now | EOS, AUTO | AUTO, EOS | vvvv | | |
| 8901 | objective fine now | EOS, AUTO | AUTO | vvvv | | AUTO sends it only at the end of service command 1E12 |
| 8Axx | stigmator X now | EOS, AUTO | AUTO, EOS | vvvv | | |
| 8Bxx | stigmator Y now | EOS, AUTO | AUTO, EOS | vvvv | | |
| 8Cxx | dynamic focus amount now | EOS | | nn | | sent with 4A01 |
| 8Dxx | magnification now | EOS | AUTO | nn | | |
| 8Exx | image shift X now | EOS | | vvvv | | |
| 8Fxx | image shift Y now | EOS | | vvvv | | |
| 90xx | fast focus coil now | EOS, AUTO | AUTO, EOS | vvvv | | |
| 91xx | focus coil alignment X now | EOS | | nn | | |
| 92xx | focus coil alignment Y now | EOS | | nn | | |
| 94xx | scan rotation now | EOS | | 9400: four words | | FIS register 52 = bytes 9 and 10 of 9400, the last word |
| 95xx | contrast now | EOS, AUTO | AUTO, EOS | vvvv | | |
| 96xx | brightness now | EOS, AUTO | AUTO, EOS | vvvv | | |
| 97xx | shadow contrast now | EOS | | vvvv | | |
| 98xx | COMPO brightness now | EOS, AUTO | | vvvv | | |
| 1F00 | working distance | EOS | AUTO | vvvv = 0.1 mm | | |

## High voltage and filament

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 01xx | filament setting | PC, AUTO | HT | nn = 00-FF, part of the full filament power | 77C0 02nn, 81nn (V1.21) | |
| 02xx | bias coarse | PC, AUTO | HT | nn = 00-FF | 82nn | |
| 03xx | bias fine | PC, AUTO | HT | nn = 00-FF | 83nn | |
| 4000 | HT OFF | PC | HT | | 4002 | |
| **4001** | HT ON, up to 30 kV | PC | HT | | 4004 | dangerous. HT V1.21 accepts it only with 2 bytes |
| 4002 | HT is off | HT | EOS, AUTO | | | AUTO V2.05 also switches the LVSE relay off |
| 4004 | HT is on | HT | EOS, AUTO | | | AUTO V2.05 also switches the LVSE relay on |
| 4008 | data for EOS | PC | | | | also 4020 and 4081, with more bytes. EOS V1.23 and V1.34 ignore them. PC software 4.04 sends 4020 with a text to AUTO to fetch search data. AUTO V2.05 does not answer it, and counts every 40xx other than 4000 and 4002 as HT on |
| 40FF | HT permitted? asks the gun unit | EVAC | LBG? | | 40F4, 40F2 | only with S2-3 ON, once a second at the start. Without an LBG nobody answers |
| 40F2 | answer of the gun unit: HT not permitted | LBG? | EVAC | | | only with S2-3 ON |
| 40F4 | answer of the gun unit: HT permitted | LBG? | EVAC | | | only with S2-3 ON |
| 4101 | start full gun alignment | HT | AUTO | | 4104, 4102 | HT sends it after 6180, not the PC. Only the filament if 3E01 was sent before |
| 4102 | gun alignment finished | AUTO | | | | |
| 4104 | gun alignment started | AUTO | | | | |
| 4191 | start full gun alignment, answer to 6190 | HT | AUTO | | V2.05: 4194, 4192 | from HT V1.21. AUTO V1.24 answers 4104, 4102 |
| 41A1 | start filament alignment, answer to 61A0 | HT | AUTO | | V2.05: 41A4, 41A2 | from HT V1.21. AUTO V1.24 runs the full alignment, answers 4104, 4102 |
| 41B1 | start gun tilt and shift alignment, answer to 61B0 | HT | AUTO | | V2.05: 41B4, 41B2 | from HT V1.21. AUTO V1.24 runs the full alignment, answers 4104, 4102 |
| 4192 | gun alignment finished, after 4191 | AUTO | | | | only V2.05 |
| 4194 | gun alignment started, after 4191 | AUTO | | | | only V2.05 |
| 41A2 | filament alignment finished | AUTO | | | | only V2.05 |
| 41A4 | filament alignment started | AUTO | | | | only V2.05 |
| 41B2 | gun tilt and shift finished | AUTO | | | | only V2.05 |
| 41B4 | gun tilt and shift started | AUTO | | | | only V2.05 |
| 6100 | no filament current | HT | | | | |
| 6101 | filament current present | HT | | | | |
| 6180 | filament test | PC | HT | | 4101 or 61FF | |
| 6190 | filament test, second kind | PC | HT | | 4191 or 61FF | only V1.21. not found in PC software 5.26 |
| 61A0 | filament test, third kind | PC | HT | | 41A1 or 61FF | only V1.21. PC software 4.04 never sends it |
| 61B0 | filament test, fourth kind | PC | HT | | 41B1 or 61FF | only V1.21. PC software 4.04 never sends it |
| 61FF | filament open | HT | | | | sent once, and only when the filament output is 80 or more |
| 62xx | load current | HT | AUTO | nn | | |
| 690x | collector voltage | PC | HT | 0 normal, 1 low | 6902, 6904 | only V1.21. PC software 4.04 never sends it |
| 6902 | collector voltage normal | HT | | | | only V1.21 |
| 6904 | collector voltage low | HT | | | | only V1.21 |
| 6A0x | full gun alignment below 5 kV | PC | AUTO | 0 at 30 kV, 1 at 5 kV | 6A8x | only V2.05 |
| 6A8x | setting for alignment below 5 kV | AUTO | | low digit = setting | | only V2.05 |
| 7702 | filament type is tungsten | LBG? | HT, FIS | | | FIS register 19 |
| 7704 | filament type is LaB6 | LBG? | HT, FIS | | | FIS register 19 |
| 7700 | filament type: tungsten | PC, FIS | LBG | | 7702 | PC: only with the vacuum in VENT, sem_SetFilaMode. FIS: its answer to 770F. HT ignores it |
| 7701 | filament type: LaB6 | PC, FIS | LBG | | 7704 | PC: only with the vacuum in VENT, sem_SetFilaMode. FIS: its answer to 770F. HT ignores it |
| 770F | asks for the filament type | LBG? | FIS | | 7700, 7701 | no known board sends it |
| 77C0 | LaB6 heating | HT | | 00nn progress, 01nn reached, 02nn accepted | | |
| 80xx | kV code now | HT | AUTO | nn | | |
| 81xx | filament setting reached | HT | AUTO | nn | | V1.21 also sends it when the setting arrives |
| 82xx | bias coarse now | HT | | nn | | |
| 83xx | bias fine now | HT | | nn | | |

## Vacuum

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 4201 | start pump-down (EVAC) | PC, FIS | EVAC | | 4204, 4202 | FIS sends it 0.5 s after a 4280 when no PC sends command 02. With S2-3 ON, EVAC then asks again with 42FF |
| 4202 | pump-down refused | EVAC | | | | |
| 4204 | pump-down accepted | EVAC | | | | |
| 4280 | may I pump down? | EVAC | FIS | | 4201 from the PC or FIS | only with S2-3 ON |
| 42F2 | answer of the gun unit: pump-down not permitted | LBG? | EVAC, FIS | | | only with S2-3 ON. FIS register F6 |
| 42F4 | answer of the gun unit: pump-down permitted | LBG? | EVAC, FIS | | | only with S2-3 ON. FIS register F6 |
| 42FF | pump-down permitted? asks the gun unit | EVAC | LBG? | | 42F4, 42F2 | only with S2-3 ON, at the start and after 4201. Without an LBG nobody answers |
| **4301** | start venting (VENT) | PC | EVAC | | 4304, 4302 | dangerous |
| 4302 | vent refused | EVAC | | | | |
| 4304 | vent accepted | EVAC | LV | | | LV V1.07 acts, V1.04 does not |
| 4310 | VV2 is about to close | EVAC | LV | | 4312 | only EVAC V2.07 and LV V1.07 |
| 4311 | VV2 is about to open | EVAC | LV | | 4314 | only EVAC V2.07 and LV V1.07 |
| 4312 | needle put back | LV | | | | only V1.07 |
| 4314 | needle opened for the vent option | LV | | | | only V1.07 |
| 4320 | vent option off | PC | EVAC | | 4322 | only EVAC V2.07. A box in the specimen window. Not in PC software 4.04 |
| 4321 | vent option on | PC | EVAC | | 4324 | only EVAC V2.07. A box in the specimen window. Not in PC software 4.04 |
| 4322 | vent option is off | EVAC | LV | | | only EVAC V2.07 and LV V1.07 |
| 4324 | vent option is on | EVAC | LV | | | only EVAC V2.07 and LV V1.07 |
| 43F2 | answer of the gun unit: vent not permitted | LBG? | EVAC, FIS | | | only with S2-3 ON. FIS register F7 |
| 43F4 | answer of the gun unit: vent permitted | LBG? | EVAC, FIS | | | only with S2-3 ON. FIS register F7 |
| 43FF | vent permitted? asks the gun unit | EVAC | LBG? | | 43F4, 43F2 | only with S2-3 ON |
| 4400 | high vacuum mode | PC | EVAC | | 4402 | |
| 4401 | low vacuum mode | PC | EVAC | | 4404 | |
| 4402 | vacuum mode is high | EVAC | HT, LV, AUTO, OPTION | | | |
| 4404 | vacuum mode is low | EVAC | HT, LV, AUTO, OPTION | | | |
| 44F2 | answer of the gun unit: low vacuum not permitted | LBG? | EVAC, FIS | | | only with S2-3 ON. FIS register F8 |
| 44F4 | answer of the gun unit: low vacuum permitted | LBG? | EVAC, FIS | | | only with S2-3 ON. FIS register F8 |
| 44FF | mode change permitted? asks the gun unit | EVAC | LBG? | | 44F4, 44F2 | only with S2-3 ON |
| 4501 | airlock: pump | PC | EVAC | | 4504 | |
| 4502 | airlock pumping refused | EVAC | | | | |
| 4504 | airlock pumping accepted | EVAC | | | | |
| 45Fx | answer of the gun unit: airlock pumping permission | LBG? | EVAC, FIS | 2 no, 4 yes | | only with S2-3 ON. FIS register F9 |
| 45FF | airlock pumping permitted? asks the gun unit | EVAC | LBG? | | 45F4, 45F2 | only with S2-3 ON |
| 4601 | airlock: vent | PC | EVAC | | | |
| 4602 | airlock vent refused | EVAC | | | | |
| 4604 | airlock vent accepted | EVAC | | | | |
| 46Fx | answer of the gun unit: airlock vent permission | LBG? | EVAC, FIS | 2 no, 4 yes | | only with S2-3 ON. FIS register FA |
| 46FF | airlock vent permitted? asks the gun unit | EVAC | LBG? | | 46F4, 46F2 | only with S2-3 ON |
| 6300 | vacuum: starting or locked | EVAC | OPTION | | | |
| 6301 | vacuum: DP BACK | EVAC | OPTION | | | |
| 6302 | vacuum: PRE EVAC | EVAC | OPTION | | | |
| 6303 | vacuum: EVAC | EVAC | LV, OPTION | | | |
| 6304 | vacuum: HT READY | EVAC | LV, OPTION | | | |
| 6380 | valves in detail | PC | | 4 bytes | | from sem_SetValveStatus, to all boards. No program reacts |
| 6305 | vacuum: VENT | EVAC | LV, OPTION | | | |
| 6306 | vacuum: good, but airlock contact open | EVAC | | | | stage type 1 only. HT is not ready |
| 6310 | vacuum: good, and the airlock is pumped | EVAC | | | | only V2.01 with an airlock, sent when the airlock becomes pumped. It replaces 6304, so FIS and the PC no longer see state 4. V2.07 not known |
| 63FF | report the vacuum state | PC | EVAC | | 4402 or 4404, 630x, 670x | LV treats the answer 4404 as a new start of LV mode: automatic control goes off, and VV2 counts as open even when it is closed |
| 6400 | no vacuum fault | EVAC | | | | |
| 64FF | report the vacuum fault | PC | EVAC | | 64nn | |
| 64xx | vacuum fault | EVAC | | nn = fault code | | |
| 65FF | report the switches S2 | PC | EVAC | | 65nn | |
| 65xx | switches S2 | EVAC | | nn, 1 = ON | | the PC library can also send 6500-6523 (sem_SetEvacSysType). No program reacts |

## Automatic functions

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 66xx | contrast and brightness for the exposure marker | AUTO | | xx = contrast, then bb00 = brightness. Both from F8 to 08 = -8 to +8 | | Only in scan mode 0, every 0.7 s after 4B80. No known program uses it: not FIS, EOS, HT, EVAC, LV or ACU |

## Vacuum

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 670x | airlock state | EVAC | | 0 rest, 1 pumping, 2 pumped, 3 stopped or venting | | names inferred from the program. 6703 is also sent when the airlock is off |
| 7400 | venting allowed | OPTION | EVAC | | 7402 | not found in PC software 5.26 |
| 7401 | venting blocked | OPTION | EVAC | | 7404 | not found in PC software 5.26 |
| 7402 | venting is allowed | EVAC | | | | |
| 7404 | venting is blocked | EVAC | | | | |
| 7730 | SET-H not reached | EVAC | LBG?, FIS | | | only with S2-3 ON. FIS register EB, chamber pressure |
| 7731 | SET-H reached | EVAC | LBG?, FIS | | | only with S2-3 ON. FIS register EB, chamber pressure |
| 771x | gun valve VT1 | LBG? | FIS | 0, 1 | | FIS register E9 |
| 774x | gun pressure reached | LBG? | FIS | 0 no, 1 yes | | FIS register EC. Meaning of the values inferred |
| 775x | ion pump, mode | LBG? | FIS | 0, 1 | | FIS register ED, SipMode |
| 776x | ion pump, power mode | LBG? | FIS | 0, 1 | | FIS register EE, SipPowerMode |
| 777x | ultra-high vacuum protection | LBG? | FIS | 0, 1 | | FIS register EF, UHV_ProtectionMode |
| 773F | asks for SET-H | LBG? | EVAC | | 7730, 7731 | |
| 77E0 | EVAC front panel off | PC | EVAC | | | |
| 77E1 | EVAC front panel on | PC, FIS | EVAC | | | FIS sends it when the PC falls silent |
| **77F1** | force fault 41 or 42 | | EVAC | | 64nn | dangerous. V2.01 fault class 2, V2.07 class 6. No sender found |
| 77F2 | airlock step | | EVAC | | | only V2.01. No sender found |
| 780x | stage type | FIS, PC | EVAC, AUTO | 0 STD, 1 CRU, 2 TSLD, 3 HS, 4 SHIC | 7880 + type | FIS sends 7800 once after start. PC software 5.26 never sends 7804. With it AUTO V2.05 takes 12.5 mm off the Z sensor |
| 788x | stage type | EVAC | | | | |
| 78FF | asks for the stage type, at the start | EVAC | FIS | | 780x | FIS answers with the type in its register FC, 0 after a start |

## Low vacuum pressure

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 7100 | pressure control manual or automatic | PC, LV | LV | to LV: 0 manual, 1 automatic. From LV: 2, 4 | 7100 | |
| 7101 | pressure search | PC, LV | LV | to LV: 1 start. From LV: 2 stopped, 4 started | 7101 | |
| 7102 | orifice | PC, LV | LV | to LV: 0 = 800, 1 = 400 um. From LV: 2, 4 | 7102 | |
| 7103 | release a valve lock | PC | LV | | 7183, 7109 | |
| 7104 | air inlet valve VV2 | LV, EVAC | EVAC, LV | LV asks: 0 open, 1 close. EVAC reports: 2 open, 4 closed. V2.01 also 0082, 0084 | 7104 | LV ignores 0082 and 0084, see versions |
| 7105 | target pressure | PC | LV | vvvv = Pa | 7185 | |
| 7106 | needle to a position | PC | LV | 00nn | 7186 | |
| 7107 | chamber pressure | LV | | vvvv = Pa | | |
| 7108 | pressure direction | LV | | 0001 up, FFFF down, 0000 settled | | |
| 7109 | needle motor cut off | LV | | 1 cut off, 0 cleared | | |
| 710A | automatic control timed out | LV | | | | |
| 710B | too many reversals | LV | | vvvv = target | | |
| **7116** | needle one step | PC | LV | 0001 up, 00FF down. Never 0000 | 7186 | dangerous with 0000: the needle runs to an unpredictable position. PC software 4.04 sends it, 5.26 only when asked for step 0 |
| 7140 | write a table entry | PC | LV | entry, gauge code, needle | | |
| 7141 | read the table | PC | LV | entry, FF = all | 71C1, 71CF | |
| 7142 | learning run | PC, LV | LV | 01 on, 00 off. From LV: 04, 02 | 7142 | |
| 7143 | time limit off | PC, LV | LV | 01 off, 00 on. From LV: 04, 02 | 7143 | |
| 7183 | valve lock released | LV | | | | |
| 7185 | target pressure accepted | LV | EVAC | vvvv. 1 keeps VV2 closed | | |
| 7186 | needle position | LV | | 00nn | | |
| 71C1 | table entry | LV | | entry, gauge code, needle | | |
| 71CF | end of the table | LV | | | | |

## Automatic functions

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 1Bxx | contrast and brightness target | PC | AUTO | | | |
| 1Dxx | working distance correction | PC | AUTO | nn = mm | | |
| 3Fxx | working distance from the Z sensor | AUTO | | nn = mm | | |
| 5201 | automatic contrast and brightness | PC | AUTO | | 5204, 5202 | button ACB |
| 5202 | automatic contrast finished | AUTO | | | | |
| 5204 | automatic contrast started | AUTO | | | | |
| 5301 | automatic focus | PC | AUTO | | 5304, 5302 | button AUTO FOCUS |
| 5302 | automatic focus finished | AUTO | | | | |
| 5304 | automatic focus started | AUTO | | | | |
| 5401 | automatic stigmator | PC | AUTO | | 5404, 5402 | button AUTO STIG |
| 5402 | automatic stigmator finished | AUTO | | | | |
| 5404 | automatic stigmator started | AUTO | | | | |
| 55xx | options for automatic chains | PC | AUTO | bits: 80 contrast around focus, 20 contrast with stigmator, 10 focus before stigmator, 08 contrast after a kV change, 04 focus after a kV change, 02 contrast before a photo, 01 focus before a photo | | Lines ACB and AFD in [AFD], [ASD], [ACCV], [PHOTO] of seminfo.ini, all OFF by default |
| 56xx | picture freeze | PC | | 00 off, 01 on | | no board does anything visible with it. FIS freezes by its own SCSI command |
| 5900 | line scan off | PC | AUTO | | 5902 | |
| 5901 | line scan on | PC | AUTO, EOS | | 5904, 6Bnn | EOS prepares the automatic scan |
| 5902 | line scan is off | AUTO, PC | EOS | | | |
| 5904 | line scan is on | AUTO | | | | |
| 59FF | line scan: next block | PC | AUTO | | 6Bnn | |
| 5B01 | stop gun alignment | PC | AUTO | | | 5.26 sends it when the filament burns out, no button does |
| 5B04 | end of gun alignment | AUTO | | | | no effect, no board uses it |
| 5D00 | give the outputs back | AUTO | EOS | | 5D02 | |
| 5D01 | give me the outputs | AUTO | EOS | | 5D04 | |
| 5D02 | EOS has the outputs | EOS | AUTO | | | AUTO waits for this |
| 5D04 | AUTO has the outputs | EOS | AUTO | | | AUTO waits for this |
| 5E0x | automatic functions before a photo | PC | AUTO | x is not used | 5E04, 5E02 | Bits 01 and 02 of the last 55xx decide what runs. With both 0 nothing runs, but the answers still come |
| 5E02 | photo functions finished | AUTO | | | | same code as a request |
| 5E04 | photo functions started | AUTO | | | | |
| 6Bxx | line scan data | AUTO | | line, block, 16 samples | | 18 or more bytes |
| 6E01 | dump of internal values | PC | AUTO | | 6Exx | only V1.24 |
| 6E08 | last focus search curve | PC, AUTO | AUTO | 0001 = send it | 6E08 to 6E12 | only V2.05. 0004 start and 0002 end come from AUTO. PC software 4.04 never sends it |
| 6E09 | last stigmator search curve | PC, AUTO | AUTO | 0001 = send it | 6E08 to 6E12 | only V2.05. 0004 start and 0002 end come from AUTO. PC software 4.04 never sends it |
| 6E0A | last contrast search curve | PC, AUTO | AUTO | 0001 = send it | 6E08 to 6E12 | only V2.05. 0004 start and 0002 end come from AUTO. PC software 4.04 never sends it |
| 6Exx | dump of internal values | PC, AUTO | AUTO | | | |

## Calibration

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 1E0x | calibration value | PC | EOS, AUTO | EOS 00-04 and 08-0B, AUTO 05-07 and 0C-0F | 1E8x | V1.34 also answers 08-0B |
| 1E1x | calibration run | PC | AUTO | 10 bias, 12 contrast then focus sweep, 13 video, 14 Z sensor, 15 and 16 wobble | 1E1x | 1E10 0001 kkuu: kk = kV code (only 00 05 0A 0F 14 19 1B 20 25 2A 2F have a start value), uu = wanted load current in uA. 1E14 1401 needs the stage at 20 mm: elsewhere it stores offset 00 and still reports success. 1E14 3001 never changes anything |
| 1E8x | calibration value set | EOS, AUTO | | | | |
| 1E0F | measure contrast and average | PC | AUTO | | 1E8F ccaa | cc = contrast, aa = average. After a good automatic contrast about 32 and 80 (hexadecimal) |
| 1F01 | bias table entry, tungsten | PC, HT | HT, AUTO | three words | 1F01 | 8 bytes |
| 1F02 | store the bias, tungsten | PC | HT | | 1F01 | |
| 1F0A | bias table entry, LaB6 | PC, HT | HT | three words | 1F0A | 8 bytes |
| 1F0B | store the bias, LaB6 | PC | HT | | 1F0A | |
| 1F03 | focus coil alignment table | PC, EOS | EOS, AUTO | | 1F03 | |
| 1F04 | focus coil alignment position | PC, EOS | EOS, AUTO | | 1F04 | |
| 1F05 | focus coil alignment, store | PC, EOS | EOS, AUTO | | 1F05 | |
| 1F06 | stigmator table | PC, EOS | EOS, AUTO | | 1F06 | |
| 1F07 | stigmator table position | PC, EOS | EOS, AUTO | | 1F07 | |
| 1F08 | stigmator table, store | PC, EOS | EOS, AUTO | | 1F08 | |
| 1F09 | set the working distance | PC | EOS, AUTO | vvvv = mm | 1F09 01 | |
| 1F82 | bias from the table, tungsten | PC | HT | | 82nn, 83nn | |
| 1F8B | bias from the table, LaB6 | PC | HT | | 82nn, 83nn | |

## Accessories (ACU board, address 32)

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 7200 | X-ray and beam position scan | PC, OPTION | OPTION | 0 off, 1 on. Answer 2, 4 | 7200, 5A01 | |
| 7201 | scan shape | PC, OPTION | OPTION | 0 line, 1 spot, 2 area. Answer 80-82 | 7201 | |
| 7203 | scan signal | PC, OPTION | OPTION | 0-2. Answer 80-82 | 7203 | |
| 721x | scan gain or offset, set | PC | OPTION | vvvv | 729x | 0-3: gain H, V, offset H, V |
| 722x | scan gain or offset, change | PC | OPTION | signed byte | 729x | |
| 723x | scan positions | PC | OPTION | | | |
| 729x | scan gain or offset now | OPTION | | vvvv | | |
| 7300 | probe current cup out | PC | OPTION | | 7302 | |
| 7301 | probe current cup in | PC | OPTION | | 7304 | |
| 7302 | probe current cup is out | OPTION | | | | |
| 7304 | probe current cup is in | OPTION | | | | |
| 7314 | probe current cup put in by hand | OPTION | | | | |
| 73EF | probe current cup warning | OPTION | | | | |
| 7500 | external scan unit off | PC | OPTION | | 5A00, 7502 | |
| 7501 | external scan unit on | PC | OPTION | | 5A01, 7504 | |
| 7502 | external scan unit is off | OPTION | | | | |
| 7504 | external scan unit is on | OPTION | | | | |
| 751x | external scan channel | PC | OPTION | 0-2 | 759x | |
| 752x | external channels asking | OPTION | | bits | | |
| 759x | external channel chosen | OPTION | | | | |
| 75EF | external scan refused | OPTION | | | | |
| 760x | DMASW line | PC | OPTION | 0 low, 1 high | | not found in PC software 5.26 |
| 72FF | option present: BCX | OPTION | | | | |
| 73FF | option present: PCD | OPTION | | | | |
| 74FF | option present: VSITF | OPTION | | | | |
| 75FF | option present: ESITF | OPTION | | | | |
| 76FF | option present: DMASW | OPTION | | | | |
| 990x | area X limits | PC | OPTION, PRD | vvvv | | |
| 9A0x | area Y limits | PC | OPTION, PRD | vvvv | | |

## Photo unit (PRD, address 30, optional)

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 7001 | start the photo | PC | PRD | | 7004, 7002 | |
| 7002 | photo ended | PRD | FIS | | | FIS register C0 = 0. Meaning inferred, no firmware of the photo unit is known |
| 7004 | photo is running | PRD | FIS | | | FIS register C0 = 1. Meaning inferred |
| 7010 | adjustment cursor off | PC | PRD | | | |
| 7011 | adjustment cursor on | PC | PRD | | | |
| 702x | which adjustment cursor | PC | PRD | 0-6 and F | | |
| 7030 | merge text into the picture | PC | PRD | | | |
| 7031 | photo unit: start of a new picture | PC | PRD | | | sent at every change of the scan or freeze. The name is inferred |
| 7038 | clear the text | PC | PRD | | | |
| 7040 | one character on the picture | PC | PRD | character, column, row as three words | | |
| 7050 | what the photo shows | PC | PRD | bits: 01 title, 02 number, 04 micron bar, 08 magnification, 10 kV, 40 count up, 80 background | | |
| 7060 | photo number | PC | PRD | 4 characters | | |
| 7061 | title | PC | PRD | 10 characters | | |
| 7062 | date | PC | PRD | 9 characters | | |
| 707x | data of a numbering unit (PNU) | PC | PRD | | | from sem_SetPnuData |

## Versions

| Code | Meaning | From | Acted on by | Value | Answer | Remarks |
|---|---|---|---|---|---|---|
| 6F00 | report your version (AUTO) | PC | AUTO | | EF21 | PC software 5.26 asks all versions last at its start, 4.04 first |
| 6F22 | report your version | PC | EOS | | EF22 | |
| 6F24 | report your version | PC | HT | | EF24 | |
| 6F25 | report your version | PC | EVAC | | EF25 | |
| 6F30 | report your version | PC | | | | to PRD. AUTO answers it |
| 6F31 | report your version | PC | LV | | EF31 | |
| 6F32 | report your version | PC | OPTION | | EF32 | |
| 6F33 | report your version | PC | | | | to LBG. AUTO answers it |
| 6Fxx | report your version | PC | AUTO | | EF21 | AUTO answers every 6F, also those meant for other boards |
| EFxx | version | all | | nn = address, version, date | | 8 bytes |
