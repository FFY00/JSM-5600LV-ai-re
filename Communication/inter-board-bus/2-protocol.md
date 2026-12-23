# How the bus works

9600 baud, 8 data bits, no parity, 1 stop bit. One character takes 1.04 ms. All numbers are hexadecimal unless they have a unit.

## Bytes

| Byte | Meaning | Who sends it |
|---|---|---|
| 20–7F | "Your turn", with the address of the next board | Every board, to the one after it |
| F1 | A message follows | The board whose turn it is |
| F9 | Refused, send it again | Any board that heard it badly or has no room |
| FA | I am lost, start a log-in | **Any board** |
| FB | Search: is this address present? | Only FIS |
| FD | The list of boards follows | Only FIS |
| FE | End of the list, the bus runs | Only FIS |

The values F0, F2, F3, F4, F5 and FC in the listings are states of the bus programs. They are never sent.

## Turns

1. FIS says `25`. EVAC has the turn.
2. EVAC sends one message, if it has one, and waits about 11 characters for a refusal.
3. EVAC says `21`, the next address on its list. And so on, back to `20`.

- **The order runs down the log-in list.** With FIS V1.32 the usual five boards take turns as 25, 21, 24, 22, 20. With all options it is 32, 31, 25, 21, 24, 22, 20. **With FIS V3.14 it is 25, 24, 22, 21, 20**, with LV 31 in front. *[E: `start_terminus`, `start_ffy00`]*
- **At most one message per turn.** A board with several messages needs several rounds.
- **If nobody reacts to the turn,** FIS V1.32 and AUTO V1.24 say it 3 times, 37.5 ms apart. FIS V3.14, AUTO V2.05 and the H8 boards say it 10 times, 17 to 19 ms apart. Then they send `FA`. *[E: `optional_dies`, `ffy00_optional_dies`, `fis_resets`]*

| Boards | A quiet round *[E: `round_time`]* |
|---|---|
| 5: FIS, AUTO, EOS, HT, EVAC | 27 ms |
| 6: with LV | 32 ms |
| 7: with LV and ACU | 38 ms |

Each short message adds about 23 ms. So the bus carries at most about 40 messages per second.

## Messages

```
F1  length  data ...  checksum
```

- **Length** is the number of data bytes. Length, data and checksum add up to 0 (lowest 8 bits).
- **FIS V1.32 and AUTO V1.24 put a `00` between `F1` and the length.** FIS V3.14 and AUTO V2.05 do not. It does not count. The other boards ignore it. *[F: EVAC 84FC; E]*
- **The first two data bytes say what it is.** Words are sent high byte first. See [3-messages.md](3-messages.md).
- **There is no destination and no receipt.** Silence means accepted.

Example: EVAC reports HT READY with `F1 02 63 04 97`, FIS asks for it with `F1 02 63 FF 9C` (V3.14) or `F1 00 02 63 FF 9C` (V1.32).

| Board | Longest message it takes | Waiting room, receive | Waiting room, send |
|---|---|---|---|
| FIS, AUTO | 40 (64 bytes) | 128 bytes | 128 bytes |
| EOS | 0A | 32 | 32 |
| HT, LV, ACU | 8 | 32 | 32 |
| EVAC | **4** | 32 | **16** |

