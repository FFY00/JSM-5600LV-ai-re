# Open questions across the project

Every question still marked open in the `Output/` pages, in one list, with how each can be answered — and, at the end, a **measurement plan for Filipe** that orders the hardware checks safely. Collated by the independent-review thread on 2026-12-23 from the 32 pages that carry an *Open questions* (or *Unknowns*) section, then re-examined against everything the project holds (other boards' firmware, the PC software and its decompile, `virtual-sem`, the drawings, the photos, the 2002 backup values, and the emulators). The *how to settle it* wording is each page author's own; the tags and the plan are this review's.

## How to read this

Many questions were written by an author who looked only in their own board. Re-checking them across areas moves a good number from "needs Filipe" to **answered** or **narrowed**, and shows that several others can be run here in software. What is genuinely left for the bench is mostly analogue **baselines** (test-point voltages no calculation can confirm) and a few live-timing checks. Those are gathered into the plan.

| Tag | Meaning |
|---|---|
| **answered / narrowed** | Settled, or nearly, from data already in the project — see the evidence given |
| **runnable here** | Answerable in software (`virtual-sem` + the board emulators), without Filipe — handed to the PC-software and bus threads |
| **acquire** | Needs a PC-software version or an older chip not in the project; find it (web, JEOL, another machine) |
| **dump** | Needs a new read of a chip on Filipe's machine |
| **plan** | A bench check for Filipe — placed in the measurement plan below, by machine state |

## Answered or narrowed from data already in the project

These were tagged "needs a measurement" by their own page, but another area settles them, in whole or in part.

| Question (page) | What the other-area evidence shows | Left to confirm |
|---|---|---|
| **Normal video reference** — *V50-AUTO* | This machine's 2002 backup used `[AUTOVIDEO] OFFSET 151, GAIN 128` (`sem-ffy00-adjustment-2002.md`); that is the reference the `1E87 01xx` message carries. **This is this machine's 2002 value, not a proven healthy-machine norm.** | Whether a healthy machine of this model uses the same, and whether the live value still matches the stored one |
| **How long does each auto function take?** — *V50-AUTO* | The emulator already gives it: 6–12 s for the first focus, 1.6–4 s for later ones (as the question itself notes). Simulation, in hand. | A live `5304`→`5302` timing would only confirm it |
| **Does EVAC clear the vent inhibit any other way?** — *ACU* | EVAC firmware settles it: only `7400` and a restart (`F: 0B4C, 6EA8`), in V2.01 and in V2.07's readable half. A firmware fact, not a measurement. | Nothing, bar the unreadable half of the V2.07 dump |
| **Do A0–A11 carry the scan line, A12–A14 the bank?** — *NP U33/U35/U55/U63* | Sheet 51 (PK02183, Filipe's own board) draws it: counters `V0–V11` → ROM `A0–A11`, and `MD0–MD2` → `A12–A14` (bank/mode), `PH_MOD` → the paired ROMs. The bank/line split inferred from the dumps is on the drawing. | The logic-probe check becomes a double-check, not the only path. Which GAL drives `MD0–2`, and the `U50`→display-DAC text path, are the parts the drawing does **not** show |
| **Which way do X and Y, A and B name the image axes?** — *EOS* | *V50-AUTO* already settled, from the programs, that the X/Y and stigmator/gun **names** match EOS and the drawings. The axis identity is fixed. | Only the on-screen **sign** (needs a beam, so HT) |
| **Does the filament stay hot after HT OFF?** — *HT* | **By the drawings, no.** The filament pair `TR1`/`TR3` (plugged into `BH10`) takes its a.c. base drive from the **detector** transformer `T2`'s windings (in on `BH11`), and the clock `U2` is held in reset without HT (`RY3`). So with HT off, or the detector supply off, the filament gets no power; the command alone sets only the DC at `TP6`. The earlier "self-oscillating, stays hot" reading was **wrong**. | **By the drawings, not measured.** Confirm `LD2`/`LD3`/`TP4` fall at HT OFF on the bench; until then treat the filament as possibly still live |
| **Is a motor stage attached, and is it XYZ?** — *STAGE* | The desk holds boards **EF and EH** (`Documents/README`), and EH (PP02147-1) carries an **HCTL-2000** quadrature motor decoder (`sem-ffy00-parts.md`); with EH's link wired Z the firmware's stage-type table gives `C` = `2` (XYZ). So the **controller is present and set up for XYZ**. | **Settled in part:** the motors are fitted (Filipe, 2026-12-23). Whether Z has one too was not said: look for a third drive unit. `C` = `2` shows only the EH board, not a motor |
| **Is an airlock fitted?** — *EVAC* | The 2026 photo `fh-fh11.jpg` shows the FH11/airlock-area connectors empty, matching the 2022 video. | A power-off look at FH11 confirms it |
| **What should a lens coil read, to tell an open or shorted one?** — *CE* | The drawings give no coil resistance, but [videos of another owner's 5600LV column](Research/lens-and-scan.md#coil-resistance) do, from panel-meter volts and milliamps: **objective ≈ 18–20 Ω, each condenser ≈ 21–23 Ω** (warmer = higher). Enough to spot an open (no reading) or a short (much lower), and to check CL1 ≈ CL2. | A video reading of another machine, ±10 %, not ours. The mains-plug-out [coil check](Boards/CE-lens-drive/README.md#coil-check-with-a-multimeter) on this machine (now in Stage A) confirms it |
| **Does the PC send kV before the first HT ON?** — *HT V1.18* | For software 5.26 the start-up list sends kV, filament 0 and unblank but no HT ON (`pc-to-hardware`), and `virtual-sem` can reproduce it. | Only the software version that matches FIS **V1.32**, which the project does not have (see *acquire*) |

## Runnable here, in software (handed to the PC-software and bus threads)

`virtual-sem` runs the PC software (5.26, 4.04); the inter-board emulator runs the boards' firmware on a simulated bus. These reproduce the program and bus-protocol behaviour — **not** the physical electrical bus, real SCSI-chip timing, or LED appearance, so a few keep a hardware twin in the plan.

| Question (page) | How to run it here |
|---|---|
| Does the bus start in this order, and stop without a board? — *FIS V1.32, FIS V3.14* | Reproduce power-on in `virtual-sem` + the emulator; the order and the stop-without-a-board case are already modelled |
| Does the PC send kV before the first HT ON? — *HT V1.18* | Run `virtual-sem` with 5.26 (and 4.04) and read the start-up message list |
| How often are messages refused (`F9`) in practice? — *inter-board-bus* | Count `F9` over a long `virtual-sem` + emulator session |
| What do the auto search curves look like? — *V50-AUTO* | `6E08 0001` after a good focus, in the AUTO emulator |
| Does the SCSI chip hang after an abort / does a bus reset free it? — *FIS V1.32, FIS V3.14* | The emulator models the SCSI DMA, so the program's reaction is simulatable (hardware twin: real SCSI timing) |
| What does software 5.50 or 1.23 send? — *pc-to-hardware* | Only 5.26 and 4.04 are runnable here; 5.50 and 1.23 need acquiring |

## Measurement plan for Filipe

Ordered so the **vacuum repair comes first** (that is the machine's actual fault), the **analogue baselines** next, and **nothing that needs HT until the ground wires are fitted and pump-down works**. Each line names the tool it needs. Unsafe checks are not in the plan; they are under *Leave these alone*.

**Highest-leverage, do early:** (1) refit and verify the ground wires — a safety prerequisite for all powered work; (2) one RS485 bus recording from power-on — it settles a dozen bus, PC and timing questions at once; (3) the EVAC gauge baseline `TP3` — the key to the pump-down fault.

> **Meter and scope 0 V — read before any reading.** Put the black (common) lead on a **0 V** lug, never a shield or guard lug. **The lug numbers are not the same on every board:** on **CH** and **FK**, TM1 is 0 V and TM2 is the shield — the reverse of CE, CF, DH and FH; on **NP** (Filipe's board) TM1 is the +5 V terminal, so use TM2 (analogue) or TM3 (digital). Some sheets even print the labels the wrong way round (sheet 18 for CH, sheet 39 for DH), so follow the [0 V / shield lug table](Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield), which goes by the wiring, not the printed label.

### Stage A — power off, mains unplugged (safe; several are prerequisites)

> **⚠ Pull the mains plug — switching off is not enough.** The LV power box (sheet 58, `PK02210`) takes its mains from the LV-PS board's `TM1` (sheet 1), **ahead of the 30 A main breaker `NB1`**, and it has its own 15 A breaker (also marked `NB1`). So the LV box feed, and the box's own input terminals, stay live with either breaker off. **Unplug the machine at the wall before any power-off work**, and before opening the LV box discharge C1 (10,000 µF) and C2 (6,800 µF) and check 0 V with a meter.

| Check | Settles / helps | Tool |
|---|---|---|
| **Refit the three desk ground wires** (W189 BJ-TM2, W188 CE-TM2, W254 CE-TM3) and verify the two column shock wires (W184/W185, TM10→TM9, well under 1 Ω) | Prerequisite and shock protection for all powered work | Multimeter (continuity) |
| **FH valve-driver checks** — coil resistances, the 2.2 Ω sense resistors, the VV3/V8 capacitors and the LV-box R1, clamp pins 9/16 (full list on the EVAC page) | The vacuum board's known burn-out fault | Multimeter |
| **Set S2 to 1 + 7**; confirm **FH11 empty** (no airlock); check whether the V4/VV1 switch pins (FH3-10, FH12-13) are populated | Vacuum configuration; airlock question | Eyes + multimeter |
| **Clean the chamber door ring before the first pump-down** — wipe the rubber ring, its groove and the door with lens paper and **99.7 % alcohol** until the paper stays clean, then rub in a **thin, even film of vacuum grease** | **Dust on this ring was the vacuum fault 12 times in 14 years** on one JSM-5600LV — its most common fault by far, and likely on any machine that has stood for years. [Source](Research/owners-and-repairs.md#six-faults-of-a-jsm-5600lv-in-14-years) | Lens paper, 99.7 % alcohol, vacuum grease |
| **Does the stage have a Z motor?** Motors are fitted (Filipe, 2026-12-23), and the controller is set to XYZ | Whether it is XYZ or only XY | Eyes. [Top of the stage door](Research/motor-stage.md#where-the-drive-units-sit): slim shaft and plain knob means by hand, thick cylinder with a cable to EH1 means motor |
| **Inspections needing no power:** a cable on DH16 (LVSE detector); cables on ES1–ES3 (external scan); the HJ panel chip label (H8/330?); the stage crystals; the stage limit switches pressed by hand; solder-side wires for the CH EMP line, lens address 14 (CE U34-10), DH latch bit 6 (U9-18), and the ACU handwritten scan amplifier | ~8 "is X fitted / wired" questions | Eyes / camera / multimeter |
| **Measure the diffusion-pump heater** (mains plug out, heater cable off at FH): at 100 V, 12.5 Ω would draw 8 A and 10 Ω would draw 10 A, so a reading well above 12.5 Ω means the heater pulls under 8 A and the printed **8 A** for `F2` is adequate. **One owner report** (a 2015 Microscopy Listserver post on a 5600LV) gives the heater as **100 V, 600 W → ~6 A, ~17 Ω hot**, which supports the drawing's 8 A over the manual's 10 A — but it is one report, not a JEOL figure, and a **cold** reading runs lower than 17 Ω ([owners-and-repairs](Research/owners-and-repairs.md#diffusion-pump-heater)). **JEOL's own T330A drawings and maintenance manual (page 6-46)** also fuse the diffusion pump at **8 A** ([parts-and-drawings](Research/parts-and-drawings.md#jeols-circuit-diagrams-of-the-jsm-t330a)) — another model, so no proof for this machine either, but a second, JEOL-sourced pointer to 8 A over the manual's 10 A. (`F7` gets no such support: the T330A's matching fuse feeds nearly all of the electronics, not a clean comparison.) This only **bounds** the current — a fuse must sit above the steady draw with margin, and one run near 100 % of its rating nuisance-blows — so **keep the standing rule: fit no fuse above the [lower printed value](Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit) until the true one is settled on this machine.** *[C; one owner report]* | Bounds the [true `F2`](Research/parts-and-drawings.md#fuses-f2-f3-f7-and-f9) | Multimeter |
| **Lens-coil resistances** (mains plug out; measure at the unplugged cable, not the board — capacitors sit across the coils): CE2 pins 3–2 ≈ **18 Ω** (objective), CE1 pins 5–4 and 3–2 ≈ **21 Ω** each (CL1, CL2). **CL1 and CL2 should be nearly equal.** No reading = open coil or cable; much lower = short. Warm coils read ~10 % more (about 20 and 23 Ω). Values from [another owner's 5600LV column, read from videos](Research/lens-and-scan.md#coil-resistance) — allow ~10 %, not measured by us. [Method](Boards/CE-lens-drive/README.md#coil-check-with-a-multimeter) | An open or shorted lens coil, before any powered lens test | Multimeter |
| **Continuity double-checks** (optional — the drawings already show most): NP `V35`→`U63` bank select and counter loading; NM `DMAAK` pins; the bus terminator at FP6/FP7 | NP/NM wiring confirmations | Multimeter (continuity) |

### Stage B — powered, HT disabled (BJ1 out), cooling water on

> **⚠ Do not apply power until Stage A is finished and good:** the ground wires fitted, and the FH valve coils, the VV3 and V8 capacitors and the 2.2 Ω resistors measured and healthy. A short or a leaky capacitor there would burn the new valve drivers the moment the board sees +24 V.

Vacuum diagnosis first, then the analogue baselines and the logic/timing checks. None of this needs HT.

| Check | Settles / helps | Tool |
|---|---|---|
| **Watch the pump-down with S2 = 1 + 7** (VV4 should light ~11 s); **log EVAC `TP3`** vented / at PRE EVAC / at HT READY, and compare SET-H and SET-L against a reference gauge. **Clean the door ring first (Stage A)** | **The pump-down fault** — the most useful vacuum baseline | Multimeter + reference gauge |
| **LV board:** `LD1` duration and `TP2` at power-on (does the needle go to 0?); `TP1` above 4.7 V?; `TP2`/`TP3` at several displayed pressures; DP thermostat switch temperature | LV / vacuum behaviour and its baselines | Multimeter (+ thermocouple) |
| **One RS485 bus recording from power-on** (NM6 pins 2–3, 9600 8N1) | **High leverage** — bus start order, what 5.26 sends, kV-before-HT, LV-request handling, `F9` rate, auto-function timing, EVAC state messages. Much is also *runnable here* | RS485 adapter + laptop |
| **Supply rails** (AA): ±15, ±48, ±6, ±5, ±20, ±10, +43, +24 V at the regulator output plugs, each against its 0 V earth lug | Confirms the power supply before trusting any other reading | Multimeter |
| **CE lens baselines** `TP3`, `TP4`, `TP16` at a few kV settings (the lenses follow the kV **request**, present without HT) | The most-asked EOS/CE baseline | Multimeter |
| **Scan and image logic (scope / logic probe; scope common on each board's 0 V lug — [table](Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield): CH TM1 = 0 V, NP TM1 = +5 V):** NP line-table pins on U33/U35/U55/U63 while changing scan (bank + line); CH count-to-4000 (U40-1), steps per line (CH8-9 vs CH8-8), H-SYNC width (CH8-8 low, ~10 µs?) and the U30-1 ramp start (~3.5–4 V), S1 positions (TP9), SCAN12 (U48-6, TP10); NP TV timing (V29-16 = 15.75 kHz), V46 scan marks, the memory write pulse; scan length (U38-5); U65 timer (TP11/TP13) | ~20 scan / image-memory / timing questions, in one or two sessions | Oscilloscope + logic probe |
| **Stage** — follow the full [first motor test](Boards/EF-motor-stage/STAGE-JV4.01/3-troubleshooting.md#first-motor-test): knobs by hand, then encoders and limit switches with the motor fuse out, then powered moves **Z away from the lens first**. Short form: send `C` (expect `2`); time a slow and a fast Z move; press the limit switches by hand | Stage type, clock/speed, limit-switch behaviour | Serial terminal + stopwatch |
| **Copy the two image-logic chips U29 and U65 from one power-on** — a 4-to-8-channel 5 V logic-analyser recording of NP30/NP31 while the key is turned to START, then `check_copy.py`. Full method and safety (verify pin 2 = 0 V, keep off the +5 V pin 1 and the PROGRAM/reset pins): [recording.md](Boards/NP-image-memory/U29-U65/recording.md) | Backs up the only parts with no known replacement, before any powered fault can take them | 5 V logic analyser + laptop on battery |
| **Operation panel (OKB):** joystick and knob codes, and the panel's expected voltages | The 8 OKB questions | Serial terminal + multimeter |
| **Video / Z sensor:** DH output levels `TP12/13/16/17`; CD `TP3` (Z sensor) against the `3Fxx` bus value | Video chain and Z-sensor questions | Multimeter / scope |

### Stage C — HT on (only after the ground wires are fitted and pump-down works)

> **⚠ Up to 30 kV. BJ board, its LEDs and the RS485 bus only — never the oil tank, its cables, the gun or the BH board, and never reach in. These test points show what is requested; they never prove the high voltage is off.** Do HT work only once the vacuum is healthy and the grounds are back. **Always wait at least 3 s after lowering the filament command before HT OFF or VENT.** **And wait 3 s after switching the focus wobbler off before you move the image** — in simulation, moving it too soon hangs EOS and the whole bus, and then **HT OFF from the PC does nothing**: switch HT off [with the key](Hardware/power-on-and-interlocks.md#switching-ht-off-with-the-key) — key to START for 1–2 s and close the PC program at once (at the next start **untick "Image appears automatically"** in the Sample and Gun windows before the vacuum is ready, or the PC brings HT back by itself at 30 kV); if anything is unclear, or before anyone touches the machine, key to OFF, breaker off, plug out; **never VENT for this.** [The hang](Boards/CD-electron-optics/EOS-V1.34/3-troubleshooting.md#the-setting-is-accepted-but-the-hardware-does-something-else). *Simulated; the bus and schematics threads are still checking the finding and the HT-off method.*

| Check | Settles / helps | Tool |
|---|---|---|
| **Before raising HT, set the PC filament to minimum** — with HT off, check `seminfo.ini` `[GUN] FILAMENT` = 0 and the file not read-only, then in the Gun window move the filament slider to the left end (it is sent to the HT board at every start and at every change, HT on or off). Raise it by hand, never Auto the first time. Full check: [15-first-ht-on.md](Software/5.26/15-first-ht-on.md) | Stops a wrong settings file heating a new filament to maximum at HT ON | PC software |
| **Measure +39 V on BJ first, with HT still off** — black lead to `TM1` on BJ (not `TM2`), red to `BJ4` pin 8 (or `BJ5` pin 2). **Good: 37.5 to 41 V. Above 42 V: do not switch HT on** — a drifting or shorted +39 V regulator can run the filament supply hard over and burn every filament (a real fault on another 5600LV). Steps and the shorted-regulator diagnostic (`BJ7` pin 8 input, 43–53 V no-load) are on the [board page](Boards/BJ-high-voltage/HT-V1.21/README.md#measure-39-v-before-the-first-ht-on) | Catches a bad +39 V rail before it can damage filaments | Multimeter, BJ board only |
| **BJ `TP1`–`TP7` at 5, 15 and 30 kV** (TP1 is also readable with HT off); do the bias motors reach position within the 2 s a kV change takes (TP5/TP2 still moving after 2 s?); does the filament monitor light `LD3` at low settings; load current `TP7` | The HT baseline — the most useful HT record | Multimeter, BJ board only |
| **Confirm CE `TP3/TP4/TP16`** at kV if not already captured in Stage B | Lens-current baseline under HT | Multimeter |
| **EOS demagnetise ramp** — focus after a kV change, with and without it (`3E01`); and which way X/Y move the image | EOS ramp and axis-sign questions | Watch the screen |
| **Does the filament go cold at HT OFF?** — *observe only*: watch whether `LD2` (BH), `LD3` and `TP4` fall after HT OFF. **By the drawings it should** — `U2` is held in reset without HT, and the detector transformer `T2` that drives the filament pair stops switching — **but this is by the drawings, not measured; until you have seen them fall, treat the filament as possibly still live.** `LD2` lit = filament current flowing; `LD2` dark only means under ~0.4 A, not proven off. **If the detector or filament seems to stay enabled after HT OFF, send HT OFF a second time — it clears a known ~1-in-250 firmware race that leaves `DET-ON` on (the high voltage itself still goes off every time).** *[E: [`--lost`](Boards/BJ-high-voltage/HT-V1.21/4-firmware.md#can-ht-off-get-lost)]* | Whether the filament really loses power at HT OFF | Multimeter / eyes, BJ side only |

### Leave these alone (unsafe — not in the plan)

- **FP1 plug off while powered** — the needle motor then runs with no cut-off. Check the end stops or slip clutch on VV6 by eye instead.
- **Deliberately trying to latch the filament on after HT OFF** with a filament you want to keep — by the drawings it should lose power at HT OFF, but that is unmeasured, so do not force it to find out.
- **Testing the fast-vacuum-loss case (finding 5) with HT on** — log `TP3` during a normal vent instead.
- **Sending raw messages on a running microscope** (e.g. the `63 80` valve command, or anything from the bus tables) — `4001` switches on 30 kV, and a wrong bias or filament value can destroy the filament.
- **Anything on the oil tank, gun, BH board or HV points, or the low-collector `R102` check** — only someone equipped for HV, with the machine isolated and discharged.
- **A DH light test with the chamber open** — light destroys a powered photomultiplier.
- **Bridging BJ1 to fake HT READY** — it keeps HT off when the vacuum is bad.

---

## Appendix — every open question, by area

The full list, verbatim, with each author's *how to settle it*. Grouped by what would answer it; the bench ones are organised into the plan above.


### Acquire — software or an older chip not in the project (4)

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
| Which PC software belongs to V1.32? **Not 5.26 and not [4.04](Software/4.04/README.md)** (2000): with both, no message reaches the boards *[tested in an [emulator](Communication/pc-to-hardware/listings/start-4.04-with-fis.txt)]*. Probably an older one *[I]* | Look in its SEM32.DLL for commands C0 (used by V1.32) or FA (not known to V1.32) |

**pc-to-hardware** — `Communication/pc-to-hardware`

| Question | How to settle it |
|---|---|
| What does software 5.50 or 1.23 send? Which version belongs to FIS V1.32, which needs `C0`? 4.04 and 5.26 do not | Their `SEM32.DLL` |

### Needs a new chip dump (16)

**GALs** — `Boards/CD-electron-optics/GALs`

| Question | How to settle it |
|---|---|
| Are Filipe's seven chips the same inside? They have the same labels *[P; U7 read on the chip by Filipe]* | Dump them. None of terminus' is read-protected |

**STAGE-JV4.01** — `Boards/EF-motor-stage/STAGE-JV4.01`

| Question | How to settle it |
|---|---|
| What is in the 28-pin chip and the GALs of EH, and what is hidden under EH? | Read the chips, photograph the boards apart |
| What is in IC5 at 11E0? A 7, 8 or 10 there would [change the program](Boards/EF-motor-stage/STAGE-JV4.01/6-reference.md#stage-types-the-program-knows) | Read IC5 |

**EVAC-V2.01** — `Boards/FH-vacuum/EVAC-V2.01`

| Question | How to settle it |
|---|---|
| Does V2.07 use the S2 switches and fault 37 the same way? | A good dump of Filipe's U16. Both existing dumps miss half of the program ([details](Boards/FH-vacuum/README.md)) |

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

> **A second source now exists.** All of these want a complete V2.07 dump. The first way is still Filipe's own U16 read with address line A10 working. The second: **PP02151-6 boards with a socketed V2.07 U16 are now on sale** (eBay, SPW, longi.net) — a socketed chip lifts out and reads without desoldering. **The board number alone does not prove the version** (a PP02151-6 can carry V2.01), so confirm the "V2.07" label on the actual U16 first, and treat any listed price as a starting point only — a real enquiry to a seller ran far higher. [Seller guide](Boards/FH-vacuum/EVAC-V2.07/README.md#getting-a-v207-chip-from-a-seller).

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

### Bench checks for Filipe, by area (114) — organised into the plan above

**ACU-V1.08** — `Boards/AT-accessories/ACU-V1.08`

| Question | How to settle it |
|---|---|
| Is that unit still in use? | If not, S1-3 can be OFF. See [the check](Boards/AT-accessories/ACU-V1.08/3-troubleshooting.md#vent-is-refused) |
| What does the DMASW line switch exactly? The 5600 drawing (PK02631) is not in the PDF. **By the JSM-5800 relay circuit (sheet 72): DMASW low = specimen/holder to the meter, high = holder to ground (touch alarm)** — the reverse of the earlier note. RY5 (pulled in by RELAY+ high) selects RY4 (holder→ground) over RY3 (holder→meter); at rest the holder goes to the meter. DMASW starts high, so the meter is selected only when the line is driven low *[I, from sheet 72; the 5600's own PK02631 not seen]* | Confirm on the DA board / AT19 pin 3 while the cup moves |
| Which way do the BCX axes and positions move on screen? | Needs the BCX option. Send 7230 and look |
| Are the scan voltages at CH4, CH5 and the D-sub sockets as calculated? | Measure TP4 and TP3 with an oscilloscope while a device scans a full picture |
| Does PCD pin 3 show the real position of the cup? | Needs the PCD drawing PK02222, or a measurement |
| Which other chips and values does an AT board of a newer revision have? | Only PK02591 is drawn |
| Was the handwritten scan amplifier (R100–R102) fitted? | Not visible on the component side in the photo. [Measure U2 pin 9 to 11](Boards/AT-accessories/ACU-V1.08/1-hardware.md#handwritten-changes-on-the-drawing), or look at the back |
| What unit is connected through AT16 on the terminus machine? | Follow the cable to the round plugs VS1 to VS4. Shorting plugs V-1 and V-2 there mean nothing is connected |
| Is the video cable to AT13 missing, or only unplugged for the photo? | Look for a loose cable from DH11 on the video board |

**HT-V1.18** — `Boards/BJ-high-voltage/HT-V1.18`

| Question | How to settle it |
|---|---|
| Are the [calculated values for TP1 to TP7](Boards/BJ-high-voltage/HT-V1.21/5-expected-voltages.md) right? | Record them on a healthy machine at a few kV settings, on the BJ board only |
| Does the filament monitor work at low filament settings? | Note the setting at which LD3 lights |
| Do the bias motors reach their position in the 2 s a kV change takes? | On BJ, watch whether TP5 and TP2 still move 2 s after a kV change |
| Does the filament lose power at HT OFF, as the drawings say? | See whether `LD2` (BH) and `LD3` (BJ) go out after HT OFF, if visible without removing a cover. By the drawings the filament needs HT READY, HT ON and detector ON, so it should; this is unmeasured. **Do not force a latch with a filament you want to keep** |

**HT-V1.21** — `Boards/BJ-high-voltage/HT-V1.21`

| Question | How to settle it |
|---|---|
| Does the filament lose power at HT OFF, as the drawings say? | Watch `LD2` (BH), `LD3`/`TP4` (BJ) fall at HT OFF; see [the fault's section](Boards/BJ-high-voltage/HT-V1.21/3-troubleshooting.md#filament-stays-at-maximum-after-ht-off). By the drawings the filament pair is driven by the detector transformer T2 and gated by HT READY + HT ON + detector ON, so it should go cold; **by the drawings, not measured.** Do not force a latch with a filament you want to keep |
| Does the low collector setting do anything on this machine? | With the machine isolated and discharged by someone equipped for it, see whether R102 is fitted on BH. Without that, compare images at low kV with both settings |
| Is overcurrent protection enabled? | Look in `semmgr.ini`, section `[HT]`, for `OVERCURRENT`. Missing or `ON` means enabled *[D]* |
| A broken filament may not read open | `R201`/`R202` (82 Ω each, sheet 11) sit in series across the filament contacts, so a broken filament measured while still connected reads about 164 Ω, not open. Disconnect the filament to test it on its own *[S: 11]* |

**EOS-V1.23** — `Boards/CD-electron-optics/EOS-V1.23`

| Question | How to settle it |
|---|---|
| Are the [calculated test point voltages](Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md) right? | Record CE TP3, TP4 and TP16 at 5, 15 and 30 kV on a healthy machine. This is the most useful baseline |
| Does the ramp at each kV change really demagnetise the lenses? | Compare focus after a kV change with and without it (command 3E01 replaces the blanked ACC ramp with an objective ramp) |
| What does lens board address 14 do? Commands 77D0 and 77D1 write it. The PC uses them for the emission pattern (EMP), a view for aligning a LaB6 gun *[D: SEM32 10011436, 100114F5]*. Neither drawing connects it | Look for a chip or wire on decoder output 14 on board CE |

**EOS-V1.34** — `Boards/CD-electron-optics/EOS-V1.34`

| Question | How to settle it |
|---|---|
| Are the [calculated test point voltages](Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md) right? | Record CE TP3, TP4 and TP16 at 5, 15 and 30 kV on a healthy machine. **This is the most useful baseline** |
| Does this machine's CH board have the EMP line (U49 bit 7, added in 2000)? **Almost certainly yes**, see [the photo](Boards/CD-electron-optics/EOS-V1.34/1-hardware.md#scan-generator-board-ch-group-3-pk02134-sheets-3538) | R97 and the wires are not visible from the front. Look at the solder side around U44, U45 and U48 |
| What does lens board address 14 do? EOS writes it only for EMP, and EMP is only for LaB6 guns | The photo shows nothing added at U34 pin 10 on board CE. Look at the solder side. **Not important with a tungsten filament** |
| Is DH latch bit 6 wired, for the LVSE detector? | The 1997 drawing shows nothing at U9 pin 18, and the photo shows no added wire. Look at the solder side of board DH |
| Is an LVSE detector fitted? Its signal comes in at AUX, and **DH16 (AUX) had no cable** in the photo | Look for a cable marked for DH16, or for the detector on the column |
| What does U17 pin 52 (P4.0) drive? | The photo shows no wire on the component side, so look at the solder side. Or measure the pin while switching the *Specimen Chamber Scope* on the PC. It should go high |
| Is `FEQ` in ADJUST.INI right for the local mains? | Open the file on the microscope PC |

**GALs** — `Boards/CD-electron-optics/GALs`

| Question | How to settle it |
|---|---|
| Is a normal scan as long as calculated? | Scope U38 pin 5: high for the whole scan. The program sets [4 to 54 ms](Boards/CD-electron-optics/GALs/README.md#how-long-a-scan-takes) |

**U65** — `Boards/CD-electron-optics/U65`

| Question | How to settle it |
|---|---|
| Do the real voltages match the table, including the V offset? | Scope TP11 and TP13 during auto focus |
| Is timer 2 clocked at 4.9152 MHz? | Time one pass at TP13. With BA and N = 80 it should last 16.7 ms and show 4 cycles |

**V50-AUTO-V2.05** — `Boards/CD-electron-optics/V50-AUTO-V2.05`

| Question | How to settle it |
|---|---|
| **`[ASD] AFD=ON` with no stigmator table wrecks the stigmators and focus.** With auto-focus-and-stigmator enabled but no stigmator calibration table loaded, the routine drives the stigmators and focus to garbage and still reports success *[D]* | Keep `AFD=OFF` unless a stigmator table is loaded; check `[ASD]` in the PC's ini |
| What are search curves on a healthy machine like? | Send 6E08 0001 after a good focus and keep the answer |
| Does the height sensor give [the calculated voltages](Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-height-sensor-is-a-potentiometer)? On Filipe's board CD12 has a cable, so it is probably fitted | CD TP3, or CD12 pin 3. Compare 3Fxx on the bus with the real distance |
| **Which model does Filipe's PC name?** It decides whether gun alignment works | Open `sem.ini` in the Windows folder, section `[System]`, line `Type` |
| Does `stigma.ini` on Filipe's PC still hold the values of 2002? | Open the file. 2048 everywhere means that it was replaced |

**GALs** — `Boards/CH-scan-generator/GALs`

| Question | How to settle it |
|---|---|
| Does Filipe's board really count to about 4000? | Scope U40 pin 1 (the highest bit). It should go high halfway through every frame, in all scans |
| Is it 16, 8, 4 and 2 steps per line? | Count the pulses on CH8 pin 9 (V_CLK) between two pulses on pin 8 (H-SYNC) |
| Is H-SYNC about 10 µs long in SLOW1 and SLOW2? | Scope the low time on CH8 pin 8; `U30` pin 1 (the ramp) should start at about 3.5–4 V. Put the scope common on a **CH 0 V** lug (TM1, TM3 or TM5 — on CH, TM2 is the shield). Background in `Boards/CH-scan-generator/GALs/README.md` and `circuits.md` |
| Are the S1 positions top, middle and bottom? | Measure TP9 (V-SCAN) with S1 at each setting and the beam off |
| What does SCAN12 do to the picture? | Measure U48 pin 6 and TP10 (H-SCAN) with EMP off and on |

**STAGE-JV4.01** — `Boards/EF-motor-stage/STAGE-JV4.01`

| Question | How to settle it |
|---|---|
| What is the processor clock, and how fast is Z really? They decide whether Z can [move to and fro](Boards/EF-motor-stage/STAGE-JV4.01/3-troubleshooting.md#z-moves-to-and-fro-around-the-target) at the end of a move. **Upper bound now inferred:** IC6 is a 2 MHz part (`G65SC51PI-2`), so the EF processor bus is probably **≤ 2 MHz** ([motor-stage](Research/motor-stage.md#serial-chip-ic6)) *[I]* — the crystal read still gives the actual value | Time a slow and a fast Z move. Read the crystals |
| Are the [calculated speeds](Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#expected-speeds) right? Deben's Sprite manual now **supports** them: it gives 2.5 mm/s at speed code 255, against our calculated 2.55, and confirms the `mm/s` unit that was only inferred before ([motor-stage](Research/motor-stage.md#deben-sprite-manual-jv301)). Still unmeasured on this stage. | Watch the position while the stage runs far from everything |
| Do the limit switches also stop the drive directly, without the program? The drawings and photos do not show it, see [limit switches](Boards/EF-motor-stage/STAGE-JV4.01/1-hardware.md#limit-switches) | [Test with a switch pressed by hand](Boards/EF-motor-stage/STAGE-JV4.01/3-troubleshooting.md#do-the-switches-also-work-without-the-program) |

**EVAC-V2.01** — `Boards/FH-vacuum/EVAC-V2.01`

| Question | How to settle it |
|---|---|
| Does Filipe's machine pump down with only S2-1 and S2-7 ON? | Set S2 with the power off, then watch the LEDs. VV4 should light at 11 s |
| What do SET-H and SET-L mean in Pa on this machine? The diagram says 0.013 Pa and 26 Pa | Record TP1 and TP2, then TP3 against a reference gauge |
| What are normal TP3 voltages? | Record TP3 when vented, at PRE EVAC and at HT READY while the machine is healthy. This is the most useful baseline to have |
| At what temperature does the DP thermostat switch? The diagram says 60 °C | Thermocouple on the DP while watching the DP1 LED |
| Are the V4 and VV1 switches two-wire? | Check whether FH3 pin 10 and FH12 pin 13 are populated |
| Can the real gauge fall fast enough for finding 5? | Log TP3 during a normal vent. Do not test it with HT on |
| What does the "10K OFF" solenoid SL1 do in LV mode? | **Very probably it takes the 10 kV off the Everhart-Thornley detector, not a limit on the accelerating HT** (inferred from sheet 11; EVAC drives SL1 through FH12 pins 6 and 5 in LV mode, where the ET detector would flash over). [Interlocks](Hardware/power-on-and-interlocks.md#chain-2-high-voltage). Confirm by listening for or measuring SL1 when switching to LV |

**LV-V1.04** — `Boards/FP-low-vacuum/LV-V1.04`

| Question | How to settle it |
|---|---|
| Does a second LV request happen in practice? Software 5.26 can repeat one, but sends no status request during the change ([details](Communication/pc-to-hardware/3-running.md#low-vacuum-requests)). Both upset this board | Record RS485 while switching to LV. Look for 4402 from EVAC while the machine goes to, or is in, LV |
| Are TP3 and TP2 as calculated? | Record both at several displayed pressures ([table](Boards/FP-low-vacuum/LV-V1.04/3-troubleshooting.md#baseline-to-record)) |
| How far is the ROM pressure table from the truth? | Compare the display with a reference gauge on the chamber |
| Is TP1 set above 4.7 V? If not, high pressures with the 400 µm orifice trip the motor cut-off | Measure TP1 |
| Does start-up sometimes miss the needle and drive it to 0? By calculation about 1 position in 8 can be missed | Note how long LD1 stays on at each power-on. About 35 s, with the needle not near 255, means a miss |
| What happens mechanically with the FP1 plug off? By calculation the motor is driven with no cut-off | Do not test. The potentiometer's end stop holds only [about 0.35 N·m](Research/low-vacuum.md#parts-on-fp-and-in-the-lv-power-box). Check by eye whether VV6 has a slip clutch |

**LV-V1.07** — `Boards/FP-low-vacuum/LV-V1.07`

| Question | How to settle it |
|---|---|
| Does it trip the lower cut-off on the way? | The same test. LD1 coming back on means yes |
| Are TP3 and TP2 as calculated? | Record both at several pressures in manual ([table](Boards/FP-low-vacuum/LV-V1.07/3-troubleshooting.md#baseline-to-record)) |
| Is TP1 set above 4.7 V? If not, high pressures with the 400 µm orifice trip the motor cut-off | Measure TP1 |
| Does the needle really go to 0 at every power-on? | Open the needle, note TP2, restart, and look at TP2 and LD1. Expected: LD1 off in under a second, TP2 about 0.25 V. V1.04 would take 6 to 36 s and leave TP2 where it was |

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
| 8 | Are the [expected voltages](Boards/HJ-operation-panel/OKB-V1.02/1-hardware.md#expected-voltages) right? |

**FIS-V1.32** — `Boards/NM-image-processor/FIS-V1.32`

| Question | How to settle it |
|---|---|
| Does the bus really start in this order, and stop without a board? | Record NM6 pins 2 and 3 with an RS485 adapter at 9600 baud, 8N1, during power-on |
| Do a stopped bus and a running bus look different on LD1 and LD2? | Watch both LEDs in normal operation, then record what they do when the bus is down |
| What drives port 150 bit 7? | On the newer NP board this bit is the signal CPUENA from the image logic *[S: 49]*. For this board, trace pin 17 of U22 and the data bus buffer next to it. See the [GAL notes](Boards/NM-image-processor/GALs/README.md) |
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
| Does the debug text really appear on NM2? | Set S1 switch 8 OFF with the power off, connect a serial adapter, switch on. See [debug text](Boards/NP-image-memory/FIS-V3.14/3-troubleshooting.md#debug-text-on-nm2) |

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
| Are the lines before and after the image really written? | Scope the write signal of U37 (pin 13) during those lines |
| Does averaging take the old value from U37 or from U58? | Set averaging above 1 with U33 and U34 removed (power off to pull them), and see whether the live picture still averages |
| Why does the table run to twice the height? | Unknown. It may only be a safety margin |

**U35** — `Boards/NP-image-memory/U35`

| Question | How to settle it |
|---|---|
| Does the table value start at DWA4? | With the power off this cannot be seen, because U32 is in between. In SCAN1, compare U36 pin 11 with DWA4 on U74 pin 18 at the start of a line: both should be high |
| Are the lines that share a row averaged, skipped, or does the last one win? The manual says averaged, but on terminus' board a logic chip [looks like it skips](Boards/NP-image-memory/GALs/README.md#live-picture-format-v35). The simulation keeps the last one | Compare the live and saved picture of a fine horizontal pattern in SCAN4 |

**U55** — `Boards/NP-image-memory/U55`

| Question | How to settle it |
|---|---|
| Is this the S pair of sheet 51? | Power off, continuity from U55 and U81 data pins to the inputs of U78–U80 and U85–U87 |
| Do the top 4 bits reach GALs V15, V24 and V30? | Power off, continuity from U55 pins 16–19 towards the counters, and from the counters to pins 5–8 of those GALs |
| Does anything get stored on FFFF lines? At the start of the line nothing: FFFF is chip number 15, and V15, V24 and V30 have no output for it *[D]*. But the counters could carry over from FFFF to 0000 during the line, and then chip 0 would be selected | Scope V15 pins 18 and 19 during the blank lines. They should stay high, apart from refresh |
| Does the live picture pass through image memory? On Filipe's newer board there is a [path without it](Boards/NP-image-memory/U33/README.md#does-the-live-picture-need-u37), at least without averaging | Pull U55 with power off, then see whether the live picture survives |

**U63** — `Boards/NP-image-memory/U63`

| Question | How to settle it |
|---|---|
| Do the outputs load U45–U49? | Power off, check continuity from U63 and U64 pins 11–13 and 15–19 to pins 3–6 of those counters |
| Does GAL V35 select the bank? | Power off, continuity from V35 pin 16 to U63 pin 2 (A12), and V35 pin 15 to U63 pin 26 (A13). If not, try U1 and V37 |
| Are the lines that share a row averaged, or does the last one win? The MP-65270 manual says averaged. V35 pins 14, 17 and 18 look like a gate that passes 1 of 2 × 2 pixels at 960 lines and 1 of 4 × 4 at 1920, which would mean skipped *[[GALs](Boards/NP-image-memory/GALs/README.md#live-picture-format-v35)]*. The simulation keeps the last one | Compare the live and saved image of a fine horizontal pattern in SCAN4 |
| Is the memory written outside the active lines? Those entries point to the first row | Scope the video memory write pulse during vertical blanking |
| Is bank 2 used on this machine? | Only with the MP-65270 option, a software release. Look for 2560 x 1920 in the list for scan 4 (Setup, Frame Store). In software 5.26 it is the line `EIM=ON` in `sem.ini` |

**U64** — `Boards/NP-image-memory/U64`

| Question | How to settle it |
|---|---|
| Is one table step really 32 pixels? | Scope U64 pin 11 (D0). It should be high all the time in SCAN1 and low in the other scans. With the power off, also check that this pin goes to the fifth-lowest bit of counters U45–U49, which leaves four bits below it |

**U66** — `Boards/NP-image-memory/U66`

| Question | How to settle it |
|---|---|
| Is PP02182-3 wired like sheet 55? | Power off, continuity: U66 pins 23, 2, 26, 27, 20 and 22 to ground (reference a confirmed 0 V lug — see the [grounding table](Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield); on an NP board TM1 can be the +5 V terminal); U66 pin 21 to U65 pin 19; U66 pins 11–13 and 15–19 to U50 |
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

**GALs** — `Boards/AT-accessories/GALs`

| Question | How to settle it |
|---|---|
| Is the handwritten scan amplifier on the solder side? The other changes [are answered](Boards/AT-accessories/ACU-V1.08/1-hardware.md#handwritten-changes-on-the-drawing) | Look at the back of the board near U2 and U19 |

**V50-AUTO-V1.24** — `Boards/CD-electron-optics/V50-AUTO-V1.24`

| Question | How to settle it |
|---|---|
| **Can auto-contrast end at 000 (black) on a weak image?** On V1.24 it walks brightness/contrast to rest the video A/D near 80; a weak COMPO or SHADOW signal that never reaches ~80 can bottom it out at contrast 000 and still report success *[D]* | Avoid auto-contrast on a weak detector signal; if the image blacks out, reset contrast by hand |
| **`[ASD] AFD=ON` with no stigmator table wrecks the stigmators and focus.** With auto-focus-and-stigmator enabled but no stigmator calibration table loaded, the routine drives the stigmators and focus to garbage and still reports success *[D]* | Keep `AFD=OFF` unless a stigmator table is loaded; check `[ASD]` in the PC's ini |
| Does the height sensor give [the calculated voltages](Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-height-sensor-is-a-potentiometer)? On Filipe's board CD12 has a cable, so it is probably fitted | CD TP3, or CD12 pin 3. Compare 3Fxx on the bus with the real distance |

**GALs** — `Boards/ES-external-scan/GALs`

| Question | How to settle it |
|---|---|
| Is this option used on Filipe's machine? | Look for cables on ES1 to ES3 |

### Answerable now from repo data (1)

| Question | Page |
|---|---|
| What uses banks 4, 5 and 6? | `U35` |

### Re-tagged to answered/narrowed (15) — see the section near the top

| Question | Page |
|---|---|
| Does EVAC clear the inhibit in any other way? | `ACU-V1.08` |
| Does the PC software of this machine also send the kV before the first HT ON? 5.26 does, but it does not fit this machin | `HT-V1.18` |
| Which way do X and Y, and A and B, move the image? | `EOS-V1.23` |
| Which way do X and Y, and A and B, move the image? | `EOS-V1.34` |
| What is a normal video reference? | `V50-AUTO-V1.24` |
| How long does each function really take? | `V50-AUTO-V1.24` |
| What is a normal video reference? | `V50-AUTO-V2.05` |
| How long does each function really take? | `V50-AUTO-V2.05` |
| Is the stage XYZ? Motors are fitted (Filipe, 2026-12-23), and the link on EH says Z | `STAGE-JV4.01` |
| Is an airlock fitted to Filipe's machine? Probably not: FH11 had no plug in the 2022 video | `EVAC-V2.01` |
| Final proof that bits 7–5 of port 0218 drive A14–A12 | `U33` |
| Final proof of the bank for each scan | `U35` |
| Final proof that bits 7–5 of port 0218 drive A14–A12 | `U55` |
| Do A12–A14 carry the bank, as on the newer board? | `U63` |
| Do A0–A11 carry the scan line? | `U63` |
