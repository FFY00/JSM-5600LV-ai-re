# Can U16 read out its own ROM while running?

The question, after the A10 input died: the running CPU still reads its whole ROM internally, because it makes the addresses itself and does not use the dead P2.2/EA10 input pin. Only the PROM-mode read-out through that pin is lost. So is there any way to make the live chip send its ROM out? Read from the firmware and the Hitachi H8/338 manual only. Nothing was tried on hardware.

**Verdict: no practical non-destructive route.** The firmware has no command and no usable bug that sends memory out, and the processor's modes stop injected code from running while the ROM is readable. The best remaining source is a dump of another V2.07 chip.

## 1. Does the firmware send memory out?

No. The message dispatcher (7F38, cases at 8000–8336) compares each 16-bit message against **25 fixed constants** and acts; none carries an address. The only replies that return stored data send fixed things:

| Message in | Reply | What it reads |
|---|---|---|
| 6F25 | version record | a **fixed** table in ROM (895C → 955C), the bytes 2.07 2001-04-10 only |
| 65FF | DIP switches | the S2 port (899A) |
| 63FF | status | state and mode flags (8364) |
| 64FF | fault | the current fault code (872A) |

No message reads an address given to it. The handlers that take a value from the message (stage type 90CC, vent option 9058) check it against a few constants and store a flag; they never use it as an index or address. The compiled jump tables (switch at 2030, 28A4) are indexed by the **internal** state, with a range check, and jump only to fixed ROM addresses. So there is no "read memory" command and no unchecked index or length that could be turned into one. The PC service tools in 4.04 and 5.26 only send these same fixed commands.

## 2. Can injected code run while the ROM is visible?

No, because of how the H8/338 modes work (*manual, sections 2 and 3*):

| Mode | On-chip ROM | External bus | On the board |
|---|---|---|---|
| 1 | **disabled** | yes | — |
| 2 | enabled | yes | — |
| 3 | enabled | no | **this board** (MD0, MD1 high) |

- The mode is set only by the MD0 and MD1 **pins**. The mode register MDCR is read-only (FFC5), so software cannot change mode.
- To run your own reset code you must disable the on-chip ROM (mode 1). The ROM is then **not in the address map**, so you cannot read it.
- To read the ROM you must enable it (mode 2 or 3). Then address 0 is on-chip ROM, so **reset runs the factory firmware**, which has no dump command.
- The factory firmware **re-initialises RAM at every reset** (015E → 0172 → fill at 01DE) and never jumps into RAM or into external space. So a small program left in on-chip RAM cannot be reached: the reset path overwrites it and runs the ROM instead.
- PROM mode addresses the ROM through the **same P2.2/EA10 pin that is dead**. That is exactly the read that failed.

The lock is: ROM visible means factory code runs; your own code runs only with the ROM switched off. There is no mode that gives both.

## 3. Routes that remain

| Route | Hardware | Risk to this chip | Confidence it works |
|---|---|---|---|
| **Dump another V2.07 chip** (aToms, see `../../compatibility.md`) | a working programmer | none | high |
| Bench fixture in mode 2 with external RAM and a dumper | custom board, logic, external RAM; chip lifted off FH | medium (handling, heat) | **none** — the factory reset vector still runs, so the dumper never starts |
| Mode 1 with a dumper in external memory | as above | medium | **none** — the ROM is disabled, so there is nothing to read |
| Decap and microprobe the EPROM array | specialist lab | destroys the chip | low, and this is Filipe's only chip |
| Glitch the running chip into a stray jump | fault-injection rig | high | very low |

**Nothing is to be tried on the installed board while it drives valves and pumps.** The address and data lines are the valve-driver and input pins (ports 1, 2, 3), so bringing up an external bus there would move valves.

**Recommendation:** read a V2.07 chip from another machine. Everything else either cannot work or risks the only chip Filipe has.

## The two bench ideas, examined in detail (2026-12-23)

Two ways to beat the mode lock were proposed. Both fail; here is exactly why.

### Idea A — plant a dumper in RAM, then warm-reset into mode 2/3

Keep the power on, run external code in mode 1 (ROM off) to fill the on-chip RAM (F780–FF7F) with a dumper and aim the firmware's three software-timer callback slots (F7E4, F7EC, F7F4) at it, then reset with the mode pins set to 2 or 3 so the factory firmware runs with the ROM readable — hoping it calls a planted pointer before it clears RAM.

**It does not work.** RAM contents *do* survive a warm reset (the manual initialises the RAME *enable* bit on reset but never says reset clears RAM, and the emulator confirms reset leaves memory untouched). But the firmware clears its variable area almost at once (0172 → 01D2/01DE), and that clear destroys the planted pointers long before anything could use them. The [emulator test](../EVAC-V2.01/tools/self_read_test.py) ([result](../EVAC-V2.01/listings/self-read-test.txt)) plants all of RAM with 0xAA and the three callback slots with a pointer into RAM, resets, and measures (steps = instructions from reset):

| slot F7E4 cleared | slot F7EC cleared | slot F7F4 cleared | interrupts first enabled (I=0) | first interrupt | code run from RAM |
|---|---|---|---|---|---|
| 834 | 802 | 770 | **1842** | 1905 | **never (0)** |

All three callback pointers are overwritten by step ~830, about a thousand instructions before interrupts are enabled at step 1842 — and the timer-callback ISR, the only code that calls through those pointers, cannot fire until then (every interrupt is gated by the I bit, which reset sets to 1). Execution never enters RAM in any scenario. **NMI is not a way in either:** its vector (ROM 0x0002) is **0x0000**, an unused/null handler, so an NMI would land at 0x0000 and run the vector table as code — and the stack pointer is not set that early, so it would crash, not divert cleanly. *[E: [self_read_test](../EVAC-V2.01/tools/self_read_test.py); manual §2 reset and RAME; ROM vector table.]*

### Idea B — switch the mode pins live to reveal the ROM

Run external code in the space that is external in both modes (above the 48 KB ROM in mode 2), start in mode 1 (ROM off), then toggle MD1/MD0 to mode 2 so the ROM appears, without a reset.

**It does not work.** The manual sets the operating mode — the address map and ROM-enable — **when the chip comes out of reset** (§2). The MDCR's MDS1/MDS0 bits only *report* the pin levels when the register is read; they do not re-map memory, and the manual gives no mechanism for the map to follow the pins while running. So changing the pins mid-run does not make the ROM readable; only a reset re-latches the mode, and a reset runs the factory firmware — which is idea A. *[Manual §2 and MDCR §2.3.]*
