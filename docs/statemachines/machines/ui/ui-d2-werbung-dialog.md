# Werbung (courtship) dialog

Generated from [`data/ui/ui-d2-werbung-dialog.json`](../../data/ui/ui-d2-werbung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Confirms the start of a courtship with the target. Accept sends command 0x41 and steps the command queue until the command has a status, then returns 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-werbung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Werbung (courtship) dialog](../../svg/ui/ui-d2-werbung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Form open (text 0x1ce5)" as s0
    state "Waiting for command status" as s1
    state "Form destroyed" as s2
    [*] --> s0
    s0 --> s2: rmb
    s0 --> s1: btn-accept
    s1 --> s1: step [!acked]
    s1 --> s2: step [acked]
    s0 --> s2: btn-cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form open (text 0x1ce5) |  | initial | Shows the target and the step count from ob_calc_WerbungsDauer. Loop flags 0x657c7. |  |
| Waiting for command status |  | normal | Busy loop: cm_StepCommandQueue until cm_GetCommandStatus is nonzero. |  |
| Form destroyed |  | final | The question whether to start the Werbung (courtship) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form open (text 0x1ce5) | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` `io_ClearInputButtonFlags` | `ob_WerbungChoosePartnerAction:20` |
| 1 | Form open (text 0x1ce5) | btn-accept |  | Waiting for command status | The player agrees to start courting the target and the order is sent. |  | `cm_SendCopyEntityData` | `ob_WerbungChoosePartnerAction:24` |
| 2 | Waiting for command status | step | `!acked` | Waiting for command status | The server has not confirmed the command yet, so the dialog keeps waiting. |  | `cm_GetCommandStatus` `cm_StepCommandQueue` | `ob_WerbungChoosePartnerAction:35` |
| 3 | Waiting for command status | step | `acked` | Form destroyed | The server confirmed; the courtship has started and the caller is told so. | `result = 1` | `cm_GetCommandStatus` `d2_DestroyForm` `io_ClearInputButtonFlags` | `ob_WerbungChoosePartnerAction:38` |
| 4 | Form open (text 0x1ce5) | btn-cancel |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` `io_ClearInputButtonFlags` | `ob_WerbungChoosePartnerAction:41` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-accept` | Accept button action | The player presses the accept button. |
| `btn-cancel` | Button action 1 | The player presses the cancel button. |
| `step` | cm_StepCommandQueue pass | One pass of the client command queue while the dialog waits for the server. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `acked` | input | bool | 1 |  | cm_GetCommandStatus(handle) is nonzero. |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ob_WerbungChoosePartnerAction` | C source | EXACT | GOLDTL `0x005d2d30` | [`d2_dialogs.c`](../../../../src/Develop/Units/d2.v1/d2_dialogs.c) |

## Notes

- The accept code is the macro WERBUNG_ACCEPT; GOLD is 395 bytes, GOLDTL and GOLDDETL 398.
- d2_DialogButtonAction is reset to -1 and io_ClearInputButtonFlags(0x11) runs on exit.
