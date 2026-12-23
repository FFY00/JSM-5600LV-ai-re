# HT board knowledge base, firmware V1.18 (JSM-5600)

How the high tension (HT) supply is controlled: accelerating voltage, filament, gun bias and detector voltages. Based on the firmware of the HT I/O board (BJ, chip U21, V1.18, 1999-10-26) and the [schematics book](../../../Documents/README.md#schematics) of September 2000.

> ## ⚠ High voltage. Read this before measuring anything
>
> - **The oil tank makes up to 30 kV.** Its cable, the gun, and the filament and bias circuits all sit at that voltage. An ordinary meter, probe or glove does not protect you. **Nothing in these documents asks you to measure there, and you should not.**
> - **The boards around it are dangerous too.** The HT DRIVE board (BH) carries about +550 V, +300 V and −120 V, and the detector line is 10 kV.
> - **HT OFF does not make it safe.** It is a relay and firmware state. Capacitors stay charged, and the PC can switch HT on again. Isolate the machine from the mains, wait, and discharge with equipment made for this voltage. If you do not have that equipment and training, leave the tank, the cables and the BH board to someone who does.
> - **The PC can switch HT on without a click.** In software 5.26, if the box for switching HT on automatically after the pump-down is ticked, it does so as soon as the vacuum is ready. Untick it before any work on the machine. *[D: Jsm5000 4B5AE5]* The PC software of this machine is unknown.
> - **Never defeat the HT READY interlock**, and never run the supply with a tank cable unplugged. The feedback signals run through those cables. *[S: 11, 14; the runaway risk is I]*
> - **HT also means X-rays.** The column is the shield. Do not run HT with the gun or column open.
>
> The checks in [3-troubleshooting.md](3-troubleshooting.md) use the low voltage BJ board, its LEDs and the messages. Even there, BJ sits next to the high voltage boards.

<a id="read-this-first-the-filament-can-stay-at-full-heat-after-ht-off"></a>

## Read this first: treat the filament as hot after HT OFF

**A firmware fault.** If HT goes off while the filament setting is still going down, the filament output jumps to its maximum within 10 ms **and stays there with HT off**. With HT off the filament should still get no power, because its supply needs the detector supply. *[S: 11, 14; I]* **At the next HT ON it gets full power at once,** for up to about 2.5 s with tungsten. Until someone has checked this on a machine, treat the filament as hot after HT OFF.

- **To avoid it:** after lowering the filament or the kV, or running an automatic gun function, wait 3 seconds before HT OFF or VENT.
- **Before opening the gun:** if you suspect it, switch the machine off first.

How to notice and clear it: [3-troubleshooting.md](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off). The firmware part was seen in the emulator. The hardware part is read from the schematic. Neither has been checked on a machine.

**HT will not switch on, drops out, or the PC says the filament is burnt out? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | MCU pins, relays, connectors, LEDs, test points, interlock, dangerous points |
| [2-operation.md](2-operation.md) | HT on and off, changing kV, filament, bias, load current |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, failure modes, safe checks |
| [4-firmware.md](4-firmware.md) | Messages, routines, variables, tables, emulator |
| [listings/](listings/) | Disassembly, pseudo-C, emulator timelines |
| [tools/](tools/) | Board model and scenarios for the emulator |

**Before the first HT ON, [measure +39 V](../HT-V1.21/README.md#measure-39-v-before-the-first-ht-on),** with HT off. On another JSM-5600LV a shorted regulator burnt every filament.

## Which machine this is

This dump is from the **terminus** machine. **Filipe's own machine (FFY00) runs V1.21, not this version.** Versions on other microscopes are in [compatibility.md](../../../compatibility.md).

V1.21 differs, so do not assume that everything here holds for it. A short comparison is in [4-firmware.md](4-firmware.md#v121-compared-with-this-version).

## Key findings

1. **HT READY cuts HT in hardware.** The contact from the EVAC board powers the enable circuits directly, so vacuum loss removes HT even if this processor has crashed. The firmware also reads it and switches everything off within milliseconds. It should stop the filament too, through the detector supply *[S: 11, 14; I]*. *[S: 13, 14, 16, 45; F: 2E70; E: `ready_lost`]*
2. **If HT READY is missing, an HT ON command is ignored and no answer is sent.** *[F: 1DBC; E: `not_ready`]*
3. **After a loss of HT READY, HT stays off until it is commanded again.** A loss of 2 ms is enough. *[F: 2E5E; E: `ready_lost`]*
4. **The filament fault described above.** *[F: 2DFC–2E20; E: `off_in_ramp`, `fil_stuck`, `lost_in_ramp`; that the filament gets no power until the next HT ON is I, from S: 11, 14]*
5. **The board never switches HT off for a broken filament or a high load current.** It only reports them. *[F: 31E6, 33A4–3420; E: `open_fil`, `overload`]* The PC program (version 5.26) switches HT off above 150 µA, unless automatic gun control is running, but does not do so for a broken filament. *[D: SEMMGR32 4064F0, Jsm5000 4B7475, 4B7482]* The PC software of this machine is unknown.
6. **If the PC or the RS485 bus dies, HT stays on.** There is no timeout, and then no overcurrent protection either. Losing HT READY still switches it off. *[E: `bus_dead`]* Restarting the PC or FIS does not reset this board. The key switch in START does, and [switches HT and the filament off](../HT-V1.21/1-hardware.md#what-can-reset-this-board). *[S: 6, 15; F: 1ADA–1B96]*
7. **After a reset the board is set to 30 kV.** HT ON without a kV command first would give 30 kV. *[F: 1B50, 1B5A; E: `on_no_kv`]* PC software 5.26 sends the kV [at every start](../../../Communication/pc-to-hardware/3-running.md#start-up-of-pc-software-526), before the HT button can be used. *[D: SEM32 1002F569, 1001012B]* **If only this board restarts while the PC runs, the next HT ON gives 30 kV.** Only a 00xx message changes the kV code *[F]*, and nothing was found in the PC that sends it again *[I]*. Close the PC software and start it again before HT ON. [Details, tested on V1.21](../HT-V1.21/2-operation.md#if-only-this-board-restarts)
8. **Bias settings are kept in RAM only** and return to defaults at every reset. The PC reloads them from its own file. *[F: 0100–01E9]*
9. **Firmware fault: LaB6 bias interpolation is wrong between the stored point and the next higher kV point.** It mixes in the tungsten table. It matters only with a LaB6 filament. *[F: 28EC, 2920; E: `store`]*
10. **More firmware faults, the same as in V1.21:** two quick kV choices can leave the old voltage until the next choice, a filament test can hang for good, and a broken filament is reported only at higher settings. *[E: `ht_extra.py --old`]* [List](../HT-V1.21/README.md#key-findings), numbers 11 to 14

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware at that ROM address |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmware did this in an emulator. Its decisions and delays are real, but the gun is invented |
| **C** | Calculated from component values. Good to a few percent at best |
| **P** | Seen in the board photo |
| **M** | JEOL manual |
| **D** | Read in the JEOL PC program |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on a microscope.**

## Open questions

None of these need a measurement on a high voltage point.

| Question | What settles it |
|---|---|
| Is the filament really without power when HT is off? | If the fault happens: TP4 on BJ at −6.63 V **and** LD3 dark supports it, if the same LD3 was lit in normal use just before and lights again afterwards. LD3 lit disproves it. Dark alone is weak evidence: LD3 needs about 0.4 A, and it is also dark with a broken filament or a faulty monitor circuit *[S: 14, 16; C]*. **Do not provoke the fault with a filament you want to keep** |
| Does the PC software of this machine also send the kV before the first HT ON? 5.26 does, but it does not fit this machine's FIS V1.32 | Record the bus from power-on to the first HT ON |
| Are the [calculated values for TP1 to TP7](../HT-V1.21/5-expected-voltages.md) right? | Record them on a healthy machine at a few kV settings, on the BJ board only |
| Does the filament monitor work at low filament settings? | Note the setting at which LD3 lights |
| Do the bias motors reach their position in the 2 s a kV change takes? | On BJ, watch whether TP5 and TP2 still move 2 s after a kV change |

## How this was checked

- **Disassembly:** all 4,716 instructions were compared with rizin's H8/300 disassembler. No differences.
- **Version:** the chip label says 1.18 and the firmware reports 1.18 over RS485.
- **Independent sources:** the kV table in the JEOL PC program is the same as the firmware's. The kV points where bias can be stored match the manual (p. 3-41). The 10 count offset the firmware subtracts from the load current matches the one the schematic adds.
- **Behaviour:** 24 emulator scenarios, all through the real RS485 protocol. None hit an unknown instruction. Finding 4 was repeated at 100 different moments of the ramp and happened in 99.
- **Correction (2026-12-23):** the first edition said the fault takes effect only at the next HT ON. A later edition said the filament stays powered with HT off. **The first was right, by the drawings:** sheets 11 and 14 show the filament transistors driven from the detector transformer. Not measured.
