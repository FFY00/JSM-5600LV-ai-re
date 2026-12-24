# The bus between the boards

The circuit boards of the microscope talk over one shared RS485 line. This is the single reference for it: wiring, the way boards take turns, every known message, version differences and fault finding.

**The microscope does not respond, or one board seems to stop all others? Go to [5-troubleshooting.md](5-troubleshooting.md).**

> ## ⚠ Listen only
>
> A single wrong byte can stop the bus, and some messages switch on the high voltage or open the vacuum system. **Never send on this bus on a running microscope.** Connecting an adapter: [listen to the bus](5-troubleshooting.md#listen-to-the-bus).

| File | Contents |
|---|---|
| [1-wiring.md](1-wiring.md) | Cables, pins, polarity, terminator, LEDs |
| [2-protocol.md](2-protocol.md) | Addresses, turns, log-in, message format, errors, timing |
| [3-messages.md](3-messages.md) | Every message: who sends it, who acts on it, value, answer |
| [4-versions.md](4-versions.md) | Differences between firmware versions, terminus' set and Filipe's set |
| [5-troubleshooting.md](5-troubleshooting.md) | What each failure looks like, and how to listen |
| [6-normal-recording.md](6-normal-recording.md) | **What a healthy recording looks like**, situation by situation |
| [listings/](listings/) | Results of the simulations and a sample recording |
| [tools/](tools/) | The simulated bus. The decoder is [`Tools/busdecode.py`](../../Tools/busdecode.py) |

## In short

- **It is a token bus.** One board at a time has the turn, may send one message, and then names the next board. The master is the FIS processor. It decides the order at start-up.
- **9600 baud, 8N1**, two wires, all boards in parallel.
- **Messages have no destination.** Every board hears every message and picks out what it knows.
- **A quiet round takes about 27 ms with 5 boards** and 38 ms with 7. *[E: `round_time`]*

| Address (hex) | Board | Must be present? |
|---|---|---|
| 20 | **FIS**, the master | Yes |
| 21 | AUTO, automatic functions (CD board) | Yes |
| 22 | EOS, electron optics (CD board) | Yes |
| 24 | HT, high voltage (BJ board) | Yes |
| 25 | EVAC, vacuum (FH board) | Yes |
| 31 | LV, low vacuum (FP board) | No |
| 32 | OPTION, the ACU (AT board) | No |
| 23, 30, 33 | PANEL, PRD (photo), LBG (LaB6 gun). No firmware known | No |

**What the LBG board does, from the other programs:** it runs the LaB6 gun with its own pump: valves VT1 and VT3, gun pressure, ion pump. EVAC asks it before pumping or venting when [S2-3 is ON](../pc-to-hardware/3-running.md#with-s2-3-on), EOS blanks the beam unless VT3 is in state 1, and HT takes the filament type from it. FIS collects its values, and the PC reads them together with command `C7 00`. *[F 3.14: F7D9A, F41D0; D: SEM32 1000FE25, `sem_GetLbgStatus`; that these messages come from the LBG is I]*

*[Names: FIS stores the version of each address under that name; E: `board_names`]*

**The operation panel (OKB, HJ board) is not on this bus.** It has its own RS-232 cable to the PC.

**The FIS processor is on the NM board in terminus' microscope (V1.32) and on the NP board in Filipe's (V3.14).** They treat errors differently. See [versions](4-versions.md).

## Key findings

1. **One missing board stops everything.** Without EOS, HT, AUTO or EVAC the bus never starts. *[F: F1FD3; E: `missing_*`]*
2. **An optional board that dies later also stops everything**, until it comes back or FIS is reset. *[E: `optional_dies`]*
3. **The bus shows which board is missing.** The last address after `FB` before the pattern repeats. See the [table](5-troubleshooting.md#find-the-missing-board).
4. **A message damaged for all boards is lost without a trace if an H8 board (EOS, HT, EVAC, LV, ACU) sent it.** **Filipe's FIS V3.14 and AUTO V2.05 lose theirs in the same way.** Only the old FIS V1.32 and AUTO V1.24 repeat them. The refusals collide, and these programs ignore a garbled refusal. In the simulation 60 of 60 messages from EOS, HT and EVAC were lost, 24 of 24 from FIS V3.14 and AUTO V2.05, and none of 24 from the old two. *[F: HT V1.18 1340–13A6, FIS V1.32 F840D–F842B, FIS V3.14 FA4A7–FA4BC; E: `repeats_*`]* How often a message is damaged on a real cable is not known.
5. **A hung AUTO processor blocks the bus.** It keeps answering, but refuses every message after about 40. FIS then repeats the same message for ever. *[E: `hung_auto`, `ffy00_hung_auto`]*
6. **A hung EOS stops the bus too, and then HT OFF from the PC does nothing.** It can happen when the image is moved just as the focus wobbler goes off. The key switch to START switches HT off. [What to do](5-troubleshooting.md#ht-is-on-and-the-pc-cannot-switch-it-off). *[E: `eos_hangs`]*
7. **A long message is skipped by boards with a small buffer, without a refusal.** EVAC takes 4 bytes at most. *[F: 8860; E: `long_message`]*
8. **JEOL's + and − are the opposite of the usual A and B.** Pin 2 is A, pin 3 is B. *[S: 15, 19, 21, 44, 59, 62]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware at that address |
| **S: sheet** | Proven. On that sheet of the schematics (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmwares did this together on a [simulated wire](tools/cobus.py). Results in [scenarios.txt](listings/scenarios.txt) |
| **P** | Seen on a photo of terminus' boards |
| **D** | From the PC program |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on a microscope.** The simulation runs the real programs of up to seven boards, but the wire is ideal: no reflections, no noise, and if two drivers fight, the 0 wins. **The speed of the two V50 processors is a guess.** The log-in time and the number of refusals at the start [depend strongly on it](6-normal-recording.md#power-on). The outcome of a normal day and of a restart of FIS or EOS with HT on was the same at half and at double speed. *[E: sessions `start`, `day`, `fis_restarts`, `eos_restarts`]*

**What was compared:** FIS V1.32 and V3.14, AUTO V1.24 and V2.05, EOS V1.23 and V1.34, HT V1.18 and V1.21, EVAC V2.01, LV V1.04 and V1.07, ACU V1.08. EVAC V2.07 only as far as its [incomplete dump](4-versions.md#evac-v207) allows.

## Open questions

| Question | What settles it |
|---|---|
| Where is the terminator when an LV board is fitted? | Look for a resistor on the plugs of FP6 and FP7. Power off, measure pin 2 to pin 3 |
| How often are messages refused in practice? In the simulation: 0 to 409 times while the PC loads its tables, [depending on the processor speed](6-normal-recording.md#power-on), never in about 300 messages of normal work after it | Count `F9` in a long recording |
| Does the LaB6 gun unit (LBG) really answer with `42F4`, `40F4` and so on? No program of it is known *[I]* | A dump of its firmware, or a recording from a microscope with a LaB6 gun |
| How often does a board [lose its turn](6-normal-recording.md#short-interruptions)? | Count `FA` in a long recording |

## Run the simulation

Needs Python 3 with `unicorn`, and `gcc`. Run from the `tools` folder.

```bash
python3 scenarios.py
```
```bash
python3 probe.py EVAC201
```

`scenarios.py` plays all situations, `scenarios.py request` only one. `probe.py` sends all 65,536 possible first words to one board and lists the reactions. `check_messages.py ../listings/probe` compares those with [messages.tsv](messages.tsv). `fis_accepts.py 3.14` or `1.32` does the same with every message routine of FIS.
