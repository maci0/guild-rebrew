# Spy cabinet dialog

Generated from [`data/ui/ui-d2-spy-cabinet-dialog.json`](../../data/ui/ui-d2-spy-cabinet-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog in the Domizil cabinet that sets a spy on a picked person (packet kind 0x99). A target picker runs first. In the loop a three step gauge selects the price tier, confirm checks the price and the assassin action lock, takes the price, sends the packet and waits for the command status.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-spy-cabinet-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Spy cabinet dialog](../../svg/ui/ui-d2-spy-cabinet-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Target picker" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "No target" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!target_picked]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: confirm [can_pay && no_assassin]
    s2 --> s2: confirm
    s2 --> s2: cancel
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Target picker |  | choice | The player picks the person to spy on from a list. d2_OpenTargetPicker is modal and returns the picked entity or 0. |  |
| Dialog loop |  | normal | The player chooses one of three intensities; the price depends on the office rank of the target. Form Locations\Domizil\kabinett_spy, frame mask 0x677c7. Each frame shows text 0x3ffd (with role_third + 2) and the tier price in text 0x3ffe. |  |
| Closed |  | final | The cabinet dialog is gone. d2_DestroyForm, then a tail jump to d3_EndCameraAndUiMode. |  |
| No target |  | final | The player picked nobody, so nothing happens. Tail jump to d3_EndCameraAndUiMode, no form. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Target picker | The target list opens first. | `sent_level = -1`<br>`close_requested = 0`<br>`price = 0` | `d2_OpenTargetPicker` | `0x0058a29c` |
| 1 | Target picker | automatic | `!target_picked` | No target | The player left the list without a choice. |  | `d3_EndCameraAndUiMode` | `0x0058a2b3` |
| 2 | Target picker | automatic |  | Dialog loop | A target was chosen; the dialog shows the intensity gauge and the price. | `price = role_third + (gauge == 0 ? 5 : (gauge == 1 ? 7 : 10))` | `amt_GetRoleLevel` `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_SetForm` `d2_InitWindowBounds` `d2_ShowTxt` `d2_AddWindowValueGauge` `d2_SetValueGaugeStepLabels` `io_AppendText` `d2_GetWindowListItem` | `0x0058a2fb` |
| 3 | Dialog loop | right-click |  | Dialog loop | The player backs out with the right mouse button. Nothing is sent to the game. | `close_requested = 1` |  | `0x0058a469` |
| 4 | Dialog loop | confirm | `can_pay && no_assassin` | Dialog loop | The player pays the price and the spy order is sent; the game waits for the server's answer and plays a comment sound. gm_ModifyHealth(local entity id, -price) at 0x0058a4ec. Packet kind 0x99, code 2, owner = id of the building owner slot, target and +0x5c = building id, +0x60 = picked person id, +0x64 = -1, +0x68 = 1, +0x6c = gauge, +0x58 = id of the person's current building (+0x170), else home building (+0x16c), else the result of ai_FindEntityInFavorRange. After the send at 0x0058a620 it pumps main_RunFrameLoop(0, 0x20007) until cm_GetCommandStatus is nonzero (skipped when the send returns -1), then plays sound -7 from KOMMENTARE in both cases. | `price = role_third + (gauge == 0 ? 5 : (gauge == 1 ? 7 : 10))`<br>`sent_level = gauge`<br>`close_requested = 1` | `d2_CheckActionBlocker` `he_HasNoActiveAssassinAction` `gm_ModifyHealth` `ai_FindEntityInFavorRange` `cm_SendCopyEntityData` `cm_GetCommandStatus` `main_RunFrameLoop` `d3snd_PlaySoundEffect` | `0x0058a4a7` |
| 5 | Dialog loop | confirm |  | Dialog loop | The player cannot pay or the check he_HasNoActiveAssassinAction fails for this building; the order is refused without a message from this function. A failed check leaves the dialog open. | `price = role_third + (gauge == 0 ? 5 : (gauge == 1 ? 7 : 10))` |  | `0x0058a4b2` |
| 6 | Dialog loop | cancel |  | Dialog loop | The player aborts without ordering a spy. | `close_requested = 1` |  | `0x0058a664` |
| 7 | Dialog loop | frame | `close_requested` | Closed | The dialog closes after the order or an abort. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x0058a68f` |
| 8 | Dialog loop | frame |  | Dialog loop | Nothing was decided; the price display follows the gauge. | `price = role_third + (gauge == 0 ? 5 : (gauge == 1 ? 7 : 10))` |  | `0x0058a67e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSpyCabinetDialog(building) | The player uses the spy option of the cabinet in the Domizil (residence). |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `confirm` | Confirm button pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the first list item of form part 3. |
| `cancel` | Cancel button pressed | The player presses the second button to abort. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop while the dialog is open. The loop reports 0 once a close was requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_picked` | input | bool | 1 |  | d2_OpenTargetPicker(filter, text 0x3ffc, 0, 0) returned a person. Filter words: [0]=1, [1]=0x400, [4]=6, [7..14]=-1. |
| `role_third` | input | int | 0 | 0..5 | amt_GetRoleLevel(target byte +0x166) / 3. |
| `gauge` | input | int | 0 | 0..2 | Gauge control value, selects the price tier. |
| `can_pay` | input | bool | 1 |  | d2_CheckActionBlocker(local slot, price) returned 1. |
| `no_assassin` | input | bool | 1 |  | he_HasNoActiveAssassinAction(building) is nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `price` | output | int | 0 |  | Price of the current tier: role_third + 5, + 7 or + 10. |
| `sent_level` | output | int | -1 | -1..2 | Gauge value sent in packet field +0x6c, -1 when nothing was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSpyCabinetDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x0058a250` | [`d2_RunSpyCabinetDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSpyCabinetDialog.c) |

## Notes

- GOLDTL (0x0058a250) and GOLDDETL are NEAR_MATCHING. The GOLDTL listing was read in full and agrees with the C body: the C prices n + 3, n + 5, n + 8 with n = level / 3 + 2 equal the native level / 3 + 5, + 7, + 10.
- A right click in the same frame wins over the buttons: the button tests are skipped (jne at 0x0058a469).
- The value passed to gm_ModifyHealth is a price in action points: the command lowers field +0x194.
- GOLD 0x00581c10 is SIZE_MISMATCH. functions.tsv lists 2176 bytes, but the body ends with the tail jump at 0x00582068 (1120 bytes). Its listing has the same calls, compares, pushed constants and branches in the same order as GOLDTL; only helper names and absolute addresses differ.
