# EVAC V2.07 (Filipe's machine): what the damaged dump can and cannot tell

**Half of the program is missing, so these pages are only half complete. The chip must be read again.** Everything readable is documented. Missing parts are marked, and nothing is filled in from V2.01.

**More V2.07 chips are for sale,** each in the socket of an FH board PP02151-6, seen on 2026-12-24, with photos whose labels read "PS00009 55/56 EVAC FH U16 VER 2.07" or "PS00009 EVAC FH U16 V2.07". The shop prices shown are only reference figures; a real enquiry came back far higher. [Offers](../../../Research/parts-and-drawings.md#boards-of-one-jsm-5600lv)

| Page | Content |
|---|---|
| [1-operation.md](1-operation.md) | States, valve sequences, the new vent option, safety checks, faults |
| [2-firmware.md](2-firmware.md) | Messages, variables, timers, routine map, what is missing |
| [3-reading-while-it-runs.md](3-reading-while-it-runs.md) | Whether the live chip can send out its own ROM (no) |
| [4-pump-down-test.md](4-pump-down-test.md) | What the pump-down should do with S2-1, S2-7 ON, and every fault it can give |
| [5-missing-half.md](5-missing-half.md) | A reconstruction (not a dump) of what the unreadable half most likely contains |
| [listings/](listings/) | Disassembly, pseudo-C, and the comparison with V2.01 |

Chip U16, board FH. The version record says 2.07, 2001-04-10. Nothing here was measured or run in an emulator: it is all read from the code.

## The dump

- In all three reads, every 1 KB block with address bit A10 set (0400–07FF, 0C00–0FFF, ... 9C00–9FFF) is an exact copy of the block below it. A10 stayed at 0 during reading.
- The three reads (2023, November 2026 and 2026-12-23) are identical from 0000 to BFFF, so they cannot repair each other.
- The other half looks sound. All but 78 of its 20,130 bytes decode as program or tables. Of the 100 routine pieces long enough to compare, 57 are the same as in V2.01, 35 differ, and 8 have no counterpart.
- V2.07 is about 5.5 KB longer than V2.01.

## The switch and fault questions

**Proven** means read in the good half of V2.07, at the address given. **Likely** means inferred.

| Question | Answer | Basis |
|---|---|---|
| S2-1 = LV fitted | **Proven** where visible. LV steps and LV valve checks depend on this setting | 3076, 328E, 38F8, 39FC, 3B68, 4810, 491C, 4A28, 72DA |
| S2-2, 4, 5 = airlock modes | **Proven** as a group: any of them runs the airlock routine and the VS1/VS2 check | 08F8–0908, 7326–7354 |
| S2-3 = wait for the host | **Proven** for the EVAC and VENT switches: they send a question instead of acting | 11A8–11C0, 1244–1250 |
| S2-6 = LV switch works VV4 by hand | The setting is still read by the front panel routine | 105E |
| S2-7 = two-wire V4 and VV1 switches | **Proven** | 7274–7292, 6906–69BC |
| Which physical switch sets which setting | **Unknown.** The routine that reads S2 (0EAA) is missing. Likely the same | below |
| Fault 37 exists, class 1, on the third bad check | **Proven.** The start of the check, which reads VS2, is missing | 7002–7018 |
| S2-5 opens VS2 right after FT1 | **Unknown** in the dump. Likely, from the video | below |
| S2-1 with S2-6 gives fault 0A | **Unknown.** The V2.01 test falls in a missing block | |
| Self-test lasts 10 s | **Unknown** in the dump. Likely, from the video | below |
| Faults 0B, 0C, 0D, 0E, 0F | **Proven**, same tests as V2.01 | 7260–7354 |
| DP: 15 min warm-up, 30 min limit, 15 min recovery | **Proven**, same limits | 7A3C, 7ACE, 7A70, 7B2C |
| 7 min SET-L limit (fault 05) | **Proven**, same limit | 795C–7970 |
| LV board detected automatically | **No sign of it, not ruled out** | below |

**Why the missing start-up code is probably unchanged.** The block 0C00–0FFF holds the self-test, the 0A test, the FT1 and VS2 start and the S2 reader. The code just before and just after it is shifted by the same 2A bytes compared with V2.01, so the total length has not changed. The S2 reader is still called from the same place (0BAE). This does not prove that the contents are the same.

**What the 2022 video adds.** It shows Filipe's own machine, with S2-1, 5 and 7 ON. FT1 lights at 10.06 s and everything stops at 10.46 s. V2.01 in the emulator gives 10.04 and 10.45 s with fault 37. If U16 was already V2.07 in 2022, this is good evidence that V2.07 has the same self-test time and the same reaction to S2-5. The code itself was not seen.

**LV detection.** The visible code clears the S2 settings once (0AB6) and never sets the LV one. All visible LV decisions read that setting. The readable receive code acts on only two messages from the LV board, 7104 and 7185, which close or open VV2 (82CE–8324). A detector would have to be in a missing block.

## Does the switch advice hold?

**Filipe's board already has this setting:** 1 and 7 ON, the rest OFF ([close-up, 2026-12-23](../../../sem-ffy00-photos/fh-s2.jpg)). Not known whether a pump-down was tried with it.

**The advice holds as a reversible test, not as a proven fix.** Nothing in the good half contradicts it.

- **6 OFF** in either case. In the good half, S2-6 only affects the front panel LV switch.
- **5 OFF** only if no airlock cable is on FH11. In the 2022 video FH11 has no plug ([picture](../../../sem-ffy00-fh11-2022.png)), and the close-up of 2026-12-23 shows it still empty, so this applies.
- **1 and 7 ON** for LV hardware and two-wire switches. A wrong S2-7 stops the self-test with 0C or 0E, and S2-1 without LV hardware gives 0D or 0E.

If it still stops, note the time from LD3 on and which LEDs were lit.

## Getting a V2.07 chip from a seller

Several shops list a PP02151-6 board whose photo shows a **socketed** U16 marked V2.07 ([offers](../../../Research/parts-and-drawings.md#boards-of-one-jsm-5600lv); the shop "reference" prices look low, but a real enquiry came back far higher). Because U16 is in a socket, the chip can be lifted out and read without desoldering. The board number alone does **not** prove the version — a PP02151-6 can carry V2.01 or V2.07 — so the U16 label has to be confirmed on the actual board.

### A question to send a seller

Copy and adjust; it asks only about the board, with no personal details.

> Hello — I'm interested in your JEOL JSM-5600LV EVAC board (PP02151-6). Could you confirm, from the actual board, the exact text on the large square chip marked U16? I'm looking for one whose label reads **"VER 2.07"** (the full label is usually "PS00009 / EVAC FH U16 / VER 2.07").
>
> Any of these would work for me:
> 1. Sell the whole board.
> 2. Sell or lend just the U16 chip — it sits in a socket, so it lifts out without desoldering.
> 3. If you have an EPROM programmer: **read** U16 and send me the file. It reads as a Hitachi **HN27C101**. Please **read only — do not erase or program it** (programming would destroy it). Reading it twice and sending both files is ideal.
>
> Thank you.

### What a read needs (option 3)

- **Adapter:** the H8/338 is an 84-pin PLCC; it reads through a PLCC-84 → DIP adapter that maps it to the HN27C101 pinout. Hitachi's own part is **HS338ESC02H**; any adapter that gives the same mapping is fine.
- **Programmer setting:** **HN27C101** (1 Mbit EPROM). **Read only.** Never erase or program — that raises pin 1 to 12.5 V and pin 32 to ~6 V and would wipe the mask data.
- The ROM is 48 KB at **0000–BFFF**; a full 128 KB read is fine (the rest is filler). **Read twice** and keep both files.

### Telling a good read from a bad one

Run each file (nothing is written):

```bash
python3 -B tools/check_dump.py THEIR_READ.bin
```

| What it prints | Meaning |
|---|---|
| `no stuck line found` **and** a `version record ... = V2.07` line | **A complete, genuine V2.07 dump — the prize.** Use it straight away (["good dump arrives", step 1](#when-a-good-dump-arrives-step-by-step)) |
| `BAD: A10 ... UPPER half ... can be the missing half` | Also valuable: it completes Filipe's read ([join the halves](#when-a-good-dump-arrives-step-by-step)) |
| `BAD: A10 ... lower half` | The **same** fault as Filipe's chip — adds nothing on its own |
| `BAD: data bits always 0/1`, `shorter than 48 KB`, or `start is ... not ... 015e` | A bad read or wrong settings — ask for another read |
| whole **64-byte stretches read as zeros** (even if no stuck line is flagged) | A **read-locked** chip: Hitachi [APPS/011](../../../Research/h8-338.md#why-filipes-v207-dump-lost-24-blocks--and-why-it-cant-simply-be-re-read) lets each 64-byte piece be locked to read as zeros. None of this project's chips is locked, so avoid such a board |

The `version record` line is the proof of version: it must say **V2.07**. A board whose U16 reads cleanly as any other version is the wrong chip for this recovery.

## Reading the chip again

U16 is read as an HN27C101 through a socket adapter. JEOL's chip is the 84-pin PLCC, for which Hitachi lists adapter HS338ESC02H. *[H8/338 manual, table 13-3 and figure 13-2]*

| Signal | Chip pin | Port | 27C101 socket pin |
|---|---|---|---|
| **A10** | **67** | P2.2 | **23** |
| A8 | 69 | P2.0 | 27 |
| OE | 68 | P2.1 | 24 |
| A11 | 66 | P2.3 | 25 |

1. Clean pin 67 and look for a bent or dirty lead.
2. With the chip in the adapter and **no power**, check continuity from chip lead 67 to socket pin 23, and that pin 23 is not shorted to ground or to pins 22 and 24.
3. If the contact is good, compare pin 67 with pins 66 and 69 in diode-test mode, chip out of circuit. A clear difference suggests a damaged pin.
4. Only read. Do not erase or program. Use the HN27C101 setting.
5. Check the file at once:

```bash
python3 tools/check_dump.py NEW.bin
```

Three reads, the first in 2023, failed in the same way, so suspect this chip's pin or its contact first.

### Reads so far

| Read | A10 | Result |
|---|---|---|
| 2023-10-18, 2026-11-26, 2026-12-23 13:54 | from the programmer | Lower half, clean |
| 2026-12-23 15:04 and 15:05 | 1 kΩ to +5 V, programmer pin 23 disconnected | **Lower half again**, with bad contacts: D3 always 1, A4 and A12 often wrong, A8 sometimes. Not usable |

In the last two files every byte is explained by the known half, so A10 was still seen as 0. Filipe measured **5 V at the chip's own A10 lead during a read**, yet it still read as 0, so **the A10 input buffer inside the chip is almost certainly dead.** PROM-mode read-out of this chip is finished.

The running CPU still reads the whole ROM, because it makes the addresses itself and does not use that pin. Whether the live chip can be made to send its ROM out is worked through in [3-reading-while-it-runs.md](3-reading-while-it-runs.md); the answer is no by any safe route, and the best source is a V2.07 chip from another machine.

Leads to check: D3 = 82 (socket 17), A4 = 74 (8), A12 = 65 (4), A8 = 69 (27).

### Finding a pin on the chip

With the lettering upright and seen from above, the pin 1 dot is at the top centre and the numbers run counter-clockwise. **A10 (67) is the 8th pin from the top on the right side.** On the board the chip sits turned 90° clockwise. *[Manual, figure 1-3; photo of the FH board]*

| Corner, lettering upright | Pin | In the read | On the FH board (sheet 44) | Worked in both reads? |
|---|---|---|---|---|
| Top left | 11 | not used | ALS lamp | not tested |
| | **12** | VPP | **CPU reset** | likely, not proven |
| Bottom left | 32 | A16 | lowest select bit of the input groups | yes |
| | 33 | not used | not connected | not tested |
| Bottom right | 53 | not used | RP2 running | not tested |
| | 54 | not used | SL1 monitor | not tested |
| Top right | 74 | A4 | V7 driver | yes |
| | 75 | A3 | V6 driver | yes |

No corner pin can cause the A10 fault.

### With a pull-up resistor on A10

**Idea:** the lower half is already known, so one read with A10 held high gives the other half.

**It has little chance if the resistor is only on adapter pin 23.** The programmer already drives that pin high for half of the read. The contact at lead 67 is the first thing to check. See [the reads so far](#reads-so-far).

*[Pins: H8/338 manual, figure 13-2. Limits: tables 13-5 and 16-1. A10 needs at least 2.4 V to read as high, and draws at most 2 µA]*

1. Power off. Check that chip lead 67 connects to adapter pin 23. If it does not, connect the resistor to **lead 67 itself**, because a resistor on pin 23 would not reach the chip.
2. Fit 4.7 kΩ from A10 to socket pin 32 (+5 V from the programmer, no other supply). Read, and save under a new name.
3. If the file is the same as before, disconnect pin 23 from the programmer, keep it connected to the chip, and use 1 kΩ to pin 32. Read again.
4. If it is still the same, measure lead 67 against socket pin 16 during a read. Near 0 V with 1 kΩ fitted means the pin is probably shorted inside the chip. Stop there, and do not use a smaller resistor. Near 5 V with an unchanged file means the A10 input is dead, and no resistor helps. Then a V2.07 chip from another machine is the best source.

**Only read.** Programming raises pin 32 to about 6 V and pin 1 to 12.5 V.

**Read twice**, and check both files:

```bash
python3 tools/check_dump.py NEW1.bin NEW2.bin
```

| Verdict | Meaning |
|---|---|
| no stuck line found | A complete dump. Go to [the next section](#when-a-good-dump-arrives-step-by-step) |
| BAD: A10, lower half | Nothing gained, A10 is still at 0 |
| BAD: A10, **UPPER half** | **The missing half.** Join it with the old dump |

```bash
python3 tools/join_halves.py OLD.bin NEW1.bin JOINED.bin
```

The script writes a file only if the two halves fit: calls from one half must land on routine starts in the other, and the program must run on correctly across the block borders. It was tested by splitting and joining V2.01, which gave back the original exactly. It refused a wrong version, shifted blocks and an unsteady read.

**On the board, pin 67 drives VV3** (chamber valve to RP2). The A10 input that is dead is used only in PROM mode; when the board runs, the same pin is P2.2, an output that drives VV3 through low-side driver U5. The input and the output are separate circuits on one pad, so the dead input does not by itself prove the output is dead. But three things now point at this one net, so the VV3 output is a leading suspect, not a remote one:

- The pin's input stage has failed (5 V on the lead still read as 0).
- On the schematic scan, the only coloured marks trace the VV3 circuit (U5 pin 7 to FH12-7, R37 to FH12-8, FH12 7/8 to F-9 pins 3/4), dated 2022-11-29. A prior investigator was already following VV3.
- U5, the VV3 driver, was replaced (it is socketed in the 2026 photo, soldered in the 2022 video).

The drive is **active low**: P2.2 low energises VV3, P2.2 high (the rest state) leaves it off. Against a hard short: Filipe's 5 V through 1 k on pin 67 means the pad is not clamped low, so an output **stuck low** (VV3 stuck on, fault 0D at ~5 s) is unlikely. The open question is the other direction, whether the pad can still actively pull **low** to energise VV3, and only PRE EVAC exercises that.

What the dumps do and do not show: in the 2022 video the self-test ran past 5 s with S2-1 ON, which a VV3-stuck-on fault (0D) would have stopped, so VV3 could switch **off**; nothing in the dumps shows it switching **on**. To separate the chip output from the downstream circuit before the warm-up, and to read the fault, see [the VV3 drive test](4-pump-down-test.md#the-vv3-drive-test). Watch the VV3 LED: off during the self-test, on in PRE EVAC. Fault 0D or 30 = stuck on; fault 31 (V2.01 numbering) = will not switch on.

## When a good dump arrives (step by step)

The tools are tested with V2.01 as a stand-in: they find the same program as the V2.01 listing, and a simulated A10 fault is caught. Run everything from the `EVAC-V2.07/` folder. The new dump is untrusted data, so pass it as an argument and never run a tool from its folder.

**Step 1 — check what arrived.** Copy the new file in (say `NEW.bin`) and run:

```bash
python3 -B tools/check_dump.py NEW.bin Firmware/FFY00/FH/EVAC-FH-U16-V2.07-*.bin
```

It reports, for each file, the version string and any stuck address line. Three outcomes:
- **"no stuck line found", version 2.07** — a complete dump. Use `NEW.bin` directly as `FULL.bin` and skip to step 3.
- **stuck at A10, reads 0x01 0x5E at the start** — the same fault as Filipe's chip (A10 low, lower blocks good). It adds nothing on its own; it would only help if a second read has A10 high.
- **stuck at A10 but the opposite half** (upper blocks good) — it completes Filipe's read. Go to step 2.

**Step 2 — join the two halves (only if needed).** With Filipe's read (A10 low, lower blocks) and the new read (A10 high, upper blocks):

```bash
python3 -B tools/join_halves.py Firmware/FFY00/FH/EVAC-FH-U16-V2.07-PS00008.bin NEW.bin FULL.bin
```

It refuses unless one file is stuck-low and one stuck-high, and it prints how well the halves fit (calls that land on a routine start across the join, border instructions, bad ones). A clean fit means the join is sound. `FULL.bin` is the complete image.

**Step 3 — confirm the readable half is unchanged.** The blocks that were always readable must match Filipe's old dump exactly, so the join or the new chip did not change the program:

```bash
python3 -B tools/verify_readable.py FULL.bin Firmware/FFY00/FH/EVAC-FH-U16-V2.07-PS00008.bin
```

It compares only the blocks Filipe could already read (A10 = 0) and must print "OK: all readable blocks ... match".

**Step 4 — make the full listing and compare with V2.01:**

```bash
python3 -B tools/make_listings.py FULL.bin listings
python3 -B tools/compare_v201.py listings/evac-v207.asm ../EVAC-V2.01/listings/EVAC-FH-U16-V2.01.asm listings/compare-v201.txt
```

**Step 5 — check the reconstruction against the truth.** Open [5-missing-half.md](5-missing-half.md): every block it predicted should now have real code, the fault handlers 20–35 (including 31 = VV3) should sit where it placed them, and the V2.07-only blocks should hold the vent option and the locks. Note every place the dump differs from the prediction — those are the real discoveries.

**Step 6 — document, in this order:**
1. Fill the entries marked "missing" in [2-firmware.md](2-firmware.md) and answer its [open questions](2-firmware.md#open-questions): the fault 0A test, the self-test at-rest checks, the LV sequence, the new vent option and the locks.
2. Extend the V2.01 [complete routine map](../EVAC-V2.01/4-firmware.md#complete-routine-map) note with anything V2.07 does differently.
3. Replace 5-missing-half.md's predictions with what was actually found, or mark it "confirmed by the DATE dump".
4. Re-check the [switch advice](README.md#does-the-switch-advice-hold) and the [VV3 drive test](4-pump-down-test.md) now that the whole program can be read.

**Step 7 — run it in the V2.01 emulator.** Change the send-routine address in `../EVAC-V2.01/tools/evac_board.c` from 7D9C to 9312 (the main state variables have not moved), rebuild, and re-run the pump-down scenarios to confirm the timings and faults on the real V2.07 code.

## Main changes from V2.01

Only from the readable half:

- **New vent option**, switched by the PC: the chamber is first filled for about 40 s through VV2, and only then V6 opens. [Details](1-operation.md#the-new-vent-option)
- **Two new lock procedures** (15 and 16). What starts them is missing.
- **Stage type requests (78xx)** are checked against the S2 settings and accept more types.
- **Airlock:** two new steps, and the contact must be steady for 10 readings instead of 5.
- **Message 77F2 is gone.** 77F1 now gives a class 6 fault. In V2.01 it was class 2, which vents.
- **Reports of VV2 to the LV board** now carry the values 4 and 2, which the LV board looks for. After a valve move, V2.01 sends 84 and 82 instead. *[V2.07 6A6A, 6B0E; V2.01 5764, 5808; LV V1.04 33E0–33F8]*
- **The same:** the readable steps of normal pump-down and EVAC LOCK, the DP rules, HT READY, the lamps and the at-rest check.

**Weakness that is still there:** a very fast vacuum loss may go unnoticed. Fault 06 still needs "HT was ready and fell" (798A), as in [V2.01](../EVAC-V2.01/4-firmware.md#why-the-fast-vacuum-loss-is-missed). The place that sets it is missing, so this is likely, not proven. To be safe, press VENT or switch off so that V4 closes.
