# EVAC V2.07 (Filipe's machine): what the damaged dump can and cannot tell

**Half of the program is missing, so V2.07 is not documented yet. The chip must be read again.** This page covers only what the good half shows. Nothing here is filled in from V2.01.

Chip U16, board FH. The version record says 2.07, 2001-04-10.

## The dump

- In both reads, every 1 KB block with address bit A10 set (0400–07FF, 0C00–0FFF, ... 9C00–9FFF) is an exact copy of the block below it. A10 stayed at 0 during reading.
- The two reads are identical from 0000 to BFFF, so they cannot repair each other.
- The other half looks sound. It disassembles cleanly, and 5,765 of its 6,828 instructions line up with V2.01 when addresses are ignored. Listing: [listings/good-half.asm](listings/good-half.asm), with the copied blocks left out.
- V2.07 is about 5.5 KB longer than V2.01, so it is not a small update.

## The switch and fault questions

**Proven** means read in the good half of V2.07, at the address given. **Likely** means inferred.

| Question | Answer | Basis |
|---|---|---|
| S2-1 = LV fitted | **Proven** where visible. LV steps and LV valve checks depend on this setting | 3076, 328E, 38F8, 39FC, 3B68, 4810, 491C, 4A28, 72DA |
| S2-2, 4, 5 = airlock modes | **Proven** as a group: any of them runs the airlock routine and the VS1/VS2 check | 08F8–0908, 7326–7354 |
| S2-3 = wait for the host | Likely the same. It is tested in matching places | 090C, 723C, 8014–81B0 |
| S2-6 = LV switch works VV4 by hand | The setting is still read by the front panel routine | 105E |
| S2-7 = two-wire V4 and VV1 switches | **Proven** | 7274–7292, 6906–69BC |
| Which physical switch sets which setting | **Unknown.** The routine that reads S2 (0EAA) is missing. Likely the same | below |
| Fault 37 exists, class 1, on the third bad check | **Proven.** The start of the check, which reads VS2, is missing | 7002–7018 |
| S2-5 opens VS2 right after FT1 | **Unknown** in the dump. Likely, from the video | below |
| S2-1 with S2-6 gives fault 0A | **Unknown.** The V2.01 test falls in a missing block | |
| Self-test lasts 10 s | **Unknown** in the dump. Likely, from the video | below |
| Faults 0B, 0C, 0D, 0E, 0F | **Proven**, same tests as V2.01 | 7296–7354 |
| DP: 15 min warm-up, 30 min limit, 15 min recovery | **Proven**, same limits | 7A3C, 7ACE, 7A70, 7B2C |
| 7 min SET-L limit (fault 05) | **Unknown**, missing | |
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
python3 check_dump.py NEW.bin
```

Two reads years apart failed in the same way, so suspect this chip's pin or its contact first.

**On the board, pin 67 drives VV3** (chamber valve to RP2). If the pin itself is damaged, VV3 may fail too. There is no evidence of that yet, and it would not explain the 2022 stop, which came before VV3 is used.

## Changes seen so far

Only from the good half, and not complete:

- New state numbers (15, 16, 17, 18 and 20, in hex) and new sequence code around them (2158–2324, 29CE–2B9A).
- The routine for state 6, EVAC LOCK, is reordered (38D4–3B48).
- **New vent option** (40B6–436C): VV4, V2, VV3 and VV2 open, then V1. After a wait VV3 closes, after another VV2 closes, then V6 opens. EVAC sends 4311 just before VV2 opens and 4310 just before it closes. The LV board answers by opening its needle valve fully, then moving it back ([LV V1.07](../../FP-low-vacuum/LV-V1.07/2-operation.md)).
- Messages 4320 and 4321 switch that option off and on, and only with S2-1 ON (8092–80B4, 9058–90CA). Not known: who sends them, and how the sequence is entered.
- LV V1.07, HT V1.21 and EOS V1.34 start the transmitter again when they pass the turn after a message (driver state F0, then FC). The older programs do not, which was harmless in the HT test. In V2.07 that code is in a missing block, so it is unknown here.
- New handling of host airlock requests, 78xx (82A8–82C4).
- V2.01 answers a redundant LV request with 4402 and a redundant HV request with 4404. In V2.07 that code is in a missing block, so this is unknown.
