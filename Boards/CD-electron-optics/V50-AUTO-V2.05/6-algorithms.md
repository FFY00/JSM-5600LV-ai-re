# The automatic functions as algorithms

Enough detail to write these functions again, or to predict what the program does in a given case. [2-auto-functions.md](2-auto-functions.md) is the short version.

- Settings and A/D numbers are hexadecimal, unless a unit follows or the text says decimal. A range `180…FFF /40` goes from 180 to FFF in steps of 40.
- Everything is read from the program (F) unless marked. The marks are explained in the [README](README.md#how-far-to-trust-each-statement). *[E: `name`]* means a test in [scenarios.py](tools/scenarios.py) or [conditions.py](tools/conditions.py).
- Distances in counts and times come from the emulator, with an invented sample and optics. They are a guide, not a measurement.

## Building blocks

**One pass.** Set the scan pattern, the sample clock N and AC or DC input, start, wait for the end. A pass stores two samples for each point. Its length is 4 × points × N / 4.9152 MHz. *[F: E0762, E224A]*

**What is calculated from the samples** (S = number of samples used, n = one A/D number 00–FF, brighter = lower):

| Name here | Formula | Where |
|---|---|---|
| Average | Sum of n / S | [F: E4F58] |
| Swing | The samples are cut into groups of 20 (decimal 32). Maximum − minimum of each group, then the mean of the groups | [F: E5062] |
| Sharpness | Sum of \|n − zero\|, without the first two and last two samples. Zero is the video reference from 1E06 or 1E13 | [F: E2286] |

**Waiting.** One delay unit is about 0.1 ms. "Wait 1000" below means about 0.1 s.

**Two ways to search:**

- **Halving.** Used for brightness. low and high are the ends of the range; the middle is measured; then low = middle + 1 or high = middle − 1, until the target is met or the range is empty. **An empty range is not seen as a failure.** The program reports failure only after 20 steps (decimal), and a range is empty after about 12. The one exception: if high goes below 000, it becomes FFFF, and the search runs on to 20 steps. So "if halving fails" below really happens only when the range starts at 000 and the picture is still too bright there. In all other cases the brightness stays at the end of the range, and the program goes on as if it had worked. *[F: E61B0] [E: `flat_picture`]*
- **Step until reached.** The program already sets the next value while it calculates the last one. When the target is reached, it goes back one step. So the result is right, but the output shows one step too much for a moment. *[F: E63DF]*
- **Sweep and keep the best.** Used for focus. **It stops after five scores in a row that are neither a new best nor higher than the score before.** Equal scores count as falling. Then it sets the best value. *[F: E2CBE, E2752]*

**Outputs used:** contrast (PMT voltage), brightness, objective OL, focus coil AFC, stigmators, condenser CL, gun tilt and shift. Addresses are in [1-hardware.md](1-hardware.md#the-shared-bus-to-the-other-boards-sheets-20-and-21). OL is always kept inside 666…FFF.

**Each step of OL sets more than OL.** The program calculates the lens distance from OL, and from that it writes the stigmators ([how](2-auto-functions.md#focus-also-moves-the-stigmators)), the raster size, range and offset, and the alignment of the focus coil. This is the same as EOS does. A copy of these functions that moves only OL would see the picture change in size and shift during the search. *[F: E1C7E] [E: `stig_follows`, `raster`]*

## Contrast and brightness (ACB)

### Targets

| Signal | Average, middle level | Swing, middle level |
|---|---|---|
| SEI and the other PMT signals | 80 | 32 at start-up, 30 after `1E0D` with the value 30 |
| TOPO, COMPO | Own tables, set by `1E0D` words 3 and 4 | |

- `1E0D aass ttuu ccvv`: average and swing for SEI, TOPO and COMPO. The nine levels are rebuilt around them: 7 for each step of swing, 0A for each step of average in SEI and TOPO, 5 or 6 in COMPO, always inside 4…FF. *[F: E3EC4]*
- **In 2002 Filipe's PC sent `1E0D 8535 8234 8234`:** SEI average 133 and swing 53, backscatter 130 and 52 (decimal). *[D: [2002 values](../../../sem-ffy00-adjustment-2002.md)]* The program then really ends at about 86 and 36. *[E: `acb_targets`]*
- For LVSE the swing target is multiplied by 16 (decimal) inside the search.

### SEI and other PMT signals

*[F: E73C1, E7119, E6EE1, E6BD0, E6AFD, E6A4B, E61B0]*

1. If the last gun command was 4101, wait for the next 62xx (load current), at most 0.3 s. Its value is not looked at. *[F: E736A]* The number of that command is never cleared, so every contrast run after a full alignment waits, until another 41xx comes. Measure average (DC, clock 28) and swing (AC, clock 50), both with pattern BA and 200 samples.
2. **If the average is within 0A and the swing within 7 of the target, go to step 5.** This is the normal case when it is pressed twice: about 1.1 s instead of 2.1 s. *[E: `acb_samples`]*
3. Brightness 680. Contrast 180…FFF /40 until the swing reaches the target. If never: the same again with groups of 40 samples. If that fails too, contrast stays at the end of its range.
4. Brightness: halve the range 000…FFF, at most 20 steps (decimal), until the average is within 2 of the target. If that fails: 000…FFF /40.
5. Contrast from −100 to +100 around the present value, /10. If it never reaches the target: quick contrast (below), and if that fails too, step 4.
6. Brightness: halve −100…+100. If that fails: the same range /10. Send 9500 and 9600.

**Signal 01** always does steps 3 to 6, starting at brightness 800. *[F: E731D]*

**Quick contrast** prepares focus and gun alignment. Brightness 680 (578 for LVSE), contrast 280…FFF /10 until the average reaches its target. Pattern 00, clock 28, 100 samples, DC. *[F: E69E7, E5DA5]*

### TOPO (signal 02)

*[F: E72E1, E67A3, E66FE]*

1. Brightness 800. Gain with relays 5: 100…E00 /40. If the swing is not reached, relays 1 and then 3 (from 800 up): 200…F80 /40. **If the first gain with relays 1 is already enough, it goes back to relays 5 with gain DFF** (COMPO does the same). *[F: E68AF] [E: `relay_step_back`]* Then the same with larger groups. If all fail, gain 800.
2. Brightness: halve 200…F00, else step 200…E00 /10. That second search never runs, because the range starts at 200. *[E: `flat_picture`]* It could not run anyway: the halving reports failure as FF, and the program compares it with FFFF. V1.24 compares correctly. *[F: E6747]*
3. At slow scan (scan mode 2 or more) switch to the slow scan relays. Send contrast, brightness and gain (518x).

### COMPO and SHADOW (signals 03, 04)

*[F: F18D8, F186C, F1342, F114E, F1602]*

The condenser CL decides the start, because it sets the beam current:

| CL | Start gain | Brightness range | Step if halving fails |
|---|---|---|---|
| below 1E3 | relays 5, 800 | 2C0…FFF | 8 |
| 1E3–2A5 | relays 5, 800 | 2C0…C00 | 6 |
| 2A6–4C4 | relays 1, 200 | 2C0…800 | 4 |
| 4C5–702 | relays 1, 400 | 2C0…800 | 4 |
| 703 and up | relays 1, 400 | 2C0…4C0 | 2 |

1. Defocus on purpose: AFC to FFF. Search the brightness, then AFC back.
2. Gain with relays 5: 000…DE0 /40, else relays 1 and 3: 200…F80 /40, first with groups of 20, then of 40 samples. If all fail, the gain ends at F40 with relays 3. *[E: `weak_backscatter`]* With relays 1 and 3, each step first corrects the brightness by up to ±100 if the average has left 60…A0. *[F: F12B2]* If that halving fails, the step search meant to follow does not start: the program looks for the failure code 0F of V1.24, but this version returns FFFF. It can only matter when the brightness is below 100. *[F: F184E]* Below CL 1E4 the swing target is 0C lower.
3. Fine brightness: ±80 below CL 1E3, ±50 below 369, ±30 below 942, else ±20. Clock 78.

**The brightness that reaches the detector board is not the number that is sent as 98.** With relays 5 or 7 the program first bends the scale, with values that the PC loads as 1C00 to 1C15 (`[BEIW1]` to `[BEIW3]` of `adjust.ini`): *[F: F0488] [E: `bei_brightness`, exact in 112 cases]*

```text
v = brightness 000…FFF;  T = values 1C00…1C15;  r = relays
if r has bit 4:
    if inverted picture: v = FFF - v
    v = limit(v + T[6] - (B00 - v) * (T[6] - T[7]) / 600)      limit = 000…FFF
    if inverted picture: v = FFF - v
v = v + T[r and 3]
if r has bit 4 and signal is SHADOW: v = v + T[0C + shadow level]
v = limit(v);  if inverted picture: v = FFF - v
write v to BD and BF of board DH
```

With the 2002 values (T[6] = −1173, T[7] = −284, decimal) 000, 800 and FFF become 1C8, 527 and 886. T[0A] and T[0B] (FILTER4) are stored but this routine does not use them.

### LVSE, low vacuum detector (signals 0C, 17)

*[F: E7446]* New in V2.05.

1. Brightness steps down from 6A4 to 44C by 32. For each value contrast goes 600…E00 /80, until the swing reaches the target. If it never does: quick contrast, and the end.
2. Fine brightness, halving ±100, else /5. Fine contrast ±100 /8, at most F00. Fine brightness again.

**Focus with LVSE uses one slow clock, 113, for every pass** instead of the clocks in the tables below. It is the product of two fixed numbers, 0B and 19. A pass of 256 points then lasts 57 ms. Contrast and stigmator use the normal clocks. *[F: E3836, E0412] [E: `lvse_clock`]*

## Focus (AFD)

*[F: EBA7A]*

### Choosing the search

```text
if first focus since power-up:
    quick contrast; wide search; AFC loop; medium; ACB; end      (sends only 8900)

d = |OL now - OL after the last focus|
level = 0 if d >= 8;  1 if d is 5…7;  2 if d is 3 or 4
        if d < 3: 3, but 2 if magnification or CL changed, or if the last level was 3
if height sensor distance changed by 0.3 mm or more:         level = 0
if contrast < 4C0 or average more than 31 from its target:   quick contrast now, and ACB after focus
if swing < target swing - 0E (or < 20 when the target is below 14): level = 0
if kV changed:                                                level = 0
if |height sensor - lens distance| >= 6 mm:                   level = 0

level 0: full search; AFC loop; medium
level 1:              AFC loop; medium
level 2:                        medium
level 3: fine
```

*[F: EA92A, EAA1E, EAD98, EAB04, EAC86]*

What follows from this:

- **Pressing focus again without a change alternates between level 3 and level 2.** *[E: `focus_levels`]*
- **Messages 40, 44, 48, 4F, 09 and 80 set the level to 0, but this has the opposite effect.** The level is worked out again before it is used, and the old value only matters for the "last level was 3" test. So after them the next focus is level 3, not 0. *[F: EAEAE] [E: `level_messages`]*
- **One step of the height sensor is 0.32 mm, so a sensor that flickers by one step forces the full search every time.** The result is still right, only slower. *[E: `focus_levels`]* The same happens if sensor and lens disagree by 6 mm. *[E: `sensor_mismatch`]*
- **With a strong beam (contrast below 4C0) every focus also changes contrast and brightness.**
- If the sensor gives no distance, or the lens distance is below 2 or above 60 mm, the difference is stored as −1. That should start the wide search, but the comparison takes −1 as a large number, so it means level 0. **With no sensor distance the centre of the full search is then the setting for 0 mm, and focus misses,** except from code 42 to 71, where distance 0 selects the wide search. *[E: `dead_sensor`]* To re-implement it correctly: no distance = wide search.

### Full search (objective)

The centre is the program's own [expected objective setting](#expected-objective-setting) for the kV and the height sensor distance. Before the sweep, OL walks to the start in steps of 18 (10 from code 72 up). From 40 mm in the first group it jumps to 666 first. AFC is at 800.

| Magnification code | Distance mm (decimal) | Sweep around the centre | Step | Pattern, clock, samples |
|---|---|---|---|---|
| 42–71 (×2000 to ×70,000) | 1–7 | ±280 | 28 | 00, 50, 100 |
| | 8–13 | ±200 | 28 | |
| | 14–22 | −140…+1C0 | 20 | |
| | 23–25 | ±100 | 18 | |
| | 26–39 | ±100 | 10 | |
| | 40–60 | ±100 | 0C | |
| | 0 | The wide search | | |
| 72 and up | 1–7 | ±280 | 18 | BA, 64, 200 |
| | 8–13 | ±200 | 18 | |
| | 14–22 | ±180 | 18 | |
| | 23–25 | ±100 | 10 | |
| | 26–39 | ±100 | 0C | |
| | 40 and up, or 0 | ±100 | 8 | |
| below 42 | As for 72 and up | Same widths | 20, 20, 20, 10, 0C, 8 | |

*[F: EB8E6, EFCD0, EFEF4, F0040, F023A]*

**Wide search:** OL 666…FFF, step 8 below 800 and 10 above, pattern BA, clock 64, 200 samples. *[F: EFA3A]*

**The wide search is the weak point.** Far from focus all scores are nearly equal, so noise alone can give five falling scores in a row. Then it stops long before the real focus. In the emulator, on slightly noisy pictures, between none and one in four first focuses ended 550 to 1650 counts (decimal) too low, and the program reported success. **The second focus was right every time** at the tested magnification code 50, because it uses the table. *[E: `first_focus`]* With pure noise, five falls in a row have a chance of about 1 in 720 at each step (C). The sweep has about 25 to 140 steps before the focus, more at a short distance and high kV.

### AFC loop, medium, fine

One OL count moves the focus as much as 13 to 1C AFC counts. **AFC back to 800** means: OL = OL + (AFC − 800) / d, then AFC = 800, wait 2000. *[F: E2040]*

| Distance, mm (decimal) | d if AFC is below 800 | d if AFC is above 800 |
|---|---|---|
| 0–8 | 13 | 13 |
| 9–10 | 17 | 15 |
| 11–20 | 19 | 18 |
| 21 and more | 1C | 19 |

| Step | Sweep of AFC | Then |
|---|---|---|
| **AFC loop**, at most 5 rounds | 000…FFF /C0, pattern 00, clock 3C, 100 samples. Below code 42: /100, pattern BA | AFC back to 800. Repeat only if the best was outside 401…BFF |
| **Medium** | 400…C00 /40, pattern 00, clock 3C. Below code 42: /80, pattern 96, 400 samples, clock 78 below code 38, else 46 | If the best is outside 601…9FF: AFC back to 800 |
| then **fine** | Table below | If it fails: AFC back to 800, fine again |
| **Fine** (level 3) | Table below | If good: finest. If it fails: medium again with pattern BA (below code 42: FC), fine, finest |
| **Finest** | ±18 /8, all 7 points, pattern FC, clock C8, 400 samples | |

*[F: EB794, EB080, EB826, EB6E8, EB53C]*

| Fine sweep around the present AFC | Width | Step |
|---|---|---|
| Below 40 mm, code 62–87 | ±80 | 0C |
| 58–61 | ±90 | 10 |
| 47–57 | ±B0 | 10 |
| 42–46 | ±E0 | 14 |
| 88 and up | ±120 | 18 |
| 40 mm and more, below code 4E | ±C0 | 0A |
| 40 mm and more, from code 4E | ±80 | 8 |
| Below code 42, any distance | ±100 | 18. Pattern 96, 400 samples, clock E6 below code 22, else B4 |

Pattern BA and clock C8, unless noted. From code 38 to 6E, fine fails if the best is within two steps of an end. Below code 42 it fails if the best is outside 601…9FF, and there is no finest step. *[F: EB2DA, EB442, EB5DA]*

The 9000 that is sent at the end is the last AFC value. It does not have to be 800.

### Backscatter and other signals

*[F: F1B40 and F1CCE, two routines with the same instructions]*

Same parts, with other limits for the level: OL moved 6 or more: 0. 4–5: 1. 2–3: 2. Below 2: 3. The change from level 3 to 2 happens only if OL did not move at all. There is no wide first search, so the noise problem above does not occur here. But without a sensor distance even the first focus misses, except from code 42 to 71. *[E: `dead_sensor_backscatter`]*

### How good it is

Emulator, sharp sample, ×5000: *[E: `focus_distances`, `focus_samples`, `focus_before_stigmator`]*

| Case | Error of the second focus |
|---|---|
| 30 to 1.2 kV, 6 to 48 mm | Below 1 count. At 20 kV and 20 mm one count is 0.026 mm |
| Lines in one direction, charging, beam flicker of 10 % | Below 1 count |
| Coarse detail only | 2 to 6 counts. At ×200 up to 12 |
| Stigmators 40 away from the right setting | 18 counts, on one of the two line foci. **Correct the stigmators, then focus again** |

## Stigmator (ASD)

*[F: E791A, E781C, E763A, EE2BA]*

```text
X0, Y0 = table[kV range][distance range], 0 counts as 800
for X in X0-A0, X0-60, X0-20, X0+20, X0+60, X0+A0:
    for Y in the same six steps around Y0:
        set X and Y, wait 80, one pass (pattern FC, clock 82, AC), score = sharpness of 400 samples
set the pair with the highest score.  The first one wins if two are equal
```

- **The table value itself is never tried.** The grid lies at −20 and +20 around it. If the stigmators are already perfect, ASD makes them wrong by 20 on both axes. *[E: `stig_grid`]*
- **Up to about ×18,000 and with exact focus,** the final error is at most 20 on each axis if the right setting is within C0 of the table, and larger if not. At higher magnification the peak becomes narrower than the grid of 40. If the right setting then lies between the grid points, a wrong point can win: 112 to 176 off (decimal) from ×185,000 up. *[E: `stig_magnifications`]*
- Focus must be right first. A focus error of 10 counts (decimal, 0.26 mm at 20 mm) already moved the result by one grid step from ×1,900 up, and also at ×100. At ×560 and ×1,000 it did not at 8 and 20 mm, but it did at 40 mm. *[E: `stig_magnifications`]*
- **The table decides everything.** With Filipe's 2002 table, the setting for 20 kV and 20 mm is reached within 32 (decimal). With the table that 5.26 installs, 2048 everywhere, X cannot be reached. *[E: `stig_2002`]* [Which entries are out of reach](2-auto-functions.md#the-table-of-2002)

## Gun alignment

### Order

*[F: E95E6, E8E1A, E922E, E7BF0]*

```text
results tilt X, tilt Y, shift X, shift Y = 80
change kV if needed; wait 10000 (20000 from kV code 10 up)
filament C8; CL 369; tilt and shift outputs 80; wait 1000; stop? wait 4000
quick contrast; tilt; shift; quick contrast; filament
old kV; wait 4000
write and send tilt (84, 86) and shift (85, 87), waiting for each echo up to about 0.8 s
restore brightness, contrast, CL
```

Every reading is the average of one pass: DC, pattern 00, clock 3C. The lowest number is the brightest.

| Step | Points | Result |
|---|---|---|
| Tilt 1 | X and Y 00…F0 /10, 256 readings (decimal) | Lowest |
| Tilt 2 | 8 × 8 points, /8, from −20 around tilt 1 | Lowest |
| Tilt 3 | 8 × 8 points, /8, from −8 | **Wrong scale, see below** |
| Tilt lines X, Y, X | 20 points, /1, from −10 to +0F | Smoothed. Middle between the first and last lowest point |
| Shift lines X, Y, X | 30 points, /1, **from 70 to 9F** | The same |

CL is 65 for the shift. Before each step it waits 2000 and does quick contrast. Smoothing: each point becomes a quarter of its two neighbours plus half of itself.

- **Fault in tilt 3** *[F: E8924]*: it moves in steps of 8, but calculates the result as if they were 2. The result is therefore between −8 and +6 around tilt 2, usually about −6. **It does no harm,** because the tilt lines that follow cover ±10.
- **Shift can only end between 70 and 9F.** If the gun needs more, the result stops at the limit. *[E: `gun_positions`]* **In 2002, shift Y was 112 and 116 (decimal). 112 is 70, the lower limit,** so the right value may have been lower. *[D: [2002 values](../../../sem-ffy00-adjustment-2002.md)]*
- With a centred gun all four results are within 4 counts. *[E: `gun_positions`]*

### Filament

This is the last step of the full alignment, with the CL of 65 left over from the shift. Command 41A1 runs it alone: CL 297, filament C8, wait 5 s, quick contrast, this search, ACB. *[F: E94DA]*

```text
for k = 2F…1: filament f(k) = 6A + 2k;  wait 300;  B[k] = mean of two readings        (C8 down to 6C)
smooth B: each point = quarter of both neighbours + half of itself, rounded down to a whole A/D number
limit = lowest + 0.2 * (highest - lowest)                                  (low number = bright)
for k = 2D down to 1: if B[k+1] is above the limit, stop
send 01 with 6A + 2k;  6A if the loop never stops
```

**The result is one step (2) below the first setting that is too dark.** Too dark means that the picture has lost more than a fifth of its brightness range. So the filament ends slightly below the knee of the curve, not above it. In the emulator a filament with its half point at 90 and 80 % point at 96 is set to 92. It is never above C4 or below 6A, so a filament that needs more is set too low. *[F: E7BF0] [E: `gun_positions`]*

**If the picture is the same at every setting (no beam, no video), the result is 6A,** the lowest value. *[E: `gun_no_picture`]* V1.24 sends C6 in that case.

**A badly aligned gun can mislead the search.** Then the picture gets darker again above saturation, [says a JEOL patent](../../../Research/automatic-functions.md#jeols-patents). The search starts at the top. If the picture there is already more than a fifth darker than at its brightest point, the search stops at once and **leaves the filament at C4, almost the highest value.** In our simulation, with an invented curve, this happened when a lower setting was 1.5 times as bright as the top. At 1.1 times the result was still right. The "false peak" that laboratories describe below saturation does no harm as long as it is the darker one. *[E: `false_peak`]*

### Stop (5B01) and what is left behind

The program reads new messages only at certain points. **Nothing brings the old values back.** *[E: `gun_stop`]*

| 5B01 arrives | Result |
|---|---|
| During the kV change | Ignored, the alignment runs to its end |
| Just after the kV change, before the first search | Tilt and shift 80, **filament stays at C8** |
| During the tilt search | Tilt and shift all 80. The filament search still runs, on a dark picture, and usually sends 6A |
| During the tilt lines or the shift | What was found so far, the rest 80. The filament search still runs |
| During the filament search | Ignored |

C8 is the highest value of the search and above saturation, which shortens the life of the filament (I). **After a stop, set filament, tilt and shift by hand.**

PC software 5.26 sends 5B01 only when the filament burns out. *[D: `SEMMGR32` 401375]*

## Distance from the height sensor

*[F: EA48A, EA584]*

`distance = 55 − (average − 43) × 0.3235` (all decimal), in mm, from 256 samples. Minus the correction of 1Dxx, and minus 12.5 after 7804. The result is limited to 5…48. At 0 or below, and at 52 or above, it is 0 = "no distance". One A/D step is 0.32 mm.

### Expected objective setting

A table in the program gives the objective setting for 30 kV rows and 51 distances, 0 to 50 mm. It is the centre of the full search. All values: [expected-objective.tsv](listings/expected-objective.tsv). In decimal: *[F: E0C5C]*

| kV | 5 mm | 8 mm | 10 mm | 15 mm | 20 mm | 30 mm | 40 mm | 48 mm |
|---|---|---|---|---|---|---|---|---|
| 30 kV | 3772 | 3172 | 2967 | 2620 | 2392 | 2089 | 1895 | 1780 |
| 25 kV | 3509 | 3116 | 2937 | 2615 | 2390 | 2093 | 1882 | 1779 |
| 20 kV | 3464 | 3125 | 2944 | 2624 | 2399 | 2101 | 1907 | 1795 |
| 15 kV | 3428 | 3100 | 2937 | 2620 | 2398 | 2098 | 1904 | 1791 |
| 10 kV | 3430 | 3104 | 2936 | 2620 | 2394 | 2093 | 1899 | 1786 |
| 5 kV | 3406 | 3084 | 2918 | 2604 | 2380 | 2076 | 1882 | 1770 |
| Code 1B–24 | 3454 | 3128 | 2958 | 2638 | 2406 | 2085 | 1891 | 1769 |
| Code 25–2E | 3480 | 3144 | 2976 | 2648 | 2412 | 2096 | 1898 | 1766 |
| Code 2F–34 | 3545 | 3191 | 3011 | 2648 | 2428 | 2103 | 1885 | 1757 |

kV codes 1B–24 share one row, 25–2E one, 2F–34 one. Codes above 34 use the 30 kV row. These numbers are JEOL's, so they are also a good check of the lens: at 20 kV and 20 mm, a sharp picture at a very different setting points to the kV, the lens current or the distance.

## Service searches

| Message | Algorithm |
|---|---|
| **1E13 1301** *[F: F2970]* | Input grounded, gain 80. Offset from 64 up to C7 until the average is exactly 80. If never, C8 is stored without an error |
| **1E14 1401** *[F: F24F4, F2316]* | **The stage must be at 20 mm.** Gain 99, offset 64…B3. Every offset that reads 18 to 22 mm is noted, the middle one of those for 20 mm is stored. **If the stage is somewhere else, it stores offset 00 and reports success.** Then every distance is wrong *[E: `z_wrong_place`]* |
| **1E14 3001** *[F: F266A]* | Meant as a check at 48 mm. It looks for an offset that gave 47 to 49 mm in the list of 1401. That list only holds 18 to 22 mm and is emptied at the end. **So it never changes anything** |
| **1E12 xxx1** *[F: F2CB8, F2AD4]* | ACB, then OL ±C0 /2 around the expected setting. Sends 8900 and 8901. If the real focus is further away than C0, it is missed *[E: `service_searches`]* |
| **1E10 0001 kkuu** *[F: F330A, F2F9C]* | Gun bias. Below |
| 1E15, 1E16 | Wobble of stigmator X, Y: a sine of ±2F4 around the present value, 18 values (decimal) for one turn, one turn in 1.7 s. After "off" it finishes the turn and stops at the old value *[E: `wobble`]* |

**1E10, gun bias.** `kk` is the kV code, `uu` the wanted load current in µA. The target on the 62xx scale is uu × 1.28.

| kV | 30, 25, 20 | 15 | 10 | 5 | 3 | 2.5 | 2 | 1.5, 1 |
|---|---|---|---|---|---|---|---|---|
| kV code | 00, 05, 0A | 0F | 14 | 19 | 1B | 20 | 25 | 2A, 2F |
| Start, coarse | FF | B4 | A0 | 8C | 64 | 50 | 3C | 1E |
| Start, fine | C8 | C8 | C8 | C8 | C8 | C8 | FA | C8 |

1. Change to that kV. Lower the coarse value (02xx) until the current is at most 6 below the target: by 3 while 29 or more is missing, by 2 while 15 or more is missing, else by 1.
2. Then lower the fine value (03xx) in the same way until the target is reached.
3. Send the result as 1F01. If both searches fail, coarse and fine go to FF, and this is reported like a normal result. **Before that, both have gone down to 00.** The search does not notice that the current reading is missing or stuck at 0. *[E: `bias_no_current`]* If only the fine search fails, fine stays at 00. *[E: `bias_stop`]*
4. **1E11 stops the search.** The bias then stays at its last step, and the kV is not changed back. A 1E11 that comes while the program still waits for the kV is ignored. *[F: F306C]* *[E: `bias_stop`]*

- **It only lowers.** If the start value already gives enough current, it is accepted as it is, even when the current is far too high. *[E: `bias`]*
- **Other kV codes have no start value.** The program then uses whatever is on the stack, 00 and 40 in the emulator. *[E: `bias`]* That is a low bias value, so the load current can be high (I). Use only the codes above.
- Filipe's values of 2002 lie well below these start values (for example coarse 47 and fine 80 at 15 kV, decimal), so the search has to run through many steps. *[D: [2002 values](../../../sem-ffy00-adjustment-2002.md)]*

## Between functions

**The program never stops measuring.** While no function is active it repeats three passes, about five times per second: *[F: E00A6] [E: `idle`]*

| Pass | Pattern | Clock N | Length |
|---|---|---|---|
| Height sensor, 256 samples (decimal) *[F: EA48A]* | 00 | 28 | 4.2 ms |
| Contrast of the present picture *[F: EEA30]* | FC | FA | 104 ms |
| Brightness of the present picture *[F: EEAC6]* | BA | 140 | 66.7 ms |

- The results are kept, and are only sent after 4B80, about every 0.7 s.
- The beam does not follow the pattern here, the normal scan goes on. But the pattern chips run, so all three patterns can be seen on TP11 and TP13 without starting a function.
- During an endless line scan (7204) this pauses.

## While a function runs

**All messages about the microscope that arrive during a function are lost.** HT on or off, a new kV, detector, magnification or vacuum mode: the program reads them while it waits for the bus, and throws them away. Afterwards it works with the old values, for example the wrong kV row in every table. **Cure: change that setting once more, or switch HT off and on.** *[F: E0942] [E: `lost_state`]*

A second function command during a run is lost in the same way. The PC then waits for an answer that never comes. *[E: `lost_command`]* A chain with 5580 avoids this.