*[F, addresses [below](#where-it-is-in-the-firmware)]* **A message that is too long is skipped silently.** It is not refused, so the sender does not know. *[F: EVAC 8860; E: `long_message`]*

## Refusals

A board sends `F9` if the checksum is wrong or its waiting room is nearly full.

| Sender | What it does after `F9` |
|---|---|
| FIS V1.32, AUTO V1.24 | Repeats at once, **without any limit** |
| FIS V3.14, AUTO V2.05, EOS, HT, EVAC, LV, ACU | Passes the turn on and repeats when its next turn comes, also without a limit |

*[E: `one_deaf_refuses`, `ffy00_one_deaf`, `ffy00_hung_auto`]*

**Two weak points:**

- **If several boards refuse together, their `F9` bytes collide** and arrive as garbage. FIS V1.32 and AUTO V1.24 take any garbage at that moment as a refusal. FIS V3.14, AUTO V2.05 and the H8 boards ignore it, and the message is lost. If the `F9` bytes came cleanly one after the other, FIS V3.14 would restart the log-in and repeat the message *[E: `refused_message` in the [FIS V3.14 study](../../Boards/NP-image-memory/FIS-V3.14/README.md)]*. In the simulation here they always collided. *[F: FIS V1.32 F840D–F842B, FIS V3.14 FA4A7–FA4BC, AUTO V2.05 F94FF–F9514, HT V1.18 1340–13A6; E: `repeats_*`]*
- **A repeated message can be carried out twice.** All boards hear it again. A board skips the copy only if it follows directly, with no `F9` and no turn in between. A copy after an `F9` or after other turns is taken as new: a step command then moves two steps. While EOS skips a copy it still reads the bytes, and an `FA` among them drops it off the bus until the next log-in *[E: [EOS pages](../../Boards/CD-electron-optics/EOS-V1.34/README.md)]*. AUTO, HT, LV and ACU take the copy as new too: all answered twice. EVAC answered once, because it only marks a request and answers later *[E: `twice`]*. *[F: state F2; E: `one_deaf_refuses`, `ffy00_one_deaf`: AUTO and EOS answer the same request twice]*

## Start and log-in

| Time after power-on *[E]* | What happens |
|---|---|
| 0–5.6 s | FIS is not ready. The others send `FA` about every 0.06 s. EOS, HT and EVAC do it together, so it looks garbled |
| 5.6 s | FIS searches the boards it needs: 22, 24, 21, 25 (V1.32) or 21, 22, 24, 25 (V3.14). If one is missing, it starts again from `FA` and never goes on |
| 5.7–7.3 s | FIS asks all addresses from 21 to 7F, one per 17.7 ms. This finds the options |
| 7.35 s | `FB FD`, then the list |
| 7.4 s | `FE`. FIS gives the first turn to the last board of the list |

**Search:** `FB 22`, and EOS answers `22`. Each board answers this once.

**The numbers above are from V1.32, V3.14 is within 0.03 s of them.** *[E: `start_ffy00`]* They are for a guessed processor speed. The first turn came at 4.6 s with twice that speed and at 13.1 s with half of it. *[E: whole system]*

**FIS first waits for its image memory** (port 150 bit 7), without a limit. If that signal never comes, the bus never starts, and only `FA` is seen. *[F: V1.32 F6131, V3.14 F5053; E: tried with V3.14]*

**List:** FIS sends pairs, "previous and next". The second board of the pair answers with its address, and remembers the first as the one to pass the turn to.

```
FB FD 00                 (order of V1.32)
20 22 00    00 22       EOS: after me comes 20
22 24 00    00 24       HT: after me comes 22
24 21 00    21 00       AUTO: after me comes 24
21 25 00    00 25       EVAC: after me comes 21
25 FE 00                done
25 00                   the first turn
```

**Restart:** when the turn gets lost, some board sends `FA`.

1. FIS tries the old list again, starting with `FA 20 22` (V1.32) or `FA 20 21` (V3.14). This short log-in takes about 60 ms.
2. After 9 failures, about 1 s, it does the full search.

*[F: FIS V1.32 F8046, F83DA, V3.14 FA94E, FA488; E: `board_resets`, `optional_dies`, `ffy00_resets`]*

- **A board that restarts comes back by itself.** EVAC restarted in the simulation, and the bus ran again after 2.7 s. *[E: `board_resets`]*
- **An optional board that was found once becomes needed.** If it disappears, FIS stays in the search at its address. The bus runs again when the board returns, or after a reset of FIS. Both versions do this. *[E: `optional_dies`, `ffy00_optional_dies`]*

## Extra bytes

A listening adapter sees more than the protocol. The programs send dummy characters as a clock, and the driver chip cuts them off somewhere. *[E: all scenarios]*

| Board | Before each transmission | After it |
|---|---|---|
| EOS, HT, EVAC, LV, ACU | a real `00` | Sometimes a short pulse. It may arrive as `FF`, `FE` or not at all |
| FIS, AUTO | nothing | a real `00` |

So the turn 24, 22, 20, 25 looks like `24 00 00 22 00 20 25 00`. **Ignore the zeros between items.**

**LV can garble its own `25`.** Its timer interrupt delays the driver by up to 3 bits, and `80 C9` or `40` arrives. LV then repeats it after about 17 ms. This is harmless and happened about once in 3 s. *[F: timer 06AE in V1.04, 06B0 in V1.07; E]* Interrupt times in the simulation are approximate.

## Timing

The programs measure all waiting times in characters of 1.04 ms.

| Wait | Characters (hexadecimal) | Firmware |
|---|---|---|
| For a refusal, after a message | about 0B | all |
| For the next board, FIS V1.32 and AUTO V1.24 | 1F, 3 times | F8046, F962A |
| For the next board, H8 boards | 0C, 10 times | HT V1.18 0F04 |
| For the next board, FIS V3.14 and AUTO V2.05 | 0B, 10 times | FAC64, FA9C1; F947E, F91DF |
| Silence before `FA`, H8 boards | about 65 (101 characters) | HT V1.18 0F04 |

## Where it is in the firmware

| Program | Start | Send interrupt | Receive interrupt | Length check |
|---|---|---|---|---|
| FIS V1.32 | F89AB | F8046 | F83DA | in F83DA |
| FIS V3.14 | FAEA8 | FA94E | FA488 | FA853 |
| AUTO V1.24 | FA0C2 | F962A | F99B8 | in F99B8 |
| AUTO V2.05 | F9BA2 | F916E | F94E0 | F98AB |
| EOS V1.23 | 1208 | 12C4 | 16E2 | 1AC8, 1B72 |
| EOS V1.34 | 1222 | 12DE | 16FC | 1AE8, 1B9C |
| HT V1.18 | 0E48 | 0F04 | 1322 | 1708, 17B2 |
| HT V1.21 | 0E4A | 0F06 | 1324 | 1710, 17C4 |
| EVAC V2.01 | 7DE2 | 805C | 847A | 8860, 890A |
| EVAC V2.07 | in the missing part | 95D2 | 99F0 | in the missing part |
| LV V1.04 | 0DBA | 0E76 | 1294 | in 1294 |
| LV V1.07 | 0DBC | 0E78 | 1296 | in 1296 |
| ACU V1.08 | 0E6E | 0F2A | 1348 | in 1348 |

FIS V1.32 and AUTO V1.24 have the same bus program, apart from the port numbers. The H8 boards share another one. **FIS V3.14 and AUTO V2.05 share a third one that works like that of the H8 boards:** same waits, repeats and treatment of garbled refusals.
