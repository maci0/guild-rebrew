# Book page person slot state

Generated from [`data/ui/ui-d2-book-action-gauge.json`](../../data/ui/ui-d2-book-action-gauge.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Worker roster book](ui-d2-worker-roster-book.md)

A person slot on a book page (for example in the worker roster) shows who fills a post. Each refresh sets its state: busy while the building runs the related action, assigned when a person is in the slot, empty otherwise.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-book-action-gauge)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 9 | `g->state` |

Reviewed: a second reader compared every transition with the code.

![Book page person slot state](../../svg/ui/ui-d2-book-action-gauge.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "Assigned" as s1
    state "Busy" as s2
    [*] --> s0
    s0 --> s2: refresh [action_running]
    s0 --> s1: refresh [has_person]
    s0 --> s0: refresh
    s1 --> s2: refresh [action_running]
    s1 --> s1: refresh [has_person]
    s1 --> s0: refresh
    s2 --> s2: refresh [action_running]
    s2 --> s1: refresh [has_person]
    s2 --> s0: refresh
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty | `0` | initial | The slot shows the placeholder text and no value. |  |
| Assigned | `1` | normal | The slot shows the person's title and name. |  |
| Busy | `2` | normal | The slot is blocked by a running action and shows the busy text. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty | refresh | `action_running` | Busy | The building has a running action of the asked type with this slot in use. The label shows the text txt_TextEntries[0x1a24], 'Is being sought.', instead of a name. |  | `he_StartHandlungSearch` `d2_SetLabelText` | `d2_PopulateBookActionGauge:14` |
| 1 | Empty | refresh | `has_person` | Assigned | A person is assigned to the slot. The label shows title and name and becomes clickable. |  | `gm_FormatEntityTitleAndName` `d2_SetLabelText` | `d2_PopulateBookActionGauge:26` |
| 2 | Empty | refresh |  | Empty | Nobody is assigned. The gauge is cleared, the label shows the 'no name' text and the icon loses its person. |  | `d2_ClearGauge` `d2_SetLabelText` | `d2_PopulateBookActionGauge:34` |
| 3 | Assigned | refresh | `action_running` | Busy | The building has a running action of the asked type with this slot in use. The label shows the text txt_TextEntries[0x1a24], 'Is being sought.', instead of a name. |  | `he_StartHandlungSearch` `d2_SetLabelText` | `d2_PopulateBookActionGauge:14` |
| 4 | Assigned | refresh | `has_person` | Assigned | A person is assigned to the slot. The label shows title and name and becomes clickable. |  | `gm_FormatEntityTitleAndName` `d2_SetLabelText` | `d2_PopulateBookActionGauge:26` |
| 5 | Assigned | refresh |  | Empty | Nobody is assigned. The gauge is cleared, the label shows the 'no name' text and the icon loses its person. |  | `d2_ClearGauge` `d2_SetLabelText` | `d2_PopulateBookActionGauge:34` |
| 6 | Busy | refresh | `action_running` | Busy | The building has a running action of the asked type with this slot in use. The label shows the text txt_TextEntries[0x1a24], 'Is being sought.', instead of a name. |  | `he_StartHandlungSearch` `d2_SetLabelText` | `d2_PopulateBookActionGauge:14` |
| 7 | Busy | refresh | `has_person` | Assigned | A person is assigned to the slot. The label shows title and name and becomes clickable. |  | `gm_FormatEntityTitleAndName` `d2_SetLabelText` | `d2_PopulateBookActionGauge:26` |
| 8 | Busy | refresh |  | Empty | Nobody is assigned. The gauge is cleared, the label shows the 'no name' text and the icon loses its person. |  | `d2_ClearGauge` `d2_SetLabelText` | `d2_PopulateBookActionGauge:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_PopulateBookActionGauge(building, gauge, type, index) | The book page is drawn or updated. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action_running` | input | bool | 0 |  | The first action that he_StartHandlungSearch(2, 0, type, 3, building id) returns has field +0xb0 + index * 4 nonzero. Later actions of the same type are not examined (no he_fn_Handlung loop). |
| `has_person` | input | bool | 0 |  | g->obj is not null and its byte +8 is nonzero. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_PopulateBookActionGauge` | C source | RELOC | GOLDTL `0x005b5ce0` | [`d2_gauge_controls.c`](../../../../src/Develop/Units/d2.v1/d2_gauge_controls.c) |

## Notes

- The new state depends only on the two inputs, not on the old state. The busy check wins over an assigned person.
