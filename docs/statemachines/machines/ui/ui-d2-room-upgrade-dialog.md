# Room upgrade dialog

Generated from [`data/ui/ui-d2-room-upgrade-dialog.json`](../../data/ui/ui-d2-room-upgrade-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog Panel_Gebaeude_Raum_Erweitern that lists the rooms a production building can add. A click on an available room pays the price and sends action 0x1f. Every frame the rows are refreshed from the running upgrade actions and from the rooms already installed. It closes on a right click, button action 1, or when the building is flagged 0x400 or no longer found.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-room-upgrade-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Room upgrade dialog](../../svg/ui/ui-d2-room-upgrade-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Check order" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s1: press-close
    s1 --> s2: press-room [row_available]
    s2 --> s1: [at_limit]
    s2 --> s1: [!can_pay]
    s2 --> s1
    s1 --> s3: frame [close_requested || building_lost]
    s1 --> s1: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The room upgrade dialog is not shown. |  |
| Dialog loop |  | normal | The player sees a list of rooms that can be added to the building, each with its price, a progress bar while it is being built, or a note that it is already installed. Up to 0x20 rows, one per prototype item of class 2 or 6 other than 0xfd. More than four rows add a scrollbar. Window 3 shows text 0x17cf with the remaining room count. | [Room upgrade row state](ui-d2-room-upgrade-dialog-row.md) |
| Check order |  | choice | The player clicked a room and the game checks the room limit and the player's money. Price = eval_ObjektPreis2Credits(room type, 100) * (gm_DifficultyLevel * 0.25 + 0.5). |  |
| Closed |  | final | The dialog is gone. d2_DestroyForm. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The list of rooms this building type can get is built, with prices scaled by the difficulty level. | `sent = 0`<br>`msgbox = 0`<br>`close_requested = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_QueryEntities` `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d2_CreateWindowScrollbar` `eval_ObjektPreis2Credits` `d2_AddElementToWindow` `io_FormatTextBuffer` `d2_ShowTxt` `d2_SetOverlayAnimation` `d2_ResetSelectionAndInput` | `0x005c2b86` |
| 1 | Dialog loop | right-click |  | Dialog loop | The player dismisses the dialog. | `close_requested = 1` |  | `0x005c2d62` |
| 2 | Dialog loop | press-close |  | Dialog loop | The player closes the dialog. | `close_requested = 1` |  | `0x005c2d6b` |
| 3 | Dialog loop | press-room | `row_available` | Check order | The player asks to build the clicked room. |  |  | `0x005c2d9a` |
| 4 | Check order | automatic | `at_limit` | Dialog loop | The building already has or is building as many rooms as its type allows. The player is told so. | `msgbox = 1` | `d2_ShowModalMessageBox` | `0x005c2dfb` |
| 5 | Check order | automatic | `!can_pay` | Dialog loop | The player cannot afford the room. Nothing is paid or sent and the dialog stays open. gm_CheckEntityStock itself shows the not enough money message (text 0x75). |  | `gm_CheckEntityStock` | `0x005c2e3e` |
| 6 | Check order | automatic |  | Dialog loop | The player pays the price and the build order for the room goes to the server. Packet: type 0x1f, +8 local player entity id, +0xc and +0x58 building id, game time, +0x36 = 1, +0x5c room type. Credits move from the player to -1. Log tag at 0x6ac618. | `sent++` | `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `0x005c2ef7` |
| 7 | Dialog loop | frame | `close_requested \|\| building_lost` | Closed | The player closed the dialog, or the building was lost or marked as unusable while the dialog was open. The building test at 0x005c2d49 runs at the top of each loop pass and sets d2_DialogCloseRequested. |  | `gm_SearchTable67` `d2_DestroyForm` | `0x005c30af` |
| 8 | Dialog loop | frame |  | Dialog loop | The dialog stays open. Progress bars, installed notes and the count of remaining rooms are refreshed. |  | `he_StartHandlungSearch` `he_fn_Handlung` `gm_GetElapsedMinutes` `gm_QueryEntities` `d2_SetLabelText` `io_AppendText` | `0x005c30af` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRoomUpgradeDialog(productionBuilding) | The player chose to extend a production building with a new room. |
| `press-room` | Room row button pressed | The player clicks the picture button of a room in the list. d2_CurrentElementId equals the button id of a row. |
| `press-close` | Button action 1 | The player presses the dialog's close control. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the general cancel gesture of the 2D UI. |
| `frame` | main_RunFrameLoop returns | One frame of the game ran (input, rendering, network) and control came back to the dialog. Frame mask 0x657c7. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_lost` | input | bool | 0 |  | Byte building+0x5b has bit 4 (state flag 0x400) or gm_SearchTable67(building id) returns 0. |
| `row_available` | input | bool | 1 |  | The clicked room row is still enabled: it is neither in progress nor installed. |
| `at_limit` | input | bool | 0 |  | Running upgrades plus installed rooms have reached prototype byte +0x21. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock accepts the room price for the local player. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `sent` | output | int | 0 |  | Number of upgrade orders sent. |
| `msgbox` | output | bool | 0 |  | The room limit message (pointer at 0x14ab260) was shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRoomUpgradeDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c2a40` | [`d2_RunRoomUpgradeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunRoomUpgradeDialog.c) |

## Sub-machines

- [Room upgrade row state](ui-d2-room-upgrade-dialog-row.md): State of one room row in the room upgrade dialog. It is recomputed every frame: a running action 0x1f for the room type turns the row into a progress gauge, an installed room of that type marks it as installed. Both disable the button.

## Notes

- GOLDTL and GOLDDETL are NEAR_MATCHING. The loop from 0x005c2d28 to 0x005c30c0 was read in the GOLDTL listing and agrees with the C body. The setup from 0x005c2a40 to 0x005c2d28 was compared through the decompile and the call order only.
- The loop is a do while loop: the input checks run once before the first frame.
- GOLDDETL uses other data addresses for the labels (0x14501c0, 0x14501c4, 0x14501c8). functions.tsv has no GOLD entry.
- The row button test does not look at the enabled flag. The guard row_available models that the GUI does not report a press on a control whose field +0x5c is 0. That GUI rule lives outside this function.
