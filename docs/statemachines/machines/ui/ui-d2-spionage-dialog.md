# Spionage dialog

Generated from [`data/ui/ui-d2-spionage-dialog.json`](../../data/ui/ui-d2-spionage-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog that hires a spy on one person (action type 0x18). Prechecks walk the local player's running type 0x18 actions: an existing one on the same target leads to a cancel question, five or more lead to a refusal. In the loop a three step gauge sets the intensity and the price, confirm sends the action packet and returns 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-spionage-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Spionage dialog](../../svg/ui/ui-d2-spionage-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Running action check" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [same_target_running]
    s1 --> s4: [running_count ≥ 5]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: confirm [target_valid && can_pay]
    s2 --> s2: confirm [target_valid && !can_pay]
    s2 --> s2: confirm [!target_valid]
    s2 --> s2: cancel
    s2 --> s3: frame [close_requested || !target_valid]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Running action check |  | choice | The game checks the player's spy missions that are already running. |  |
| Dialog loop |  | normal | The player chooses one of three spying intensities and sees the price, which grows with the wealth of both persons. Form locations\wohnsitz\spy, frame mask 0x677c7. Each frame recomputes the price (int)((wealth(self) * 0.005 + wealth(target) * 0.005) truncated, times the factor) and shows text 0x42b8. |  |
| Closed |  | final | The spy dialog is gone; the caller learns whether a spy was hired. d2_DestroyForm and d3_EndCameraAndUiMode, returns ret. |  |
| Rejected |  | final | No spy dialog was shown because of the running missions. Returns 0 without loading the form. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Running action check | The request starts and the running spy missions are searched. | `cancelled_old = 0`<br>`sent_level = -1`<br>`ret = 0`<br>`close_requested = 0` | `he_StartHandlungSearch` | `0x005bf5a3` |
| 1 | Running action check | automatic | `same_target_running` | Rejected | This person is already being spied on. The player is asked whether to end that mission, and on yes it is ended. Question text 0x42c1 with flags 0x101. On yes the action's time field is set to gm_GameTime and its pending command id is the cm_SendSetHE(-1, action) result (0x005bf66d). | `cancelled_old = cancel_yes` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` `cm_SendSetHE` | `0x005bf5c5` |
| 2 | Running action check | automatic | `running_count >= 5` | Rejected | The player already runs five spy missions, the maximum, and is told so. Text 0x42c0 with the limit 5, flags 0x104. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005bf5d5` |
| 3 | Running action check | automatic |  | Dialog loop | The spy dialog opens with the intensity gauge and two buttons. |  | `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_SetForm` `d2_InitWindowBounds` `d2_ShowTxt` `d2_AddWindowValueGauge` `d2_SetValueGaugeStepLabels` `d2_CreateButtonRow` | `0x005bf691` |
| 4 | Dialog loop | right-click |  | Dialog loop | The player backs out with the right mouse button. Nothing is sent to the game. | `close_requested = 1` |  | `0x005bf7b9` |
| 5 | Dialog loop | confirm | `target_valid && can_pay` | Dialog loop | The player can afford the price: the spy order goes to the server and a confirmation message is shown. Packet: type 0x18, +8 local entity id, +0xc -1, +0x36 2, +0x70 target id, +0x58 id of the building at slot +0x170 or -1, +0x90 price, +0x94 gauge. Then message text 0x42bf with flags 0x100. | `sent_level = gauge`<br>`ret = 1`<br>`close_requested = 1` | `gm_CheckEntityStock` `cm_SendLogAction` `d2_GetControlValue` `cm_SendCopyEntityData` `cm_SendTraceEnd` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005bf8b2` |
| 6 | Dialog loop | confirm | `target_valid && !can_pay` | Dialog loop | The player cannot afford the price. gm_CheckEntityStock shows text 0x75 ("You do not have sufficient %w!") with the currency item and returns 0; nothing is sent and the dialog stays open. |  | `gm_CheckEntityStock` `d2_ShowModalMessageBox` | `0x005bf8bc` |
| 7 | Dialog loop | confirm | `!target_valid` | Dialog loop | The target person no longer exists, so the dialog is closed instead. | `close_requested = 1` |  | `0x005bf7bf` |
| 8 | Dialog loop | cancel |  | Dialog loop | The player aborts without hiring a spy. | `close_requested = 1` |  | `0x005bf991` |
| 9 | Dialog loop | frame | `close_requested \|\| !target_valid` | Closed | The dialog closes after an order, an abort or the loss of the target. An invalid target sets d2_DialogCloseRequested at 0x005bf995 in the frame, the next main_RunFrameLoop call returns 0. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005bf9ba` |
| 10 | Dialog loop | frame |  | Dialog loop | Nothing was decided this frame; the dialog stays on screen. |  |  | `0x005bf9a9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSpionageDialog(rec) | The player wants to set a spy on a person from the Wohnsitz (residence). |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `confirm` | Button sel[0] pressed | The player presses the first button of the row to order the spying. |
| `cancel` | Button sel[1] pressed | The player presses the second button of the row to abort. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop while the dialog is open. The loop reports 0 once a close was requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `same_target_running` | input | bool | 0 |  | One of the player's type 0x18 actions has field +0xc4 equal to the target id at rec+4. |
| `running_count` | input | int | 0 | 0..8 | Number of the player's type 0x18 actions found by he_StartHandlungSearch(2, 2, slot, 0, 0x18) and he_fn_Handlung. |
| `cancel_yes` | input | bool | 0 |  | d2_ShowModalMessageBox(text 0x42c1, 0x101) returned nonzero. |
| `target_valid` | input | bool | 1 |  | The word at rec is not 0xffff. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local slot, price, town) is nonzero. |
| `gauge` | input | int | 0 | 0..2 | Gauge control value. Price factor is gauge * 0.33 + 1.0. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `cancelled_old` | output | bool | 0 |  | The existing action got the current game time at +0x52 and was sent with cm_SendSetHE. |
| `sent_level` | output | int | -1 | -1..2 | Gauge value sent in packet field +0x94, -1 when nothing was sent. |
| `ret` | output | bool | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSpionageDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005bf580` | [`d2_RunSpionageDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSpionageDialog.c) |

## Notes

- GOLDTL and GOLDDETL are NEAR_MATCHING. The GOLDTL listing of 0x005bf580 was read in full and has the same control flow as the C body.
- A confirm press without enough money falls through to the cancel button compare at 0x005bf987, which does not match. gm_CheckEntityStock (0x00526010, RELOC) shows text 0x75 "You do not have sufficient %w!" for the currency item (byte 0x773d75) before it returns 0.
- The float constants 0.33, 1.0 and 0.005 are the single precision values at 0x664188, 0x6628a0 and 0x664138 in the GOLDTL image, loaded at 0x005bf7e3, 0x005bf7ec, 0x005bf813 and 0x005bf82a.
