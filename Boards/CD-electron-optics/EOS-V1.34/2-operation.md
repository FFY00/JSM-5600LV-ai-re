# Operation

All numbers after "code" and all commands are hexadecimal. The commands are listed in [4-firmware.md](4-firmware.md).

## Start-up

Times are from power-on in the emulator, with the bus ready at once.

| Time | What happens |
|---|---|
| 0.01 s | Safe values are written: PMT voltage low, lenses, scan and alignment at mid-scale |
| 0.08 s on | EOS reports each value on RS485 and waits whenever its send queue is full |
| 0.13 s | Beam blanked. LD1 lights |
| 0.16–2.2 s | ACC reference ramps from full scale to 0 and back |
| 0.43 s | EOS sends **772F**, start-up finished |
| 3.1 s | Beam unblanked, EOS sends 4702 |

*[F: 5498; E: `boot`, `led`]*

Start values: 30 kV lens setting, magnification code 09 (×35), scan mode 1, PMT signal, CL1 half scale, objective coarse 97E (59 %). *[F: 5498; E: `boot`]*

**No working distance is sent at start-up.** EOS calculates it (20.1 mm for the start values) but reports it only after the first change of focus or kV. If the PC shows no distance, or an old one, right after power-on, that is normal for V1.34. *[F: 6CC6 starts the report, 254C replaces it with a silent one; E: `startup_reports`]*

During start-up EOS also accepts calibration messages (1E00 to 1E03, 1E09 to 1E0B) and 77D0 or 77D1. **1E08 is missing from that list**, so an H position sent in the first 0.2 s or so is lost. *[F: 9792, 8A8C; E: `startup_cal`]*

EOS does not switch the accelerating voltage. That is the job of the HT board. EOS is only told the kV, so that the lenses can follow it.

## Changing kV

The kV is sent as a code. *[F: tables A13C, A1AA; E: `kv`; the kV values are I, but table A1AA equals 1000 × √(kV/30) at every step]*

| Code (decimal) | kV |
|---|---|
| 0 to 27 | 30 down to 3, in steps of 1 |
| 28 to 54 | 2.9 down to 0.3, in steps of 0.1 |

One code drives the ACC reference DAC, and all lens currents follow it. Full scale is 30 kV.

| Time after the command | What happens |
|---|---|
| 0 | Beam blanked, autofocus coil centred |
| 0–2.05 s | ACC reference steps down by 128 every 25.8 ms, waits at 0, and climbs back to the new value |
| 0 | New working distance calculated and used |
| 0.78 s | Working distance sent |
| 2.07 s | EOS sends 4802, ramp finished |
| 3.0 s | Beam unblanked, EOS sends 4702 |

After command 3E01 it works differently. The ACC reference is set at once and the objective lens ramps instead. The beam is still blanked for 3.0 s. *[F: 1E28, 6D58; E: `kv_noblank`]*

## Focus and working distance

The objective lens has a coarse and a fine DAC, 12 bits each.

- The coarse DAC cannot go below 666 when it is stepped. A direct setting is not limited. *[F: 6BC2; E: `ol`]*
- Steps are larger at low magnification: 20 coarse units at ×25, 1 or less at high magnification. *[F: 69E2–6AB8]*
- After a change, EOS calculates the working distance at once, and corrects magnification, scan and stigmators for it. It sends the distance as 1F00, in units of 0.1 mm, 0.75 s later. *[F: 8D68, 8F52; E: `ol`]*
- A change of the autofocus coil (10) is recalculated after 0.75 s but **not reported**. *[F: 254C; E: `startup_reports`]*

