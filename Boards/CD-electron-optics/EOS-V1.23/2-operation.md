# Operation

All numbers after "code" and all commands are hexadecimal. The commands are listed in [4-firmware.md](4-firmware.md).

## Start-up

Times are from power-on in the emulator, with the bus ready at once.

| Time | What happens |
|---|---|
| 0.02 s | Safe values are written: PMT voltage low, lenses, scan and alignment at mid-scale |
| 0.02 s on | EOS reports each value on RS485 and waits whenever its send queue is full |
| 0.16 s | Beam blanked. LD1 lights |
| 0.22–2.3 s | ACC reference ramps from full scale to 0 and back |
| 0.53 s | EOS sends **772F**, start-up finished |
| 1.0 s | First working distance is sent |
| 3.2 s | Beam unblanked, EOS sends 4702 |

*[F: 5168; E: `boot`, `led`]*

Start values: 30 kV lens setting, magnification code 12 (×70), scan mode 1, PMT signal, CL1 half scale, objective coarse 97E (59 %). *[F: 5168; E: `boot`, `relative`]*

EOS does not switch the accelerating voltage. That is the job of the HT board. EOS is only told the kV, so that the lenses can follow it.

## Changing kV

The kV is sent as a code. *[F: tables 94FE, 956C; E: `kv`; the kV values are I, but table 956C equals 1000 × √(kV/30) at every step]*

| Code (decimal) | kV |
|---|---|
| 0 to 27 | 30 down to 3, in steps of 1 |
| 28 to 54 | 2.9 down to 0.3, in steps of 0.1 |

One code drives the ACC reference DAC, and all lens currents follow it. Full scale is 30 kV.

| Time after the command | What happens |
|---|---|
| 0 | Beam blanked, autofocus coil centred |
| 0–2.05 s | ACC reference steps down by 128 every 25.8 ms, waits at 0, and climbs back to the new value |
| 0.75 s | New working distance calculated and sent |
| 2.07 s | EOS sends 4802, ramp finished |
| 3.0 s | Beam unblanked, EOS sends 4702 |

After command 3E01 it works differently. The beam stays on, the ACC reference is set at once, and the objective lens ramps instead. *[E: `kv_noblank`]*

## Focus and working distance

The objective lens has a coarse and a fine DAC, 12 bits each.

- The coarse DAC cannot go below 666 when it is stepped. A direct setting is not limited. *[F: 65AA; E: `ol`]*
- Steps are larger at low magnification: 20 coarse units at ×25, 1 or less at high magnification. *[F: 63C4–649A]*
- 0.75 s after a change, EOS calculates the working distance and sends it as 1F00, in units of 0.1 mm. *[F: 81D6]*

