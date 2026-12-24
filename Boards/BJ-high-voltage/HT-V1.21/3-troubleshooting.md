# Troubleshooting

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **⚠ First fit the missing ground wires** and check W184 and W185, with the mains plug out. [What to do](README.md#-do-not-switch-this-machine-on-yet-ground-wires-are-missing)

> ## ⚠ Lethal voltages
>
> - **Only the BJ board, its LEDs and the RS485 bus are used here.** Do not measure on the oil tank, its cables, the gun or the HT DRIVE board (BH).
> - Connect meter leads to BJ with the machine isolated from the mains, then stand clear and power up. Do not reach in while it is on.
> - Before unplugging any cable: HT OFF, mains isolated, and stored charge removed with proper high voltage equipment.
> - Do not bridge BJ1 to fake HT READY. It keeps HT off when the vacuum is bad.
> - After a filament burns out, the Wehnelt stays hot for about an hour. *[M]*

<a id="filament-stays-at-maximum-after-ht-off"></a>

## Filament command stays at maximum after HT OFF

**A firmware fault, also present in V1.18.** The filament moves in small timed steps. HT OFF sets the output to 0 but forgets to cancel the next step. If the filament was going down, that step calculates 0 − 1, which becomes 255, the maximum. Nothing corrects it while HT is off. *[F: 1DFA, 2E3C–2E62; E: `fil_stuck`]*

**What it does:** with HT off, the filament should get no power in spite of this, because [its supply needs the detector supply](1-hardware.md#what-ht-ready-and-ht-on-switch-off-and-what-they-do-not). *[S: 11, 14; I]* **At the next HT ON it gets full power at once** and then falls to its setting by 1 count per 10 ms: about 0.5 s from 255 to 200, 2.5 s to 0. *[F: 2B6C; E: `clear_on_off`]* A cold or new filament suffers most. *[I]* The PC can send that HT ON by itself after a pump-down.

**Not checked on a machine. Until someone has, treat the filament as hot after HT OFF.**

**When it can happen.** HT goes off for any reason, including a vacuum trip or VENT, during one of these:

| Situation | The filament is going down for |
|---|---|
| Filament slider just moved down | up to 2.6 s (10 ms per count) |
| kV just lowered | about 0.2 s, starting 1.5 s after the change |
| End of a filament test or automatic gun function | up to 1.6 s |

*[F: 2B6C, 33F8; E: `off_in_ramp`, `fault_kv`, `fault_evac`, `lost_in_ramp`]* The filament exchange and gun alignment procedures in the manual turn the slider down, so moving it to the left end and pressing HT OFF at once is a likely way to meet it.

**To avoid it:** wait **3 seconds** after any of these before HT OFF or VENT. *[E: `fil_wait`]* Wait as well before closing the PC program with HT on, or switching on the chamber scope. Both send HT OFF. *[D: Jsm5000 476425, SEM32 100201F0]*

**To notice it:**

- **TP4 on BJ shows −6.63 V instead of 0 V** with HT off. This is the only sure sign. *[S: 16; C]*
- LD3 "FIL MONI" on BJ should be dark all the same. If it is lit, the filament is hot: switch the machine off, and please report it. Look only if it can be seen without removing a protective cover. *[S: 11, 14; I]*
- At the next HT ON, the filament starts too hot and settles over about 2 s. *[E: `clear_on_off`]*
- The PC program shows nothing. The board even reports 6100, "no filament current". *[E]*

**To clear it:**

| Action | Works? |
|---|---|
| HT ON, wait 4 s, HT OFF, without touching the filament or kV | **Yes**, if the vacuum is ready, but this HT ON gives the filament the full power once *[E: `clear_on_off`]* |
| Switch the machine off, or turn the key switch to START | **Yes** *[F: 1B8E–1B94; S: 6, 15]* START also [resets the other boards and the vacuum system](2-operation.md#when-the-pc-or-the-bus-goes-silent) |
| Restart the PC, or press RESET (S3) on the EVAC board | No. Neither [resets this board](1-hardware.md#what-can-reset-this-board). S3 does open HT READY, so it switches HT off, but the filament command stays at maximum *[S: 15, 44; E: `fault_evac`]* |
| Move the filament slider or change the kV with HT off | No *[E: `clear_slider`]* |
| Press the HT button again | Not by itself. It sends HT ON, not a second HT OFF *[D]* |
| A second HT OFF message, 1 s after the first | **Yes**, in 100 of 100 tries *[E: `off_repeat`, `--sweep`]* But the PC does not send it: it repeats HT OFF only if no report comes within 1 s, and this board reports at once *[D; E]* |

**Before opening the gun, if you suspect it:** if HT READY is already gone, HT ON does not work. Switch the machine off. This clears the fault, and it is safe even if the filament has power after all. In air, a hot filament burns out at once. *[I]*

## Quick finder

Voltages are against ground on BJ, for the settings shown on the PC. Full tables: [expected voltages](5-expected-voltages.md). *[I] for the suspected parts, unless the section says more.*

| Symptom | Likely cause | Measure or check next | Expected | If not, suspect |
|---|---|---|---|---|
| HT ON does nothing | No HT READY | LD2 on BJ, then LD2 and PL1 on FH | All on | One dark on FH: [vacuum](../../FH-vacuum/README.md). Both on, BJ dark: cable, FH2, BJ1, BJ2, BJ4, +15 V on BH, optocoupler |
| | Command not received | 4004 on the bus | Within 0.1 s | +5 V, BJ12/BJ13, reset line, U21, U27 |
| HT on, no beam, load current 0 | Filament cold or broken | LD3, then TP4 | On, −0.026 V × output | TP4 right and LD3 dark: filament, its contacts, BH, **or the detector supply, next row**. TP4 wrong: U17, U11, U4, U5 |
| **No secondary electron image and no filament current together,** perhaps with "FILAMENT BURNT OUT." | One fault in the detector supply, which also drives the filament *[S: 11, 14; I]* | LD4 (+30 V), then LD3 | LD4 on, LD3 on | U2, RY8, TR10, TR6 or T2 on BH, the chassis and in the tank. **High voltage work.** If kV works, U2 is good |
| Beam at one kV range only | Range relay | TP1 | As in the table, the same at 3 and 30 kV | TP1 right: P9.3, RY5 on BH. TP1 wrong: U16, U10, U9 |
| Wrong only at 0.9 kV and below | Series/parallel relays | TP1 at 0.9 kV | 3.01 V | TP1 right: P9.2, RY1, RY2 on BH |
| **PC shows one kV, picture looks like another** | [Two quick kV choices](2-operation.md#changing-the-kv-messages-00xx-then-6000), or [a rare collision](4-firmware.md#collision-in-the-output-routine) | Choose the kV again, wait 3 s, TP1 | As in the table | TP1 still wrong: U16, U10 |
| PC shows a wrong kV or load current for a moment, while the filament slider moves | [Two reports mixed](4-firmware.md#garbled-messages-from-two-reports-at-once), rare | Set the kV again, TP1 | As in the table | Often: check the RS485 wiring, U27 |
| Every kV wrong by the same factor | Reference | TP1 at 30 kV, TP4 with a known setting | 9.96 V, table | Both off: U9 (REF01). Only TP1: U10, U5 |
| Dark or unstable picture, short filament life | Bias | TP6, TP3 | [Values of this machine](5-expected-voltages.md#bias) | Built-in values: the PC table did not arrive. Otherwise U18, U19, U12, U13, D19 |
| | Bias motor | TP5, TP2 after a kV change | Move, then stand still | U1, U3, motor or position resistor in the tank |
| Load current wrong | Measuring circuit | TP7 with HT off | About 0.4 V | 0 V: U2, −15 V, R22 |
| | Converter | TP7 with HT on | 0.38 V + 0.050 V per µA shown | U14, P2.5 |
| **PC shows HT on after a loss of HT or a dip in the supply** | [This board restarted](2-operation.md#if-only-this-board-restarts). HT is off, and the next HT ON gives 30 kV | LD7 (+5 V) | On | Restart the PC software before HT ON. Often: +5 V, BJ10 |
| **HT OFF on the PC does nothing** | Dead bus, for example [EOS hangs](#ht-off-on-the-pc-does-nothing), or vacuum not shown as ready | **Get HT off first: key to START.** Then the bus | Turns of all boards | EOS, then the other boards |
| **PC shows HT off, picture or load current still there** | [FIS alone restarted](#pc-shows-ht-off-but-ht-may-be-on) | Start the PC software again, HT ON, 3 s, HT OFF | 4004, then 4002 on the bus | Supply of the FIS board |
| New filaments burn at once, often after a PC change | Stored filament setting too high | Gun window with HT off | Slider at the left end | [Settings of the PC](../../../Software/5.26/15-first-ht-on.md) |
| "FILAMENT ABNORMAL." | Emission above 150 µA | TP7, TP6, TP3 | Below 7.9 V, bias as above | Wehnelt, centring, leakage |
| **Filament slider has no effect** | [Stuck filament test](#filament-setting-is-ignored) | 81xx on the bus after moving it | Within 0.1 s | None: reset. No part is broken |
| No picture, no message, load current 0 at low kV | [Broken filament not reported](#a-broken-filament-is-not-reported) | LD3 | On | Filament |
| LD3 lit with HT off | [Filament fault](#filament-stays-at-maximum-after-ht-off) | TP4 | 0 V | −6.63 V: the firmware fault, and the filament has power with HT off, against the drawing. 0 V: monitor circuit |

## First look

0. **Ground wires.** On this machine [three were missing](README.md#-do-not-switch-this-machine-on-yet-ground-wires-are-missing) on 2026-12-23. Do not start before they are fitted and checked.
1. **LD1, LD4, LD5, LD6, LD7 on BJ** should all be on. One dark means a missing supply. [Which fuse and rectifier belong to it](#one-supply-led-is-dark).
2. **LD2 (HT READY).** Dark means the loop is open. First look at the FH board: LD2 there shows only relay RY1, and PL1 shows the gauge contact PC1. **Both must be lit before you rule out the vacuum side.** Then suspect the cable, BJ1, BJ2, BJ4, the +15 V on BH, or an optocoupler. *[S: 14, 16, 45]* See [the EVAC documents](../../FH-vacuum/README.md).
3. **LD3 (filament)** should light soon after HT ON and go out after HT OFF.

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
| LD2 dark | No HT READY. The board ignores HT ON and sends no answer *[F: 1D90; E: `not_ready`]* |
| LD2 on, no 4004 on the bus | The command did not arrive or the processor is not running. Check +5 V, BJ12/BJ13 and the reset line on BJ15 |
| LD2 on, 4004 sent, but no HT | The firmware did its part. The fault is on the BH board or in the tank. **Stop here unless you are equipped for high voltage work** |

### HT drops out by itself

| On the bus | Cause |
|---|---|
| 4002, 6100, **4002** | HT READY was lost, perhaps for milliseconds. Suspect the vacuum, the EVAC board, or a bad contact at BJ1 or FH2 |
| 4000 to HT, then 4002, 6100 | The PC switched it off. With "FILAMENT ABNORMAL." the load current was above 150 µA |
| Nothing, then HT logs in to the bus again | Processor reset. Suspect +5 V or the reset lines *[I]* **The board is now at 30 kV.** [Restart the PC software before HT ON](2-operation.md#if-only-this-board-restarts) |

*[E: `ready_lost`, `on`; D]*

### "FILAMENT ABNORMAL."

The load current was above 150 µA. Software 5.26 has switched HT off. *[D]* **With 4.04, HT stays on until you press OK.** *[E]* Causes in the manual include a filament that is off centre or has a whisker, and a dirty or freshly cleaned Wehnelt. *[M: 198]* Also possible: *[I]*

- Wrong bias. On BJ, TP5 should move with TP6, and TP2 with TP3. [They are not equal](5-expected-voltages.md#at-a-glance).
- Bias tables back at their built-in values after a reset.
- Leakage or discharge in the gun or cable, which also makes the value jump.
  **On two other JSM-5600LVs the high voltage cable was bad,** once with a cracked end. The value jumped between 15 and 150 µA, also with new filaments. [Source](../../../Research/high-voltage.md#two-jsm-5600lv-with-a-bad-high-voltage-cable)
- A wrong bias value after a kV change made while the filament was moving, [rare](4-firmware.md#collision-in-the-output-routine). Move the bias one step and back, or choose the kV again. The same cure is in [a manual of the JSM-5800LV](../../../Research/high-voltage.md#load-current-what-is-normal).

### "FILAMENT BURNT OUT."

**If a new filament burns at once, stop.** Do not try another one. [Measure +39 V](README.md#measure-39-v-before-the-first-ht-on) first.

The board sent 61FF. **HT is still on, so switch it off yourself.** *[E: `open_fil`; D: SEMMGR32 401BEF–401C0A, Jsm5000 4B7482, 5D0A5A, 5D3F9A]*

1. Most likely the filament is broken. Replace it as in the manual, after the Wehnelt has cooled. Measure the filament only after it has been taken out of the gun: a good one reads about 1 Ω or less *[I]*. **Measured while still connected, a broken filament reads about 164 Ω, not open,** because R201 and R202 (82 Ω each) in the tank lie across its contacts. With the meter leads one way round it can read differently, through the rectifier diodes. *[S: 11; C; I]*
2. If the filament is good, the detector supply may be dead, because it drives the filament too. *[S: 11, 14; I]* Check that LD4 (+30 V) is lit.
3. Otherwise suspect the filament's contacts, the HT cable or the monitor circuit. All of these need high voltage precautions.

### A broken filament is not reported

The board reports it only if the filament **output** is 128 or more. Below 15 kV the output is less than the setting. *[F: 3286, 3562; E: `broken_128`]*

| kV | 15 and up | 10 to 14 | 8 to 9 | 7 | 5 to 6 | 4 | 2.1 to 3 | 2 and below |
|---|---|---|---|---|---|---|---|---|
| Lowest setting that gives a message | 128 | 131 | 134 | 135 | 137 | 141 | 144 | 148 |

**In February 2002 this machine worked at 3 kV with setting 128.** At that setting a broken filament gives no "FILAMENT BURNT OUT.", only a dark picture and load current near 0. *[[2002 values](../../../sem-ffy00-adjustment-2002.md); E: `broken_128`; the picture is I]*

**To check:** look at LD3, or start the gun alignment. It heats the filament to 160 first, which is enough at every kV. *[F: 33FA; E: `test_kv`, `tests`]* The board also stays silent while [a filament test is stuck](#filament-setting-is-ignored).

### Filament setting is ignored

A filament test, the first step of every gun alignment, did not finish. While it is pending the board ignores the slider **and does not report a broken filament**. *[F: 2F26, 3280]*

| What happened | Does it end by itself? |
|---|---|
| HT went off while the filament was heating up to 160 | Yes, about 5 s after the next HT ON *[E: `test_cut`]* |
| HT went off while the filament was returning to a setting that gives an output below 160, about 1 s | **No** *[E: `test_stuck2`]* |
| The slider was moved from above 128 to below, and gun alignment was started before the filament got there | **No** *[E: `test_lowered`]* |

In the last two cases the gun alignment never starts, and the PC keeps waiting for it. HT OFF and ON do not help.

1. Switch HT off and wait 3 s.
2. Close the PC software and start it again, so that it forgets the running alignment. *[I]*
3. Switch HT on and run the gun alignment once. A new test clears the old one. *[E]*
4. If that fails, turn the key switch to START, then [restart the PC software](2-operation.md#if-only-this-board-restarts). *[F: 1B52]*

**To avoid it:** wait 3 s after moving the slider before a gun alignment, and do not switch HT off during one.

### Poor secondary electron image at 8 kV and below

V1.18 lowers the collector voltage there by itself. **V1.21 does not.** Check the collector setting in the PC program. If the EOS board or PC software is older than this firmware, it may not send 69xx at all. *[F: 2B0C; E: `collector`; the effect on the image is I]* On the drawing, [the low setting seems to have no effect](1-hardware.md#collector-voltage), so this may not matter on every board.

### No secondary electron image, HT works

Check the signal selection. 4F81 or LV mode selects BEI. After LV mode is announced, the board changes to BEI only at the next 4Fxx message. *[F: 2AAC; E: `signals`]*

### Bias goes back to old values, or "Set" has no effect

The tables are in RAM and return to built-in values at every reset. The PC has to load them again. Storing works only at [certain kV values](2-operation.md#bias).

### HT cannot be switched off

Go down [this list](README.md#how-to-switch-ht-off-and-what-protects-you-if-that-fails): HT button, close the program, key switch to START, key to OFF, main breaker.

### HT OFF on the PC does nothing

**The bus may be dead while HT stays on.** The PC then gets no answer from any board, and no command arrives. One known cause is a [hang of the lens board EOS](../../CD-electron-optics/EOS-V1.34/3-troubleshooting.md#the-setting-is-accepted-but-the-hardware-does-something-else): the image was moved about 2 s after the focus wobbler was switched off. A [stuck send queue](4-firmware.md#can-the-send-queue-get-stuck-for-good) in any board does the same, but is much rarer. This board is healthy when another one hangs. It keeps HT, filament and detector voltage on without a time limit. *[E: `bus_silent`; EOS thread: `wobbler_hang`]*

**It seems to have happened on a real machine.** In 2008 the owners of a JSM-5610LV reported that focus and magnification stopped working and HT could not be switched off. They blamed changing the magnification too fast, and switched the microscope off and on. *[[paper](../../../Research/software.md#5-a-jsm-5610lv-that-freezes-with-ht-on); that it was a dead bus is our guess, I]* **Our simulation of all boards could not repeat it** with fast magnification changes: HT OFF always worked, up to 5.8 s late. The PC program was not part of that test. [Details](../../CD-electron-optics/EOS-V1.34/3-troubleshooting.md#can-fast-magnification-changes-hang-the-microscope) *[E]*

**First, is the vacuum shown as ready?** If not, the HT button does nothing even with a good bus. Closing the program normally still sends HT OFF.

**If no board answers:**

1. **Key switch to START, hold it 1 to 2 s.** [Why this works without the bus](../../../Hardware/power-on-and-interlocks.md#switching-ht-off-with-the-key)
2. **The PC program then shows "Disconnected!!" and closes itself.** *[E: 5.26 on the simulated microscope, bus thread]* If it stays open, close it.
3. If anything is unclear, or before anyone touches the machine: key to OFF, breaker off, plug out.
4. Start the PC program again before the next HT ON, because this board is back at 30 kV. **Untick "Image appears automatically"** in the windows Sample and Gun before the vacuum is ready. If it is ticked, HT comes on by itself after the pump-down.

[The same case, seen from the bus](../../../Communication/inter-board-bus/5-troubleshooting.md#ht-is-on-and-the-pc-cannot-switch-it-off)

What the two effects of START do to this board while the bus is dead, the same in V1.21 and V1.18:

| | HT READY lost, even for 5 ms | Reset |
|---|---|---|
| HT, ACC, detector and photomultiplier off | Within 0.4 ms *[E]*, and in hardware as well *[S: 14]* | 1.0 to 1.3 ms after the reset ends *[E]*. During the reset the hardware loop holds HT off *[S: 14]* |
| When HT READY comes back | Stays off | Stays off |
| What the PC hears when the bus runs again | 4002 and 6100, **or nothing at all** if the load current moved meanwhile. Its reports then fill the send queue, and 4002 is dropped | Nothing |
| kV at the next HT ON | The old one | **30 kV** |

*[E: `ht_deadbus.py`, `ht_deadbus_all.py`. The key itself was not tried on a machine]*

**So the PC can show HT on although it is off.** LD2 on BJ tells more than the PC: dark means that HT READY is open, so HT is off. Lit means only that HT is possible.

### PC shows HT off, but HT may be on

**This happens when the FIS board alone restarts while HT is on.** FIS forgets everything, and this board reports HT only when it changes. A restart of the PC does not correct the display. *[E: [whole microscope](../../../Communication/virtual-microscope/README.md), `fis_restarts`]*

1. The main window has closed with "Disconnected!!". **Start the PC software again.** HT stays on during this, and [the kV may change](#pc-froze-while-ht-was-on).
2. The button shows blue, "HT Ready", although HT is on. **Press it once.** The display changes to on. The board only answers 4004, and nothing changes at the gun.
3. Wait 3 s. If the software has just started, wait 10 s, because it also sets the filament.
4. **Press it again.** This HT OFF is real.

*[E: JEOL's 5.26 programs on the simulated microscope, FIS without power for 6 s; `on_twice`; the waiting times are for the [filament fault](#filament-stays-at-maximum-after-ht-off)]* A shorter FIS reset and software 4.04 were not tried.

**If that does not work, turn the key switch to START** and close the PC program. By the drawings START opens HT READY and resets this board, and [each of the two switches HT off](../../../Hardware/power-on-and-interlocks.md#switching-ht-off-with-the-key). *[S: 6, 14, 15, 44; E: `ht_deadbus.py`; the key itself was not tested]* The PC may still show HT on, and the board is back at 30 kV: [restart the PC software](2-operation.md#if-only-this-board-restarts) before the next HT ON.

### PC froze while HT was on

**HT and the filament stay on for as long as the machine has power, and nothing watches the load current.** *[E: `pc_silent`, `silent_overload`]* Do not leave it like that. If the PC program does not come back quickly, use the machine's main switch. [Details](2-operation.md#when-the-pc-or-the-bus-goes-silent). Venting also removes HT, but wait 3 s after any filament or kV change.

**When the PC software starts again, it sets the kV of its last normal exit, while HT is still on.** In the test HT jumped from 20 to 30 kV. *[E: [whole microscope](../../../Communication/virtual-microscope/README.md), `pc_crashes`]* If a higher kV would be a problem for the sample or the gun, use the key switch at START instead of restarting the PC.

**If you restart the PC software while HT is still on,** it sends its stored filament setting near the end of its start, which can lower the filament. Wait about 10 s after the main window opens before pressing HT OFF, or it can cause the [filament fault](#filament-stays-at-maximum-after-ht-off). *[D: [start of the PC software](../../../Communication/pc-to-hardware/3-running.md#start-up-of-pc-software-526); the 10 s is an estimate]*

## Failure modes

| Failure | Result | Seen as |
|---|---|---|
| HT READY contact open | HT off in hardware and firmware | LD2 dark, 4002 twice |
| P8.0 stuck low | Firmware misses the loss. Hardware still removes HT, and with it the filament *[I]*. HT comes back by itself with HT READY | LD2 dark, LD3 dark, no 4002 |
| +15 V lost | All relays on BH drop, and the DAC inputs go to 0. HT and filament requests off *[S: 13, 16; I]* | LD5 dark |
| −15 V lost | The DACs and TP4 need it. Filament and kV requests about 0, HT relay may stay on *[S: 16; I]* | LD6 dark |
| **+39 V too high,** regulator U1 shorted | A new filament burns at every HT ON. Has happened on another JSM-5600LV | [Measure it before HT ON](README.md#measure-39-v-before-the-first-ht-on). LD1 looks normal |
| +39 V lost | No filament heating. The rest works *[S: 14, 17; I]* | LD1 dark, LD3 dark, TP4 right |
| +30 V lost | No accelerating and detector voltage, and so no filament. 61FF is possible *[S: 11, 14, 17; I]* | LD4 dark, LD3 dark, TP1 right |
| Detector supply dead (RY8, TR10, TR6, T2) | No detector voltage **and no filament**. 61FF from output 128 *[S: 11, 14; I]* | LD3 dark, TP4 right |
| +5 V or its ground lost, ±15 V still there | HT relay, filament, kV and bias requests all go to 0. This is the safe direction. *[S: 16; I]* [Why](1-hardware.md#what-the-missing-wire-does) | LD7 dark, or TP1 and TP4 at 0 V, HT off the bus |
| P8.0 stuck high | HT ON is ignored | LD2 on, no 4004 |
| Filament monitor stuck "current" | A broken filament is never reported | LD3 lit with HT off, TP4 at 0 V |
| Filament latch wrong or stuck | Filament heated or cold whatever is set | TP4 does not follow the setting |
| Filament monitor stuck "no current" | False 61FF at output 128 and above | LD3 dark with an image |
| RS485 lost | HT stays as it is. No overcurrent protection | No answers |
| Processor hangs | HT and filament stay as they are. No watchdog is used. HT READY still removes HT, and with it the filament *[I]* | No answers |
| Bias motor or position sensor | Wrong bias, never reported | TP5 does not move with TP6, or TP2 with TP3 |
| ADC U14 | Wrong load current, so the PC limit may not work | TP7 and display differ |

These follow from the code and the schematic. Only those with an E mark above were run. *[F, S, I]*
