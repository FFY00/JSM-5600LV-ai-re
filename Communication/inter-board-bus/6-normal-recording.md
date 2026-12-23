# What a normal recording looks like

Use this page to compare a recording from the microscope with a healthy one. How to record: [listen to the bus](5-troubleshooting.md#listen-to-the-bus).

**Quickest way:** let the program compare. It says what the machine did, what is normal and what is not:

```bash
python3 buscheck.py bus.bin
```

> **Nobody has recorded a real bus yet.** Everything here comes from the [virtual microscope](../virtual-microscope/README.md): JEOL's PC library 5.26 and the real board programs with the versions of Filipe's machine, except EVAC, where V2.01 is used. *[E: `sessions.py`]*
>
> - **Trust the order and the values.** They come from the programs.
> - **Trust times between messages** to about 10 %.
> - **Do not trust times that depend on the machine:** pressures, currents, how long a pump-down takes, pictures. The pumps, the filament and the picture are invented.

## The first check: numbers

| What | Normal | Not normal |
|---|---|---|
| One quiet round, all boards once | 31 to 33 ms with 6 boards, 36 to 38 ms with 7 | More than twice that |
| Longest silence once the bus runs | 31 ms | More than 0.2 s |
| `F9` (refusals) while the PC loads its settings | None, up to about 1 for 3 messages, [depending on the processor speed](#power-on). Only in the first minute | |
| `F9` later | None in 151 messages of a day with imaging, automatic functions, vent and pump-down, and none in 1007 messages of ten minutes of mixed work | The same message with `F9` again and again: a board hangs |
| New log-in (`FA`) after the start | None, or one of 0.2 s in some minutes. [Why](#short-interruptions) | One that takes seconds: a board restarted |
| Damaged messages | None | Any. Look at plugs, cable and terminator |

**A real line has noise that the simulation lacks.** A few damaged bytes in an hour would not be alarming. *[I]*

## Power on

PC and diffusion pump already on, settings from the 2002 floppy of Filipe's machine. Times from switching the boards on.

| Time | What | Bytes to look for |
|---|---|---|
| 0–5.6 s | FIS is not ready. The others ask for a log-in | `FA`, often garbled |
| 5.6–7.4 s | FIS searches for boards | `FB 21`, `FB 22` ... `FB 7F` |
| 7.4 s | Log-in finished: FIS, AUTO, EOS, HT, EVAC, LV | `FB FD`, the list, `FE` |
| 7.5–8.2 s | Each board reports its state without being asked | EOS: `4F80 8580 8780 8480 8680 9500 8800 8900 8901 9000 772F`. AUTO: `3Fnn`. LV: `7107 7186`. EVAC: `6300 78FF` |
| 8.5–9.1 s | FIS asks EVAC | `7800`, `63FF`, `65FF`, `64FF`. Answers `7880`, `630n`, `65nn`, `6400` |
| 9–42 s | The PC loads its tables: backscatter, LV, calibration, bias | `1Cnn`, `7140`, `1Enn`, `1F01`, with most of the `F9` |
| 42 s | The PC sets the last kV | `00nn`, answers `4704 6000 4704` from EOS, `80nn` from HT |
| 42–50 s | Versions of all boards. **The boards that are missing (`6F23`, `6F30`, `6F32`, `6F33`) are asked 16 times each** | `6Fnn`, answers `EF` with number and date. AUTO answers every question with its own `EF21`, about 75 times |

At a normal exit the PC reads the LV table back: `7141 FF`, answered by about 50 `71C1`.

**All of it: 939 messages and 103 refusals in 52 s.** The time depends on the size of the settings and on the PC.

**The log-in time and the number of refusals depend on how fast the V50 processors of FIS and AUTO really are.** NEC's clock tables give about 0.83 µs for an average instruction of FIS, which is **1.2 in this table and our best estimate.** *[C: [real times](../../Boards/NM-image-processor/FIS-V1.32/2-operation.md#real-times), V1.32, not counted for AUTO]* The same start with other speeds: *[E: `V50_SPEED`, whole system]*

| V50 speed in the simulation | First turn at | Messages | Refused (`F9`) |
|---|---|---|---|
| Half | 13.1 s | 1326 | 409 |
| Normal, 1 million instructions per second | 7.4 s | 939 | 103 |
| **1.2 times, best estimate** | **6.5 s** | **870** | **62** |
| Double | 4.6 s | 778 | **0** |

So anything from no refusal to about 400 is normal while the PC loads its tables. Every refused message is repeated, and FIS delivered the same commands at half, normal and double speed.

The real time can lie on either side of 6.5 s: small waits are not in the calculation, and filling memory is faster than in the simulation.

With the PC off, everything after 9 s is missing.

**The pump-down runs at the same time and does not wait for the PC:**

| Message from EVAC | Meaning | In the simulation |
|---|---|---|
| `6300` | Starting or locked | 7.5 s |
| `6302` | PRE EVAC | 10.2 s |
| `6303` | EVAC | 23.9 s |
| `6304` | HT READY | 49 s |

**A real JSM-5600 needs much longer:** 96 s from `6302` to `6303`, and more than 125 s from there to `6304`, which the recording did not reach. *[[Recording by someone else](../pc-to-hardware/6-real-recording.md#times), unknown EVAC version]* A cold diffusion pump adds its warm-up. **Without `6304`, HT ON does nothing.** If the list stops at one step, look up that step in the [FH pages](../../Boards/FH-vacuum/README.md).

## Changing the kV

**The PC sends the kV twice, about 1.1 s apart.** The second start interrupts the first. That is normal.

```
52.42  FIS   000A        set kV code 0A = 20 kV
52.46  EOS   4704        beam blanked
52.52  EOS   6000        kV change: start
52.57  EOS   4704
52.63  EOS   9000 0800   fast focus coil
52.69  EOS   4804        lens reset started
53.19  EOS   1F00 001F   working distance
53.25  EOS   6800 5DF2
53.31  EOS   8A00 0787   stigmator
53.36  EOS   8B00 06B3
53.53  FIS   000A        again, and EOS starts again
54.04  HT    800A        the HT board has the kV now
54.55  HT    824B 835F   gun bias for this kV
55.60  EOS   4802        lens reset finished
56.56  EOS   4702        beam on
```

- **`80nn` from HT must have the same number as `00nn`.** If it is missing, the HT board did not take the kV: do not switch HT on.
- The kV codes are in the [message list](3-messages.md).

## High voltage on and off

| Time after the command | Message | Meaning |
|---|---|---|
| 0 | `4001` from FIS | HT ON |
| 0.04 s | `4004` from HT | HT is on |
| 0.3 s | `6101` from HT | Filament current present. Only if the filament is not at 0 |
| every 0.3 s while it changes | `62nn` from HT | Load current, µA = value × 0.78 |
| about 1 s | `81nn` from HT | Filament setting reached |
| | | |
| 0 | `4000` from FIS | HT OFF |
| 0.03 s | `4002` from HT | HT is off |
| 0.1 s | `6100` from HT | No filament current |

**No answer to `4001`** means that the HT board refused. Usual reason: HT READY is open. It gives no message for that.

**`62C2` or more is above 150 µA.** The PC must send `4000` about half a second later. *[E: `overcurrent`]*

## Imaging

| You do | On the bus |
|---|---|
| Change the scan speed | `5600`, `7031`, `5103` → `5183`, `4B0n` → `4B8n` |
| Freeze | `5601`, `4701` → `4704` |
| Unfreeze | `5600`, `7031`, `4700` → `4702`, `5103` → `5183`, `4B0n` → `4B8n` |
| Change the magnification | `0Dnn` → `8Dnn`, up to twice |
| Focus | `0900 nnnn` → `8900 nnnn`, 0.8 s later `1F00` and `6800` (working distance), then `8A00`, `8B00` (stigmator) |

**With nothing touched, the bus carries only turns:** `31 25 24 22 21 20`, over and over. An image makes no traffic, it does not travel on this bus.

## Automatic functions

All three have the same frame. The part in the middle depends on the picture.

```
FIS   5601               freeze
FIS   5201 / 5301 / 5401 contrast / focus / stigmator
AUTO  5D01   EOS 5D04    AUTO takes over the outputs of EOS
AUTO  5204 / 5304 / 5404 started
      ... silence, only turns ...
AUTO  results:           contrast 9500 9600, focus 8900, stigmator 8A00 8B00
AUTO  5D00   EOS 5D02    EOS has its outputs back
AUTO  4B0n   EOS 4B8n    scan mode back
AUTO  5202 / 5302 / 5402 finished
```

| Function | In the simulation |
|---|---|
| Contrast | 7 s |
| Focus | 24 s |
| Stigmator | 5 s |

- **"Finished" does not mean "good".** AUTO never reports a failure. Compare the picture.
- **"Started" without "finished"** for more than two minutes: AUTO waits for the scan. The boards still take turns, and HT stays on. Look at the scan generator, then reset the CD board. *[E: `auto_hangs`]*
- **Do not change kV, HT, detector or magnification while one runs.** AUTO loses the change. *[from the [AUTO pages](../../Boards/CD-electron-optics/README.md)]*

## Low vacuum

| Step | On the bus |
|---|---|
| Low vacuum on | `4401` → `4404` from EVAC. LV opens the inlet: `7104 0001` |
| Pressure wanted | `7105 nnnn` → `7185 nnnn`, then `7108 0001` (rising) or `7108 FFFF` (falling), `7101 0004` (searching) |
| Pressure reached | `7108 0000` |
| Pressure on the way | `7107 nnnn` |
| High vacuum again | `4400` → `4402` from EVAC, `7104 0000`, then PRE EVAC, EVAC and HT READY as after power-on |

## Vent and pump down

**Vent:** `4301` → `4304` after 0.04 s. HT READY opens at once. `6305` after 3.8 s: EVAC has closed the valves and starts to vent. EVAC sends no message while air comes in.

**If HT was still on**, the HT board switches off by itself, before any valve moves: `4002 6100 4002`. *[E: `vent_ht_on`]* **If `4002` does not come after `4304`, HT is still on. Switch it off.** That is what a READY contact stuck closed looks like. *[E: `ready_stuck`]*

**Pump down:** `4201` → `4204`, then `6302` after 3.5 s, `6303`, `6304`.

## Short interruptions

In the simulation a board sometimes loses its turn. It looks like this and is over in 0.2 s:

```
... 24 22 FF  22  22  22  22  22  22  22  22  22  FA ...
```

**Cause:** the board before it lets go of the line too late. After its last byte an H8 board starts one more, unused byte, and switches its driver off in the interrupt that follows. If its 0.1 s timer interrupt runs at that moment, the driver stays on about 80 µs longer, and the start of the unused byte gets out as a short pulse. The next board takes the pulse for another sender and backs off. *[E: traced with HT V1.21 before EOS V1.34; F: HT V1.21 1218, EOS V1.34 16FC]*

It happened 6 times in 1600 s of a quiet machine: EOS after HT, and EVAC after LV. HT stayed on. **How often the real machine does it is unknown.** The pulse counts only if it is longer than half a bit, 52 µs, and the simulated processor speed is not exact enough for that. Count them in a long recording.

## What faults look like

The [table of failures](5-troubleshooting.md#what-each-failure-looks-like) has the bus side. These are the ones that need care, because **the PC shows nothing or something wrong:**

| What happens | On the bus | What the PC shows |
|---|---|---|
| **The HT board restarts** | `24` ten times, log-in, and **no** `4002` | "HT on", though it is off. [Danger](5-troubleshooting.md#an-ht-board-that-restarts-does-not-say-so) |
| **FIS restarts while HT is on** | Silence of 3 s or more, then a full log-in | "Disconnected!!", and the window closes. After the program is started again: "HT Ready", so off, **though it is on**. [Danger](5-troubleshooting.md#fis-restarts-while-ht-is-on) |
| EOS or AUTO restarts | `22` or `21` ten times, log-in after 2 s, EOS sends its start list again | Nothing. HT stays on |
| The LV board dies | `31` ten times, then log-ins for ever | Nothing. **HT stays on, and no command arrives any more** |
| The filament breaks | `6100`, `6200` | HT stays on, load current 0 |
| Cooling water stops | EVAC opens HT READY, `4002`, then `6303`, `6401` | Vacuum fault 01 |
| The SCSI cable comes out | Nothing. The bus runs on | "Disconnected". **HT stays on** |

*[E: the sessions of the [virtual microscope](../virtual-microscope/README.md)]*

## Compare with the examples

The virtual microscope wrote complete recordings and time lines. See [its listings](../virtual-microscope/README.md#sessions).
