# Soeldnerbuch row state

Generated from [`data/ui/ui-d2-soeldnerbuch-dialog-row.json`](../../data/ui/ui-d2-soeldnerbuch-dialog-row.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Soeldnerbuch dialog](ui-d2-soeldnerbuch-dialog.md)

State byte +0x20 of each of the twelve row records in the Soeldnerbuch dialog. The per frame refill assigns building staff to rows, and the repaint pass creates or destroys the row's portrait, name label and relation gauge to match.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-soeldnerbuch-dialog-row)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 | `rows[i].row_state (row record +0x20)` |

Reviewed: a second reader compared every transition with the code.

![Soeldnerbuch row state](../../svg/ui/ui-d2-soeldnerbuch-dialog-row.svg)

```mermaid
stateDiagram-v2
    state "0 Empty" as s0
    state "1 Staffed" as s1
    state "2 Hire pending" as s2
    [*] --> s0
    s0 --> s1: refresh [has_entity]
    s0 --> s2: refresh [hire_pending]
    s2 --> s1: refresh [has_entity]
    s2 --> s0: refresh [!hire_pending]
    s1 --> s2: refresh [!has_entity && hire_pending]
    s1 --> s0: refresh [!has_entity]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Empty | `0` | initial | The position is vacant. Name label shows the text at 0x14abc28, value label is blank. |  |
| 1 Staffed | `1` | normal | A mercenary holds the position; the row shows him and how he stands towards the employer. Portrait, name from gm_FormatEntityTitleAndName and a gauge fed by gm_GetEntityRelation. |  |
| 2 Hire pending | `2` | normal | A hiring for this position is under way. Name label shows the text at 0x14abbb0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Empty | refresh | `has_entity` | 1 Staffed | A mercenary took the vacant position and appears in the row. | `widgets = 1` | `d2_SetForm` `d2_AddElementToWindow` `gm_FormatEntityTitleAndName` `d2_SetLabelText` `d2_AddWindowValueGauge` `gm_GetEntityRelation` `d2_SetElementValue` | `0x005b7fee` |
| 1 | 0 Empty | refresh | `hire_pending` | 2 Hire pending | The player ordered a hiring for this position; the row says so. |  | `d2_SetLabelText` | `0x005b8116` |
| 2 | 2 Hire pending | refresh | `has_entity` | 1 Staffed | The hiring succeeded and the new mercenary appears. | `widgets = 1` | `d2_SetForm` `d2_AddElementToWindow` `gm_FormatEntityTitleAndName` `d2_SetLabelText` `d2_AddWindowValueGauge` `gm_GetEntityRelation` `d2_SetElementValue` | `0x005b7fee` |
| 3 | 2 Hire pending | refresh | `!hire_pending` | 0 Empty | The hiring ended without a new mercenary; the row is vacant again. |  | `d2_DestroyElement` `d2_SetLabelText` | `0x005b8182` |
| 4 | 1 Staffed | refresh | `!has_entity && hire_pending` | 2 Hire pending | The mercenary left and a new hiring is already under way. The widgets of a row whose entity changed are destroyed in the diff pass at 0x005b7f29. | `widgets = 0` |  | `0x005b8116` |
| 5 | 1 Staffed | refresh | `!has_entity` | 0 Empty | The mercenary left or was dismissed; the row is vacant again. | `widgets = 0` | `d2_DestroyElement` `d2_SetLabelText` | `0x005b8182` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | Per frame row refresh | Once per frame the book compares its rows with the building's current staff. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_entity` | input | bool | 0 |  | The refill put an entity record into the row: an object slot id that is not 0xffff and whose entity byte +0x164 is 0. |
| `hire_pending` | input | bool | 0 |  | The first type 6 action that he_StartHandlungSearch(2, 0, 6, 3, building id) returns has byte +0xac equal to 0x13 and a nonzero dword at +0xb0 + 4 * row. Later type 6 actions of the building are not looked at. |
| `widgets` | output | bool | 0 |  | Portrait element and relation gauge exist for the row. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSoeldnerbuchDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005b7880` | [`d2_RunSoeldnerbuchDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSoeldnerbuchDialog.c) |

## Notes

- Read from the GOLDTL decompile of 0x005b7880 plus the call and branch addresses of 0x005b7e7f to 0x005b8252. The state byte writes are at row offset +0x20: 1 after the gauge is created, 2 on the pending path, 0 on the empty path.
- The refill keeps an entity in the row it already had and puts a new entity into the first free row.
