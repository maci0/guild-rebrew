# Title offices 0x23 to 0x25: nominate, vacate, assign

Generated from [`data/offices/amt-title-office-cycle.json`](../../data/offices/amt-title-office-cycle.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Cycle that awards one of the three title offices per year. In years not divisible by 4 one title is selected by year modulo 4. Up to four holders of the matching top city office are nominated, the current title holder is removed, and the ruler picks the nominee with the best score. The selected index is shared with all machines through a system message.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-title-office-cycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 3 | 10 | `amt_SelectedSpecialOfficeIdx (GoldTL 0x007728d0)` |

Reviewed: a second reader compared every transition with the code.

![Title offices 0x23 to 0x25: nominate, vacate, assign](../../svg/offices/amt-title-office-cycle.svg)

```mermaid
stateDiagram-v2
    state "No title selected" as s0
    state "Title selected, nominees flagged" as s1
    state "Old title holder removed" as s2
    [*] --> s0
    s0 --> s0: nominate [year ＜ 4 || year % 4 == 0]
    s0 --> s1: nominate [!ruler_present]
    s0 --> s1: nominate
    s1 --> s2: vacate [year ≥ 4 && year % 4 != 0 && title_holder_alive]
    s1 --> s2: vacate
    s2 --> s0: assign [!ruler_present]
    s2 --> s0: assign [nominees ＞ 0]
    s2 --> s0: assign
    s0 --> s0: assign
    s0 --> s0: vacate
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No title selected | `-1` | initial | None of the three title offices is up for award. amt_GetSpecialOfficeId returns 0. |  |
| Title selected, nominees flagged |  | normal | One title office is up for award and its candidates are chosen. amt_GetSpecialOfficeId returns the title role. d2_RunTagesordnungDialog reads it for the Tagesordnung (agenda). |  |
| Old title holder removed |  | normal | The title is free and waits for the ruler's choice among the nominees. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No title selected | nominate | `year < 4 \|\| year % 4 == 0` | No title selected | No title in the first four years and in years divisible by 4. |  |  | `amt_NominateSpecialOfficeCandidates.c:61` |
| 1 | No title selected | nominate | `!ruler_present` | Title selected, nominees flagged | The index is sent first (system message 0x14). Without a ruler nobody is nominated. | `sel = year % 4 - 1`<br>`title = 0x22 + year % 4`<br>`nominees = 0`<br>`appointed = 0` | `amt_SendSpecialOfficeSlot` `amt_GetOfficeOverlord` | `amt_NominateSpecialOfficeCandidates.c:75` |
| 2 | No title selected | nominate |  | Title selected, nominees flagged | The four best scores get the nomination bit 0x4000, 0x8000 or 0x10000. Player characters get message 0x42b1. | `sel = year % 4 - 1`<br>`title = 0x22 + year % 4`<br>`nominees = min(eligible, 4)`<br>`appointed = 0` | `amt_SendSpecialOfficeSlot` `amt_ScoreOfficeCandidate` `cm_RequestChangeBits` `he_PostEntityMessage` | `amt_NominateSpecialOfficeCandidates.c:109` |
| 3 | Title selected, nominees flagged | vacate | `year >= 4 && year % 4 != 0 && title_holder_alive` | Old title holder removed | Status 1 system command without a character empties the title slot. amt_ApplyOfficeAssignment clears the title bit of the old holder. |  | `amt_SendOfficeCommand` | `amt_VacateSpecialOffice.c:27` |
| 4 | Title selected, nominees flagged | vacate |  | Old title holder removed | The title slot is already empty or the year has no title, so nothing is removed. |  |  | `amt_VacateSpecialOffice.c:21` |
| 5 | Old title holder removed | assign | `!ruler_present` | No title selected | No ruler: the nomination bit is cleared on every nominee and index -1 is sent. | `sel = -1`<br>`nominees = 0` | `cm_RequestChangeBits` `amt_SendSpecialOfficeSlot` | `amt_AssignSpecialOffices.c:129` |
| 6 | Old title holder removed | assign | `nominees > 0` | No title selected | The nominee with the highest score gets the title by a status 1 system command. If he has type 5, 6 or 7, message 0xa5 goes to him and to every player. The apply step clears the nomination bit on all characters. | `sel = -1`<br>`nominees = 0`<br>`appointed = 1` | `amt_ScoreOfficeCandidate` `amt_SendOfficeCommand` `cm_SendCopyEntityData` `amt_SendSpecialOfficeSlot` | `amt_AssignSpecialOffices.c:146` |
| 7 | Old title holder removed | assign |  | No title selected | Nobody was nominated, so the title stays vacant and the selection is reset. | `sel = -1` | `amt_SendSpecialOfficeSlot` | `amt_AssignSpecialOffices.c:175` |
| 8 | No title selected | assign |  | No title selected | Index 3 or above, read as unsigned, returns at once. This covers -1. |  |  | `amt_AssignSpecialOffices.c:102` |
| 9 | No title selected | vacate |  | No title selected | No title is selected this year, so the vacate step does nothing. |  |  | `amt_VacateSpecialOffice.c:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `nominate` | amt_NominateSpecialOfficeCandidates() | Step 2 of he_RunSpecialOffices. |
| `vacate` | amt_VacateSpecialOffice() | Step 3 of he_RunSpecialOffices. |
| `assign` | amt_AssignSpecialOffices() | Step 4 of he_RunSpecialOffices. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `year` | input | int | 5 | 0..400 | First dword of gm_GameTime (year counter). |
| `ruler_present` | input | bool | 1 |  | amt_GetOfficeOverlord found a holder: slot 0x27 for title 0x24, slot 0x26 for titles 0x23 and 0x25. |
| `eligible` | input | int | 2 | 0..768 | Characters with the required bit, none of the bits 0x3e00, byte +0xd at least 7 and type 2 to 7, whose nomination score is above 0. The top-four insertion starts from empty entries of score 0, so a candidate scoring 0 or less is never nominated (amt_NominateSpecialOfficeCandidates.c:86-90). |
| `title_holder_alive` | input | bool | 1 |  | The title slot has a holder record. |
| `sel` | internal | int | -1 | -1..2 | amt_SelectedSpecialOfficeIdx. 0, 1, 2 select titles 0x23, 0x24, 0x25. |
| `nominees` | internal | int | 0 | 0..4 | Characters carrying the nomination bit. |
| `title` | output | int | 0 |  | Title office of the current cycle. |
| `appointed` | output | bool | 0 |  | 1 when the assign step granted the title to a nominee. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_NominateSpecialOfficeCandidates` | C source | RELOC | GOLDTL `0x004ad2e0` | [`amt_NominateSpecialOfficeCandidates.c`](../../../../src/Develop/DieGildeAddOn/game/amt_NominateSpecialOfficeCandidates.c) |
| `amt_VacateSpecialOffice` | C source | RELOC | GOLDTL `0x004ad630` | [`amt_VacateSpecialOffice.c`](../../../../src/Develop/DieGildeAddOn/game/amt_VacateSpecialOffice.c) |
| `amt_AssignSpecialOffices` | C source | RELOC | GOLDTL `0x004ad6a0` | [`amt_AssignSpecialOffices.c`](../../../../src/Develop/DieGildeAddOn/game/amt_AssignSpecialOffices.c) |
| `amt_SetSpecialOfficeIndex` | C source | RELOC | GOLDTL `0x004ad2d0` | [`amt_SetSpecialOfficeIndex.c`](../../../../src/Develop/DieGildeAddOn/game/amt_SetSpecialOfficeIndex.c) |
| `amt_GetSpecialOfficeId` | C source | EXACT | GOLDTL `0x004ad2b0` | [`amt_GetSpecialOfficeId.c`](../../../../src/Develop/DieGildeAddOn/game/amt_GetSpecialOfficeId.c) |
| `amt_SendSpecialOfficeSlot` | C source | RELOC | GOLDTL `0x004ad4d0` | [`amt_SendSpecialOfficeSlot.c`](../../../../src/Develop/DieGildeAddOn/game/amt_SendSpecialOfficeSlot.c) |
| `amt_ScoreOfficeCandidate` | C source | RELOC | GOLDTL `0x004ad500` | [`amt_ScoreOfficeCandidate.c`](../../../../src/Develop/DieGildeAddOn/game/amt_ScoreOfficeCandidate.c) |
| `amt_GetOfficeOverlord` | C source | RELOC | GOLDTL `0x004e9110` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- Tables read from the GoldTL data at 0x00664e0c: title by year modulo 4 is 0x23, 0x24, 0x25 for 1, 2, 3. Required bits are 0x40, 0x80, 0x100 (top city office of groups 4, 5, 6). The excluded mask is 0x3e00 for all three. Nomination bits are 0x4000, 0x8000, 0x10000.
- The index is not written directly. amt_SendSpecialOfficeSlot sends system message 0x14 and the command handler (command.c:5840) calls amt_SetSpecialOfficeIndex on every machine.
- he_RunSpecialOffices (actions slice) drives the cycle: its steps 0 and 1 handle the historical rulers, steps 2, 3, 4 call the three functions modelled here, with timed waits between them.
- amt_VacateSpecialOffice derives the title from the year again and does not read the selected index.
- amt_ScoreOfficeCandidate adds relation to the ruler times 0.01 (doubled in the assign step), 0.2 times (byte +0xd + 1), and for the held and the highest city office the average relation to the other holders of that group weighted by the office level divided by the level of role 0x1b.
- amt_SelectedSpecialOfficeIdx (GoldTL 0x007728d0) is 0 in the executable image, but every game sets it before use: gm_LoadHistoricalTable writes -1 (gm_historical_table.c:24, 0x004acbcc), gm_FreeHistoricalTable writes -1 (0x004acf56), and ls_LoadHighOfficeTargets reads the saved value or writes -1 on a read error (ls_LoadHighOfficeTargets.c:30-34, 0x004adc02 and 0x004adc2b). The model therefore starts with -1.
- In the nominate step a missing ruler returns after the index was sent, so the index stays selected with no nominees until the assign step resets it.
