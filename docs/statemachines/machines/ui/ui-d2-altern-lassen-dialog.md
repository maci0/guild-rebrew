# Altern lassen (age a person) dialog

Generated from [`data/ui/ui-d2-altern-lassen-dialog.json`](../../data/ui/ui-d2-altern-lassen-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Graveyard order: pick a target person, then confirm in a two button dialog. Confirm needs 4 action points and one selected worker, sends packet type 0x89 and waits for the command before closing.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-altern-lassen-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Altern lassen (age a person) dialog](../../svg/ui/ui-d2-altern-lassen-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Target picker" as s1
    state "Confirm dialog open" as s2
    state "Wait for the command" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!picked]
    s1 --> s2
    s2 --> s2: ok [!blocker_ok]
    s2 --> s2: ok [!worker_selected]
    s2 --> s3: ok
    s3 --> s2: command-done
    s2 --> s2: cancel
    s2 --> s2: right-click
    s2 --> s4: [close_requested]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Target picker |  | choice | The player first chooses the person who is to be aged, using the office overview target picker. | [Office overview target picker](ui-d2-target-picker.md) |
| Confirm dialog open |  | normal | The player sees a two button scroll asking to confirm the Altern lassen (age a person) order against the picked target. |  |
| Wait for the command |  | normal | The order was sent. The game keeps drawing frames until the server reports that the command was processed. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Target picker | The player chose the aging action in the Friedhof (graveyard). The target picker opens. |  | `d2_OpenTargetPicker` | `0x0058f6eb` |
| 1 | Target picker | automatic | `!picked` | Closed | The player left the picker without a target. The camera returns to normal and nothing is ordered. |  | `d3_EndCameraAndUiMode` | `0x0058f6f7` |
| 2 | Target picker | automatic |  | Confirm dialog open | A target was picked. The HUD switches to the player bar so a worker can be selected, and the confirm scroll appears. |  | `d2_InitPlayerBar` `d2_LoadForm` `d2_GetWindowListItem` | `0x0058f706` |
| 3 | Confirm dialog open | ok | `!blocker_ok` | Confirm dialog open | The player presses OK without the 4 action points the order costs. The blocker check shows its own message and the dialog stays open. |  | `d2_CheckActionBlocker` | `0x0058f836` |
| 4 | Confirm dialog open | ok | `!worker_selected` | Confirm dialog open | The player presses OK without a selected worker. A message box says nobody is selected and the dialog stays open. | `msgbox = 1` | `d2_ShowModalMessageBox` | `0x0058f83e` |
| 5 | Confirm dialog open | ok |  | Wait for the command | The player presses OK with enough action points and a worker selected. The kind 0x89 message carries the building owner and building as actor (+8, +0xc), the selected worker (+0x60, +0x38), the picked target (+0x5c), the value 4 (+0x64) and a second person (+0x58): the entity at target record +0x170, else the one at +0x16c, and only when both are empty the person ai_FindEntityInFavorRange finds for the local player (0x0058f8d7..0x0058f95e). | `sent = 1` | `ai_FindEntityInFavorRange` `cm_SendCopyEntityData` | `0x0058f96a` |
| 6 | Wait for the command | command-done |  | Confirm dialog open | The server processed the order. A message box confirms it to the player and the dialog closes. | `msgbox = 2`<br>`close_requested = 1` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x0058f996` |
| 7 | Confirm dialog open | cancel |  | Confirm dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `0x0058f9d6` |
| 8 | Confirm dialog open | right-click |  | Confirm dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `0x0058f7b5` |
| 9 | Confirm dialog open | automatic | `close_requested` | Closed | The dialog is removed, the worker selection is cleared and the normal HUD and camera come back. |  | `d2_DestroyForm` `d2_RestoreHudAfterDialog` `sv_ClearObjectSelection` `d3_EndCameraAndUiMode` | `0x0058f9f6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAlternLassenDialog(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `ok` | OK button pressed | The player presses the button that confirms the choice. |
| `cancel` | Cancel button pressed | The player presses the button that backs out without ordering anything. |
| `command-done` | cm_GetCommandStatus returns nonzero | The server acknowledged the command that was sent. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `picked` | input | bool | 1 |  | d2_OpenTargetPicker returned a person. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(player, 4) returned nonzero. |
| `worker_selected` | input | bool | 1 |  | An entity slot has byte +0x188 set. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `sent` | output | bool | 0 |  | The aging order (packet 0x89) was sent to the server. |
| `msgbox` | output | int | 0 | 0 = none, 1 = dword 0x14b556c, no worker selected, 2 = text 0x40a7, confirmation | Which message box the player was shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAlternLassenDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x0058f6a0` | [`d2_RunAlternLassenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAlternLassenDialog.c) |

## Notes

- Read from GOLDTL native code (status NEAR_MATCHING). The whole function was read and matches the C control flow.
- The target picker state links to ui-d2-target-picker, which is shared by several callers and keeps its own parent.
- When cm_SendCopyEntityData returns -1 the wait is skipped (0x0058f974), but the confirmation text 0x40a7 is still shown and the dialog closes.
