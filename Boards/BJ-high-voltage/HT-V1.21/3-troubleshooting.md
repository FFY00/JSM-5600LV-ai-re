# Troubleshooting

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> ## ⚠ Lethal voltages
>
> - **Only the BJ board, its LEDs and the RS485 bus are used here.** Do not measure on the oil tank, its cables, the gun or the HT DRIVE board (BH).
> - Connect meter leads to BJ with the machine isolated from the mains, then stand clear and power up. Do not reach in while it is on.
> - Before unplugging any cable: HT OFF, mains isolated, and stored charge removed with proper high voltage equipment.
> - Do not bridge BJ1 to fake HT READY. It keeps HT off when the vacuum is bad.
> - After a filament burns out, the Wehnelt stays hot for about an hour. *[M]*

## Filament stays at maximum after HT OFF

**A firmware fault, also present in V1.18.** The filament moves in small timed steps. HT OFF sets the output to 0 but forgets to cancel the next step. If the filament was going down, that step calculates 0 − 1, which becomes 255, the maximum. Nothing corrects it, and with HT off [no hardware switches the filament off](1-hardware.md#what-ht-ready-and-ht-on-switch-off-and-what-they-do-not). *[F: 1DFA, 2E3C–2E62; E: `fil_stuck`; hardware part is I]*

**When it can happen.** HT goes off for any reason, including a vacuum trip or VENT, during one of these:

| Situation | The filament is going down for |
|---|---|
| Filament slider just moved down | up to 2.6 s (10 ms per count) |
| kV just lowered | about 0.2 s, starting 1.5 s after the change |
| End of a filament test or automatic gun function | up to 1.6 s |

*[F: 2B6C, 33F8; E: `off_in_ramp`, `fault_kv`, `fault_evac`, `lost_in_ramp`]* The filament exchange and gun alignment procedures in the manual turn the slider down, so moving it to the left end and pressing HT OFF at once is a likely way to meet it.

**To avoid it:** wait **3 seconds** after any of these before HT OFF or VENT. *[E: `fil_wait`]* Wait as well before closing the PC program with HT on, or switching on the chamber scope. Both send HT OFF. *[D: Jsm5000 476425, SEM32 100201F0]*

**To notice it:**

- LD3 "FIL MONI" on BJ stays lit with HT off. Look only if it can be seen without removing a protective cover. *[S, I]*
- At the next HT ON, the filament starts too hot and settles over about 2 s. *[E: `clear_on_off`]*
- The PC program shows nothing. The board even reports 6100, "no filament current". *[E]*

**To clear it:**

| Action | Works? |
|---|---|
| HT ON, wait 4 s, HT OFF, without touching the filament or kV | **Yes**, if the vacuum is ready *[E: `clear_on_off`]* |
| Switch the machine off, or turn the key switch to START | **Yes** *[F: 1B8E–1B94; S: 6, 15]* START also [resets the other boards and the vacuum system](2-operation.md#when-the-pc-or-the-bus-goes-silent) |
| Restart the PC, or press RESET (S3) on the EVAC board | No. Neither [resets this board](1-hardware.md#what-can-reset-this-board) *[S: 15, 44]* |
| Move the filament slider or change the kV with HT off | No *[E: `clear_slider`]* |
| Press the HT button again | Not by itself. It sends HT ON, not a second HT OFF *[D]* |
| A second HT OFF message, 1 s after the first | **Yes**, in 100 of 100 tries *[E: `off_repeat`, `--sweep`]* But the PC does not send it: it repeats HT OFF only if no report comes within 1 s, and this board reports at once *[D; E]* |

**Before opening the gun, if you suspect it:** if HT READY is already gone, HT ON does not work. Switch the machine off so that the filament goes out. A filament at full heat in air will probably burn out at once. *[I]*

## First look

1. **LD1, LD4, LD5, LD6, LD7 on BJ** should all be on. One dark means a missing supply.
2. **LD2 (HT READY).** Dark means the problem is in the vacuum system or the wire to BJ1. See [the EVAC documents](../../FH-vacuum/README.md).
3. **LD3 (filament)** should light soon after HT ON and go out after HT OFF.

## By symptom

### HT ON does nothing

| Check | Meaning |
|---|---|
| LD2 dark | No HT READY. The board ignores HT ON and sends no answer *[F: 1D90; E: `not_ready`]* |
| LD2 on, no 4004 on the bus | The command did not arrive or the processor is not running. Check +5 V, BJ12/BJ13 and the reset line on BJ14/BJ15 |
| LD2 on, 4004 sent, but no HT | The firmware did its part. The fault is on the BH board or in the tank. **Stop here unless you are equipped for high voltage work** |

### HT drops out by itself

| On the bus | Cause |
|---|---|
| 4002, 6100, **4002** | HT READY was lost, perhaps for milliseconds. Suspect the vacuum, the EVAC board, or a bad contact at BJ1 or FH2 |
| 4000 to HT, then 4002, 6100 | The PC switched it off. With "FILAMENT ABNORMAL." the load current was above 150 µA |
| Nothing, then HT logs in to the bus again | Processor reset. Suspect +5 V or the reset lines *[I]* **The board is now at 30 kV.** [Restart the PC software before HT ON](2-operation.md#if-only-this-board-restarts) |

*[E: `ready_lost`, `on`; D]*

### "FILAMENT ABNORMAL."

The load current was above 150 µA and the PC switched HT off. *[D]* Causes in the manual include a filament that is off centre or has a whisker, and a dirty or freshly cleaned Wehnelt. *[M: 198]* Also possible: *[I]*

- Wrong bias. On BJ, TP5 should follow TP6, and TP2 should follow TP3.
- Bias tables back at their built-in values after a reset.
- Leakage or discharge in the gun or cable, which also makes the value jump.

### "FILAMENT BURNT OUT."

The board sent 61FF. **HT is still on, so switch it off yourself.** *[E: `open_fil`; D: SEMMGR32 401BEF–401C0A, Jsm5000 4B7482, 5D0A5A, 5D3F9A]*

1. Most likely the filament is broken. Replace it as in the manual, after the Wehnelt has cooled.
2. If the filament is good, suspect its contacts, the HT cable or the monitor circuit. All of these need high voltage precautions.

A filament that breaks at a low setting (output below 128) gives only 6100 and no message on screen. *[F: 3286; the screen part is I]*

### Filament setting is ignored

HT went off during a filament test. Switch HT on and wait about 5 s for the test to finish. A reset also clears it. *[E: `test_cut`]*

### Poor secondary electron image at 8 kV and below

V1.18 lowers the collector voltage there by itself. **V1.21 does not.** Check the collector setting in the PC program. If the EOS board or PC software is older than this firmware, it may not send 69xx at all. *[F: 2B0C; E: `collector`; the effect on the image is I]* On the 1998 drawing, [the low setting seems to have no effect](1-hardware.md#collector-voltage), so this may not matter on every board.

### No secondary electron image, HT works

Check the signal selection. 4F81 or LV mode selects BEI. After LV mode is announced, the board changes to BEI only at the next 4Fxx message. *[F: 2AAC; E: `signals`]*

### Bias goes back to old values, or "Set" has no effect

The tables are in RAM and return to built-in values at every reset. The PC has to load them again. Storing works only at [certain kV values](2-operation.md#bias).

### PC froze while HT was on

**HT and the filament stay on for as long as the machine has power, and nothing watches the load current.** *[E: `pc_silent`, `silent_overload`]* Do not leave it like that. If the PC program does not come back quickly, use the machine's main switch. [Details](2-operation.md#when-the-pc-or-the-bus-goes-silent). Venting also removes HT, but wait 3 s after any filament or kV change.

**If you restart the PC software while HT is still on,** it sends its stored filament setting near the end of its start, which can lower the filament. Wait about 10 s after the main window opens before pressing HT OFF, or it can cause the [filament fault](#filament-stays-at-maximum-after-ht-off). *[D: [start of the PC software](../../../Communication/pc-to-hardware/3-running.md#start-up-of-pc-software-526); the 10 s is an estimate]*

## Failure modes

| Failure | Result | Seen as |
|---|---|---|
| HT READY contact open | HT off in hardware and firmware | LD2 dark, 4002 twice |
| P8.0 stuck low | Firmware misses the loss, so the filament stays heated. Hardware still removes HT | LD2 dark, LD3 lit, no 4002 |
| P8.0 stuck high | HT ON is ignored | LD2 on, no 4004 |
| Filament monitor stuck "current" | A broken filament is never reported | LD3 lit with HT off, TP4 at 0 V |
| Filament latch wrong or stuck | Filament heated or cold whatever is set | TP4 does not follow the setting |
| Filament monitor stuck "no current" | False 61FF at 128 and above | LD3 dark with an image |
| RS485 lost | HT stays as it is. No overcurrent protection | No answers |
| Processor hangs | HT and filament stay as they are. No watchdog is used. HT READY removes HT but not the filament | No answers |
| Bias motor or position sensor | Wrong bias, never reported | TP5/TP6 or TP2/TP3 differ |
| ADC U14 | Wrong load current, so the PC limit may not work | TP7 and display differ |

These follow from the code and the schematic. Only those with an E mark above were run. *[F, S, I]*
