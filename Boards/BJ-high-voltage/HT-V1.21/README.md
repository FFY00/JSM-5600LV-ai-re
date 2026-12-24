# HT board knowledge base, firmware V1.21 (JSM-5600)

How the high tension (HT) supply is controlled: accelerating voltage, filament, gun bias and detector voltages. Based on the firmware of the HT I/O board (BJ, chip U21, V1.21, 2001-02-20) and the [schematics book](../../../Documents/README.md#schematics) of September 2000.

> ## ⚠ Do not switch this machine on yet: ground wires are missing
>
> In the photos of 2026-12-23, the thick wire from **BJ TM2 "GND(+5V)"** to the ground bar TM2 in the desk is missing, and two more on the lens board CE. [Picture and list](../../../sem-ffy00.md#three-ground-wires-are-missing). **Before any power-on or HT test, with the mains plug out:**
>
> 1. Fit all three wires (W189 to BJ, W188 and W254 to CE).
> 2. **Check the two thick wires W184 and W185** between ground bar TM10 (column) and TM9 (desk). [A photo](../../../sem-ffy00-photos/column-ground-wires.jpg) shows two thick wires behind the desk, but not which ones or where they end, so measure. **They matter most:** they ground the column and the oil tank that you can touch.
> 3. Check [the rest of the ground path](1-hardware.md#the-three-grounds-of-this-board) with a meter.

> ## ⚠ High voltage. Read this before measuring anything
>
> - **The oil tank makes up to 30 kV.** Its cable, the gun, and the filament and bias circuits all sit at that voltage. An ordinary meter, probe or glove does not protect you. **Nothing here asks you to measure there, and you should not.**
> - **The boards around it are dangerous too.** The HT DRIVE board (BH) carries about +550 V, +300 V and −120 V. The detector line and the corona ring are at 10 kV.
> - **HT OFF does not make it safe.** Capacitors stay charged and the PC can switch HT on again. Isolate the machine from the mains, wait, and discharge with equipment made for this voltage. Without that equipment and training, leave the tank, the cables and the BH board to someone who has them.
> - **The PC can switch HT on without a click.** In software 5.26, if the box for switching HT on automatically after the pump-down is ticked, it does so as soon as the vacuum is ready. Untick it before any work on the machine. *[D: Jsm5000 4B5AE5]*
> - **Never defeat the HT READY interlock**, and never run the supply with a tank cable unplugged.
> - **HT also means X-rays.** Do not run HT with the gun or column open.

<a id="read-this-first-the-filament-can-stay-at-full-heat-after-ht-off"></a>

## Read this first: treat the filament as hot after HT OFF

**A firmware fault.** If HT goes off while the filament setting is still going down, the filament output jumps to its maximum and stays there with HT off. *[E]*

- **With HT off the filament should still be cold,** because its supply needs the detector supply, which stops with HT. *[S: 11, 14; I]*
- **At the next HT ON it gets full power at once,** instead of the slow rise, for up to about 2.5 s with tungsten. That can shorten the life of a filament, also of a new one. *[E: `clear_on_off`; the effect is I]*
- **Nobody has checked this on a machine.** Until then, treat the filament as hot after HT OFF.

**To avoid it: after lowering the filament, lowering the kV, or running an automatic gun function, wait 3 seconds before HT OFF or VENT.**

How to notice and clear it: [3-troubleshooting.md](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off).

## How to switch HT off, and what protects you if that fails

**Normally:** move the filament slider down or leave it alone, wait 3 s, then press the HT button on the PC. If it does nothing, go down this list:

| Way | Works when | Remember |
|---|---|---|
| 1. HT button on the PC. If the PC shows HT off but you doubt it, [start the software again, HT ON, 3 s, HT OFF](3-troubleshooting.md#pc-shows-ht-off-but-ht-may-be-on) | The PC, the bus and this board run, **and the PC shows vacuum ready** (state 4). Otherwise the button does nothing, also for switching off *[D: Jsm5000 46CCA0–46CCBE]* | |
| 2. Close the JEOL program normally | The PC and the bus run. It sends HT OFF even while the vacuum is not ready and the button does nothing *[D: Jsm5000 4763DD–476425; E: software 5.26 and 4.04 on the simulated microscope]* | Useless if the program has crashed |
| 3. **Key switch to START,** hold it 1 to 2 s. [How it works](../../../Hardware/power-on-and-interlocks.md#switching-ht-off-with-the-key) | **Also with a dead PC or bus.** It opens HT READY in hardware and resets this board. It needs the cable at FH5 and relay RY2. With only FH15 or BJ15 unplugged HT still goes off *[S: 6, 12, 14, 15, 44]* | The PC program then closes itself with "Disconnected!!". If it stays open, close it. **At the next start untick "Image appears automatically"** before the vacuum is ready, or HT may come on by itself after the pump-down. The vacuum system starts again. Next HT ON is 30 kV: [restart the PC software](2-operation.md#if-only-this-board-restarts) |
| 4. **Key switch to OFF** | Surer than START: it takes the supplies away and needs no reset line *[S: 1, 6, 13, 14]* | The pumps stop until the next START |
| 5. **Main breaker, then the plug** | Always | The surest way, also for the filament, and needed before anyone touches the machine. Charge remains in the tank |

**Do not use VENT to switch HT off.** VENT does remove HT, but the PC sends no HT OFF first. It relies on the single HT READY line below. *[E: PC software 5.26 on the simulated microscope]*

### What acts by itself

| Protection | Stops | Fails if |
|---|---|---|
| **HT READY line,** FH2 to BJ1 | HT in hardware at once, and in the firmware within 1 ms of the contact opening. About 6 s later EVAC lets air in *[S: 13, 14, 16, 45; F: 2EA0; E]* | The two wires touch each other, or both parts below fail |
| PC limit, **software 5.26 only** | HT OFF from count C2 (151.6 µA) *[D: SEMMGR32 406503 compares whole µA; E]*. **Software 4.04 only shows "FILAMENT ABNORMAL" and sends HT OFF when someone presses OK.** With nobody there, HT stays on *[E]* | The main window has crashed, **even if SEMMGR32 still runs** *[E]*. Also during gun alignment, or if switched off in `semmgr.ini` |
| This board | **Nothing by itself.** No current limit, no time limit | |

**If the HT READY line stays closed,** VENT lets air in with HT and filament on. Neither the hardware nor this board notices. Expect discharges and a burnt filament, and HT stays on with the chamber open unless the PC limit trips. *[F, S; E: [whole microscope](../../../Communication/virtual-microscope/README.md), `ready_stuck`; the effects are I]*

On the vacuum board, two parts are in series in this line: relay contact RY1, opened by the program, and PC1, opened by the gauge when the vacuum gets worse. *[S: 45]* If only one sticks, the other still opens it. With RY1 stuck, that happens only once air is coming in. **A short in the cable or at a plug defeats both.**

### Test the line without HT

HT stays off for the whole test, and the filament at 0. Untick "switch HT on automatically" first. Fit the ground wires first, as above. Look at LD2 on BJ from a distance, or let a camera look. Do not reach in.

| Step | LD2 on BJ must be | If not |
|---|---|---|
| 1. Chamber vented | Dark | **Lit: the line is shorted, or both parts stick. Do not use HT** |
| 2. Pumping, before the vacuum is ready | Dark | Lit: RY1 sticks, or a short |
| 3. Vacuum ready | Lit, like LD2 **and** PL1 on FH | LD2 or PL1 on FH dark: vacuum side. Both lit: cable, FH2, BJ1, BJ2, BJ4, +15 V on BH, or an optocoupler. HT will not start |
| 4. Press VENT. Watch the first seconds, before air comes in | **Dark at once,** together with LD2 on FH, while PL1 on FH is still lit | Goes dark only later: RY1 sticks. **Do not use HT until it is replaced** |

*[S: 16, 45; F: 2EA0; not tried on a machine]* Step 4 tests the relay by itself. PC1 cannot be tested alone this way. Repeat it now and then, and after any work on FH2 or BJ1.

### Measure +39 V before the first HT ON

**On another JSM-5600LV this supply failed after a thunderstorm, and every new filament burnt at HT ON.** The regulator on this board had shorted, and about 70 V reached the filament circuit. A new regulator died at once. The HT DRIVE board and the oil tank had to be replaced too. [Source](../../../Research/high-voltage.md#a-jsm-5600lv-that-burnt-every-filament)

**It can be measured with HT off,** because +39 V is there whenever the desk has power. *[S: 7, 12, 17]* First fit the ground wires, as above. HT off, filament at 0, "switch HT on automatically" unticked, BJ1 unplugged. **Clip the leads on with the mains plug out,** then switch on and only look.

| Black lead | Red lead | Good | Bad |
|---|---|---|---|
| **TM1 on BJ,** the lug of the thick wire from the oil tank. **Not TM2,** which is another ground | BJ4 pin 8, or BJ5 pin 2: **+39 V** | **37.5 to 41 V** *[C: LM317HV 1.20 to 1.30 V, R61, R66 1 %]* | **Above 42 V: do not switch HT on.** Below 37 V: weak supply or a load |
| The same | BJ7 pin 8: input of the regulator | About 43 to 53 V, highest without load *[S: 7; C]* | Within 1 V of the output: the regulator has shorted |

LD1 only shows that some voltage is there. It is lit with too much voltage too.

**If it is too high:**

1. Mains plug out. Wait until the +43 V has gone, and check with the meter. That can take minutes.
2. Take out fuse F12 on the AC board (RGLTR-1). It feeds only this supply. *[S: 7]*
3. **Do not just fit a new regulator.** First measure the resistance from +39 V to TM1, and look for a short in the 50 V capacitors C51 on BJ and C50, C51 on BH, and in transistor TR5 on plug BH12. Everything must be discharged. *[S: 11, 14, 17]*
4. Leave the filament out until +39 V has stayed right for a while.

**How high it can get.** On a revision C board like this one, about 48 to 53 V. On older boards the supply stands on +15 V, so it reaches about 63 to 68 V. That fits the 70 V of the report. *[S: 7, 17; C]* Both are above the 50 V rating of the capacitors. The filament has its own regulator on BH, which should hold its voltage even then. *[S: 13, 14; I]* So a burnt filament means that TR5 or its driver has failed as well.

## Files

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Processor pins and what they drive, interlock, LEDs, test points |
| [2-operation.md](2-operation.md) | HT on and off, kV, filament, bias, load current |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, failure modes, safe checks |
| [4-firmware.md](4-firmware.md) | Every message, timer, routine and variable, all known faults, a correction on paper, **differences from V1.18** |
| [5-expected-voltages.md](5-expected-voltages.md) | **What every test point should show** at each kV, filament and bias setting, with this machine's 2002 values |
| [listings/](listings/) | Disassembly, pseudo-C, emulator timelines |
| [tools/](tools/) | Extra emulator scenarios for this version |

## Which machine this is

The dump is from **Filipe's own machine, FFY00**, board PP02122-4 *[P]*: [`HT-BJ-U21-V1.21-PS00010.bin`](../../../Firmware/FFY00/BJ/HT-BJ-U21-V1.21-PS00010.bin). The firmware itself reports version 1.21.

Known firmware sets, **as given by Filipe on 2026-12-23**:

| Microscope | Software version | EOS (CD U17) | EVAC (FH U16) | HT (BJ U21) | LV (FP U9) | ACU (AT U44) |
|---|---|---|---|---|---|---|
| aToms | 5.50 | V1.34 | V2.07 | **V1.21** | V1.07 | not listed |
| FFY00 | 5.26 | V1.34 | V2.07 | **V1.21** | V1.07 | not listed |
| 55555 | 1.23.0.4 | V1.19 | V1.14 | V1.13 | not listed | not listed |
| terminus | unknown | V1.23 | V2.01 | V1.18 | V1.04 | V1.08 |

Links to the dumps and notes on this list are in [compatibility.md](../../../compatibility.md).

## Key findings

1. **The filament fault above.** HT OFF during a downward ramp left the output at 255 in 99 of 100 tries. *[F: 1DFA, 2E3C–2E62; E: `fil_stuck`, `--sweep`]*
2. **The HT button of the PC program cannot clear it.** One click sends one HT OFF. Once HT is off, the same button sends HT ON. *[D: Jsm5000.exe 46CC00, 46CD17–46CD4D, _SEM32.DLL FFEA]* A second HT OFF would clear it, but the PC library repeats HT OFF only if no 40xx report comes within 1 s, and in the fault the report comes at once. *[E: `off_repeat`; D]*
3. **HT READY cuts HT in hardware**, even if this processor has crashed. It should stop the filament too, through the detector supply. *[S: 11, 13, 14; the filament part is I]*
4. **Without HT READY, an HT ON command is ignored and not answered.** *[F: 1D90; E: `not_ready`]*
5. **The board never acts on a high load current.** PC software 5.26 does (4.04 only after someone presses OK): above 150 µA it switches HT off and shows "FILAMENT ABNORMAL.", unless this is disabled in `semmgr.ini` or automatic gun control is running. *[E: `overload`; D: SEMMGR32 406503, Jsm5000 4B7475]* So there is **no overcurrent protection if the PC has stopped**.
6. **A burnt-out filament does not switch HT off**, on the board or in the PC program. *[E: `open_fil`; D: 4B7482]*
7. **If the PC or the RS485 bus dies, HT, the filament and the detector voltage stay on, with no time limit.** The program has no timeout for it, and nothing changed in 10 minutes in the emulator. Only an HT OFF message, loss of HT READY, a processor reset or loss of power switches HT off. **Restarting the PC or FIS does not reset this board. The key switch in START does.** *[S: 6, 12, 15, 49]* *[F: 2EBE, 2FEC; E: `pc_silent`, `bus_silent`]* [Details](2-operation.md#when-the-pc-or-the-bus-goes-silent)
8. **After a reset the board is set to 30 kV**, so HT ON without a kV command first gives 30 kV. *[F: 1B62–1B6C; E: `on_no_kv`]* The PC sends the kV at every start of its software, before HT can be switched on. *[D: SEM32 1002F569, 1001012B]* **But if this board restarts while the PC software keeps running, the next HT ON gives 30 kV.** The board does not report the restart or the new kV. *[E: `restart`]* That the PC does not send it again is *[I]*. [What to do](2-operation.md#if-only-this-board-restarts)
9. **V1.21 needs PC software that controls the collector voltage.** V1.18 lowered it by itself at 8 kV and below. V1.21 waits for a message. Version 5.26 has that function. *[F: 2B0C; E: `collector`; D: `sem_SetCollectorMode`]*
10. **With a LaB6 filament, stored bias is interpolated wrongly** toward the next higher kV point. *[F: 28AE, 28E2; E: `store`]*
11. **A broken filament is reported only at higher settings,** 144 and up at 3 kV. This machine ran at 128 there in 2002, so it would have got no message. *[F: 3286, 3562; E: `broken_128`]* [Table](3-troubleshooting.md#a-broken-filament-is-not-reported)
12. **A filament test can hang for good.** Then the filament slider does nothing, gun alignment never starts and a broken filament is not reported. *[F: 32CC, 337E–3396; E: `test_lowered`, `test_stuck2`]* [How to clear it](3-troubleshooting.md#filament-setting-is-ignored)
13. **Two kV choices within 2 s can leave the old voltage with the new bias.** On this machine the PC corrects it within 3 s. *[F: 1C6C–1CFE; E: `--kvsweep`, `pc_kv`]* [Details](2-operation.md#changing-the-kv-messages-00xx-then-6000)
14. **Very rarely, about once in 5000 kV changes made while the filament is moving, a wrong voltage can be set.** *[F: 2D20–2D2C; E: `--race`, `--lost`]* [Details](4-firmware.md#collision-in-the-output-routine)
15. **HT OFF was never lost in 144,000 tries, but in about 1 of 250 the detector supply stays switched on.** The PC does not show it. By the drawings no voltage comes out. *[F: 1DDE–1E14, 3524; E: `--lost`; the last part is I]* [Details](4-firmware.md#can-ht-off-get-lost)

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in this firmware at that ROM address |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmware did this in an emulator. Its decisions and delays are real, but the gun is invented |
| **D** | Read in the JEOL PC program. The copy is from a JSM-5610 set, version 5.26 |
| **C** | Calculated from component values |
| **P** | Seen in a board photo |
| **M** | JEOL manual, page of the PDF |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on a microscope.** The schematics book is from September 2000 and this firmware from February 2001, so the board may differ in details.

## Open questions

None of these needs a measurement on a high voltage point.

| Question | What settles it |
|---|---|
| Is the filament really without power when HT is off? | If the fault happens: TP4 at −6.63 V **and** LD3 dark supports it, if the same LD3 was lit in normal use just before and lights again afterwards. LD3 lit disproves it. Dark alone is weak evidence: LD3 needs about 0.4 A, and it is also dark with a broken filament or a faulty monitor circuit *[S: 14, 16; C]*. LD3 dark with TP4 at 0 V proves nothing. See [the fault's section](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off). **Do not provoke the fault for this with a filament you want to keep** |
| Is overcurrent protection enabled? | Look in `semmgr.ini`, section `[HT]`, for `OVERCURRENT`. Missing or `ON` means enabled *[D]* |
| Does software 1.23.0.4 know the collector message? | Look for `sem_SetCollectorMode` in its `SEM32.DLL` |
| Does the low collector setting do anything on this machine? | With the machine isolated and discharged by someone equipped for it, see whether R102 is fitted on BH. Without that, compare images at low kV with both settings |

## How this was checked

- **Disassembly:** all 4,810 instructions agree with rizin's H8/300 disassembler.
- **Comparison with V1.18:** every instruction of both programs was compared after correcting for moved addresses. The result agrees with the separate V1.18 study.
- **Behaviour:** the 24 scenarios of V1.18 and 8 new ones were run on this dump, and later 5 more about a silent PC or bus and 2 about a repeated HT OFF and a restart, through the real RS485 protocol. None hit an unknown instruction.
- **Unusual orders and failures:** 19 more scenarios, 60 moments for a second kV command, interrupts placed inside the output routine, and 3600 random series of 40 commands per version, 1000 of them with LaB6 commands. Every deviation belonged to a fault listed here. *[E: `ht_extra.py`]*
- **Timers:** all scenarios were repeated with a fuller model of the processor's timers. The decisions were the same. Only times moved, by about 1 %, and the counts of the timing sweeps by 1 to 5 in 100.
- **Dead bus:** EOS made to hang with all boards on one simulated wire, 24 runs over both families, and 192 runs of this board and V1.18 alone. *[E: `ht_deadbus_all.py`, `ht_deadbus.py`]*
- **Reset line:** followed on sheets 1, 6, 10, 12, 15, 21, 44, 49 and 57, and checked against the cables in the photos.
- **Filament supply:** followed on sheets 7, 11, 13, 14, 16 and 17. The base drive was traced again on enlarged scans of sheets 11 and 14, which corrected this page. All timelines were run again with this wiring in the board model: the firmware decided the same everywhere.
