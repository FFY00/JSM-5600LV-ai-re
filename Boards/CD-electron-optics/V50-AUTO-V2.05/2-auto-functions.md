# Automatic functions

All numbers after a register, setting or message are hexadecimal, unless a unit follows. Lens and video settings go from 000 to FFF. Times are emulator estimates.

This page is the short version. [6-algorithms.md](6-algorithms.md) has every step, limit and constant.

## How every function runs

```mermaid
sequenceDiagram
  participant PC
  participant V50
  participant EOS
  PC->>V50: xx01, start
  V50->>EOS: 5D01, asks for the outputs
  EOS->>V50: 5D04
  V50->>PC: xx04, started
  Note over V50: scan, sample, change, repeat
  V50->>EOS: 5D00, gives the outputs back
  EOS->>V50: 5D02
  V50->>EOS: 89, 90, 95, 96: new values
  V50->>PC: xx02, finished
```

**The objective is sent after the outputs are given back.** EOS also writes magnification, raster and stigmators when it gets 8900 or 9000, and those writes are lost while the V50 owns the outputs. 9000, 8A00 and 8B00 are sent *before* 5D00, but every function that changes the focus sends 8900 once more *after* 5D02. So EOS brings everything up to date then. *[F: E0942, E3546; E: order of messages in all functions]*

The order of the last messages varies a little. *[F: E09FC, E0A6E, EF6F6; E: `acb`, `afd`, `gun`]*

