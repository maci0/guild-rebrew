# Personalbuch worker row state

Generated from [`data/ui/ui-d2-personalbuch-dialog-row-state.json`](../../data/ui/ui-d2-personalbuch-dialog-row-state.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Personalbuch dialog](ui-d2-personalbuch-dialog.md)

State byte of one worker row in the Personalbuch (offset +0x20 of the 0x5c byte row record). Every frame the dialog reassigns the building's object slots with occupation code 0 to rows and then sets each row to occupied, hire pending or empty.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-personalbuch-dialog-row-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 9 | `rows[i].row_state` |

Reviewed: a second reader compared every transition with the code.

![Personalbuch worker row state](../../svg/ui/ui-d2-personalbuch-dialog-row-state.svg)

```mermaid
stateDiagram-v2
    state "0 Empty" as s0
    state "1 Occupied" as s1
    state "2 Hire pending" as s2
    [*] --> s0
    s0 --> s1: frame [has_record]
    s0 --> s2: frame [hire_action]
    s0 --> s0: frame
    s2 --> s1: frame [has_record]
    s2 --> s2: frame [hire_action]
    s2 --> s0: frame
    s1 --> s1: frame [has_record]
    s1 --> s2: frame [hire_action]
    s1 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Empty | `0` | initial | The place is vacant. Name label shows the text at 0x14abc28, value label is empty, no portrait, no gauge. |  |
| 1 Occupied | `1` | normal | A worker is employed here. Portrait (entity field +0x18c), name and relation gauge (resource 0x75) exist. |  |
| 2 Hire pending | `2` | normal | A worker is being hired for this place; the name label shows the text at 0x14abbb0, txt_TextEntries[0x1a24], 'Is being sought.' in the game's text data. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Empty | frame | `has_record` | 1 Occupied | A worker now fills the vacant place: portrait, name and relation bar appear. | `has_portrait = 1`<br>`relation_value = 50` | `d2_AddElementToWindow` `gm_FormatEntityTitleAndName` `d2_SetLabelText` `d2_AddWindowValueGauge` `gm_GetEntityRelation` `d2_SetElementValue` | `0x005b95dc` |
| 1 | 0 Empty | frame | `hire_action` | 2 Hire pending | A hire for this vacant place has started; the row shows the pending text. |  | `d2_SetLabelText` | `0x005b967c` |
| 2 | 0 Empty | frame |  | 0 Empty | The place stays vacant and keeps the no name text. |  | `d2_SetLabelText` | `0x005b9720` |
| 3 | 2 Hire pending | frame | `has_record` | 1 Occupied | The hired worker has arrived and takes the place. | `has_portrait = 1` |  | `0x005b95dc` |
| 4 | 2 Hire pending | frame | `hire_action` | 2 Hire pending | The hire is still in progress; the pending text stays. |  |  | `0x005b967c` |
| 5 | 2 Hire pending | frame |  | 0 Empty | The hire action ended without a worker arriving; the place is shown vacant again. |  |  | `0x005b9720` |
| 6 | 1 Occupied | frame | `has_record` | 1 Occupied | The place stays filled and the relation bar is updated. If another worker moved into this place, the old portrait, gauge and extra elements are destroyed first (0x005b9448) and rebuilt. | `has_portrait = 1` | `d2_DestroyElement` `gm_GetEntityRelation` `d2_SetElementValue` | `0x005b9522` |
| 7 | 1 Occupied | frame | `hire_action` | 2 Hire pending | The worker left and a replacement hire is already running; the row switches to the pending text. The old elements were destroyed by the changed record check at 0x005b9448. | `has_portrait = 0` |  | `0x005b967c` |
| 8 | 1 Occupied | frame |  | 0 Empty | The worker left (dismissed, died or reassigned); portrait and bar are removed and the place is vacant. | `has_portrait = 0`<br>`relation_value = 0` | `d2_DestroyElement` `d2_SetLabelText` | `0x005b9720` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Row refresh | The dialog refreshes this worker place once per frame (pass at 0x005b935a to 0x005b9779). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_record` | input | bool | 0 |  | A worker is assigned to this place after the per frame scan: a slot from gm_CollectBuildingObjectSlots (index 0xd..0x18, not 0xffff) whose occupation code byte (0x7f4e04 + slot * 0x21c) is 0. |
| `record_changed` | input | bool | 0 |  | A different worker (or none) occupies this place than in the previous frame. |
| `hire_action` | input | bool | 0 |  | A hire for this place is in progress: he_StartHandlungSearch(2, 0, 6, 3, building id) returned a record with byte +0xac == 0x13 and a nonzero dword at +0xb0 + 4 * row. |
| `has_portrait` | internal | bool | 0 |  | The worker's portrait is on the page (portrait_element is not -1). |
| `relation_value` | output | int | 0 |  | How the worker stands toward the player, shown as a bar in percent: (relation + 128) * 100 / 255, written each frame while occupied. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunPersonalbuchDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005b88b0` | [`d2_RunPersonalbuchDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunPersonalbuchDialog.c) |

## Notes

- Evidence is the GOLDTL listing of d2_RunPersonalbuchDialog, 0x005b935a to 0x005b9779.
- record_changed is declared for documentation; the destroy step it triggers is folded into the s1 transitions.
- The relation_value 50 in the simulator is a placeholder for the computed gauge value.
