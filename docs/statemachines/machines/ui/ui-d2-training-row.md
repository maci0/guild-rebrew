# Training dialog unit row

Generated from [`data/ui/ui-d2-training-row.json`](../../data/ui/ui-d2-training-row.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Lifetime of one of the 32 unit rows in the equipment and training dialogs. A row is created for each entity of the listed group whose category slot is 10 to 12 and destroyed when its entity leaves the list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-training-row)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 5 | `d2_TrainingRows[i].entity` |

Reviewed: a second reader compared every transition with the code.

![Training dialog unit row](../../svg/ui/ui-d2-training-row.svg)

```mermaid
stateDiagram-v2
    state "0 Free" as s0
    state "Row shown" as s1
    [*] --> s0
    s0 --> s1: refresh [listed]
    s1 --> s0: refresh [!listed]
    s1 --> s1: refresh
    s1 --> s0: reset
    s0 --> s0: refresh
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Free | `0` | initial | entity 0, element ids -1. |  |
| Row shown |  | normal | Row element 0x74c at y = i * 0x78, portrait, a 0xb4 by 0x50 child window with the name, health percent and two segmented bars (entity bytes +0x83 and +0x82), and up to six item buttons. | [Training row item button](ui-d2-training-row-item-button.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Free | refresh | `listed` | Row shown | Created in the second loop, after the row count for this call was taken. | `rows = 0` | `d2_SetForm` `d2_AddElementToWindow` `d2_CreateChildWindow` `d2_SetElementFont` `io_AppendText` `gm_MapEntityToCategorySlot` | `d2_UpdateTrainingRows.c:357` |
| 1 | Row shown | refresh | `!listed` | 0 Free | Portrait, row element and window are destroyed. The row was already counted for this call. | `rows = 1` | `d2_DestroyElement` | `d2_UpdateTrainingRows.c:272` |
| 2 | Row shown | refresh |  | Row shown | Refresh the name, health and bars and sync the item buttons. | `rows = 1` | `io_AppendText` `d2_DrawSegmentedBar` `gm_QueryEntities` `gm_GetEntityHealthRatio` `d2_DestroyElement` `d2_SetForm` `d2_AddWindowField` `d2_GetControlValue` `d2_SetElementValue` `gm_NextEntityQueryMatch` `d2_AddDisplayCounter` | `d2_UpdateTrainingRows.c:301` |
| 3 | Row shown | reset |  | 0 Free | All rows are cleared without destroying elements. | `rows = 0` |  | `d2_ResetTrainingRows.c:18` |
| 4 | 0 Free | refresh |  | 0 Free | A free row is skipped by the refresh. | `rows = 0` |  | `d2_UpdateTrainingRows.c:261` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateTrainingRows(dialog, form) | Called each frame by d2_RunEquipmentDialog and the two Diebesgilde (thieves guild) training dialogs. |
| `reset` | d2_ResetTrainingRows() | The equipment or training dialog clears its whole unit list, for example before it is filled again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `listed` | input | bool | 0 |  | The entity is in the 32 entry list at 0x7e4260 (0x78c560 on GOLDDETL). For a free row: an unassigned listed entity with gm_MapEntityToCategorySlot from 10 to 12 exists. |
| `rows` | output | int | 0 | 0..1 | This row's contribution to d2_TrainingRowCount. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateTrainingRows` | C source | RELOC | GOLDTL `0x005c6a10` | [`d2_UpdateTrainingRows.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTrainingRows.c) |
| `d2_ResetTrainingRows` | C source | RELOC | GOLDTL `0x005c69d0` | [`d2_ResetTrainingRows.c`](../../../../src/Develop/Units/d2.v1/d2_ResetTrainingRows.c) |

## Sub-machines

- [Training row item button](ui-d2-training-row-item-button.md): Lifetime of one of the six item amount buttons of a training row. A button appears for each Objekt (item) type in the unit's inventory and is destroyed when the unit no longer holds that type.

## Notes

- The removal path at lines 63 to 76 does not destroy the row's item buttons and leaves their ids and Objekt ids in place. d2_ResetTrainingRows clears all fields without destroying elements.
- A listed entity gets no row when all 32 rows are taken (line 145).
- The function returns 1 when any item button of any row has a nonzero value (see ui-d2-training-row-item-button).
- GOLDTL and GOLDDETL are RELOC. The C names only the GOLDDETL address of d2_ResetTrainingRows; functions.tsv lists it as RELOC on GOLDTL at 0x005c69d0 and on GOLD at 0x005baf60. d2_UpdateTrainingRows has no GOLD row in functions.tsv; GOLD.d2_UpdateTrainingRows.c (GOLD 0x005bafa0) has the same control flow with the entity list at 0x7603a0, the health format at 0x62d034 and a window element stride of 0x3c4.
