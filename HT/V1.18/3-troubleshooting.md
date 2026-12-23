# Troubleshooting

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> ## ⚠ Lethal voltages
>
> - **Only the BJ board, its LEDs and the RS485 bus are used here.** Do not measure on the oil tank, its cables, the gun or the HT DRIVE board (BH). See [dangerous points](1-hardware.md#dangerous-points-do-not-touch-do-not-probe).
> - Connect meter leads to BJ with the machine isolated from the mains, then stand clear and power up. Do not reach in while it is on.
> - Before any cable is unplugged: HT OFF, mains isolated, and stored charge removed with proper high voltage equipment. HT OFF alone is not enough.
> - Do not bridge BJ1 to fake HT READY. It is the interlock that keeps HT off when the vacuum is bad.
> - After a filament burns out, the Wehnelt stays hot for about an hour. *[M: 2.2.1]*

## First look

1. **BJ LEDs LD1, LD4, LD5, LD6, LD7** should all be on. One dark means a missing supply.
2. **BJ LD2 (HT READY).** Dark means the problem is in the vacuum system or the wire to BJ1, not here. See [the EVAC documents](../../EVAC/README.md).
3. **BJ LD3 (filament monitor)** should light soon after HT ON.
4. **Listen to the bus** if you can. It names most faults. See [messages](#what-the-messages-mean).

## By symptom

### HT ON does nothing

| Check | Meaning |
|---|---|
| LD2 dark | No HT READY. The board ignores HT ON and sends no answer. *[F: 1DBC; E: `not_ready`]* |
| LD2 on, no 4004 on the bus | The board did not get the command, or the processor is not running. Check +5 V, BJ12/BJ13 and the reset lines on BJ14/BJ15 |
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

**61FF means: filament DAC at 128 or more, and no filament current for 1.5 s.** *[F: 31E6]* The PC contains this text, and I assume it is shown for 61FF. *[D, I]*

1. HT is still on. **Switch it off.**
2. Most likely the filament is broken. Replace it as in the manual, chapter 4, after the Wehnelt has cooled.
3. If the filament is good, suspect the contact at the gun, the HT cable, or the monitor circuit (TR12 and PC7 on BH, LD3 on BJ). All but LD3 need high voltage precautions.

A filament that breaks at a low setting (DAC below 128) gives only 6100. It is reported as open only once the setting is raised or a filament test is run.

### "FILAMENT ABNORMAL" or load current too high

The manual gives 150 µA as the limit. *[M]* I assume this text belongs to it. *[I]* The board does not switch off, so **switch HT off yourself.**

Causes in the manual: whisker on the filament, filament off centre, dirty Wehnelt, or a Wehnelt that was just cleaned. *[M: 3-117]* Other possible causes: *[I]*

- Bias resistor or motor not at its position. On BJ, TP5 should follow TP6, and TP2 should follow TP3.
- Bias tables back at their defaults after a reset, or LaB6 values in use with a tungsten filament.
- Leakage or discharge in the gun or cable. This also makes the value jump.

### Load current reads zero, but there is an image

Compare TP7 on BJ with the display. If TP7 moves and the display does not, suspect U14 or P2.5. If TP7 does not move, the fault is before BJ. *[I]*

### Filament starts at maximum

**A firmware fault.** If HT goes off while the filament setting is being lowered, one leftover step turns 0 into 255. The next HT ON starts at 255 and ramps down at 10 ms per count. *[F: 1E38, 2DFC–2E20; E: `off_in_ramp`]*

The filament is being lowered in these cases:

- the filament setting was just reduced (10 ms per count)
- the kV was just reduced (up to about 0.3 s)
- the end of a filament test or automatic gun control (up to 1.6 s)

It also happens if HT READY is lost at such a moment. *[E: `lost_in_ramp`]*

**To avoid it:** wait about 3 seconds after lowering the filament, and after automatic gun control has finished, before switching HT off.

**To clear it:** a second HT OFF message (4000) sets the DAC to 0, if the PC sends one while HT is already off. *[E: `off_twice`]* A reset of the board does too. *[F: 1B7C]*

**To see it:** with HT off, TP4 on BJ should be about 0 V. About 6.6 V means the fault is present. *[C]*

### Filament setting is ignored

HT was switched off during a filament test. Switch HT on and wait about 5 seconds for the test to finish. *[E: `test_cut`]* A board reset also clears it.

### Wrong kV or unstable image after a kV change

1. Wait 2 s. The bias changes last.
2. Compare TP1 on BJ with the [table](1-hardware.md#dacs). If it is right, the firmware and DAC are right. The fault is after them, on the high voltage side.
3. Wrong only at 3 kV and below: range relay RY5 or P9.3. Wrong only below 1 kV: RY1, RY2 or P9.2. *[I]*
4. S1 on BH must be in AUTO. *[S: 13]*

### No secondary electron image, HT works

DET-ON comes 0.12 s after HT ON and PMT-ON at once. Check the signal selection first: a 4F81 message or LV mode selects BEI. The board changes to BEI only at the next 4Fxx message after LV mode is announced. *[F: 2AEA, 2FB0; E: `signals`]*

### Bias goes back to old values

Normal after a reset. The tables are in RAM and the PC must reload them. If "Set" has no effect, check that the kV is one of the [points where storing works](2-operation.md#bias).

### PC froze while HT was on

**HT stays on.** *[E: `bus_dead`]* Venting from the EVAC board removes HT READY and so HT. Otherwise use the machine's main switch.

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

How to read the bus is described in the [EVAC documents](../../EVAC/V2.01/3-troubleshooting.md#reading-the-exact-fault-code). The bus is low voltage, but tap it at the EOS or EVAC board, not at BJ.

## Failure modes

| Failure | Result | Seen as |
|---|---|---|
| HT READY contact open | HT off in hardware and firmware | LD2 dark, 4002 twice |
| HT READY input P8.0 stuck low | Firmware misses the loss and believes HT is on. Hardware still removes HT | LD2 dark, no 4002 |
| P8.0 stuck high | HT ON is ignored | LD2 on, no 4004 |
| Filament monitor stuck "current" | A broken filament is never reported | LD3 on with HT off |
| Filament monitor stuck "no current" | False 61FF at setting 128 and above | LD3 dark with an image |
| RS485 lost | HT stays as it is | No answers |
| Processor hangs | HT stays as it is. No watchdog is used | No answers. HT READY still works |
| Bias motor or position sensor | Wrong bias, never reported | TP5/TP6 or TP2/TP3 differ |
| ADC U14 | Wrong load current, so the PC limit may not work | TP7 and display differ |

The effects follow from the code and the schematic. Only those marked E above were run in the emulator. *[F, S, I]*
