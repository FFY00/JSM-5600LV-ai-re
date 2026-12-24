# Troubleshooting

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **⚠ Check the ground wires before any power-on or HT test,** with the mains plug out: BJ TM2 (W189), CE TM2 (W188), CE TM3 (W254), and the two thick wires from TM10 (column) to TM9 (desk). On terminus' machine the three on BJ and CE are fitted, on Filipe's they were missing. Also check that BJ TM1 (W312, to the oil tank) is tight. It is fitted on Filipe's machine. [Path and test](../HT-V1.21/1-hardware.md#the-three-grounds-of-this-board)

> ## ⚠ Lethal voltages
>
> - **Only the BJ board, its LEDs and the RS485 bus are used here.** Do not measure on the oil tank, its cables, the gun or the HT DRIVE board (BH). See [dangerous points](1-hardware.md#dangerous-points-do-not-touch-do-not-probe).
> - Connect meter leads to BJ with the machine isolated from the mains, then stand clear and power up. Do not reach in while it is on.
> - Before any cable is unplugged: HT OFF, mains isolated, and stored charge removed with proper high voltage equipment. HT OFF alone is not enough.
> - Do not bridge BJ1 to fake HT READY. It is the interlock that keeps HT off when the vacuum is bad.
> - After a filament burns out, the Wehnelt stays hot for about an hour. *[M: 2.2.1]*

<a id="filament-stays-at-maximum-after-ht-off"></a>

## Filament command stays at maximum after HT OFF

**A firmware fault, also present in V1.21.** HT OFF sets the filament DAC to 0 but does not cancel the next ramp step. If the filament was going down, that step calculates 0 − 1, which becomes 255, the maximum. **It stays at 255 for as long as HT is off.** *[F: 1E38, 2DFC–2E20; E: `off_in_ramp`, `fil_stuck`]* With HT off the filament should still get no power, because [its supply needs the detector supply](../HT-V1.21/1-hardware.md#what-ht-ready-and-ht-on-switch-off-and-what-they-do-not). *[S: 11, 14; I]* **At the next HT ON it gets full power at once,** then falls to its setting by 1 count per 10 ms. *[E: `clear_on_off`]* Not checked on a machine, so treat the filament as hot after HT OFF.

It can happen when HT goes off for any reason, including a vacuum trip or VENT, while the filament is going down:

| Situation | Goes down for |
|---|---|
| Filament setting just lowered | 10 ms per count, up to 2.6 s |
| kV just lowered | up to about 0.3 s, starting 1.5 s after the change |
| End of a filament test or automatic gun control | up to 1.6 s |

**To avoid it:** wait **3 seconds** after any of these before HT OFF or VENT. *[E: `fil_wait`]*

**To notice it:** TP4 on BJ shows −6.63 V instead of 0 V with HT off. *[S: 16; C]* LD3 should be dark all the same. If it is lit, the filament is hot: switch the machine off, and please report it. *[S: 11, 14; I]* The board still reports 6100, "no filament current", so the PC shows nothing. *[F: 1E7C]*

**To clear it:**

| Action | Works? |
|---|---|
| Switch the machine off, or turn the key switch to START | **Yes** *[F: 1B7C–1B82; S: 6, 15]* START also resets the other boards and the vacuum system: valves close and pumps stop for a while *[S: 44, 45]* |
| Restart the PC, or press RESET (S3) on the EVAC board | No. Neither [resets this board](../HT-V1.21/1-hardware.md#what-can-reset-this-board). S3 does open HT READY, so it switches HT off, but the filament command stays at maximum *[S: 15, 44; E: `lost_in_ramp`]* |
| HT ON, wait 4 s without touching filament or kV, HT OFF | **Yes**, if HT READY is present, but this HT ON gives the filament the full power once *[E: `clear_on_off`]* |
| Change the filament or the kV with HT off | No *[E: `clear_slider`]* |
| Press the HT button again | Not by itself. PC program 5.26 then sends HT ON, not a second HT OFF *[D: Jsm5000 46CD17–46CD4D]* |
| A second HT OFF message | **Yes** *[E: `off_twice`]* But with FIS V1.32 the PC sends HT OFF only once *[D, E: [PC link](../../../Communication/pc-to-hardware/3-running.md#when-the-pc-switches-ht)]* |

**Before opening the gun, if you suspect it, switch the machine off.** Without HT READY, HT ON does not work, so it cannot clear the fault. Switching off is safe even if the filament has power after all. In air, a hot filament burns out at once. *[I]*

**A table with symptom, next measurement, expected value and suspected part** is on the [V1.21 page](../HT-V1.21/3-troubleshooting.md#quick-finder). It fits this version too, except for the collector voltage.

**How to switch HT off if the button does nothing, and a test of the HT READY line without HT:** [V1.21 page](../HT-V1.21/README.md#how-to-switch-ht-off-and-what-protects-you-if-that-fails). It applies here too.

## First look

1. **BJ LEDs LD1, LD4, LD5, LD6, LD7** should all be on. One dark means a missing supply. [Which fuse and rectifier belong to it](#one-supply-led-is-dark).
2. **BJ LD2 (HT READY).** Dark means the loop is open. On the FH board, LD2 shows only relay RY1 and PL1 the gauge contact PC1. **Both must be lit before you rule out the vacuum side.** Then suspect the cable, BJ1, BJ2, BJ4, the +15 V on BH, or an optocoupler. *[S: 14, 16, 45]* See [the EVAC documents](../../FH-vacuum/README.md).
3. **BJ LD3 (filament monitor)** should light soon after HT ON and go out after HT OFF.
4. **Listen to the bus** if you can. It names most faults. See [messages](#what-the-messages-mean).

## One supply LED is dark

**On another JSM-5600LV the gun gave no current twice, because a bridge rectifier in the power supply had failed.** The paper does not name the board or the part. *[[report](../../../Research/owners-and-repairs.md#six-faults-of-a-jsm-5600lv-in-14-years)]* On ours, each HT supply has its own fuse and rectifier on the [AC board](../../AA-power-supply/3-regulators.md#ac-rgltr-1-sheet-7), and its LED on BJ after the regulator: *[S: 7, 17]*

| Dark on BJ | Supply | Fuse on AC | Rectifier on AC | Regulator | What is missing *[I]* |
|---|---|---|---|---|---|
| LD1 | +39 V | F12, 2 A | D19, RS604 | U1, plug BJ5 | Filament heating |
| LD4 | +30 V | F9, 2 A | D16, RS604 | U4, plug BJ6 | Accelerating voltage, detector voltage and filament |
| LD5 | +15 V | F11, 2 A | D18, SB204 | U2, plug BJ8 | All relays, so HT and filament |
| LD6 | −15 V | F10, 0.8 A | D17, SB204 | U3, plug BJ9 | The filament and kV commands. **The HT relay may stay on** |
| All four | All of the above | F8 in the main supply feeds them all | - | - | HT, and some supplies of other boards |

LD7 is the +5 V for the processor. It comes from PS3, not from the AC board.

**To find the part,** with the mains plug out: check the fuse first, then the rectifier. **The capacitors stay charged for minutes,** so measure them before touching anything. If a new fuse blows too, suspect a shorted rectifier or capacitor. *[I]*

**A lit LED does not prove a good rectifier.** With one of its four diodes open, the supply is weak but the LED can still light. A lit LD1 does not rule out [too much voltage](../HT-V1.21/README.md#measure-39-v-before-the-first-ht-on) either. *[I]*

## By symptom

### HT ON does nothing

| Check | Meaning |
|---|---|
| LD2 dark | No HT READY. The board ignores HT ON and sends no answer. *[F: 1DBC; E: `not_ready`]* |
| LD2 on, no 4004 on the bus | The board did not get the command, or the processor is not running. Check +5 V, BJ12/BJ13 and the reset line on BJ15 |
| LD2 on, 4004 sent, but no HT | The firmware did its part. The fault is after it: BJ2, BJ4, the BH board or the tank. **This is where high voltage work starts, so stop unless you are equipped for it** |

### HT drops out by itself

The board switches HT off only for a 4000 message or a loss of HT READY. *[F: callers of 1DA2]* It also goes off if the processor resets.

| On the bus | Cause |
|---|---|
| 4002, 6100, **4002** | HT READY was lost, perhaps for only milliseconds. Suspect the vacuum, the EVAC board, or a bad contact at BJ1 or FH2 |
| 4002, 6100 | The PC or EOS board sent 4000 |
| Nothing, then the board logs in to the bus again | Processor reset. Suspect +5 V or the reset lines |

*[E: `ready_lost`, `on`; last row is I]*

A bad contact can be too short to see on LD2. Firmware does not filter it.

### "FILAMENT BURNT OUT" or 61FF

**61FF means: filament DAC at 128 or more, and no filament current for 1.5 s.** *[F: 31E6]* The PC contains this text, and version 5.26 shows it for this message without switching HT off. *[D: Jsm5000 4B7482]*

1. HT is still on. **Switch it off.**
2. Most likely the filament is broken. Replace it as in the manual, chapter 4, after the Wehnelt has cooled. Measure the filament only after it has been taken out of the gun: a good one reads about 1 Ω or less *[I]*. **Measured while still connected, a broken filament reads about 164 Ω, not open,** because R201 and R202 (82 Ω each) in the tank lie across its contacts. With the meter leads one way round it can read differently, through the rectifier diodes. *[S: 11; C; I]*
3. If the filament is good, the detector supply may be dead, because it drives the filament too. *[S: 11, 14; I]* Otherwise suspect the contact at the gun, the HT cable, or the monitor circuit (TR12 and PC7 on BH, LD3 on BJ). All but LD3 need high voltage precautions.

A filament that breaks at a low setting (DAC below 128) gives only 6100. It is reported as open only once the setting is raised or a filament test is run.

### "FILAMENT ABNORMAL" or load current too high

The limit is 150 µA. *[M]* The board does not switch off. PC program 5.26 does, and shows this text, but not during automatic gun control. **Program 4.04 shows the text and switches HT off only when someone presses OK.** *[E: 4.04 on the simulated microscope]* *[D: SEMMGR32 4064F0, Jsm5000 4B7475]* Check that HT is off.

Causes in the manual: whisker on the filament, filament off centre, dirty Wehnelt, or a Wehnelt that was just cleaned. *[M: 3-117]* Other possible causes: *[I]*

- Bias resistor or motor not at its position. On BJ, TP5 should move with TP6, and TP2 with TP3. [They are not equal](../HT-V1.21/5-expected-voltages.md#at-a-glance).
- Bias tables back at their defaults after a reset, or LaB6 values in use with a tungsten filament.
- Leakage or discharge in the gun or cable. This also makes the value jump. **Two other JSM-5600LVs had a bad high voltage cable.** [Source](../../../Research/high-voltage.md#two-jsm-5600lv-with-a-bad-high-voltage-cable)

### Load current reads zero, but there is an image

Compare TP7 on BJ with the display. If TP7 moves and the display does not, suspect U14 or P2.5. If TP7 does not move, the fault is before BJ. *[I]*

### Filament setting is ignored

A filament test, the first step of gun alignment, did not finish. If HT went off while the filament was heating up, switch HT on and wait about 5 seconds. *[E: `test_cut`]*

**It never ends** if HT went off while the filament was going back to its setting, or if the test was started while the filament was still going down from 128 or more to less. Meanwhile a broken filament is not reported either. A new filament test or a board reset clears it. *[F: 3244, 32F6–330E, 31F8; E: `test_stuck2`, `test_lowered`]* [Steps](../HT-V1.21/3-troubleshooting.md#filament-setting-is-ignored)

### Bus suddenly slow or full of strange long messages, HT still on

Possible after moving the filament slider: two reports mixed in the send queue. HT OFF normally still works. **If it does not, turn the key switch to START:** in this version the queue can, very rarely, [stop the whole bus](../HT-V1.21/4-firmware.md#can-the-send-queue-get-stuck-for-good), mostly after a "filament open" report. Otherwise switch HT off, wait 3 s, then turn the key switch to START and restart the PC software. *[E: `--queue`; rare, about 1 in 7000 filament settings while the load current changes, C]* [Details](../HT-V1.21/4-firmware.md#garbled-messages-from-two-reports-at-once)

### Wrong kV or unstable image after a kV change

First choose the kV again and wait 3 s. [Two quick kV choices](2-operation.md#changing-the-kv-messages-00xx-then-6000) can leave the old voltage.

1. Wait 2 s. The bias changes last.
2. Compare TP1 on BJ with the [table](1-hardware.md#dacs). If it is right, the firmware and DAC are right. The fault is after them, on the high voltage side.
3. Wrong only at 3 kV and below: range relay RY5 or P9.3. Wrong only below 1 kV: RY1, RY2 or P9.2. *[I]*
4. S1 on BH must be in AUTO. *[S: 14]*

### No secondary electron image, HT works

DET-ON comes 0.12 s after HT ON and PMT-ON at once. Check the signal selection first: a 4F81 message or LV mode selects BEI. The board changes to BEI only at the next 4Fxx message after LV mode is announced. *[F: 2AEA, 2FB0; E: `signals`]*

### Bias goes back to old values

Normal after a reset. The tables are in RAM and the PC must reload them. If "Set" has no effect, check that the kV is one of the [points where storing works](2-operation.md#bias).

### HT OFF on the PC does nothing

The bus may be dead, for example after a [hang of the lens board EOS](../../CD-electron-optics/EOS-V1.23/3-troubleshooting.md). This board then keeps HT on. **Key switch to START for 1 to 2 s, then close the PC program if it does not close itself.** V1.18 reacts exactly as V1.21, see [the steps and the test](../HT-V1.21/3-troubleshooting.md#ht-off-on-the-pc-does-nothing). *[E: `ht_deadbus.py`, `ht_deadbus_all.py`]*

### PC froze while HT was on

**HT stays on, and restarting the PC or FIS does not switch it off.** *[E: `bus_dead`; S: 15]* Turning the key switch to START does, because it opens HT READY and [resets this board](../HT-V1.21/1-hardware.md#what-can-reset-this-board). Close the PC program after it, if it does not close itself. It resets the other boards and the vacuum system too. Venting from the EVAC board removes HT READY and so HT. The filament goes out too, as long as this board still runs. Otherwise use the machine's main switch.

**A PC that starts again with HT on sets the kV of its last normal exit.** In a test with V1.21 and PC software 5.26, HT jumped from 20 to 30 kV. *[E: [whole microscope](../../../Communication/virtual-microscope/README.md)]*

### PC shows the wrong HT state

- **HT board restarted alone:** the PC still shows HT on, though it is off, and the next HT ON gives 30 kV. Restart the PC software first.
- **FIS restarted alone:** the PC shows HT off, though it may be on. Start the PC software again (its main window closes with "Disconnected!!"), then press HT ON, wait 3 s, and press HT OFF. [Details](../HT-V1.21/3-troubleshooting.md#pc-shows-ht-off-but-ht-may-be-on)

*[E: whole microscope with V1.21. This version reports HT the same way (`on_twice`), but its PC software and FIS version were not tested together]*

## What the messages mean

| Message from HT | Meaning |
|---|---|
| 4004, 4002 | HT on, HT off |
| 80xx | kV setting xx now active ([table](4-firmware.md#kv-codes)) |
| 81xx | Filament setting xx reached |
| 6101, 6100 | Filament current present, absent |
| **61FF** | **Filament open** |
| 4101 | Filament test passed |
| 62xx | Load current, xx × 0.78 µA |
| 82xx, 83xx | Bias coarse, fine |

How to read the bus is described in the [EVAC documents](../../FH-vacuum/EVAC-V2.01/3-troubleshooting.md#reading-the-exact-fault-code). The bus is low voltage, but tap it at the EOS or EVAC board, not at BJ.

## Failure modes

| Failure | Result | Seen as |
|---|---|---|
| HT READY contact open | HT off in hardware and firmware | LD2 dark, 4002 twice |
| HT READY input P8.0 stuck low | Firmware misses the loss and believes HT is on. Hardware still removes HT, and with it the filament *[I]*. HT comes back by itself with HT READY | LD2 dark, LD3 dark, no 4002 |
| P8.0 stuck high | HT ON is ignored | LD2 on, no 4004 |
| Filament monitor stuck "current" | A broken filament is never reported | LD3 on with HT off |
| Filament monitor stuck "no current" | False 61FF at setting 128 and above | LD3 dark with an image |
| Detector supply dead (RY8, TR10, TR6, T2) | No detector voltage **and no filament**. 61FF from DAC 128 *[S: 11, 14; I]* | LD3 dark, TP4 right |
| RS485 lost | HT stays as it is | No answers |
| Processor hangs | HT and filament stay as they are. No watchdog is used. Losing HT READY removes HT, and with it the filament *[I]* | No answers |
| Bias motor or position sensor | Wrong bias, never reported | TP5 does not move with TP6, or TP2 with TP3 |
| ADC U14 | Wrong load current, so the PC limit may not work | TP7 and display differ |

The effects follow from the code and the schematic. Only those marked E above were run in the emulator. *[F, S, I]*
