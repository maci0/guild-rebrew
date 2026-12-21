# Schleichende Laehmung dialog

Generated from [`data/ui/ui-d2-schleichende-laehmung-dialog.json`](../../data/ui/ui-d2-schleichende-laehmung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Orders the cabinet action Schleichende Laehmung (creeping paralysis poison) against a picked target. A target picker runs first. The kabinett form then shows the price, 2 percent of the combined wealth of player and target. Confirm checks money, action points and the assassin action limit, pays, sends a type 0x99 action message, waits for the command status and closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-schleichende-laehmung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Schleichende Laehmung dialog](../../svg/ui/ui-d2-schleichende-laehmung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Target picker" as s1
    state "Target checks" as s2
    state "Dialog loop" as s3
    state "Waiting for command status" as s4
    state "Closed" as s5
    state "Rejected" as s6
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: picker-closed
    s2 --> s6: [!target_free]
    s2 --> s6: [!target_picked]
    s2 --> s3
    s3 --> s3: right-click
    s3 --> s4: confirm [can_pay && points_ok && no_assassin]
    s3 --> s3: confirm
    s3 --> s3: cancel
    s4 --> s3: command-done
    s3 --> s5: frame [close_requested]
    s3 --> s3: frame
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Target picker |  | normal | The player chooses the victim from a list of persons. d2_OpenTargetPicker with query {1, 0x400, kind 6} and the title text at 0x14b53d0. |  |
| Target checks |  | choice | The game checks that a victim was chosen and is not already being poisoned. |  |
| Dialog loop |  | normal | The player sees the price for poisoning the chosen victim and can accept or decline. Form Locations\Domizil\kabinett, frame mask 0x677c7. Text 0x402e shows the price and the target. |  |
| Waiting for command status |  | normal | The order was paid and sent; the game waits for the server to confirm it. Frames with mask 0x20007 until cm_GetCommandStatus is nonzero. |  |
| Closed |  | final | The cabinet dialog is removed and the camera and UI return to normal play. d2_DestroyForm and d3_EndCameraAndUiMode. |  |
| Rejected |  | final | No order was placed: either no victim was chosen or the victim is already under this action. No form was loaded and d3_EndCameraAndUiMode is not called. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Target picker | The player's wealth is noted for the price and the victim picker opens. | `sent = 0`<br>`msgbox = 0`<br>`close_requested = 0` | `gm_CalcPersonWealth` `d2_OpenTargetPicker` | `0x0058a70a` |
| 1 | Target picker | picker-closed |  | Target checks | The picker returned and the choice is examined. |  | `he_HasNoActiveAction0x9b` | `0x0058a712` |
| 2 | Target checks | automatic | `!target_free` | Rejected | The victim is already the target of this action (kind 0x9b), so a message box says so and nothing is ordered. This test runs before the null test and reads the word at target+0. | `msgbox = 1` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x0058a71c` |
| 3 | Target checks | automatic | `!target_picked` | Rejected | The player cancelled the picker. |  |  | `0x0058a752` |
| 4 | Target checks | automatic |  | Dialog loop | The price is worked out from both fortunes and the offer is shown. |  | `gm_CalcPersonWealth` `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_SetForm` `d2_InitWindowBounds` `io_AppendText` `d2_GetWindowListItem` | `0x0058a77e` |
| 5 | Dialog loop | right-click |  | Dialog loop | The player dismisses the dialog with the right mouse button. Nothing is sent. | `close_requested = 1` |  | `0x0058a821` |
| 6 | Dialog loop | confirm | `can_pay && points_ok && no_assassin` | Waiting for command status | The player accepts and can afford it: the price is paid, the deed costs 16 action points, and the poisoning order is sent for the victim's location. Checks at 0x58a86f, 0x58a89b and 0x58a8ac. Adds the price to field +0x28 of the entity table entry, moves the money (0x58a8fd), lowers the action points by 0x10 (0x58a91d) and sends the message (0x58aa3c). The message target building is the victim's field +0x170, else +0x16c, else an ai_FindEntityInFavorRange result. | `sent = 1` | `gm_CheckEntityStock` `d2_CheckActionBlocker` `he_HasNoActiveAssassinAction` `gm_GetEntityTableEntry` `cm_RequestTransferCurrencyNoKill` `gm_ModifyHealth` `ai_FindEntityInFavorRange` `cm_SendCopyEntityData` | `0x0058a8ac` |
| 7 | Dialog loop | confirm |  | Dialog loop | The player accepts but lacks money or action points, or an assassination is already running from this building. Nothing is paid or sent and the dialog stays open. Each failed check shows its own message box from inside the checker: gm_CheckEntityStock text 0x75, d2_CheckActionBlocker text 0x74, he_HasNoActiveAssassinAction the text at he_AssassinActionActiveMessage. |  | `gm_CheckEntityStock` `d2_CheckActionBlocker` `he_HasNoActiveAssassinAction` `d2_ShowModalMessageBox` | `0x0058a86f` |
| 8 | Dialog loop | cancel |  | Dialog loop | The player declines the offer. | `close_requested = 1` |  | `0x0058aa81` |
| 9 | Waiting for command status | command-done |  | Dialog loop | The order is confirmed. A comment sound plays and the dialog is marked to close. Plays KOMMENTARE at 0x58aa77 and sets d2_DialogCloseRequested at 0x58aa87. | `close_requested = 1` | `cm_GetCommandStatus` `d3snd_PlaySoundEffect` | `0x0058aa57` |
| 10 | Dialog loop | frame | `close_requested` | Closed | The close request takes effect: the form is removed and the caller continues. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x0058aaa5` |
| 11 | Dialog loop | frame |  | Dialog loop | Nothing was decided in this frame, so the dialog stays open. |  |  | `0x0058aa9b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSchleichendeLaehmungDialog(building) | The player orders the poison Schleichende Laehmung (creeping paralysis) from the Kabinett (cabinet) of the Domizil (residence). |
| `picker-closed` | d2_OpenTargetPicker returns | The player chose a victim or cancelled the target picker. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `confirm` | First button pressed | d2_DialogButtonAction is not -1 and the element at 0x67d370 is the first list item of text 0x402f. |
| `cancel` | Second button pressed | The player presses the decline button. |
| `command-done` | cm_GetCommandStatus is nonzero or the command id is -1 | The server answered the order. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_picked` | input | bool | 1 |  | d2_OpenTargetPicker returned a target. |
| `target_free` | input | bool | 1 |  | he_HasNoActiveAction0x9b(target) is nonzero. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local slot, price, town) is nonzero. |
| `points_ok` | input | bool | 1 |  | d2_CheckActionBlocker(local slot, 0x10) returns 1. |
| `no_assassin` | input | bool | 1 |  | he_HasNoActiveAssassinAction(building) is nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `sent` | output | bool | 0 |  | The 0x99 message and the payment were sent. |
| `msgbox` | output | bool | 0 |  | Message box with text 0x4030 (target already has action 0x9b). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSchleichendeLaehmungDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x0058a6b0` | [`d2_RunSchleichendeLaehmungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSchleichendeLaehmungDialog.c) |

## Notes

- SIZE_MISMATCH in GOLD, GOLDDETL and GOLDTL. All transitions were read from the GOLDTL listing and decompile of 0x0058a6b0 (1047 bytes). The native control flow agrees with the C body.
- A right click is tested first and skips the button handling of that frame (jump at 0x58a821).
- Editions: the title text is read from 0x14b53d0 in GOLDTL (0x0058a6e4), 0x145a330 in GOLDDETL (0x005703a4) and 0x144a270 in GOLD (0x005820a4). GOLDDETL 0x00570370 has the same instruction sequence as GOLDTL apart from absolute addresses. GOLD 0x00582070 (1056 bytes) has the same calls, compares and branches in the same order.
