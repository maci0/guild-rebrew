# Alchemy recipe order dialog

Generated from [`data/ui/ui-d2-alchemy-dialog.json`](../../data/ui/ui-d2-alchemy-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Lists up to three active draw slots (recipes) with four essence bars each, selected through a radio group. OK sends the order for the selected slot, the OK button is enabled only while a radio entry is selected.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-alchemy-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Alchemy recipe order dialog](../../svg/ui/ui-d2-alchemy-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Any active recipe?" as s1
    state "Recipe list open" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [active_recipes == 0]
    s1 --> s2
    s2 --> s2: frame
    s2 --> s2: ok [radio_sel ≥ 0 && order_ok]
    s2 --> s2: ok
    s2 --> s2: cancel
    s2 --> s2: right-click
    s2 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Any active recipe? |  | choice | The dialog only makes sense when at least one of the three recipe slots holds an active recipe. |  |
| Recipe list open |  | normal | The player sees up to three recipes with four essence bars each and picks one with a radio button. OK is greyed out until one is picked. Entry: `ok_enabled = radio_sel != -1`. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Any active recipe? | The player opens the alchemy order. The game collects the three recipe slots and scores each recipe. |  | `gm_FindOrAllocHeadSet` `ahm_GetDrawSlot` `ahm_CalcRecipeScore` | `0x005848de` |
| 1 | Any active recipe? | automatic | `active_recipes == 0` | Closed | No recipe is active. A green message box says so and the camera returns to the room. |  | `io_FormatTextBuffer` `d2_ShowGreenMessageBox` `d3_EndCameraAndUiMode` | `0x0058490b` |
| 2 | Any active recipe? | automatic |  | Recipe list open | At least one recipe is active. The list with radio buttons, essence bars and OK and cancel buttons appears. |  | `d2_LoadForm` `d2_CreateRadioGroup` `d2_AddElementToWindow` `d2_DrawSegmentedBar` `d2_CreateButtonRow` | `0x0058495f` |
| 3 | Recipe list open | frame |  | Recipe list open | Each frame the OK button is enabled only while a recipe is selected. |  |  | `0x00584e2a` |
| 4 | Recipe list open | ok | `radio_sel >= 0 && order_ok` | Recipe list open | The player presses OK with a recipe selected and the order is accepted. The alchemist starts on that recipe and the dialog closes. | `ordered = 1`<br>`close_requested = 1` | `d2_DispatchAlchemyOrder` | `0x00584e87` |
| 5 | Recipe list open | ok |  | Recipe list open | The player presses OK but no recipe is selected or the order was refused. The dialog stays open. |  |  | `0x00584e6a` |
| 6 | Recipe list open | cancel |  | Recipe list open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `0x00584ea5` |
| 7 | Recipe list open | right-click |  | Recipe list open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `0x00584e4c` |
| 8 | Recipe list open | automatic | `close_requested` | Closed | The dialog is removed, its radio group is released and the camera returns to the room. |  | `d2_ClearRadioGroup` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x00584ec9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAlchemyDialog(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `ok` | OK button pressed | The player presses the button that confirms the choice. |
| `cancel` | Cancel button pressed | The player presses the button that backs out without ordering anything. |
| `frame` | Frame without input | One pass of the frame loop while the dialog or menu is on screen. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `active_recipes` | input | int | 1 | 0..3 | Draw slots from ahm_GetDrawSlot(0..2) whose is_active field is nonzero. |
| `radio_sel` | input | int | -1 | -1..2 | Selected index of the radio group, dword at 0x102cbc8 + group * 0x8c. |
| `order_ok` | input | bool | 1 |  | d2_DispatchAlchemyOrder(building, slot, score) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `ok_enabled` | output | bool | 0 |  | Argument of d2_SetElementEnabled for the OK button. |
| `ordered` | output | bool | 0 |  | The alchemist was given the selected recipe. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAlchemyDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005848b0` | [`d2_RunAlchemyDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAlchemyDialog.c) |

## Notes

- Read from GOLDTL native code (status SIZE_MISMATCH). Verified: the slot scan and early exit 0x005848de to 0x0058495a and the loop 0x00584e2a to 0x00584eec. The row layout code between them was only skimmed.
- The OK handler loops id over 0..2 and dispatches for the id that equals the radio index, also when that index is beyond the number of listed recipes.