The calculation uses kV, objective current and the autofocus coil. The result is always between 3.1 and 54.1 mm. 54.1 mm means the lens is set very weak. **3.1 mm means it is set very strong, or nearly off** ([limits](../EOS-V1.34/6-formulas-and-voltages.md#working-distance)). *[F: 1E7E, 81D6; table 96DE; E: `wd`]*

**At 30 kV:**

| Coarse DAC (decimal) | 1779 | 2000 | 2200 | 2430 | 2800 | 3200 | 4000 |
|---|---|---|---|---|---|---|---|
| Working distance, mm | 48.1 | 33.7 | 25.9 | 20.1 | 12.9 | 8.5 | 4.7 |

Because it is calculated from the DAC setting, **the displayed distance is right only when the image is in focus and the lens circuit works**.

The PC can also ask for a distance in mm with 1F09. EOS then sets the objective lens for it. *[F: 83DC; E: `cal`]*

## Magnification

The code has a decade in bits 5–7 and an index into table 94DE (18 to 170) in bits 0–4. The highest is 87, ×300,000. *[F: 5E58, 6142; E: `mag`]*

The lowest magnification depends on the working distance. EOS raises a lower request by itself: *[F: 5E7A–5EBA; E: `wd`]*

| Working distance | Lowest magnification |
|---|---|
| 45 mm or more | ×18 |
| 30 to 44.9 mm | ×25 |
| 18 to 29.9 mm | ×35 |
| 11 to 17.9 mm | ×50 |
| Below 11 mm | ×70 |

For each change EOS sets the range relays, the magnification DAC, a size correction for kV and lens current, the offset and gain for that range, and the raster size and position. When the range changes, it first sets the scan to zero, so the coils carry no scan current while the range switches (I).

## Step sizes

For the relative commands and for moving the image. The steps shrink at high magnification, so that one step looks about the same on the screen. *[F: 639A, 4688, 48B4, 7BD4; E: tested at nine magnifications in both versions]*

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

**Others:** stigmators 2A and 2B step by 8 up to ×27,000 and by 4 above. CL1 has no relative command in this version. All others step by 1.

## Scan modes

| Mode (4B) | CH address 80 | Video filter | |
|---|---|---|---|
| 0 | 0C | 0 | |
| 1 | 0D | 0 | Start value |
| 2 | 09 | 1 | |
| 3 | 02 | 2 | |
| 4 | 06 | 3 | |
| 5 | 03 | 3 | |

The filter gets heavier as the scan gets slower (I). The PC program of the JSM-5610 (V5.26) calls modes 0 to 5 SLOW1, SLOW2, SLOW3, PHOTO1, PHOTO2 and PHOTO3. *[F: 6DF6; E: `scan`; the names come from the [V1.34 documents](../EOS-V1.34/4-firmware.md)]*

## Detectors, contrast and brightness

| Signal (4F) | Input | Contrast changes | Notes |
|---|---|---|---|
| 00, 01 | PMT | PMT high voltage | Two sets of stored contrast and brightness |
| 02 | Backscatter TOPO | Video gain | |
| 03 | Backscatter COMPO | Video gain | |
| 04 | COMPO with shadow | Video gain | |
| 05, 06 | Unchanged | Nothing | EOS also sends 7202. Brightness and gain get an undefined value, see [4-firmware.md](4-firmware.md#firmware-faults) |
| 07, 09–0B | AUX | Second detector high voltage | |
| 10–16 | AUX | Second detector high voltage, not for 14 and 16 | Also writes the option connector |

*[F: 4CA0, 38BA, 2DFC; E: `signal`, `video`]*

The same PC program sends 00 SEI, 01 REF, 02 TOPO, 03 COMPO, 04 SHADOW, 05 XR1, 06 XR2, 07 CLI, 08 EMF, 0A AUX, 0B BEI, 0C LVSE. Numbers 10 to 17 are for a microscope with the optional signal switch: 10 BEIC, 11 BEIR, 12 BEIY, 13 CLI, 14 EMF, 15 and 16 AUX, 17 LVSE. It never sends 09 and 0D to 0F. *[D: SEM32 100117BA; [table](../../../Communication/pc-to-hardware/2-commands.md#scan-modes-and-signals)]* **V1.23 has no code for the low vacuum detector (LVSE).** *[F: 4DFE, 4E7E]*

**With the PMT, contrast sets the detector voltage and the video gain is fixed at 400.** So noise that rises with contrast is normal, and no response to contrast points to the high voltage rather than the video amplifier.

When CL1 changes with signal 00, EOS moves the PMT voltage too, to keep the brightness of the image about equal. Setting CL1 stronger or weaker therefore also changes the contrast value. *[F: 3110, tables 946A–94CA; E: `lenses`]*

**The PMT voltage follows the HT.** The HT board reports HT on as 4004 and HT off as 4002. EOS hears this and restores the PMT voltage for the stored contrast, or sets it to zero. *[F: 4BC4; E: `video`; HT side: [HT V1.18](../../BJ-high-voltage/HT-V1.18/2-operation.md)]*

## Stigmator, alignment and shift

- Stigmator values are kept in a table of 8 kV zones and 7 working-distance zones. EOS interpolates and **changes the stigmators by itself** when kV or focus changes. *[F: 734C, table F936]*
- The autofocus coil alignment has a 3 × 3 table. *[F: 23C6, table FA16]*
- Image shift can be set directly, or driven in one of eight directions with a repeat, one step every 86 ms, until 4C00 stops it. Steps get smaller as magnification rises. *[F: 45B0, 4688; E: `shift`]*
- With scan rotation, 3D shifts at an angle, using a sine table in ROM. *[F: 8CAC, 8DD6, table 9628; E: `shift`]*

## Focus aids

| Function | Command | Behaviour |
|---|---|---|
| Wobbler | 49 | 01 on, 00 off. After 00 it runs on for 2.0 s. **Do not move the image in that time, and do not change the kV or reset the lenses while it is on,** or [EOS can hang](4-firmware.md#firmware-faults). *[F: 87C0; E: `wobbler`]* |
| Dynamic focus | 4A, amount 0C | Depends on kV, working distance and magnification. *[F: 3C0E]* |
| Autofocus coil sweep | 4D | A sine wave, 72 steps of 14.3 ms, about 1.0 s for each wave. It repeats until 4D00, and then finishes the wave. *[F: 257A; E: `wobbler`]* |
| Lens reset | 48 | 01 ramps all lenses with the beam blanked, 11 ramps the objective only. *[F: 6726; E: `reset`]* |

## Calibration

The PC side sends these after start-up. EOS keeps them only in RAM. *[F: 5168, 4B5E, 812E, 4AF8, 80C8, 703C–729C, 205C, 795C]*

| Value | Size | Start value |
|---|---|---|
| H and V offset and gain of the scan | One per range (4) | 80 |
| H and V size and position of the raster | 6 scan modes × 4 | 800 |
| Stigmator table | 8 × 7 pairs | 800 |
| Autofocus coil alignment | 3 × 3 pairs | 80 |
| Objective zero, F7C4 | 1 | 0 |

The PC sets the focus to 1638 + `OFFSET` (ADJUST.INI, `[OLWD]`) and then sends 1E04 ([formula](../EOS-V1.34/6-formulas-and-voltages.md#the-zero-point-comes-from-the-pc)). Objective zero is taken from the current focus by 1E04, but only if the coarse DAC is between 1720 and 1844 (decimal). Outside that range the command is ignored without any reply. *[F: 6AD8]*

### Adjusting a table entry by hand

Both tables can be adjusted at the machine. *[F: 795C, 205C, 1DF8; E: tested in both versions]*

| Step | Stigmator | AFC alignment |
|---|---|---|
| 1. Open an entry | 1F0700 *zone, distance* | 1F0400 *zone, distance* |
| 2. Set the value | 0A, 0B | 11, 12 |
| 3. Store and close | 1F08. EOS answers 1F06 with the new values | 1F05. EOS answers 1F03 |

- *Zone, distance* is one byte: the high digit is the kV zone (0 to 7, or 0 to 2), the low digit the distance (0 to 6, or 0 to 2).
- While an entry is open, EOS does not change these settings by itself. If it is never closed, the automatic stigmator stays off.
- **A kV change closes the entry without saving.**

## Handing the outputs to the V50

5D01 gives the bus to the V50. EOS then only accepts 5D, and 83 to 98, which tell it what the V50 has set. It stores those values without writing them. After 89 (objective) and 90 (autofocus coil) it also works out the working distance, magnification and stigmators again and writes them. While the V50 has the bus these writes do not reach the boards. So the V50 first sends 5D00, and then its new values. 5D00 takes the bus back, but writes nothing. The V50 also sets the scan boards CF and CH itself while it measures, from its own copy of the calibration values. The 8900 that it sends after a focus function makes EOS write its own values again ([V50 notes](../V50-AUTO-V2.05/4-firmware.md)). *[F: 2B18, 3F42, 40BC, 7D84; E: `video_v50`]*

**If the V50 fails while it has the bus, EOS ignores lens, scan and detector commands until it receives 5D00 or is reset.** EOS has no time limit for this. *[F: 2B18, 3F42; I: consequence]*
