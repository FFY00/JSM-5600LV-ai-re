# ACU troubleshooting

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **Safety.** AT16, AT18 and AT19 carry +24 V. The vent interlock may protect an expensive detector window. Before defeating it, find out what is connected to AT16. Change S1 only with the power off. It is read only at start-up.

## VENT does nothing

Also use this when the machine **refuses to switch between HV and LV**.

1. **Did it work before HT READY, and stop after?** That is the pattern of the ACU interlock.
2. **Is S1-3 ON?** It is in the photo of the terminus board. If OFF, the ACU never blocks venting.
3. **Is the unit on the AT16 cable switched on?** If it is off or unplugged, both inputs are open and venting is blocked.
4. **Measure AT16 pins 2 and 4 against pin 1:**

| Pin 2 | Pin 4 | Meaning |
|---|---|---|
| near 0 V | near 0 V | Vent allowed. If still refused, see step 5 |
| about 24 V | any | CH1 blocks |
| any | about 24 V | CH2 blocks. **Both are needed.** A single unit must drive both, or have the other one linked |

If +24 V is missing at AT6 pins 6–8, the relays cannot pull in and venting is blocked, although both pins may read 0 V.

5. **The lock was released, but EVAC still refuses.** The release was probably missed. Return to HV mode and wait for HT READY. If that is impossible, press RESET on the EVAC board, which also clears the inhibit. A reset closes the valves and restarts its self-test. *[F: 2936–2946, EVAC 0B4C]*

**If the external unit no longer exists:** with the power off, set S1-3 to OFF. The ACU then sends no vent messages. *[F: 300A, 3380; E: `messages_ignored_when_switch_off`]*

EVAC has its own reasons to refuse venting. See [EVAC troubleshooting](../../FH-vacuum/EVAC-V2.01/3-troubleshooting.md). On the bus, a refusal by this interlock shows as `7401` earlier and `6406` when VENT is pressed.

## No image, or the image is frozen or strange

An external device may own the beam.

1. Unplug the three external scan connectors CH1 to CH3 at the rear. The scan should return to normal in under a second.
2. If it does, that device holds EXT SCAN ENA low. A device that is **powered off** can do this too. *[I]*
3. If not, measure AT17 pins 2, 3 and 4. About 5 V means no request, near 0 V means a request.
4. As a test, set S1-4 to OFF with the power off. The ACU then never asks for external scan.

## External scan does not work

| Check | Points to |
|---|---|
| S1-4 OFF | Option disabled |
| AT17 pins 2–4 stay high when the device asks | Cable, or GAL U11 on the ES board |
| PC reports an error when turning it on (75EF) | No device is asking. The device must pull the line low first |
| Beam moves, but the device gets no picture | **AT13 is empty in the photo.** Video from DH11 should arrive there |
| TP4 and TP3 do not follow the device | AT10, U1, U2, U3 |
| Second device ignored after the first stops | Normal. It must release and ask again |

## All options are dead

1. **LD2 INT** in a dark room: a very faint glow means the program is running. Completely dark means it is waiting for message 6000, or not running.
2. Check +5 V at AT6 pin 10 and ±5 V at AT20 or AT8.
3. Check the RS485 cable AT2 to CD4 and the reset cable AT4 to CD14.
4. **Restart the whole machine**, not just this board. Message 6000 is sent when EOS starts.
5. Record the bus (settings in [EVAC troubleshooting](../../FH-vacuum/EVAC-V2.01/3-troubleshooting.md#reading-the-exact-fault-code)). A working ACU sends `F1 02 74 FF 8B` and `F1 02 75 FF 8A` soon after `F1 02 60 00 9E`. An ACU that has not been accepted sends a single `FA` every 0.11 s. *[E]*

## EVAC board has no power

Power for EVAC passes through AT6 and AT7 without any active part. Compare the voltages at AT6, AT7 and FH9. The pump relay lines (pins 4 and 5) go the same way, so a bad contact there stops RP1 and the DP heater while everything else works. *[S: 61, 65]*

As a test, plug the A-10 cable straight into FH9. A machine without ACU is wired this way, with the same plug and pin order. *[S: 1, 61; I: the cable may not reach]*

## Probe current detector (only with S1-2 ON)

| Symptom | Check |
|---|---|
| Cup does not move | AT18 pin 2 should drop to 0 V on "in". If it does, the fault is in the PCD unit |
| Cup moves, but the PC waits forever | AT18 pin 3 must go to 0 V when the cup is in. There is no timeout |
| Warning although nobody asked for it (73EF) | Sense line shorted to 0 V, or the cup is moved by its own switch |

## Faults the firmware cannot see

| Failure | What happens |
|---|---|
| VENT LOCK wiring broken | Looks like a locked unit. Vent blocked, no error |
| VENT LOCK wiring shorted to 0 V | **Interlock lost.** Vent always allowed |
| RY1 or RY2 welded or open | HT READY to the external unit is wrong. Not read back |
| Cup stuck half way | Nothing sent |
| DAC, analog switch or ±5 V failure | Never checked |
| RS485 lost while running | The ACU drops off after about 0.1 s of silence and tries to join again. Outputs keep their last state *[E]* |

The board has no fault codes and no error LED.
