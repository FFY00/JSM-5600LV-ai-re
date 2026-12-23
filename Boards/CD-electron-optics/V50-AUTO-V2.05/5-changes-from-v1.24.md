# Changes from V1.24 to V2.05

V1.24 is dated 1999-06-16 and V2.05 is dated 2002-08-05. Of 1,083 routines, 841 are the same apart from addresses. The scan patterns, the A/D targets and the hardware are the same. Commands are hexadecimal, and code addresses are V2.05.

Both versions were run in the emulator. Effects marked I are what the change should mean on the machine. None has been seen on one.

## What you may notice

| Change | V1.24 | V2.05 | On the machine |
|---|---|---|---|
| **Gun commands 41A1, 41B1, 4191** | All ran the full alignment and answered 4104, 4102 | Filament only, tilt and shift only, and full. Own answers *[F: E9D50; E: `gun_filament`, `gun_align`, `gun_4191`]* | The PC's separate functions for filament and alignment work |
| **Gun alignment below 5 kV** | Always 30 kV. Filament only: present kV | 5 kV for the parts, and for the full one after 6A01 *[E: `gun_5kv`]* | Enough beam to align, without going to 30 kV |
| **Low vacuum detector, 0C and 17** | Focus, stigmator, contrast did nothing | All work *[F: E7446; E: `lvse`]* | Automatic functions with LVSE |
| **Automatic focus after a kV change** | Started after 2.5 s even with the beam blanked | Not started, sends 5F02 only. After 3E01 as before *[E: `after_kv_blanked`]* | No nonsense focus on a black screen |
| **Contrast or brightness search fails** | Result could be undefined | Other methods, or a fixed value *[F: E6BD0]*. The limit of 20 tries (decimal) when halving is the same in both | Fewer strange results (I) |
| **Gun alignment stopped during the search** | Filament stays at C8, its highest search value | The filament search still runs, except when the stop comes before the first search *[E: `gun_stop`]* | Less risk of an overheated filament |
| **Gun alignment on a black picture** | Filament goes to **C6**, almost the highest value of the search | Filament goes to 6A, the lowest *[F: E7F12, jump `jae` changed to `ja`; E: `gun_no_picture`]* | Less risk of an overheated filament |
| **COMPO or SHADOW too weak for the target** | Last search uses the fixed value 80. If the A/D does not rest near 80, contrast ends at 000 *[F: F0D6E]* | That search is gone. Gain ends at F40 *[E: `weak_backscatter`]* | The picture no longer disappears after ACB |
| **COMPO contrast search** | Brightness fixed while the gain rises | Brightness is corrected at each step *[F: F12B2]* | Search does not run into white or black (I). But without a picture ACB now takes 56 to 87 s instead of 4 s *[E: `flat_picture`]* |
| **Brightness by halving** | Ends within 1 of the target | Ends within 2, but with COMPO and SHADOW still within 1 *[F: E61B0, E553A, F0924]* | Not noticeable |
| **Contrast after a full gun alignment (4101)** | Starts at once | Every run waits 0.3 s first, until another gun command comes. The number of the last gun command is no longer cleared *[F: E736A, EC860; E: ACB timed with both values]* | Not noticeable |
| **Quick contrast before focus and gun alignment** | Brightness 620, contrast steps of 8 | Brightness 680, steps of 10 *[F: E69E7]* | Gun alignment takes 36 s instead of 41 s in the emulator |
| **Z sensor type 7804** | Unknown, sensor used as it is | 12.5 mm subtracted *[E: `z_offset`]* | For another sensor position (I). PC software 5.26 never sends it |
| **Search curves** | 6Exx answers with an empty list | 6E08, 6E09, 6E0A send the curves *[E: `curves`]* | [Diagnosis](4-firmware.md#search-curves) |

## What matters on the bus

| Change | V1.24 | V2.05 |
|---|---|---|
| **`00` after `F1`** | Sent | Not sent *[E: `refused`]* |
| **Message refused with F9** | Repeated at once | Repeated at its next turn *[E: `refused`]* |
| **Refusals of several boards collide** | Repeated | **Message lost** *[F: F94E0; E: `refused`]* |
| **Next board does not take the turn** | 3 tries | 10 tries *[E: `lost_turn`]* |
| **1E07 reports** | Every 0.5 s, tried for ever when the queue was full | Every 0.7 s, tried once *[F: E0604]* |
| **Version answer** | EF21 0102 0499 0616 | EF21 0200 0502 0805 |

The bus program changed in the same way as in [FIS V3.14](../../../Communication/inter-board-bus/4-versions.md).

## New and changed messages

| Message | Change |
|---|---|
| 4191, 41A1, 41B1 | Own meaning. Answers 4194, 4192, 41A4, 41A2, 41B4, 41B2 |
| 6A0x | New, with answer 6A8x |
| 6E08, 6E09, 6E0A with 0001 | New meaning, answers 6E08 to 6E12 |
| 7804 | New |
| 40xx | Also switches the low vacuum detector relay |
| 4F0C, 4F17 | Now supported |

**Codes, parameters and answers of 52, 53, 54, 59, 5B and 5E did not change.** Only what they do with signals 0C and 17 did. *[F: the command tables of both versions were compared entry by entry]*

## Still the same

- No failure message, and no time limit for the end of sampling. *[E: `black`, `no_sampling_end`]*
- A hang still blocks the bus. *[E: `hung_blocks_bus`]*
- Messages that arrive during a bus request are thrown away. *[F: E08D8, E0942]*
- The stigmator search, its table and its undefined result when all scores are 0. *[F: E791A, E763A; E: `asd_no_signal`]*
- The widest focus search is never reached when the Z sensor is out of range. *[F: EBB97–EBBAD]*
- 3E01 limits gun alignment to the filament.
- All limits of the focus and stigmator searches, the table of expected objective settings, and how the PC's adjustment values are used. **So the values of 2002 mean the same in both versions.** *[F: compared routine by routine; E: `stig_2002`, `acb_targets`, `bei_brightness`]*
- Lost settings during a function, the weak first focus, the stigmator grid without its centre, the scaling fault in the third tilt grid, and the faults of 1E10 and 1E14. *[E: the same [conditions](listings/emulator-conditions.txt) give the same decisions]*

## Swapping the chips

- **U22 and U23 must be from the same version.** Each holds half of every instruction.
- **V2.05 in terminus' microscope (I):** the bus works mixed, see the [bus pages](../../../Communication/inter-board-bus/4-versions.md). HT V1.18 never sends the new gun commands, so only the full alignment remains.
- **V1.24 in Filipe's microscope (I):** the PC's filament and alignment functions would both run the full alignment at 30 kV and answer 4102. FIS V3.14 waits for 41A2 and 41B2 in separate registers, so the PC would not see them end. *[[FIS V3.14 registers](../../NP-image-memory/FIS-V3.14/4-firmware.md#registers)]*
