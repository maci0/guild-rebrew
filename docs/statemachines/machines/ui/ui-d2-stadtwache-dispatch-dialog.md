# Stadtwache dispatch dialog

Generated from [`data/ui/ui-d2-stadtwache-dispatch-dialog.json`](../../data/ui/ui-d2-stadtwache-dispatch-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal confirm dialog that sends the selected Stadtwache (town guard) units to a target. It needs a target and at least one selected entity slot. Confirm sends a type 0x44 packet with up to 6 selected ids and returns 1. Cancel or a right click returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-stadtwache-dispatch-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Stadtwache dispatch dialog](../../svg/ui/ui-d2-stadtwache-dispatch-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!has_target]
    s1 --> s4: [selected == 0]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: confirm [selected ＞ 0]
    s2 --> s2: confirm
    s2 --> s2: cancel
    s2 --> s3: frame [close_requested != 0]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Prechecks |  | choice | The game checks that there is a target and that the player has selected at least one unit. |  |
| Dialog loop |  | normal | The player is asked whether to send the selected guards to the named target. Form s_6ab348, text 0x1a6d with the target name, frame mask 0x677c7. d2_DialogButtonAction is reset to -1 before the loop. |  |
| Closed |  | final | The question is answered; the caller learns whether guards were sent. d2_DestroyForm, returns the sent flag. |  |
| Rejected |  | final | No question was asked because there was nothing to send or no target. Returns 0 without loading the form. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The order starts with nothing sent yet. | `sent = 0`<br>`msgbox = 0`<br>`close_requested = 0` |  | `d2_RunStadtwacheDispatchDialog.c:69` |
| 1 | Prechecks | automatic | `!has_target` | Rejected | There is no target, so the order is dropped silently. |  |  | `d2_RunStadtwacheDispatchDialog.c:70` |
| 2 | Prechecks | automatic | `selected == 0` | Rejected | No unit is selected; the player is told so in a message box. | `msgbox = 1` | `d2_ShowModalMessageBox` | `d2_RunStadtwacheDispatchDialog.c:78` |
| 3 | Prechecks | automatic |  | Dialog loop | The confirmation question with the target's name appears. |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `d2_RunStadtwacheDispatchDialog.c:82` |
| 4 | Dialog loop | right-click |  | Dialog loop | The player backs out with the right mouse button. Nothing is sent to the game. | `close_requested = 1` |  | `d2_RunStadtwacheDispatchDialog.c:92` |
| 5 | Dialog loop | confirm | `selected > 0` | Dialog loop | The guards are sent: up to six selected units get the order, a worker voice confirms it, and the player is warned when more than six were selected. Packet type 0x44, x36 = 2, x8 = local player entity id, x58 = the id read at param+1 (the target), x5c = the id read at d2_VisitedBuilding+1, ids = first 6 selected entity ids. | `sent = 1`<br>`msgbox = selected > 6 ? 2 : msgbox`<br>`close_requested = 2` | `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunStadtwacheDispatchDialog.c:107` |
| 6 | Dialog loop | confirm |  | Dialog loop | The selection became empty while the question was open, so nothing is sent. No slot is selected any more. Nothing is sent but the dialog still closes with 2. | `close_requested = 2` |  | `d2_RunStadtwacheDispatchDialog.c:127` |
| 7 | Dialog loop | cancel |  | Dialog loop | The player cancels the dispatch. | `close_requested = 1` |  | `d2_RunStadtwacheDispatchDialog.c:130` |
| 8 | Dialog loop | frame | `close_requested != 0` | Closed | The question closes after confirm, cancel or right click. |  | `d2_DestroyForm` | `d2_RunStadtwacheDispatchDialog.c:134` |
| 9 | Dialog loop | frame |  | Dialog loop | Nothing was decided this frame; the dialog stays on screen. |  |  | `d2_RunStadtwacheDispatchDialog.c:133` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunStadtwacheDispatchDialog(unused, param) | The player orders selected Stadtwache (town guard) units to a target. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `confirm` | Button btn1 pressed | The player confirms the dispatch. d2_DialogButtonAction is not -1 and d2_CurrentElementId is the first list item. |
| `cancel` | Button btn2 pressed | The player presses the cancel button. d2_DialogButtonAction is not -1 and d2_CurrentElementId is the second list item. |
| `frame` | main_RunFrameLoop returns | Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_target` | input | bool | 1 |  | The param pointer is not 0. |
| `selected` | input | int | 1 | 0..12 | Number of the 768 entity slots whose selected flag is set. |
| `close_requested` | internal | int | 0 | 0 = open, 1 = cancel, 2 = confirmed | d2_DialogCloseRequested. Confirm writes 2, cancel and right click write 1. |
| `sent` | output | bool | 0 |  | Return value: the dispatch packet was sent. |
| `msgbox` | output | int | 0 | 0 = none, 1 = g_14abc98 text, nothing selected, 2 = text 0x19ef, more than 6 selected | Message box shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStadtwacheDispatchDialog` | C source | RELOC | GOLDTL `0x005af550` | [`d2_RunStadtwacheDispatchDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStadtwacheDispatchDialog.c) |

## Notes

- When a right click and the confirm button arrive in the same frame, confirm runs second and overwrites d2_DialogCloseRequested with 2.
- Addresses exist for GOLDTL and GOLDDETL only.
