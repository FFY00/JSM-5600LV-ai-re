# Differences: drawings, terminus and Filipe

Where the drawings, terminus' machine and Filipe's machine do not agree, and where the drawings disagree with themselves. Marks as in the [README](README.md#marks). The photo comparison board by board is in [parts and date codes](../sem-ffy00-parts.md).

## Boards fitted

| Board | On the drawings | Terminus | Filipe |
|---|---|---|---|
| CE lens | PK02132 (5600) and PK02137 (5500) | PP02132-2 | PP02132-2, revision E |
| CF scan drive | PK02133 | not photographed close | PP02133-4, revision D |
| CH scan generator | PK02134, revision J | PP02134-3, before revision E | PP02134-3A, revision I or J |
| DH video | PK02143 | not photographed close | PP02143-4, revision D (number confirmed in full by a third machine's board photo) |
| CD | PK02161 | see [parts](../sem-ffy00-parts.md) | PP02161-2 |
| FH | PK02151, revision C | see [parts](../sem-ffy00-parts.md) | PP02151-6 |
| BJ | PK02122, revision C | PP02122-4, revision C | PP02122-4, revision C likely |
| FP | PK02213 | see [parts](../sem-ffy00-parts.md) | PP02213-3 |
| NP | **PK02183 only** | PP02182-3, not drawn | PP02183-1 |
| NM | **not in the book** | PP02181-4 | none |
| Options | [Table](options.md) | ACU, external scan, scan rotation | Motor stage, probably backscatter |

**The board number does not tell the revision.** Compare the parts named in [drawing revisions](../Documents/drawing-revisions.md).

**The book fits Filipe's machine better than terminus'.** For terminus' two image boards there is no drawing at all.

## Same on both machines, not as drawn

| Item | Drawing | Both machines |
|---|---|---|
| Reset of the HT board | Sheets 15 and 18: from CD14 | From FH15, as sheet 12 shows. [Resets](power-on-and-interlocks.md#resets) |
| V4 position switch | Three wires, older revision | Two, S2-7 ON |

## The drawings disagree with each other

"Use" is what the wiring itself, a later revision or a photo supports.

| Topic | One place | Another | Use |
|---|---|---|---|
| Cooling water fails | 1, 45: valves, pumps and DP heater lose their supply. Electronics, PC outlets and high voltage are not in that chain | The manual [contradicts itself](../Documents/manuals.md#if-the-cooling-water-fails): the general cautions say that the main power shuts down, pages 3-5 and 3-117 fit the drawings | The drawings, most likely *[I]*. Not tested. **Switch the machine off yourself.** No wire for a full switch-off is drawn: the CW-TEMP plug AB6 is [not used](../Boards/AA-power-supply/2-control-board.md#ab6-and-the-board-relay-ry3-are-not-used-here) *[I]* |
| Fuses F2, F3, F7, F9 | Sheet 1 | Manuals | [Lower value](../Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit) |
| OT4 pins | Label on 10 | Wiring on 10 | Wiring. Measure first |
| Supply of DH5 | 39, 40: AC9, ±18 and ±8 V | 2, 7: AC7, ±20 and ±10 V | AC7 |
| Image shift supply | 18: CF12 | 2: CF13, revision D | Both sockets are joined |
| CF2 source | "AD44" on 32 | 2, 8: AD9, AD3 | AD9, AD3 |
| Data cable of CE9 | 28: "PK02131 CD2" | 18, 20: CD6 | CD6 |
| Data cable of CF5 | 32: "PK02131 CD3" | 18, 20: CD5 | CD5 |
| CE6 partner | 28: "PK02133 CN23" | 18: CH2 | CH2 |
| CH2 partner | 35: "CW6" | 18: CE6 | CE6 |
| DH9 pins 3 and 1 | Printed "0V" on 42 | Wiring on 42, and 71 | **+5 V and −5 V** |
| FH6 source | 44: "CD4" | 43, 48: NM7 | NM7 |
| Reset + and − | BJ14, BJ15 on 15 | FH5 on 44, CD2 on 18 | Pin 3 is + |
| Video at CD11 | 39 as printed: pin 3, orange | 39 revision A, by hand: pin 2, red. 22: pin 2, and 3 not connected | Pin 2 |
| RP1 signal | 1: contact of RY5 on pins 2 and 1, white wire on 3 | 44: FH16 needs 3 and 2 | 3 and 2 |
| BJ13 | 12: terminator | 57: cable to FP6 | LV machine: cable |
| Bus cables at FH and BJ | 5: BJ13 to FH6, FH7 to the desk | 12, 43, 48: NM7 to FH6, FH7 to BJ12 | 12, 43, 48. FH6 and FH7 are joined on the board, and so are BJ12 and BJ13, so both ways work electrically. The end of the bus still needs its terminator |
| Bias motor and pot pairs on BJ3 | 12: motor 10/9 with pot 6/5/4, motor 8/7 with 3/2/1 | 16: motor 8/7 with pot 6/5/4, motor 10/9 with 3/2/1 | [Unknown](../Boards/BJ-high-voltage/circuits.md#connectors) |
| Wires at BJ | 12: W203, W204 | 3: W189, W198, W312 | Sheet 3 |
| TM1–TM2 on DH | 3: fitted | 39: crossed out | Unknown |
| TM1–TM2 on CD and FH | 3: no wire | 18: link on CD. 43: two wires on FH | No wire, on both machines *[P]* |
| TM1 and TM3 on DH | 39: TM1 ground, TM3 guard | 40: TM1 chassis, TM3 0 V | Sheet 40. [All lugs](grounding.md#which-lug-is-0-v-and-which-is-the-shield) |
| TM1 and TM2 on CH | 18: TM1 guard, TM2 ground | 35: TM1 0 V, TM2 chassis | Sheet 35. [All lugs](grounding.md#which-lug-is-0-v-and-which-is-the-shield) |
| ACU supply AC10 | 61: AT20 | 67, 74: AT8 | The two sockets are joined on the board *[S: 65]* |
| BCX number | 61: PK02610 | 67: PK02620 | PK02620. PK02610 is the motor stage |
| NP4 partner of BCX | 67, 68: PK02182 | 49: PK02183 | Depends on the machine |
| Motor stage mains | 76: plug "A5" | 76: text "A4, LV REMOTE" | [Look at the machine](options.md#motor-stage-supply) |
| EF4 | 76: PC socket | 77: ribbon to the Z board | Two different connectors |
| Auto scan blanking | 50: socket with a blurred number | 56: NP14 | NP14 carries both signals |
| Photo recorder transformer | 81: 28, 19, 9 V at 0.8 A | 90: 23.3, 16.2, 8.5 V at 1.4 A | Probably without and with load *[I]* |
| LV reset sockets | 60: EP4, EP5 | 57: FP4, FP5 | The same parts |
| FH11 | 43, 57: 15 pins | 46, 66: 10 pins | 10 pins *[P]* |
| CH6 and DH19 | 39: a cable joins them | 18: CH6 without cable. 35–38, 40–42: neither socket | Unknown |
| Source of CD10 | 23: "A15" | 6, 18: A-13. A-15 is the reset on CD2 | A-13 |
| Reset source of the LV board | 57: BJ14 | 60: "FH15" | The same line: FH15 feeds BJ15, which is joined to BJ14 |
| ACU plug AT10 | 64: "ES4" | 74, 75: ES5 | ES5 |
| ACU plug AT19 | 61: 5600-DMASW, plug DA4 | 63: 5600-ACT, plug EK8 | Same drawing number, PK02631. [Pins](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md#current-meter-switch-at19) |
| Photo recorder bus to the ACU | 61: LN17 to AT2 | 62 and 84, by hand: LN15 to AT3 | Either. LN15 and LN17 are joined, and so are AT2 and AT3 |
| Use of CD4 and CD14 | 21: "OPTION PRD", the photo recorder | 61: the ACU, AT2 and AT4. 81: the recorder is on NM6 and NM8 | 61 and 81. With both options the ACU bus cable goes to the recorder (LN17) instead of CD4 *[S: 61]* |
| ES1 | 75: "PK02330" | 74: PK02320 | PK02320 |
| Source of LN18, photo recorder reset | 84: NM5 | 81: NM8 | NM8 |
| Plugs called F5 and F6 | 43: DP thermostat and V8 capacitor | 58: VV3, and a mains plug marked F6 or F8 | Different plugs with the same name. [How to tell them apart](../Boards/FP-low-vacuum/unit-wiring.md#measure-the-coil-and-the-capacitor) |
| PA45 pins 1 and 8 | 18: 8 output, 1 current limit | 34: 1 output, 8 current limit | [Sheet 18](../Boards/CF-scan-drive/README.md#the-power-amplifiers) |
| Wire numbers W312, W317, W254 | Used twice | | [Grounding](grounding.md#unclear-on-the-drawings) |
| Backscatter board | 41, 42: PK01251 | 69 to 71: PK02251 | PK02251 |
| Name of the low vacuum unit | 58, label at plug F+9: "5800-LV" | Titles of 57 and 58: 5600-LV | 5600-LV |

## Hand changes in the book

The book is a copy of drawings with corrections in pen. Those that change a value are in the revision tables of the board pages. A copy of the book also has yellow and red marks on the VV3 wires (sheets 46, 57, 58). They follow one circuit and change nothing. Someone was tracing [the VV3 circuit](../Boards/FP-low-vacuum/unit-wiring.md#vv3-overloads-its-driver) before.

## What the drawings cannot answer

- Any measured voltage, current or waveform. JEOL prints almost none.
- Terminus' NM and NP boards, the PC, the inside of the switching supplies.
- The motor stage boards EF and EH (made by Deben). Only their cables are drawn.
- The probe current unit PK02222 and the meter switch PK02631.
- The contents of the logic chips. [Most were read](../Boards/GALs.md), U29, U65 and U67 on NP were not.
- The vacuum pipes in real size, water connections, and any transformer in front of the machine.
- What SL1 moves, though [the detector switch in the tank](power-on-and-interlocks.md) is very probable, and where fuse F2 of the LV box sits.
- Values that cannot be read: F1 on PS CTRL, R92 on CH, the crossed-out older hand values of R45, R46 and R57 on DH, F6 of the photo recorder, and the dates of CF revision D, DH revisions B and D, and ES revision B.
