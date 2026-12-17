# Law target dialog dispatch

Generated from [`data/ui/ui-d2-law-target-dialog-dispatch.json`](../../data/ui/ui-d2-law-target-dialog-dispatch.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Entry point for choosing the target of a law related action on a building. Buildings whose type has a building category slot get no dialog and an empty selection. All others open the law target selection dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-law-target-dialog-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 5 |  |

![Law target dialog dispatch](../../svg/ui/ui-d2-law-target-dialog-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not called" as s0
    state "Does the building need the dialog?" as s1
    state "Law target selection dialog" as s2
    state "Empty selection" as s3
    state "Dialog result returned" as s4
    [*] --> s0
    s0 --> s1: call
    s1 --> s3: [!has_building]
    s1 --> s3: [has_category_slot]
    s1 --> s2
    s2 --> s4: closed
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | No law target is being chosen. |  |
| Does the building need the dialog? |  | choice | A null building or a building type with a category slot skips the dialog. |  |
| Law target selection dialog |  | normal | The player picks the target in the selection dialog. | [Law target select dialog](ui-d2-law-target-select-dialog.md) |
| Empty selection |  | final | No dialog was shown. The caller gets 0. |  |
| Dialog result returned |  | final | The dialog's result goes back to the caller unchanged. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | call |  | Does the building need the dialog? | A caller needs a law target for this building. |  |  | `0x005d0460` |
| 1 | Does the building need the dialog? | automatic | `!has_building` | Empty selection | Without a building there is nothing to choose. | `ret = 0` |  | `0x005d0467` |
| 2 | Does the building need the dialog? | automatic | `has_category_slot` | Empty selection | The building type belongs to a category that has no target choice. A helper that always returns 0 is tail called. | `ret = 0` | `gm_GetBuildingCategorySlot` `d2_ReturnEmptyLawTargetSelection` | `0x005d048c` |
| 3 | Does the building need the dialog? | automatic |  | Law target selection dialog | The selection dialog opens with the caller's three arguments. |  | `d2_RunLawTargetSelectDialog` | `0x005d04a1` |
| 4 | Law target selection dialog | closed |  | Dialog result returned | The player has finished the target selection and its result goes to the caller. | `ret = 1` |  | `0x005d04a6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | d2_DispatchLawTargetDialog(building, a2, a3, a4) | A law related action on a building needs the player to choose a target. |
| `closed` | Dialog returns | The player finished or cancelled the target selection. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_building` | input | bool | 1 |  | The building pointer is not null. |
| `has_category_slot` | input | bool | 0 |  | gm_GetBuildingCategorySlot(type) returned nonzero. |
| `ret` | output | int | 0 |  | Return value (1 stands for the dialog result). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DispatchLawTargetDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005d0460` | [`d2_DispatchLawTargetDialog.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchLawTargetDialog.c) |

## Notes

- The C body is SIZE_MISMATCH in GOLD (0x005c4250), GOLDDETL (0x005b1e70) and GOLDTL (75 bytes). The GOLDTL listing was read: null test at 0x005d0467, gm_GetBuildingCategorySlot at 0x005d0477, tail jump at 0x005d048c, dialog call at 0x005d04a1. It matches the C body.
- GOLD calls am_RunBuergermeisterUpgrade as the zero returning helper according to the C body. The GOLD listing was not read.
- Which building categories have a slot was not traced, so the game reason for skipping the dialog is unknown.
