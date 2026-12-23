# Talente (talent training) dialog

Generated from [`data/ui/ui-d2-talente-dialog.json`](../../data/ui/ui-d2-talente-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows one of the five talents of the local player and offers to train it for action points. The cost comes from the talent value band, minus 1 when the matching privilege is held. Button 2 starts training only in the affordable state.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-talente-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Talente (talent training) dialog](../../svg/ui/ui-d2-talente-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry check" as s0
    state "Returned∶ talent index ≥ 5" as s1
    state "Cost computed" as s2
    state "Open∶ training in progress" as s3
    state "Open∶ talent at maximum" as s4
    state "Open∶ training affordable" as s5
    state "Open∶ not enough action points" as s6
    state "Form destroyed" as s7
    [*] --> s0
    s0 --> s1: call [talent ≥ 5]
    s0 --> s2: call
    s2 --> s3: [training]
    s2 --> s4: [value ≥ 0xfc]
    s2 --> s5: [points ≥ cost]
    s2 --> s6
    s5 --> s7: btn2
    s3 --> s7: btn1
    s4 --> s7: btn1
    s5 --> s7: btn1
    s6 --> s7: btn1
    s3 --> s7: rmb [!dragging]
    s4 --> s7: rmb [!dragging]
    s5 --> s7: rmb [!dragging]
    s6 --> s7: rmb [!dragging]
    s1 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry check |  | initial | The player clicked one of the five talents in the character sheet. |  |
| Returned: talent index >= 5 |  | final | The talent number is not one of the five talents, so nothing is shown. |  |
| Cost computed |  | choice | Bands of the talent value: below 0x2a cost 1, below 0x54 cost 2, below 0x7e cost 4, below 0xa8 cost 6, below 0xd2 cost 9, else 12. The privilege subtracts 1. |  |
| Open: training in progress |  | normal | Text 0x16b3. Each frame the progress control shows elapsed minutes divided by the action duration. |  |
| Open: talent at maximum |  | normal | Text 0x16b2, talent value >= 0xfc. |  |
| Open: training affordable |  | normal | Text 0x16b1 without privilege, 0x16b0 with privilege. |  |
| Open: not enough action points |  | normal | Text 0x16b4. |  |
| Form destroyed |  | final | The Talente (talents) sheet is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry check | call | `talent >= 5` | Returned: talent index >= 5 | An invalid talent index was passed. |  |  | `d2_RunTalenteDialog.c:104` |
| 1 | Entry check | call |  | Cost computed | The talent sheet opens and the training price in action points is worked out from the current talent level. | `cost = (value < 0x2a ? 1 : value < 0x54 ? 2 : value < 0x7e ? 4 : value < 0xa8 ? 6 : value < 0xd2 ? 9 : 12) - (privilege ? 1 : 0)` | `gm_CheckPrivilege` `d2_LoadForm` `d2_DrawSegmentedBar` | `d2_RunTalenteDialog.c:117` |
| 2 | Cost computed | automatic | `training` | Open: training in progress | The character is already training a talent, so the sheet only shows the progress. | `textId = 0x16b3` |  | `d2_RunTalenteDialog.c:160` |
| 3 | Cost computed | automatic | `value >= 0xfc` | Open: talent at maximum | The talent is at its maximum and cannot be trained further. | `textId = 0x16b2` |  | `d2_RunTalenteDialog.c:163` |
| 4 | Cost computed | automatic | `points >= cost` | Open: training affordable | The player has enough action points, so training is offered. | `textId = privilege ? 0x16b0 : 0x16b1` |  | `d2_RunTalenteDialog.c:169` |
| 5 | Cost computed | automatic |  | Open: not enough action points | The player lacks the action points for this training. | `textId = 0x16b4` |  | `d2_RunTalenteDialog.c:211` |
| 6 | Open: training affordable | btn2 |  | Form destroyed | Charges the cost, sends command 0x60 with the talent index and reports tutorial input 0x2c. | `started = 1` | `cm_RequestModifyHealth` `cm_SendCopyEntityData` `d2_DispatchTutorialInput` `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:227` |
| 7 | Open: training in progress | btn1 |  | Form destroyed | The player closes the sheet. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:243` |
| 8 | Open: talent at maximum | btn1 |  | Form destroyed | The player closes the sheet. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:243` |
| 9 | Open: training affordable | btn1 |  | Form destroyed | The player closes the sheet without training. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:243` |
| 10 | Open: not enough action points | btn1 |  | Form destroyed | The player closes the sheet. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:243` |
| 11 | Open: training in progress | rmb | `!dragging` | Form destroyed | A right click closes the sheet unless a control is being dragged. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:224` |
| 12 | Open: talent at maximum | rmb | `!dragging` | Form destroyed | A right click closes the sheet unless a control is being dragged. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:224` |
| 13 | Open: training affordable | rmb | `!dragging` | Form destroyed | A right click closes the sheet unless a control is being dragged. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:224` |
| 14 | Open: not enough action points | rmb | `!dragging` | Form destroyed | A right click closes the sheet unless a control is being dragged. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunTalenteDialog.c:224` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn2` | Button action 2 (train) | The player presses the confirm button (dialog button action 2). |
| `btn1` | Button action 1 (close) | The player presses the cancel button (dialog button action 1). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `talent` | input | int | 0 | 0..7 | Third argument, talent index 0 to 4. |
| `value` | input | int | 0 | 0..255 | Talent byte at player +0x80 + talent. |
| `privilege` | input | bool | 0 |  | gm_CheckPrivilege(id, player, buf) has bit 2 set. Privilege ids by talent: 0x3a, 0x1a, 0x17, 0x18, 0x19. |
| `training` | input | bool | 0 |  | he_StartHandlungSearch(2, 2, local slot, 0, 0x60) found a running training action. |
| `points` | input | int | 12 | 0..30 | Action points at player +0x194. |
| `dragging` | input | bool | 0 |  | tp_d2_SelectedControl is nonzero: the player holds a control, so a right click does not close the sheet. |
| `cost` | output | int | 0 |  | Action point cost shown and charged. |
| `textId` | output | int | 0 |  | Text id written into window 3. |
| `started` | output | bool | 0 |  | Command 0x60 was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTalenteDialog` | C source | RELOC | GOLDTL `0x005bebe0` | [`d2_RunTalenteDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunTalenteDialog.c) |

## Notes

- Button 2 does nothing in the running, maxed and poor states (flag stays 0).
- The cost is stored in an unsigned char, so a privilege on the lowest band gives cost 0.
