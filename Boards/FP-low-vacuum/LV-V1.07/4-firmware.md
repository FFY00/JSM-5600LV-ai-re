# Firmware reference

Addresses are ROM addresses in `Output/Firmware/FFY00/FP/LV-FP-U9-V1.07-PS00015.bin`. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Processor

| Item | Value |
|---|---|
| MCU | H8/338. The EVAC guide has the [memory map and manual link](../../FH-vacuum/EVAC-V2.01/4-firmware.md#processor) |
| Program | 0114–3E43, tables 3E44–4243. The rest is empty (FF) |
| RAM used | F780–F8CA, all cleared at reset (0128) |
| TMR0 | 26.7 ms tick. Compare A: control step |
| TMR1 | 1.67 ms tick. Compare A: gauge and needle search. Compare B: delays |
| A/D | AN0 to AN3 scanned. AN4 alone during start-up |
| Interrupts used | IRQ0, TMR0, TMR1, serial port 0, A/D |
| Watchdog | None in this chip or on the board. A hung program stays hung until reset |

## RS485 messages

Bus address 31. The [bus reference](../../../Communication/inter-board-bus/README.md) covers all boards. The driver is of the same family as [EVAC's](../../FH-vacuum/EVAC-V2.01/4-firmware.md#rs485-bus). Data frames have no destination, so every board hears every message. Numbers are hex. The second word is a 16-bit parameter unless one byte is shown.

### Received

| Message | Meaning | Condition | Address |
|---|---|---|---|
| 4404 / 4402 | LV mode on / off | | 3990, 39C2 |
| 6303, 6304 | EVAC, HT READY: resume | | 3BBA |
| 6305, 4304 | VENT, vent accepted: suspend | | 3C9C |
| 4324 / 4322 | Vent option on / off | | 3D7A, 3D88 |
| 4311 / 4310 | VV2 about to open / close: needle to 255 / back | Vent option on | 3DE4, 3D9A |
| 7104 0004 / 0002 | From EVAC: VV2 closed / open. 0084 and 0082, which EVAC V2.01 sends when it moves VV2 by itself, are ignored ([details](../../../Communication/inter-board-bus/4-versions.md#messages)) | | 3216 |
| 7100 0001 / 0000 | Automatic / manual | | 38D0 |
| 7105 pppp | Target in Pa. 1 = lowest | Automatic and LV | 3AD6 |
| 7101 0001 | Start the search | **Neither is checked** | 369A |
| 7101 other | Only answers 7101 0002, **does not stop the search** | | 3704 |
| 7106 00pp | Needle to position pp | Manual and LV | 2B60 |
| 7116 0001 / 00FF | Needle one step up / down | Manual and LV | 2B10 |
| ⚠ 7116 0000 | **Needle goes to an arbitrary position,** the program uses a byte that was never set. It was 5 in every test, and the new position is not reported. PC software 4.04 can send it, 5.26 cannot | Manual and LV | 2B46–2B5E |
| 7102 0000 / 0001 | Orifice 800 µm / 400 µm. A change stops automatic | | 3138 |
| 7103 | Release a valve lock | | 35CE |
| 7140 ii gg pp | Write table entry ii: gauge code, needle position. ii = FF fills in between | | 3270 |
| 7141 ii | Read entry ii. FF = all, which takes 3 s and drops messages meanwhile | | 3352 |
| 7142 01 / 00 | Learning run on / off | On: LV, not suspended | 34EA |
| 7143 01 / 00 | Time limit off / on | | 3496 |
| 6F31 | Version request | | 3B7E |

- **7101 without a target moves the needle once,** even in HV mode. After reset the target is 0 and the result is unpredictable. *[F: 3A9E, 369A; E: `no_4404`]*

- **Send in this order:** 7100 0001, 7105, 7101 0001. A target sent before automatic is ignored, one sent after the start needs a new 7101 0001. Software 5.26 keeps to it. *[E: `order_target_first`, `target_midway`; D: Jsm5000 5284C0]*
- **To stop,** send 7100 0000. The needle stays where it is and the board no longer holds the pressure. The Stop button and the arrows of software 5.26 do this. *[D: [controls](../../../Software/5.26/7-controls-and-commands.md#low-vacuum); F]*
- **Use only the targets of the PC software:** 1 Pa, every single Pa from 10 to 130, and 140 to 270 in steps of 10 (those only with the 400 µm orifice). All were tested *[E: `lv_odd.py` pc_list]*. Some others send the needle to an [arbitrary position](../code-reference.md#one-control-step) first.
- **In steps by hand, stop at 255.** With the 800 µm orifice the board only checks whether the needle is exactly at its limit. If automatic left it above, for example with a blocked inlet, one step more at 255 goes to 0. *[E: `wrap_blocked`]*

### Sent

| Message | Meaning |
|---|---|
| 7100 0004 / 0002 | Automatic / manual |
| 7101 0004 / 0002 | Search started / stopped |
| 7102 0004 / 0002 | Orifice 400 / 800 µm set |
| 7104 0001 / 0000 | **To EVAC: close / open VV2** |
| 7107 pppp | Chamber pressure in Pa, **or the target** once settled in automatic |
| 4314 / 4312 | Vent option: needle opened / put back |
| 7108 0001 / FFFF / 0000 | Pressure going up / down / settled |
| 7109 0001 / 0000 | Motor cut off, position out of range / cleared |
| 710A | Automatic timed out |
| 710B pppp | Too many reversals at this target while learning |
| 7142, 7143 04 / 02 | Learning run, time limit off: on / off |
| 7183 | Lock released |
| 7185 pppp | Target accepted. **EVAC also acts on it:** 0001 stops VV2 from opening, anything else allows it (EVAC V2.07 8306) |
| 7186 00pp | Needle position |
| 71C1 ii gg pp, 71CF | Table entry, end of table |
| EF31 0100 0701 0209 | Version 1.07, 2001-02-09. *[The split into version and date is I]* |

7107 is sent from power-on until the first 4402, and again after the next 6303 or 6304 in LV mode. *[E: `hv_reports`]*

### A pressure report can break the send queue

Messages are put in the send queue with interrupts enabled. The pressure report 7107 comes from a timer interrupt. If it falls inside a reply that the main program is just putting in, both write to the same place. If the reply is not 4 bytes long, its length byte and the end of the queue no longer fit, and the board sends pieces of old messages. EOS has [the same fault](../../CD-electron-optics/EOS-V1.34/4-firmware.md). *[F: 1970 to 19D6, 2BEE; E: `lv_queue.py`]*

| Reply being queued | Dangerous time | Result | Good again |
|---|---|---|---|
| EF31, version, 8 bytes | about 90 µs | Queue broken | After 2 to 3 s |
| 71C1, table entry, 5 bytes | about 55 µs | Queue broken | After 1 s |
| 7142, learning, 3 bytes | about 30 µs | Queue broken | After 1 s |
| 7183, lock released, 2 bytes | about 30 µs | Queue broken | After 3 s |
| All with 4 bytes | about 35 µs | One of the two messages is lost, queue good | At once |

"Good again" was tried with one version question a second. It is luck: the reading position happens to meet the end of the queue again. If it does not, only a reset (S1) helps. *[E: next section]*

- **It needs a changing pressure.** Then a report comes every 0.84 s at most. With a steady display there is no report and no danger. *[F: 2C44; E]*
- **It is rare:** about 1 in 9,000 for one version question while the pressure changes. **Reading the whole table (7141 FF) is the most exposed case,** 50 replies in a row, about 1 in 300. PC software 5.26 does that when it is closed in the normal way. *[C]*
- Regulation goes on. Lost can be replies, reports and a request to open or close VV2. *[I]*
- **The cut-off report 7109 can do the same.** It also comes from an interrupt (1E6C). If the motor cut-off trips within about 0.05 ms of another message being queued, the PC can get no report or a wrong number in it, and the queue can break. The cut-off itself still works. *[E: `lv_ports.py`]*

### A broken send queue can stop the whole bus

> **⚠ Danger: this can happen by itself, very rarely. HT OFF from the PC then does not work.** Turn the key to START. *[E: simulation only, never seen on a microscope]*

If the reading position of the broken queue meets a byte `FF`, the program takes it for a length, adds 2 and gets 1. It sends `F1 00` at every turn and never moves on. *[F: 10D6 to 1158]* The `FF` mostly comes from this board's own message **7108 FFFF, pressure going down.** 7186 00FF and 7107 00FF can bring one too.

| Reply being queued when the report came in | Stuck at FF, of all broken queues |
|---|---|
| Version, 6F31 | **25 of 275** in automatic control. 6 of 254 at positions and pressures near 255. 0 of 255 below 250 without automatic |
| Lock released, 7103 | 3 of 82, and 3 of 78 near 255 |
| Learning on, 7142 01 | 0 of 326. It always recovered |
| Table entry, 7141 ii | 0 of 506. It always recovered |

*[E: [`lv_stuck.py`](../tools/lv_stuck.py), the command put in at every 10 µs around real pressure reports, nothing in the program changed]*

- **How rare:** about 1 in 100,000 version questions asked while automatic control is changing the pressure. PC software 5.26 asks for the version at its start. *[C]*
- **On the simulated bus** 8 of 148 breaks at a version question ended in a stopped bus, with Filipe's set of boards (EVAC V2.01 in place of V2.07). *[E: [`lv_stuck_bus.py`](../tools/lv_stuck_bus.py)]*
- **Closing the PC software is safe in this respect.** It reads the whole table (7141 FF). In 16,000 tries no queue was still broken 3.5 s later. *[E]*
- **To end it,** press S1 on FP. The start empties the queue. *[F: 0DF4 to 0E0E]*
- **Length `FE` also stops the bus,** but it never came up in the search. The board counts the bytes it has sent in 8 bits. After 256 bytes the count is 0 again, so it starts the same message once more, before the end, and never gives the turn away. *[F: 10D6 to 1158; E]* It would need a pressure or position of 254. *[I]*
- **The board can also repeat one wrong message for ever while the bus goes on.** Seen at these lengths: 5F: the bus works. 5B, 5E: the bus works slowly. HT OFF then worked after 0.2 to 4 s, tried with three such queues. A length one less than a multiple of 32 brings the reading position back to the same place. Why 5B, 5E and 36 also stay was not traced. *[E]* Only S1 ends it. *[I]*
- **The motor cut-off report 7109 can cause it too.** Stuck at FF, of all queues it broke: 6F31 302 of 6678, 7142 01 130 of 2878, 7103 48 of 2112, 7141 ii 0 of 4380. FE never came up. The cut-off must fall within about 0.1 ms of such a reply, so this needs a motor or position fault at exactly the wrong moment. *[E: `lv_stuck.py 45 cutoff`, tripped at every 1 µs]*

All numbers: [test-results.txt](../test-results.txt), at the end.

### A needle write cannot be spoiled by an interrupt

On the ACU board an interrupt can [send an output to the wrong address](../../AT-accessories/ACU-V1.08/4-firmware.md#two-timing-faults). **That cannot happen here.**

| Output | Written by the main program | Written by an interrupt |
|---|---|---|
| Port 4, needle value | Yes | No, after start-up |
| Port 6, chip select, write, motor connect | Yes *[F: 2126–2156, 3DF2–3E22]* | Yes, by the motor cut-off *[F: 1E6C]* |
| Port 9, RS485 direction | At start-up only | Yes, bus only |
| Ports 1 and 3 | Set as outputs, never written | No |

There is no shared internal bus: the needle DAC is the only chip behind these ports. The cut-off interrupt leaves port 6 at FF, the same rest state the main program uses, and does not touch port 4.

Tested with the cut-off tripping at 660 moments around each kind of write, on up to 36 different instructions for a manual position and 56 for a release: the needle value was right every time, and the motor was connected or off as it should be. *[E: `lv_ports.py`: manual position, release 7103 and the vent option]*

- Valves and pumps are not on this board. They are switched by EVAC, so only a lost message can affect them, [see above](#a-pressure-report-can-break-the-send-queue).
- The needle value is written once per change and not repeated. A write that was lost for another reason would stay wrong until the next step. *[F]*
- During start-up a timer interrupt does write the needle: needle_search_tick at 2CB2. That lasts 0.3 s and ends with target 0 *[F: 1C9A–1D30]*

## Routines

| Address | Purpose |
|---|---|
| 1A6C | Main loop: one message, then time limit, learning run and control step |
| 3954 | Message handler, also used during start-up. 71xx goes through a jump table at 3A6C |
| 3BBA, 3C9C, 3D66 | Resume, suspend, vent option |
| 1C0E, 2CB2 | Start-up, needle search |
| 1DE4 | Ports and timers |
| 1B5A, 1E6C | A/D interrupt, motor cut-off interrupt |
| 1B9A | 5.3 s tick |
| 1ED2 | Start of a search: first jump |
| 21E0, 259A, 2426 | Control step, coarse part, fine part |
| 2AF8 | Manual moves |
| 2112, 2184 | Write DAC A (position), DAC B (offset) |
| 2BEE, 2DB6 | Pressure report, 16-sample average |
| 2E6C, 2FF0 | Look up, store learned position |
| 3724 | Learning run |
| 1798, 1906, 0C34 | Send word with parameter, queue a message, read a message |

**Never called:** 2D38, a faster pressure watch that would block needle moves above 250 Pa. It looks unfinished. *[F: no reference to it]*

All names are in [`listings/names.txt`](listings/names.txt) and are used in the pseudo-C.

**All of them, with every variable, are in the [code reference](../code-reference.md).**

## Variables

| RAM | Meaning |
|---|---|
| F838, F839, F83A, F83B | A/D: gauge, position, vent, motor |
| F83C | Needle target, 0 to 255 |
| F83E, F83D | Averaged gauge code, value at the last step |
| F842, F840 | Requested target, target in use, in Pa |
| F844 | Steps since start, compared with 59 or 89 |
| F847 | LV mode |
| F848 | Suspended |
| F849 | Settled |
| F84B | 0 idle, 1 automatic, 2 manual |
| F84C | Search running |
| F84D | Orifice: 1 = 800 µm, 2 = 400 µm |
| F84F | EVAC reports VV2 closed |
| F850 | Direction |
| F852, F853 | Time limit off, learning run on |
| F780, F781 | Reversals, last direction |
| F792 | Manual limit with 800 µm, 140 at reset |
| F8B9 | Time limit in steps, 59 or 89 |
| F8BB | Vent option on |
| F8BC | Needle hold: 1 put back by 4310 (cleared by the next message), 2 held open by 4311 |
| F855–F886, F887–F8B8 | Learned table, 50 entries each: gauge codes, needle positions |

**Learned table entries:** 0 to 24 are 10 to 130 Pa in steps of 5. 25 to 38 are 140 to 270 Pa in steps of 10. 39 to 49 hold the last results at other pressures, such as 33 or 48 Pa. The PC list has every single Pa, so these entries are used in practice. *[F: 2FF0–3102]*

## Constants

| Rule | Value | Address |
|---|---|---|
| Control step | 200 × 26.7 ms = 5.33 s | 1B44, 3C16 |
| Time limit | 59 steps, 315 s | 3AAC |
| Time limit after reset or vent, until the next start | 89 steps, 475 s | 1A6E, 3CCE |
| Motor amplifier "balanced" | codes 70 to 90 hex | 2CDC |
| Start-up search limit | 9C40 hex, acts as 0. See [start-up](2-operation.md#why-the-search-does-not-run) | 1CC0 |
| Position in range | codes 11 to EF hex | 1E80 |
| Vented | AN3 under 10 hex | 3CB6 |

## Making the listing again

The message handler uses a jump table that the disassembler does not follow, so its entries are given by hand:

```bash
python3 -B Tools/h8dis.py Firmware/FFY00/FP/LV-FP-U9-V1.07-PS00015.bin /tmp/lv107.asm 3a90 3a9e 3ab6 3ac2 3aca 3ad6 3afc 3b1e 3b40 3b5a 3b64 3b6e
```

## Running the emulator

From the `Output` folder. Only the two libraries are written, to `/tmp`.

```bash
gcc -O2 -shared -fPIC -o /tmp/lv107_board.so Boards/FP-low-vacuum/LV-V1.07/tools/lv_board.c -lm
```

```bash
python3 -B Boards/FP-low-vacuum/LV-V1.07/tools/lv_sim.py Firmware/FFY00/FP/LV-FP-U9-V1.07-PS00015.bin /tmp/lv107_board.so auto_27
```

With the EVAC firmware beside it. This has to be V2.01 until there is a complete dump of V2.07:

```bash
gcc -O2 -shared -fPIC -o /tmp/evac_board.so Boards/FH-vacuum/EVAC-V2.01/tools/evac_board.c -lm
```

```bash
python3 -B Boards/FP-low-vacuum/LV-V1.07/tools/lv_sim.py Firmware/FFY00/FP/LV-FP-U9-V1.07-PS00015.bin /tmp/lv107_board.so --evac Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin /tmp/evac_board.so repeat_lv
```

Without a scenario name, all run, in under 30 seconds. Every scenario checks its own result and prints PASS or FAIL. Put measured values for the needle and chamber in `board_reset` in `lv_board.c`.