| Message | Function | Emulator time |
|---|---|---|
| 5201 | ACB, contrast and brightness | 2.3 s |
| 5301 | AFD, focus | 6 to 12 s the first time, then 1.6 to 4 s |
| 5401 | ASD, stigmator | 2.4 s |
| 4101, 4191 | [Full gun alignment](#gun-alignment) | 36 s |
| 41A1 | Filament only | 12 s |
| 41B1 | Gun tilt and shift only | 32 s |

### How exact these times are

**No real time has been measured. Expect the real functions to take somewhat longer, up to about a third.** The emulator counts the sampling and the waiting, but not the computing in between.

| One run, sample at 20 mm | Emulator | Of it delays | Of it sampling and waiting for answers | Computing, not counted |
|---|---|---|---|---|
| Contrast, 5201 | 2.4 s | 1.3 s | 1.0 s | 0.5 s |
| Focus, first time | 7.8 s | 3.9 s | 3.9 s | 2.1 s |
| Focus, again | 2.2 s | 1.0 s | 1.2 s | 0.6 s |
| Stigmator, 5401 | 2.4 s | 0.4 s | 2.0 s | 0.7 s |
| Full gun alignment | 36.5 s | 27.7 s | 8.8 s | about 0.3 s |

- **Sampling** is set by the timer crystal, so it is exact for the clocks in the listing. *[C]*
- **Delays** are counting loops at E0462. One unit is 0.095 ms at 9.83 MHz. The program sets no wait states for memory (port FFF5 = 00). Memory refresh adds 3%. If the board adds waits, the delays get longer. *[C; F]*
- **Computing** is added up from NEC's clock table for each instruction that ran, on average 0.9 µs. It is a lower limit. The same method gave 152 ms for the FIS program, where [a recording shows 150 ms](../../../Research/fis-and-imaging.md). This board has the same crystal and refresh. *[C]*
- **Answers** of the other boards are simulated and come quickly. Slow boards add time.

### When a function is skipped

The program checks these before it starts. If one fails, it sends xx02 without xx04. *[F: E08D8, E09AC]*

- HT is on: the last 40xx was not 4000 or 4002.
- No kV change is going on: the last 47xx was not 4701 or 4704.
- No line scan is going on (59xx).
- EOS answered 5D01 with 5D04. The V50 looks 4096 times, about 0.2 s in the emulator.

### What must not change while a function runs

**HT, kV, detector, magnification and vacuum changes are ignored during a function.** The program throws those messages away and goes on with the old values, also afterwards. A second command (52, 53, 54) is lost too, and the PC then waits for its end. **A version request (6F00) sent meanwhile gets no answer.** The next one after the end does, so ask again before you call the board dead *[E: tried by hand, 0 to 3 s after 5301]*. *[F: E0942; E: `lost_state`, `lost_command`]* **Wait for the end, then change the setting. If it already happened, change it once more.**

### What the PC does

This is PC software 5.26. *[D: `SEM32.DLL` 10002BC2–10002DBE and 100189CA, `Jsm5000` 46BFC0, `SEMMGR32` 401375; [PC pages](../../../Communication/pc-to-hardware/3-running.md#automatic-functions)]*

| Button | Sends |
|---|---|
| ACB | 5201 |
| AUTO FOCUS | 5301 |
| AUTO STIG | 5401 |

- **It does not notice a missing xx04.** A skipped function looks finished.
- **It waits for xx02 without a time limit.** Until then it refuses every automatic function and every change of scan speed, with only a beep. Closing the JEOL software completely and starting it again should clear this (I).

### Chains

Message 55 chooses extra steps. *[F: E0AE6, E0B60, EF6F6; E: `acb_around_focus`, `after_kv`]*

| Bits in 55xx | Effect | Line in the PC's `seminfo.ini` |
|---|---|---|
| 80 | Focus (5301) also does contrast and brightness, before and after | `[AFD] ACB` |
| 10 | Stigmator (5401): focus first, then the stigmator, then a fine focus | `[ASD] AFD` |
| 20 | Stigmator (5401) with contrast and brightness | `[ASD] ACB` |
| 04 | After a kV change: focus. Sends 5F04 and 5F02 | `[ACCV] AFD` |
| 08 | After a kV change: contrast and brightness | `[ACCV] ACB` |
| 01 | At 5E0x, before a photo: focus. Sends 5E04 and 5E02 | `[PHOTO] AFD` |
| 02 | At 5E0x, before a photo: contrast and brightness | `[PHOTO] ACB` |

The bits can be added. The PC sends 55xx at start-up and at each change of these settings. All are OFF by default. *[D: `SEM32.DLL` 10003CA6]*

**The number in 5E01, 5E02 and 5E03 is not used.** Only bits 01 and 02 of the last 55xx decide. With both 0, 5E0x runs nothing and still sends 5E04 and 5E02. *[F: EF980; E: `photo_chain`]*

**Do not combine the stigmator with focus (bit 10) before the PC has loaded the stigmator table (1F06).** The program sets the stigmators to the table value before it focuses. An empty entry is 0 here, not the middle as in the plain stigmator function. In the emulator stigmators and focus were then both wrong, and it still reported "finished". With the table loaded it works. *[F: EF5EC, EF646; E: `stig_with_focus`]*

After 80xx (new kV active) it waits up to 2.5 s for 4702 from EOS (beam on again). **If the beam is still blanked after that, it runs nothing and sends only 5F02.** V1.24 started anyway. After 3E01 V2.05 still starts anyway. *[F: EF6F6, EF830; E: `after_kv_blanked`]*

**Several kV changes in a row run the chain several times.** Each 80xx that arrives while the program still waits for 4702 starts its own chain, and they all run one after the other. Three changes give three times 5F04 and 5F02. Wait until the last 5F02. *[E: `kv_in_a_row`]*

**The chains work with every supported detector.** Times on the same good sample in the emulator, as the first focus after start-up, so SEI does its wide search: *[E: `chain_signals`]*

| | SEI | TOPO, COMPO (02–04) | 07, 15 | LVSE (0C) |
|---|---|---|---|---|
| Focus | 8.3 s | 2.2 s | 2.2 s | 3.7 s |
| Focus + contrast (80) | 9.3 s | 3.2–4.5 s | 5.9 s | 8.3 s |
| Stigmator | 2.4 s | 2.3 s | 2.3 s | 2.3 s |
| Stigmator + contrast (20) | 4.6 s | 3.5–4.3 s | 6.1 s | 7.0 s |
| Focus + stigmator (30) | 13.6 s | 6.9–8.1 s | 9.5 s | 11.7 s |

After focus + stigmator the objective ends 2 to 7 counts away from the place where focus alone ends. The picture is just as sharp: the lens makes up for the small stigmator error that the search leaves (I).

## Which signals are supported

| Signal (4F) | Focus | Stigmator | Contrast and brightness |
|---|---|---|---|
| 00 SEI | Yes | Yes | Yes |
| 01 PMT, second setting | BEI method | Yes | Own method |
| 02 Backscatter TOPO | BEI method | Yes | Own method |
| 03, 04 Backscatter COMPO | BEI method | Yes | Own method |
| 07, 0A, 0B, 10–13, 15 | BEI method | Yes | Yes |
| **0C, 17 LVSE, low vacuum detector** | BEI method, with a slow clock | Yes | Own method. **New** |
| 05, 06, 08, 09, 0D–0F, 14, 16 | **Nothing** | **Nothing** | **Nothing** |

One exception for the last row: with bit 10 of 55xx, 5401 still runs the fine search of the focus coil (17 passes, 1 s). *[F; E: `chain_signals`]*

*[F: jump tables at E3836, E7A8E, E74A9; E: `signal_05`, `lvse`, `backscatter`]*. **The vacuum mode makes no difference.** The program does pick one of two focus routines for signals 02 to 15, one for 4404 and one for all other modes, but the two have the same instructions. It uses the mode nowhere else. *[F: E3836, F1B40, F1CCE; E: tried by hand, same steps in both modes; the meaning of 44 is from [HT](../../BJ-high-voltage/HT-V1.21/4-firmware.md)]* The signal names are from [EOS](../EOS-V1.34/2-operation.md#detectors-contrast-and-brightness).

## ACB, contrast and brightness

*[F: E73C1, E7119, E6EE1, E6BD0, E6AFD, E6A4B; E: `acb`]*

1. Measure once. If the average is within 10 counts of its target and the contrast within 7, go to step 4. The second press of ACB therefore takes about half the time.
2. Set brightness to 680. Raise contrast from 180 to FFF in steps of 40, until the picture's peak-to-peak value reaches its target. If it never does, the same search runs again with larger groups of samples.
3. Find the brightness that gives the target average, by halving the range 000–FFF, at most 20 times.
4. Fine contrast, ±100 in steps of 10. Fine brightness, ±100.
5. Send 9500 (contrast) and 9600 (brightness).

**Targets.** Message 1Bcb chooses one of nine levels, from −4 to +4, for contrast (c) and brightness (b). Each digit is C, D, E, F, 0, 1, 2, 3, 4 for −4 to +4. The normal level is 0. On the A/D scale (00–FF) these are the start-up values for SEI: *[F: EC216, E4216, tables at 0040:0082 and 0040:005E]*

| Level | −4 | −3 | −2 | −1 | 0 | +1 | +2 | +3 | +4 |
|---|---|---|---|---|---|---|---|---|---|
| Peak-to-peak | 16 | 1D | 24 | 2B | 32 | 39 | 40 | 47 | 4E |
| Average | B0 | A4 | 98 | 8C | 80 | 74 | 68 | 5C | 50 |

A brighter level has a lower number, because [the A/D input is inverted](1-hardware.md#direction-of-the-video-signal). Backscatter signals have their own tables. The PC can move the middle value with 1E0D. *[F: E3EC4]* In 2002 Filipe's PC used 133 (average) and 53 (contrast), decimal. The 5.26 disc has 128 and 48. *[D: [2002 values](../../../sem-ffy00-adjustment-2002.md)]*

**Low vacuum detector (0C, 17).** Contrast is raised from 600 to E00 while brightness steps down from 6A4. Then fine brightness, fine contrast and fine brightness again. *[F: E7446, E6F7F, E7033; E: `lvse`]*

For SEI, contrast is the PMT high voltage and the video gain stays at 400. *[F: E39FA]*

## AFD, focus

The sharpness score is the sum of the distances between each sample and a **stored reference level**. More detail gives a higher score. *[F: E2286, E2302]*

**First time after power-up:** quick contrast, then the whole objective range from 666 to FFF. The step is 8 below 800 and 10 above. It stops after five falling scores. Then a finer search and ACB. Only 8900 (objective) is sent. *[F: EBA7A, EFA3A; E: `afd`]*

**This first focus can go wrong on a noisy picture.** Far from focus the scores are random, and five falling ones in a row stop the search too early. It still reports success. **Press focus a second time:** that one starts from a table and was right every time at the tested magnification (code 50). *[E: `first_focus`]* [Why](6-algorithms.md#full-search-objective)

**After that**, the search range depends on what changed. *[F: EBA7A]*

| Change since the last focus | Search |
|---|---|
| Objective setting moved less than 3 | Finest. Medium if the last one was already the finest |
| Moved 3–4, or magnification or condenser changed | Medium |
| Moved 5–7 | Fast focus coil, then medium |
| Moved 8 or more, kV changed, low contrast | Full, by magnification and working distance |
| Z sensor and EOS (1F00) disagree by 6 mm or more, or one is out of range | Full |
| **Z sensor distance changed by 0.3 mm or more. One step of the sensor is 0.32 mm** | Full |

**HT off and on, another vacuum mode, another detector and a lens reset do not cause a full search,** although the program tries to. They set the level to "full", but the next focus calculates it again. If the objective was not moved, it even gets the *narrowest* search. *[F: EC83A, EBA7A; E: `level_messages`]* **If the picture is far out of focus after one of these, turn the focus by 8 objective steps or more, then press AFD.**

The fine search does not use the objective lens. It uses the **fast focus coil** (AFC, lens board address 08), because that reacts faster (I). It then moves the objective so that the coil returns to its middle. One objective step equals 19 to 28 coil steps (decimal), depending on the working distance. *[F: E2E10, E2040]* Both 9000 (coil) and 8900 (objective) are sent.

A separate, wider search was planned for a sensor out of range, but a comparison error makes it unreachable. *[F: EBB97–EBBAD]*

In the emulator the finest search takes about 1.6 s and the full one 2.2 to 4 s. *[E: `focus_levels`]* A detector other than SEI has slightly different limits, and no wide first search.

The magnification limits of the full search are codes 42 (×2000) and 72 (×70,000). *[F: EB8E6; D: `_MAG.DAT`]*

### Focus also moves the stigmators

**While it changes the objective, the program sets the stigmators too.** It uses the same formula as EOS: stigmator = table value for the kV and distance (interpolated between the columns) + the correction that was set by hand or by the stigmator function. The correction stays the same. *[F: F7F2C; E: `stig_follows`]*

- With 2048 (800) in every entry, as on the 5.26 disc, nothing moves. **With the table of 2002 the stigmators follow the working distance.**
- **After the PC has loaded the table (1F06), focus needs this order: a lens or kV report first (8900 or 80xx), then 8A00 and 8B00.** The program starts with a table of zeros. At the first lens or kV report it adds the whole new table value to the stigmators, and only 8A00 and 8B00 after it put that right. In the wrong order the stigmators go to their ends (FFF/000), and **every focus after that misses, by about 170 counts at 20 mm.** *[E: `stig_follows`]*
- **A normal start is safe.** A replay of the real start-up lists of 5.26 and 4.04 into EOS V1.34, and of 4.04 into EOS V1.23, gives the right order: the PC sends the lens setting first and the stigmators at the end. *[E: `pc_start.py`]* The danger is a restart of the V50 alone, or your own software. (I)

### Wrong height sensor

**With a dead sensor (code stuck at 00 or FF), focus depends on the magnification:** *[F: EBB97, EB8E6; E: `dead_sensor`]*

| Magnification | What happens |
|---|---|
| ×2,000 to just below ×70,000 (codes 42 to 71) | Every focus is the wide search over the whole range. Slow. Mostly right, but it can stop too early on a noisy picture, like the first focus after power-up |
| Below ×2,000, and from ×70,000 up | **Every focus except the first after power-up misses.** It ends 270 to 1500 objective steps too high at 20 mm. The first is the wide search, so it is as good as without the fault. **With a backscatter detector there is no such first search, and every focus misses** *[E: `dead_sensor_backscatter`]*. The program searches around the setting for 0 mm. It still reports success |

The cause is a programming fault. "No distance" is stored as −1 and should start the wide search, but the comparison takes −1 as a large number and starts the normal full search. **Until the sensor is repaired, use automatic focus between ×2,000 and ×70,000,** or focus by hand.

**A sensor that gives a believable but wrong distance also makes focus miss:** with 55 mm shown and 10 mm real, focus ended far off each time after the first. *[E: `distances_and_kv`]* How much error it accepts depends on the magnification: *[E: `sensor_error`]*

| Height sensor wrong by | Focus at 10 and 20 mm |
|---|---|
| 3 mm | Right at every magnification |
| 8 mm | Right up to ×18,000, not certain above |
| 12 mm | Right at ×5,800, wrong at ×185,000 |

**To check, measure the sensor with a meter,** see the next section.

**If contrast and stigmator are bad too,** the fault is not the sensor but [the A/D converter U58](3-troubleshooting.md), which reads both.

### The height sensor is a potentiometer

**VR1 has three wires: 2 V on one end, ground on the other, the slider to CD12 pin 3.** *[S: sheets 18 and 22]* Its full travel corresponds to **55 mm**. Three things agree: the circuit gives 170 steps of the A/D converter for 2 V, the program's formula gives 170 steps for 55 mm, and `ADJUST.INI` holds the gain (153) that this needs. *[C; F; D]*

| Height, mm | 5 | 10 | 20 | 30 | 48 |
|---|---|---|---|---|---|
| CD12 pin 3, V | 1.82 | 1.64 | 1.27 | 0.91 | 0.25 |
| CD TP3, V | −0.81 | −0.63 | −0.27 | +0.10 | +0.75 |

*[C; E: `sensor_wires`]* 1 mm is 36 mV. **The change from one height to another is more reliable than the single value,** because the offset is adjusted for each machine. With the offset of 2002 (130 instead of 125) pin 3 is about 0.04 V higher.

| Fault | Pin 3 | What the program does |
|---|---|---|
| Unplugged, or the 2 V wire (red) or slider wire (white) open | 0 V | About 56 mm. 52 mm or more counts as **no sensor**, 3F00. Same as a dead sensor, see above |
| **Ground wire (green) open** | 2 V | **Taken for a real 5 mm,** 3F05 at every height. Focus misses at medium and high magnification |
| Worn track | Jumps while the stage moves | Full search each time, or a miss |

*[C; E: `sensor_wires`]* **Test with the power on:** pin 5 must have 2.0 V, and pin 3 must rise smoothly while the stage goes up. **Plug and unplug only with the power off,** as the manual says.

**Do not start the calibration (1E14 1401) with the sensor unplugged or away from 20 mm.** It then stores offset 00, and the program finds no distance at 20 mm. Write down `[ZSENSOR]` in `adjust.ini` first. *[F; C]*

### Magnification matters

Focus error in objective steps in the emulator. The sample is invented, so take the pattern, not the numbers. *[E: `magnifications`]*

| Magnification (code) | Distance | First focus (wide) | Second (full) | Third (fine) |
|---|---|---|---|---|
| ×100 (18) | 10 mm | 2 | -8 | -5 |
| ×100 (18) | 20 mm | 2 | -2 | -3 |
| ×1,900 (41) | 10 mm | 0 | 0 | 0 |
| ×1,900 (41) | 20 mm | 0 | -1 | 0 |
| ×18,200 (60) | 10 mm | 0 | 0 | 0 |
| ×18,200 (60) | 20 mm | 0 | 0 | 0 |
| ×70,000 (72) | 10 mm | **-1079** | 0 | 0 |
| ×70,000 (72) | 20 mm | 0 | 0 | 0 |
| ×184,700 (80) | 10 mm | **-1079** | 0 | 0 |
| ×184,700 (80) | 20 mm | 0 | 0 | 0 |
| ×300,000 (87) | 10 mm | **-1079** | **-196** | **-192** |
| ×300,000 (87) | 20 mm | **-554** | 0 | 0 |

- **Below about ×1,000 the focus is only rough,** because the depth of focus is large.
- **At high magnification the first focus after power-up can fail, here from ×70,000 at 10 mm.** Far from focus nothing is visible, and five falling scores stop the search. The second one was right up to code 80.
- **At ×300,000 and a short distance no search was right.** The peak is probably narrower than one step (I).

**Focus first at about ×2,000 to ×10,000, then at the final magnification** (I).

## ASD, stigmator

*[F: E791A, E781C, EE2BA; E: `asd`, `asd_own_start`]*

Unchanged from V1.24.

1. Take the start value from a table of 8 kV ranges × 7 working distance ranges. **The present setting is not used.** An empty entry counts as 800.
2. Try a 6 × 6 grid around it: X and Y from −A0 to +A0 in steps of 40.
3. Set the best pair and send 8A00 and 8B00.

- There is no finer search. The result is always one of the 36 grid points, so it can be up to half a step (20) off.
- **It never tries the table value itself,** only 20 above and below it. Stigmators that were already right get 20 worse on both axes. *[E: `stig_grid`]* Use it to correct a visible error, not to improve a good picture.
- **It is most reliable at about ×500 to ×1,000.** There the result was at most 16 off at 8 and 20 mm, even with the focus 10 objective steps wrong. At 40 mm that focus error costs one step of the search (64). At ×185,000 and more it can end more than 100 off with perfect focus, because the peak is narrower than one step of the search. The sample in the emulator is invented, so the exact limits will differ on a real one. *[E: `stig_magnifications`]*
- It does not focus. Focus first.
- The PC loads the table with 1F06. It is empty after power-up. *[F: EE24E]*

| Table | Ranges |
|---|---|
| kV | 30–26, 25–21, 20–16, 15–11, 10–6, 5–1.1, 1.0–0.6, 0.5 or less |
| Working distance, mm | 0–7, 8–14, 15–19, 20–29, 30–37, 38–44, 45–60 |

### The table of 2002

Filipe's PC had an adjusted table in `stigma.ini` in 2002. The 5.26 disc installs 2048 (800) almost everywhere. The search reaches A0 (160) from the table value. **So with the table of the 5.26 disc, 27 of the 56 settings of 2002 cannot be reached.** X, Y = this axis is too far away: *[D: [2002 values](../../../sem-ffy00-adjustment-2002.md); C: more than 192 from the 5.26 value; E: `stig_2002`]*

| kV | 6 mm | 8 | 15 | 20 | 30 | 38 | 48 |
|---|---|---|---|---|---|---|---|
| 30 | Y | Y | X | X | X | X, Y | X, Y |
| 25 | | | X | X | X | X, Y | X, Y |
| 20 | | | X | X | X | X | X, Y |
| 15 | | | | X | X | X | X, Y |
| 10 | | | | | | | Y |
| 5 | | | | | | | Y |
| 1.0 and 0.5 | | | | | | Y | Y |

**If the automatic stigmator is always wrong at 15 to 30 kV, look at `stigma.ini` on the PC first.** If it holds 2048 everywhere, the old values are worth trying. The column may have been changed since 2002, so check the result by eye.

## Gun alignment

*[F: EC860, E9D50, E95E6, E8E1A, E922E, E7BF0; E: `gun`, `gun_4191`, `gun_filament`, `gun_align`]*

V2.05 has three commands. V1.24 ran the full alignment for all of them.

| Command | Does | Answers |
|---|---|---|
| 4101, 4191 | Everything: tilt, shift, filament | 4104, 4102; 4194, 4192 |
| 41A1 | Filament only | 41A4, 41A2 |
| 41B1 | Tilt and shift only, then ACB | 41B4, 41B2 |

### Who sends them

The PC does not send 41xx. It asks the HT board to test the filament. The HT board's "filament is good" message is what starts this program.

```mermaid
sequenceDiagram
  participant PC
  participant HT
  participant V50
  PC->>HT: 6180, 61A0 or 61B0
  alt filament has current
    HT->>V50: 4101, 41A1 or 41B1
    V50->>PC: 41x4 started, 41x2 finished
  else no current
    HT->>PC: 61FF, and nothing is started
  end
```

*[[HT V1.21](../../BJ-high-voltage/HT-V1.21/2-operation.md#filament-test-61xx); PC functions StartAGC, StartAFS and StartAGA in `SEM32.DLL`, D: 10002EBC, 10003047, 1000315A]*

### The model name in the PC decides

**After 3E01 all of these commands do only the filament. Tilt and shift are never searched.** They still report "finished". *[F: E9D50; E: `gun_model_5610`]*

PC software 5.26 sends 3E00 or 3E01 once, at start-up. It is meant for EOS, but every board hears it. The choice comes from `Type` in the section `[System]` of `sem.ini`: *[D: `SEM32.DLL` 1002A157; checked by running its start-up with each name]*

| Type | Sent | Gun alignment |
|---|---|---|
| JSM-5600 | 3E00 | Complete |
| JSM-5500, **JSM-5610**, JSM-5510 | 3E01 | **Filament only** |

**The disc in this project installs `Type=JSM-5610`.** Filipe's microscope is a JSM-5600LV whose lens board has gun alignment, so check this line on the PC. The same message changes [how EOS ramps the lenses at a kV change](../EOS-V1.34/2-operation.md#changing-kv).

### Steps of the full alignment

1. Change the kV if needed, see below. Give the bus back, send the kV code, wait for 4702 for up to about 4 s, take the bus again.
2. Filament setting C8, condenser 369, gun tilt and shift to the middle (80).
3. **Tilt:** a 16 × 16 grid over the whole range, then an 8 × 8 grid in steps of 8, one more grid that adds nothing because of a [scaling fault](6-algorithms.md#order), then single lines. Lowest A/D average (brightest picture) wins.
4. **Shift:** condenser 065, then lines in X, Y and X again. **Only 70 to 9F is searched.**
5. **Filament:** lowered from C8 by 2, 47 times, down to 6C. It takes the setting just below the point where a fifth of the brightness range is lost.
6. Back to the old kV. Sends 5B04 ([no effect](4-firmware.md#message-5b04)), then 84, 86 (tilt X, Y), 85, 87 (shift X, Y), brightness, contrast and condenser.

41A1 does step 5 with condenser 297, followed by ACB. 41B1 does steps 3 and 4 with the filament left as it is, then step 6 and ACB. *[F: E94DA, E99DC]*

### Which kV it uses

| Command | Set kV is 5 kV or more | Set kV is below 5 kV |
|---|---|---|
| 4101, 4191 with 6A00 (start value) | **30 kV** | **30 kV** |
| 4101, 4191 with 6A01 | Stays | 5 kV (code 19) |
| 41A1, 41B1, and all after 3E01 | Stays | 5 kV |

Afterwards it goes back to the old kV. *[F: E95E6, E94DA, E99DC; E: `gun`, `gun_5kv`, `gun_filament`]* PC software 5.26 sends 6A00 at start-up. It takes the value from `AGCTYPE` in `seminfo.ini`, normally 0. *[D: start-up list line 335 in the [PC link](../../../Communication/pc-to-hardware/listings/start-up-5.26.txt)]*

### Stop and failure

**A message equal to 5B01 stops the gun alignment.** *[F: E86C4, start value of 0040:019E]* **The old tilt, shift and filament do not come back.** They end at 80, or at what was found so far. If the stop comes just after the kV change, the filament stays at C8, the highest value of the search. *[E: `gun_stop`]* [Table](6-algorithms.md#stop-5b01-and-what-is-left-behind)

If there is no beam, it still finishes, and sends whatever values came out. In the emulator the tilt went to 0F, near the end of its range. *[E: `gun_no_beam`]*

## Working distance from the Z sensor

The main loop samples the Z sensor all the time and sends **3Fxx**, the distance in mm, when it changes. *[F: EA48A, EA75E; E: `working_distance`]*

| A/D code (hex) | 20 or less | 40 | 60 | 80 | A0 | C0 | FF |
|---|---|---|---|---|---|---|---|
| Distance, mm | 0 | 48 | 37 | 27 | 17 | 6 | 0 |

Distance = 55 − (code − 43) × 0.3235, all decimal, so one step of the code is 0.32 mm. Usable readings are limited to 5–48 mm. A reading outside the sensor's range gives 0. **7801, 7802 or 7803 makes the program use a fixed 20 mm for its own searches.** New: 7804 uses the sensor and subtracts 12.5 mm. *[F: EA584, EA6BA; E: `z_offset`]* PC software 5.26 sends the type at start-up, from `TYPE` under `[STAGE]` in `seminfo.ini`: STD 7800, CRU 7801, TSLD 7802, HS 7803. It never sends 7804. *[D: `SEM32.DLL` 1000966C, 10009370]* This is not the distance that EOS sends as 1F00, which is calculated from the lens current.

## Line scan

5901 starts it. The program sends 5904, then blocks of 16 samples as 6Bxx messages, 40 blocks for each line, then 5902. The high byte of the second word of 7204 is the number of lines, 0 = without end. *[E: `scan_lines`]* *[F: ECB02, F1FA4; E: `line_scan`]* Automatic functions are refused meanwhile.
