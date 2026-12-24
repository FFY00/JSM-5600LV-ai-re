# Firmware reference

Addresses are ROM addresses in `Output/Firmware/terminus/FP/LV-FP-U9-V1.04-PS00015.bin`. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Processor

| Item | Value |
|---|---|
| MCU | H8/338. The EVAC guide has the [memory map and manual link](../../FH-vacuum/EVAC-V2.01/4-firmware.md#processor) |
| Program | 0112–3ADD, tables 3ADE–3EDD. The rest is empty (FF) |
| RAM used | F780–F8C1, all cleared at reset (0126) |
| TMR0 | 26.7 ms tick. Compare A: control step |
| TMR1 | 1.67 ms tick. Compare A: gauge and needle search. Compare B: delays |
| A/D | AN0 to AN3 scanned. AN4 alone during the needle search |
| Interrupts used | IRQ0, TMR0, TMR1, serial port 0, A/D |
| Watchdog | None in this chip or on the board. A hung program stays hung until reset |

## RS485 messages

Bus address 31. The driver is of the same family as [EVAC's](../../FH-vacuum/EVAC-V2.01/4-firmware.md#rs485-bus). Data frames have no destination, so every board hears every message. Numbers are hex. The second word is a 16-bit parameter unless one byte is shown.

### Received

| Message | Meaning | Condition | Address |
|---|---|---|---|
| 4404 / 4402 | LV mode on / off | | 1AA6, 1AD8 |
| 6303, 6304 | EVAC, HT READY: resume | | 1BC0 |
| 6305 | VENT: suspend | | 1B3A |
| 7104 0004 / 0002 | From EVAC: VV2 closed / open. 0084 and 0082, which EVAC V2.01 sends when it moves VV2 by itself, are ignored ([details](../../../Communication/inter-board-bus/4-versions.md#messages)) | | 33D0 |
| 7100 0001 / 0000 | Automatic / manual | | 3A5A |
| 7105 pppp | Target in Pa. 1 = lowest | Automatic and LV | 1C78 |
| 7101 0001 | Start the search | **Neither is checked** | 3836 |
| 7106 00pp | Needle to position pp | Manual and LV | 2DF0 |
| 7116 0001 / 00FF | Needle one step up / down | Manual and LV | 2DA2 |
| ⚠ 7116 0000 | **Needle goes to an arbitrary position,** the program uses a byte that was never set. It was 5 in every test. PC software 4.04 can send it, 5.26 cannot | Manual and LV | 2DA2 |
| 7102 0000 / 0001 | Orifice 800 µm / 400 µm. A change stops automatic | | 32F4 |
| 7103 | Release a valve lock | | 376A |
| 7140 ii gg pp | Write table entry ii: gauge code, needle position. ii = FF fills in between | | 342A |
| 7141 ii | Read entry ii. FF = all, which takes 3 s and drops messages meanwhile | | 34EE |
| 7142 01 / 00 | Learning run on / off | On: LV, not suspended | 3686 |
| 7143 01 / 00 | Time limit off / on | | 3632 |
| 6F31 | Version request | | 1D30 |

- **7101 without a target moves the needle once,** even in HV mode. After reset the target is 0 and the result is unpredictable. *[F: 1C2E, 3836; E: `no_4404`]*
- **7101 with any parameter other than 1 is ignored without an answer.** *[F: 3848–384A]*
- **F0 and FC are states of the bus driver, not bytes on the bus.** F0 means the message was sent and could still be refused. FC means pass the turn. When it goes from F0 to FC, the firmware does not start the transmitter again. The [FIS analysis](../../NM-image-processor/FIS-V1.32/4-firmware.md) found this harmless, because the transmitter is still running, but tested it only with HT V1.18 and V1.21. *[F: 1530–1544, compare 14A0–14A2; that it is harmless here is I]*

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
| 7107 pppp | Chamber pressure in Pa |
| 7108 0001 / FFFF / 0000 | Pressure going up / down / settled |
| 7109 0001 / 0000 | Motor cut off, position out of range / cleared |
| 710A | Automatic timed out |
| 710B pppp | Too many reversals at this target while learning |
| 7142, 7143 04 / 02 | Learning run, time limit off: on / off |
| 7183 | Lock released |
| 7185 pppp | Target accepted. **EVAC also acts on it:** 0001 stops VV2 from opening, anything else allows it (EVAC 70EC) |
| 7186 00pp | Needle position |
| 71C1 ii gg pp, 71CF | Table entry, end of table |
| EF31 0100 0499 0818 | Version 1.04, 1999-08-18 |

7107 is sent from power-on until the first 4402, and again after the next 6303 or 6304 in LV mode. *[E: `hv_reports`]*

### A pressure report can break the send queue

Messages are put in the send queue with interrupts enabled. The pressure report 7107 comes from a timer interrupt. If it falls inside a reply that the main program is just putting in, both write to the same place. If the reply is not 4 bytes long, its length byte and the end of the queue no longer fit, and the board sends pieces of old messages. EOS has [the same fault](../../CD-electron-optics/EOS-V1.34/4-firmware.md). *[F: 196C to 19D2, 2E6A; E: `lv_queue.py`]*

| Reply being queued | Dangerous time | Result | Good again |
|---|---|---|---|
| EF31, version, 8 bytes | about 90 µs | Queue broken | After 2 to 3 s |
| 71C1, table entry, 5 bytes | about 55 µs | Queue broken | After 1 s |
| 7142, learning, 3 bytes | about 18 µs | Queue broken | Not within 60 s in 6 of 6 tries. [It is stuck](#a-broken-send-queue-can-stop-the-whole-bus) |
| 7183, lock released, 2 bytes | about 18 µs | Queue broken | After 3 s |
| All with 4 bytes | about 35 µs | One of the two messages is lost, queue good | At once |

"Good again" was tried with one version question a second. It is luck: the reading position happens to meet the end of the queue again. If it does not, only a reset (S1) helps. *[E: next section]*

- **It needs a changing pressure.** Then a report comes every 0.84 s at most. With a steady display there is no report and no danger. *[F: 2EC0; E]*
- **It is rare:** about 1 in 9,000 for one version question while the pressure changes. **Reading the whole table (7141 FF) is the most exposed case,** 50 replies in a row, about 1 in 300. PC software 5.26 does that when it is closed in the normal way. *[C]*
- Regulation goes on. Lost can be replies, reports and a request to open or close VV2. *[I]*
- **The cut-off report 7109 can do the same.** It also comes from an interrupt (213E). If the motor cut-off trips within about 0.05 ms of another message being queued, the PC can get no report or a wrong number in it, and the queue can break. The cut-off itself still works. *[E: `lv_ports.py`]*

### A broken send queue can stop the whole bus

> **⚠ Danger: this can happen by itself, very rarely. HT OFF from the PC then does not work.** Turn the key to START. *[E: simulation only, never seen on a microscope]*

If the reading position of the broken queue meets a byte `FF`, the program takes it for a length, adds 2 and gets 1. It sends `F1 00` at every turn and never moves on. *[F: 10D4 to 1156]* The `FF` mostly comes from this board's own message **7108 FFFF, pressure going down.** 7186 00FF and 7107 00FF can bring one too.

| Reply being queued when the report came in | Stuck at FF, of all broken queues |
|---|---|
| Learning on, 7142 01 | **333 of 339.** Almost every break ends here |
| Version, 6F31 | 39 of 236 in automatic control. 29 of 256 at positions and pressures near 255. 0 of 275 below 250 without automatic |
| Lock released, 7103 | 2 of 75, and 7 of 74 near 255 |
| Table entry, 7141 ii | 0 of 514. It always recovered |

*[E: [`lv_stuck.py`](../tools/lv_stuck.py), the command put in at every 10 µs around real pressure reports, nothing in the program changed]*

- **How rare:** about 1 in 30,000 starts of a learning run, and 1 in 70,000 version questions, while the pressure is changing. *[C]*
- **On the simulated bus** 55 of 62 breaks at 7142 01 and 13 of 148 at a version question ended in a stopped bus, with terminus' set of boards. *[E: [`lv_stuck_bus.py`](../tools/lv_stuck_bus.py)]*
- **Closing the PC software is safe in this respect.** It reads the whole table (7141 FF). In 16,000 tries no queue was still broken 3.5 s later. *[E]*
- **To end it,** press S1 on FP. The start empties the queue. *[F: the same code as 0DF4 to 0E0E in V1.07]*
- **Length `FE` also stops the bus,** but it never came up in the search. The board counts the bytes it has sent in 8 bits. After 256 bytes the count is 0 again, so it starts the same message once more, before the end, and never gives the turn away. *[F: 10D4 to 1156; E]* It would need a pressure or position of 254. *[I]*
- **The board can also repeat one wrong message for ever while the bus goes on.** Seen at these lengths: 1F: the bus works. 36, 5E: the bus works slowly. HT OFF then worked after 0.2 to 4 s, tried with three such queues of V1.07. A length one less than a multiple of 32 brings the reading position back to the same place. Why 5B, 5E and 36 also stay was not traced. *[E]* Only S1 ends it. *[I]*
- **The motor cut-off report 7109 can cause it too.** Stuck at FF, of all queues it broke: 6F31 646 of 6798, 7142 01 all 2878, 7141 ii 0 of 4420. A reply to 7103 was never broken. FE never came up. The cut-off must fall within about 0.1 ms of such a reply, so this needs a motor or position fault at exactly the wrong moment. *[E: `lv_stuck.py 45 cutoff`, tripped at every 1 µs]*

All numbers: [test-results.txt](../test-results.txt), at the end.

### A needle write cannot be spoiled by an interrupt

On the ACU board an interrupt can [send an output to the wrong address](../../AT-accessories/ACU-V1.08/4-firmware.md#two-timing-faults). **That cannot happen here.**

| Output | Written by the main program | Written by an interrupt |
|---|---|---|
| Port 4, needle value | Yes | No, after start-up |
| Port 6, chip select, write, motor connect | Yes *[F: 23EC–241C]* | Yes, by the motor cut-off *[F: 213E]* |
| Port 9, RS485 direction | At start-up only | Yes, bus only |
| Ports 1 and 3 | Set as outputs, never written | No |

There is no shared internal bus: the needle DAC is the only chip behind these ports. The cut-off interrupt leaves port 6 at FF, the same rest state the main program uses, and does not touch port 4.

Tested with the cut-off tripping at 660 moments around each kind of write, on up to 32 different instructions for a manual position and 53 for a release: the needle value was right every time, and the motor was connected or off as it should be. *[E: `lv_ports.py`: manual position, release 7103]*

- Valves and pumps are not on this board. They are switched by EVAC, so only a lost message can affect them, [see above](#a-pressure-report-can-break-the-send-queue).
- The needle value is written once per change and not repeated. A write that was lost for another reason would stay wrong until the next step. *[F]*
- During start-up a timer interrupt does write the needle: needle_search_tick at 2F06, and the main program throws messages away meanwhile *[F: 1FC4–1FD4]*

## Routines

| Address | Purpose |
|---|---|
| 1A68 | Main loop: one message, then time limit, learning run and control step |
| 1EE0, 2F06 | Start-up, needle search |
| 20B6 | Ports and timers |
| 1E28, 213E | A/D interrupt, motor cut-off interrupt |
| 1E68 | 5.3 s tick |
| 21A4 | Start of a search: first jump |
| 24A6, 282C, 26B8 | Control step, coarse part, fine part |
| 2D8A | Manual moves |
| 23D8, 244A | Write DAC A (position), DAC B (offset) |
| 2E6A, 2F90 | Pressure report, 16-sample average |
| 3046, 31CA | Look up, store learned position |
| 38AE | Learning run |
| 1794, 1902, 0C32 | Send word with parameter, queue a message, read a message |

All names are in [`listings/names.txt`](listings/names.txt) and are used in the pseudo-C.

**All of them, with every variable, are in the [code reference](../code-reference.md).**

## Variables

| RAM | Meaning |
|---|---|
| F836, F837, F838, F839 | A/D: gauge, position, vent, motor |
| F83A | Needle target, 0 to 255 |
| F83C, F83B | Averaged gauge code, value at the last step |
| F840, F83E | Requested target, target in use, in Pa |
| F842 | Steps since start, compared with 59 or 89 |
| F845 | LV mode |
| F846 | Suspended |
| F847 | Settled |
| F849 | 0 idle, 1 automatic, 2 manual |
| F84A | Search running |
| F84B | Orifice: 1 = 800 µm, 2 = 400 µm |
| F84D | EVAC reports VV2 closed |
| F84E | Direction |
| F850, F851 | Time limit off, learning run on |
| F780, F781 | Reversals, last direction |
| F853–F884, F885–F8B6 | Learned table, 50 entries each: gauge codes, needle positions |

**Learned table entries:** 0 to 24 are 10 to 130 Pa in steps of 5. 25 to 38 are 140 to 270 Pa in steps of 10. 39 to 49 hold the last results at other pressures, such as 33 or 48 Pa. The PC list has every single Pa, so these entries are used in practice. *[F: 3178–31AE, 31CA–32DC]*

## Constants

| Rule | Value | Address |
|---|---|---|
| Control step | 200 × 26.7 ms = 5.33 s | 1C00, 1E12 |
| Time limit | 59 steps, 315 s | 1C3E |
| Time limit after reset or vent, until the next start | 89 steps, 475 s | 1A6E, 1B50 |
| Motor amplifier "balanced" | codes 70 to 90 hex | 2F2E |
| Position in range | codes 11 to EF hex | 2152 |
| Vented | AN3 under 10 hex | 1B40 |

## Running the emulator

From the `Output` folder. Only the two libraries are written, to `/tmp`.

```bash
gcc -O2 -shared -fPIC -o /tmp/lv_board.so Boards/FP-low-vacuum/LV-V1.04/tools/lv_board.c -lm
```

```bash
python3 -B Boards/FP-low-vacuum/LV-V1.04/tools/lv_sim.py Firmware/terminus/FP/LV-FP-U9-V1.04-PS00015.bin /tmp/lv_board.so auto_27
```

With the EVAC firmware beside it:

```bash
gcc -O2 -shared -fPIC -o /tmp/evac_board.so Boards/FH-vacuum/EVAC-V2.01/tools/evac_board.c -lm
```

```bash
python3 -B Boards/FP-low-vacuum/LV-V1.04/tools/lv_sim.py Firmware/terminus/FP/LV-FP-U9-V1.04-PS00015.bin /tmp/lv_board.so --evac Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin /tmp/evac_board.so repeat_lv
```

Without a scenario name, all run, in under 30 seconds. Every scenario checks its own result and prints PASS or FAIL. Put measured values for the needle and chamber in `board_reset` in `lv_board.c`.