The calculation uses kV, objective current and the autofocus coil. The result is always between 3.1 and 54.1 mm. 54.1 mm means the lens is set very weak. **3.1 mm means it is set very strong, or nearly off** ([limits](6-formulas-and-voltages.md#working-distance)). *[F: 1E88, 8D68; table A31C; E: `wd`]*

**At 30 kV:**

| Coarse DAC (decimal) | 1779 | 2000 | 2200 | 2430 | 2800 | 3200 | 4000 |
|---|---|---|---|---|---|---|---|
| Working distance, mm | 48.1 | 33.7 | 25.9 | 20.1 | 12.9 | 8.5 | 4.7 |

Because it is calculated from the DAC setting, **the displayed distance is right only when the image is in focus and the lens circuit works**.

The PC can also ask for a distance in mm with 1F09. EOS then sets the objective lens for it and reports the distance after 0.28 s. *[F: 8FCE; E: `cal`]*

## Magnification

The code has a decade in bits 5–7 and an index into table A11C (18 to 170) in bits 0–4. The highest is 87, ×300,000. *[F: 6476, 6760; E: `mag`]*

The lowest magnification depends on the working distance. EOS raises a lower request by itself: *[F: 6498–64D8; E: `wd`]*

| Working distance | Lowest magnification |
|---|---|
| 45 mm or more | ×18 |
| 30 to 44.9 mm | ×25 |
| 18 to 29.9 mm | ×35 |
| 11 to 17.9 mm | ×50 |
| Below 11 mm | ×70 |

For each change EOS sets the range relays, the magnification DAC, a size correction for kV and lens current, the offset and gain for that range, and the raster size and position. When the range changes, it first sets the scan to zero, so the coils carry no scan current while the range switches (I).

## Step sizes

For the relative commands and for moving the image. The steps shrink at high magnification, so that one step looks about the same on the screen. *[F: 69B8, 4864, 4A90, 874C; E: tested at nine magnifications in both versions]*

**Focus,** in DAC steps. One coarse step is 4096 fine steps.

| Magnification up to | ×95 | ×160 | ×270 | ×500 | ×950 | ×1,600 | ×2,700 | ×5,000 | More |
|---|---|---|---|---|---|---|---|---|---|
| Coarse, 2900 | 20 | 15 | 10 | 6 | 4 | 3 | 2 | 2 | 1 |
| Fine, 2901 | 1 coarse | 3000 | 2000 | 1200 | 800 | 600 | 400 | 300 | 200 |

2910 and 2911 move the coarse and the fine DAC by exactly the number given.

**Image shift,** in DAC steps:

| Magnification up to | ×5,000 | ×9,500 | ×16,000 | ×27,000 | ×50,000 | ×95,000 | ×160,000 | More |
|---|---|---|---|---|---|---|---|---|
| 4C and 3D, slow | 67 | 33 | 17 | 10 | 6 | 3 | 2 | 1 |
| 4C and 3D, fast | 200 | 100 | 50 | 30 | 17 | 9 | 5 | 3 |

2E and 2F step by 10 up to ×5,000, 5 up to ×10,000, 4 up to ×27,000 and 2 above. The program contains a step of 1 for the highest magnifications, but overwrites it with 2.

**Others:** stigmators 2A and 2B step by 8 up to ×27,000 and by 4 above. CL1 (28) steps by 1 up to 32, by 8 up to 222 and by 16 above. A step of 4 is also in the program, but is overwritten. All others step by 1.

## Scan modes

| Mode (4B) | PC name | CH address 80 | Video filter | |
|---|---|---|---|---|
| 0 | SLOW1 | 8C | 0 | |
| 1 | SLOW2 | 8D | 0 | Start value |
| 2 | SLOW3 | 89 | 1 | |
| 3 | PHOTO1 | 82 | 2 | |
| 4 | PHOTO2 | 86 | 3 | |
| 5 | PHOTO3 | 83 | 3 | |
| 8 | EMP1 | 0C | 0 | Scan of mode 0 with EMP size and position |
| 9 | EMP2 | 0D | 0 | Scan of mode 1 with EMP size and position |

The names are the section names in the PC's calibration file. *[W: ADJUST.INI sections used by SEM32.DLL]* For 60 Hz, add 10 to the value for address 80.

The filter gets heavier as the scan gets slower (I). Modes 6, 7 and A are not handled. PC software 5.26 sends A only for the 20 s scan, which it offers on the JSM-6060, 6360 and 6460. On a JSM-5600 only a changed `seminfo.ini` could cause it ([details](../../../Communication/pc-to-hardware/2-commands.md#scan-modes-and-signals)). See [firmware faults](4-firmware.md#firmware-faults). *[F: 741C; E: `scan`, `undefined`]*

### Mains frequency

The PC sends 5700 for 50 Hz or 5701 for 60 Hz each time it starts, from `[POWERSYNC] FEQ=` in ADJUST.INI. EOS stores it and uses it **at the next scan command**, not at once. After power-on EOS assumes 50 Hz. *[F: 8D20, 7524; E: `mains`; W: sem_InitPowerSync]*

A wrong setting gives the wrong ramp resistors in SLOW3 and the photo modes, so the picture width is probably off there. SLOW1 and SLOW2 are not affected. *[S: sheet 36; the effect is I]*

### EMP mode

77D1 turns it on and 77D0 off. Modes 0 and 1 then use a slower horizontal ramp and their own raster size and position. The other modes do not change. It also acts only at the next scan command. *[F: 9680, 7444, 7986; E: `geometry`]*

| | H position | H size | V position | V size |
|---|---|---|---|---|
| Mode 0 (EMP1) | 9A0 | 900 | 9F6 | 6DE |
| Mode 1 (EMP2) | B00 | FFF | 6A6 | DCF |

These are start values. The PC can replace them with 1E08 to 1E0B. **EMP is the emission pattern,** a view for aligning a LaB6 gun. The PC offers it only when a LaB6 gun is reported, so with a tungsten filament it stays off. *[W: sem_SetEmpMode; [PC commands](../../../Communication/pc-to-hardware/2-commands.md)]*

## Detectors, contrast and brightness

The names come from the PC program. A machine with the option signal switch (SSU) uses 10 to 17, one without uses 07 to 0C. The PC sends 0B for all three backscatter signals BEIC, BEIR and BEIY, and never sends 09 or 0D to 0F ([list](../../../Communication/pc-to-hardware/2-commands.md#scan-modes-and-signals)). *[W: sem_SetIms]*

| Signal (4F) | Input | Contrast changes | Notes |
|---|---|---|---|
| 00 SEI, 01 REF | PMT | PMT high voltage | Two sets of stored contrast and brightness |
| 02 TOPO | Backscatter TOPO | Video gain | |
| 03 COMPO | Backscatter COMPO | Video gain | |
| 04 SHADOW | COMPO with shadow | Video gain | |
| 05 XR1, 06 XR2 | Unchanged | Nothing | EOS also sends 7202. Brightness and gain get an undefined value, see [4-firmware.md](4-firmware.md#firmware-faults) |
| 07 CLI, 09 TEI, 0A AUX, 0B BEI | AUX | Second detector high voltage | |
| **0C LVSE** | AUX | DH address BC | **New.** Low vacuum secondary electron detector, no switch |
| 10–12 BEIC, BEIR, BEIY | AUX | Second detector high voltage | Also writes the option connector |
| 13 CLI, 14 EMF, 15 and 16 AUX | AUX | Second detector high voltage. Signals 14 and 16 do not switch it on when selected | Also writes the option connector |
| **17 LVSE** | AUX | DH address BC | **New.** As 0C, and writes 05 to the option connector |

*[F: 4EE0, 39C4, 2E46; E: `signal`, `video`]*

**With the PMT, contrast sets the detector voltage and the video gain is fixed at 400.** So noise that rises with contrast is normal, and no response to contrast points to the high voltage rather than the video amplifier.

When CL1 changes with signal 00, EOS moves the PMT voltage too, to keep the brightness of the image about equal. Setting CL1 stronger or weaker therefore also changes the contrast value. *[F: 321A, tables A0A8–A108; E: `lenses`]*

For LVSE, brightness goes to DH address BD, inverted, and video gain stays at 400. *[F: 50C6, 5210, 3D06; E: `newsig`]*

**The detectors follow the HT board.** 4004 and 4002 are the HT board's own reports for *HT on* and *HT off*. EOS listens to them. 4004 restores the PMT voltage for the stored contrast, and 4002 sets it to zero. With LVSE selected they also switch DH latch bit 6 on and off. EOS remembers the last one and sets bit 6 to match when LVSE is selected. *[HT messages: [HT notes](../../BJ-high-voltage/HT-V1.18/4-firmware.md); F: 4DA0, 50E2; E: `video`]*

## Stigmator, alignment and shift

- Stigmator values are kept in a table of 8 kV zones and 7 working-distance zones. EOS interpolates and **changes the stigmators by itself** when kV or focus changes. *[F: 7EE4, table F950]*
- The autofocus coil alignment has a 3 × 3 table. *[F: 23D0, table FA30]*
- Image shift can be set directly, or driven in one of eight directions with a repeat, one step every 86 ms, until 4C00 stops it. Steps get smaller as magnification rises. *[F: 478C, 4864; E: `shift`]*
- With scan rotation, 3D shifts at an angle, using a sine table in ROM. *[F: 989E, 99C8, table A266; E: `shift`]*

## Focus aids

| Function | Command | Behaviour |
|---|---|---|
| Wobbler | 49 | 01 on, 00 off. After 00 it runs on for 2.0 s. **Do not move the image in that time, and do not change the kV or reset the lenses while it is on,** or [EOS can hang](4-firmware.md#firmware-faults). *[F: 93A6; E: `wobbler`]* |
| Dynamic focus | 4A, amount 0C | Depends on kV, working distance and magnification. *[F: 3DDA]* |
| Autofocus coil sweep | 4D | A sine wave, 72 steps of 14.3 ms, about 1.0 s for each wave. It repeats until 4D00, and then finishes the wave. *[F: 2584; E: `wobbler`]* |
| Lens reset | 48 | 01 ramps all lenses, 11 ramps the objective only. **Both blank the beam for 3.0 s.** *[F: 6D30; E: `reset`]* |

## Calibration

The PC side sends these after start-up. EOS keeps them only in RAM. *[F: 5498, 4D3A, 8CB4, 4CD4, 8C4E, 77B6–7D40, 2066, 84D4]*

| Value | Size | Start value |
|---|---|---|
| H and V offset and gain of the scan | One per range (4) | 80 |
| H and V size and position of the raster | 6 scan modes × 4, and one each for the 2 EMP modes | 800. EMP as [listed above](#emp-mode) |
| Stigmator table | 8 × 7 pairs | 800 |
| Autofocus coil alignment | 3 × 3 pairs | 80 |
| Objective zero, F7C4 | 1 | 0 |

The PC sets the focus to 1638 + `OFFSET` (ADJUST.INI, `[OLWD]`) and then sends 1E04 ([formula](6-formulas-and-voltages.md#the-zero-point-comes-from-the-pc)). Objective zero is taken from the current focus by 1E04, but only if the coarse DAC is between 1720 and 1844 (decimal). Outside that range the command is ignored without any reply. *[F: 70FE]*

### Adjusting a table entry by hand

Both tables can be adjusted at the machine. *[F: 84D4, 2066, 1E16; E: tested in both versions]*

| Step | Stigmator | AFC alignment |
|---|---|---|
| 1. Open an entry | 1F0700 *zone, distance* | 1F0400 *zone, distance* |
| 2. Set the value | 0A, 0B | 11, 12 |
| 3. Store and close | 1F08. EOS answers 1F06 with the new values | 1F05. EOS answers 1F03 |

- *Zone, distance* is one byte: the high digit is the kV zone (0 to 7, or 0 to 2), the low digit the distance (0 to 6, or 0 to 2).
- While an entry is open, EOS does not change these settings by itself. If it is never closed, the automatic stigmator stays off.
- **A kV change closes the entry without saving.**

## Handing the outputs to the V50

5D01 gives the bus to the V50. EOS then only accepts 5D, and 83 to 98, which tell it what the V50 has set. It stores those values without writing them. After 89 (objective) and 90 (autofocus coil) it also works out the working distance, magnification and stigmators again and writes them. While the V50 has the bus these writes do not reach the boards. So the V50 first sends 5D00, and then its new values. 5D00 takes the bus back, but writes nothing. The V50 also sets the scan boards CF and CH itself while it measures, from its own copy of the calibration values. The 8900 that it sends after a focus function makes EOS write its own values again ([V50 notes](../V50-AUTO-V2.05/4-firmware.md)). *[F: 2B36, 410E, 4298, 88FC; E: `video_v50`]*

**Automatic gun alignment changes the kV.** The V50 gives the bus back, sends 0000 (30 kV), waits for 4702 and takes the bus again. EOS V1.34 accepts this. It passes the change on with 6000 and sends 4702 after 3.0 s. A kV code sent while the V50 still owns the bus is ignored. *[E: `v50_gun`; the V50 side is from the [V50 notes](../V50-AUTO-V1.24/2-auto-functions.md), made from another microscope's version]*

**If the V50 fails while it has the bus, EOS ignores lens, scan and detector commands until it receives 5D00 or is reset.** EOS has no time limit for this. *[F: 2B36, 410E; I: consequence]*
