# Before the first HT ON with a new or restored PC

A wrong settings file can heat the filament to its maximum at every HT ON. The check below takes two minutes and is done with HT off. It holds for 5.26 and 4.04.

> **⚠ Filipe's machine: not yet.** Ground wires are missing. [First fit and check them](../../Boards/BJ-high-voltage/HT-V1.21/README.md).

**Tried only on a [simulated microscope](../tools/virtual-sem/README.md),** never on a real one.

## The check

**1. With the JEOL software closed, look at the files in the Windows folder**

| File | Look at | Good | If not |
|---|---|---|---|
| `seminfo.ini` | `[GUN]`, line `FILAMENT` | **0** | Set it to 0 and save |
| `seminfo.ini` | Properties, "Read-only" | Not ticked | Untick it. **This is what makes a high value come back every time** |
| `gunbias.ini` | The numbers | Those of this microscope. [Filipe's, from the floppy](../JSM-5600-floppies/README.md#gun-bias) | Copy the file from the backup |
| `semmgr.ini` (5.26) | `[GUNBIAS] LOAD` | `ON`, or no such line | With `OFF` the HT board uses its built-in table |

**2. Start the software, leave HT off, and open the Gun window**

- **The filament slider must be at the left end.** It shows the stored value before HT is on.
- If it is not, move it to the left end now. This works with HT off. *[E: virtual-sem, 5.26]*
- Untick the box that switches HT on by itself after the pump-down.

**3. Test that the software can save**

Move the slider a little to the right, then close the software and look at `seminfo.ini`. `FILAMENT` must have changed. Then set it to 0 again. **If it did not change, do not use HT.** See [why](#why-it-can-come-back-at-every-start).

**4. HT ON**

- Keep the Gun window open. With the slider at the left, expect only a small load current, about 1 µA per kV. *[C, [sources](../../Research/high-voltage.md#load-current-what-is-normal)]*
- Raise the filament slowly by hand. Do not use Auto the first time. *[I]*
- Stop at the [normal load current](14-normal-values.md#load-current-for-each-voltage), about 85 µA at 15 to 30 kV and less below.
- **Too high? Move the slider left, wait 3 s, then HT OFF.** The wait avoids a [fault of the HT board](../../Boards/BJ-high-voltage/HT-V1.21/README.md#read-this-first-the-filament-can-stay-at-full-heat-after-ht-off).

**You cannot react in time if the value is wrong.** The HT board goes from 0 to the maximum in about 2.5 s. *[F]* So steps 1 and 2 are the protection, not a quick hand.

**The 150 µA switch-off does not protect the filament.** It watches the load current, not the heat. In the paper below, filaments burnt at a little over 130 µA.

## Every day

**Move the filament slider to the left end before you close the software.** The position stays in the file, also after a normal exit, and the next HT ON goes straight back to it. This matters most before you fit a new filament.

## What the software does

1. Each time the microscope reports a filament setting, the software writes it to `seminfo.ini`. *[SEMMGR32 401375, case 12; E]*
2. At every start it sends that number to the HT board, message `01nn`, whether HT is on or off. *[SEM32 5.26 1002F569, 4.04 10028143; E]*
3. HT ON sends no filament value. The HT board goes by itself to the setting it already has. *[E; F]*

| Tried in the simulator | Filament sent at the start |
|---|---|
| 5.26 with the files from the disc | 0 |
| `seminfo.ini` missing | 0 |
| Filament at 176, HT on, **normal exit**, start again | **176** |
| `FILAMENT=255` | **255, the maximum** |
| `FILAMENT=255` and the file read-only. Slider lowered by hand, exit, start again | **255 again** |
| `FILAMENT=300` | 44. Only the low byte is used |
| 4.04 with `FILAMENT=200` | 200 |

- **`GENERAL.USR` also has a line `FILAMENT`. It is not used at the start.** 255 there sent 0. *[E, 5.26]* So the [backup floppy](../JSM-5600-floppies/README.md) cannot bring a filament value back: it has no `seminfo.ini`.
- **A full copy of an old disk can.** The two disk backups of 2002 hold 156 and 128.
- Choosing another user while the software runs sends neither filament nor gun bias. *[SEM32 1002B050, code only]*

### Why it can come back at every start

The file keeps its old value if the software may not write to it:

- the file is read-only, *[E]*
- or the Windows user has no right to write in the Windows folder. *[I]*

Windows Vista and 7 can also [redirect such files](https://learn.microsoft.com/en-us/archive/blogs/patricka/tales-of-application-compatibility-weirdness-demystifying-uac-virtualization) to a private copy for each user, under `AppData\Local\VirtualStore\Windows`. Then the file you edit may not be the one the software reads. *[I, not tried]* Look there too.

### Gun bias, the second value to check

Bias limits the current from the filament. It does not change the heat. The table is sent at every start.

| Table | Coarse bias at 30 / 10 / 5 / 3 kV | Effect on Filipe's microscope *[I]* |
|---|---|---|
| Filipe's, floppy | 99 / 40 / 24 / 15 | Right |
| Example on the 5.26 disc | 120 / 29 / 5 / 0 | **Too little bias at 10 kV and below:** more load current |
| File missing | 128 / 128 / 128 / 128 | Too much: low load current, dark picture |

*[E: virtual-sem; SEM32 1001082A]*

**Do not turn up the filament to make up for a dark picture with a wrong table.** Correct the table first.

## The report behind this page

A [2024 paper about a JSM-6360](../../Research/owners-and-repairs.md#filaments-burning-out-after-a-new-pc): after a PC change the program set the filament to maximum at every start, over 130 µA, and new filaments burnt at once. Matching the settings of the new PC cured it. The paper does not name the setting.

**Our reading: a high `FILAMENT` in `seminfo.ini` that could not be overwritten.** It is the only stored filament value that we found 5.26 and 4.04 sending at the start, and it explains why lowering by hand helped only until the next start. **Not proven:** the JSM-6360 has other software, and a wrong bias table may have added to it. *[I]*
