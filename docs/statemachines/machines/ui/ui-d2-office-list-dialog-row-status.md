# Office list row status icons

Generated from [`data/ui/ui-d2-office-list-dialog-row-status.json`](../../data/ui/ui-d2-office-list-dialog-row-status.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Office list dialog](ui-d2-office-list-dialog.md)

For each listed person the rebuild picks the fourth status icon (row field +0x28, drawn in the lower right corner of the portrait tile): icon 0x6cb when the local player has a running action 0x45, HE_ERPRESSUNG (blackmail), against the person, otherwise one of four icons by gm_GetEntityHealth thresholds.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-office-list-dialog-row-status)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 7 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Office list row status icons](../../svg/ui/ui-d2-office-list-dialog-row-status.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Row not computed" as s0
    state "Pick icon" as s1
    state "0x6cb blackmail running" as s2
    state "0x6d2 below 100" as s3
    state "0x6d1 below 350" as s4
    state "0x6d0 below 650" as s5
    state "0x6cf 650 or more" as s6
    [*] --> s0
    s0 --> s1: compute
    s1 --> s2: [action_45]
    s1 --> s3: [value ＜ 100]
    s1 --> s4: [value ＜ 350]
    s1 --> s5: [value ＜ 650]
    s1 --> s6
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Row not computed |  | initial | The person's card does not yet have its fourth status icon. |  |
| Pick icon |  | choice | The game decides which status icon describes the person for the local player. |  |
| 0x6cb blackmail running | `0x6cb` | final | The card shows icon 0x6cb: the local player is already blackmailing this person (action 0x45, HE_ERPRESSUNG; an interrogation uses the same action). |  |
| 0x6d2 below 100 | `0x6d2` | final | The card shows icon 0x6d2, the lowest of four grades of the value gm_GetEntityHealth returns. |  |
| 0x6d1 below 350 | `0x6d1` | final | The card shows icon 0x6d1, the second lowest grade of that value. |  |
| 0x6d0 below 650 | `0x6d0` | final | The card shows icon 0x6d0, the second highest grade of that value. |  |
| 0x6cf 650 or more | `0x6cf` | final | The card shows icon 0x6cf, the highest grade of that value. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Row not computed | compute |  | Pick icon | While the list is rebuilt, the game checks whether the local player is already acting against this person. | `text4 = 0` | `he_StartHandlungSearch` `he_fn_Handlung` | `0x005cb10a` |
| 1 | Pick icon | automatic | `action_45` | 0x6cb blackmail running | The player already has that action running against the person, and the card says so. | `text4 = 0x6cb` |  | `0x005cb10a` |
| 2 | Pick icon | automatic | `value < 100` | 0x6d2 below 100 | No action is running and the person's value is below 100, the lowest grade. | `text4 = 0x6d2` | `gm_GetEntityHealth` | `0x005cb161` |
| 3 | Pick icon | automatic | `value < 350` | 0x6d1 below 350 | No action is running and the person's value is below 350. | `text4 = 0x6d1` |  | `0x005cb17c` |
| 4 | Pick icon | automatic | `value < 650` | 0x6d0 below 650 | No action is running and the person's value is below 650. | `text4 = 0x6d0` |  | `0x005cb194` |
| 5 | Pick icon | automatic |  | 0x6cf 650 or more | No action is running and the person's value is 650 or more, the highest grade. | `text4 = 0x6cf` |  | `0x005cb1aa` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `compute` | Rebuild reaches the row | The list rebuild reaches this person's row. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action_45` | input | bool | 0 |  | A Handlung of type 0x45 has +0xac equal to the local player's entity id and +0xb0 equal to the person's id. |
| `value` | input | int | 500 | 0..1000 | gm_GetEntityHealth(person) as an integer. Thresholds are the floats at 0x662cf8 (100.0), 0x664e88 (350.0 per the C source) and 0x6660d4 (650.0 per the C source). |
| `text4` | output | int | 0 | 1739 = 0x6cb, 1743 = 0x6cf, 1744 = 0x6d0, 1745 = 0x6d1, 1746 = 0x6d2 | Row field +0x28. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunOfficeListDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005cadc0` | [`d2_RunOfficeListDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunOfficeListDialog.c) |

## Notes

- The other row icons are independent flags and are not modeled as states: +0x1c is 0x6c9 when person byte +0xc is nonzero, else 0x6ca. +0x20 is 0x6cc when the person is of another family byte (+9), has bit 0x800000 in +0x1c8 and a Handlung of type 0x6f by the local player targets them. +0x24 is 0x6cd when CountMatchingStraftatEntries is above 0, else 0x6ce when a Handlung of type 0x18 by the local player targets them (+0xc4).
- The row fields +0x1c to +0x28 are sprite numbers, not text ids: d2_DrawPersonTile (d2_DrawPersonTile.c:66-88) passes them to d2_AddElementToWindow as the image of the four corners of the portrait tile. In the game's text data the same ids are building pool names (0x6cb Just Rewards, 0x6cf Heavy Hammer), which do not fit a person card. The sprite names are not in the data read.
- The thresholds were read from the binary: GOLDTL floats 100.0 at 0x662cf8, 350.0 at 0x664e88 and 650.0 at 0x6660d4, compared with fcom at 0x005cb161, 0x005cb17c and fcomp at 0x005cb194, each followed by test ah, 5 / jp, which branches to the next test when the value is not below the threshold.
