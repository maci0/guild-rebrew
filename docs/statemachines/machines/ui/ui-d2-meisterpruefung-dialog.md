# Meisterpruefung dialog

Generated from [`data/ui/ui-d2-meisterpruefung-dialog.json`](../../data/ui/ui-d2-meisterpruefung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog for the Meisterpruefung (master examination) at the residence. On entry it picks one of four pages from the pending action search, the completion grade and the rank. Confirm is only handled when the grade is at least 1.0: it costs 4 action points (slot field +0x194), then sends action type 0x26, HE_MEISTER_BESTANDEN (master exam passed), and closes. So the examination cannot be failed here: the action delivers the diploma 2 hours later.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-meisterpruefung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Meisterpruefung dialog](../../svg/ui/ui-d2-meisterpruefung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Select page" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [!exam_pending && grade_ok && rank ≤ 6]
    s1 --> s2: [exam_pending]
    s1 --> s2: [rank ≥ 7]
    s1 --> s2
    s2 --> s2: confirm [grade_ok && !points_ok]
    s2 --> s2: confirm [grade_ok]
    s2 --> s2: confirm
    s2 --> s2: cancel [grade_ok]
    s2 --> s2: cancel
    s2 --> s2: right-click
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Select page |  | choice | The game decides which of four texts fits the player's career progress. |  |
| Dialog loop |  | normal | The player reads the examination text and can confirm, cancel or dismiss. Form locations\wohnsitz\meisterpruefung, frame mask 0x677c7. |  |
| Closed |  | final | The dialog is gone and the camera returns to normal play. d2_DestroyForm and d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Select page | The player asks about the Meisterpruefung (master examination) at home. | `page = 0`<br>`sent = 0`<br>`warned = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `gm_CalcActionCompletionTime` `he_StartHandlungSearch` | `d2_RunMeisterpruefungDialog.c:62` |
| 1 | Select page | automatic | `!exam_pending && grade_ok && rank <= 6` | Dialog loop | The player has enough experience for the next title. The dialog offers to take the examination. Text 0x15c0 is added when the rank is odd. | `page = 1` |  | `d2_RunMeisterpruefungDialog.c:71` |
| 2 | Select page | automatic | `exam_pending` | Dialog loop | An examination is already scheduled. The dialog only reminds the player. | `page = 2` |  | `d2_RunMeisterpruefungDialog.c:84` |
| 3 | Select page | automatic | `rank >= 7` | Dialog loop | The player already holds the highest title. The dialog says no further examination exists. | `page = 3` |  | `d2_RunMeisterpruefungDialog.c:97` |
| 4 | Select page | automatic |  | Dialog loop | The player is not ready yet. A gauge shows how far the experience has come. Gauge shows grade * 100. | `page = 4` | `d2_AddWindowValueGauge` `d2_SetElementValue` | `d2_RunMeisterpruefungDialog.c:104` |
| 5 | Dialog loop | confirm | `grade_ok && !points_ok` | Dialog loop | The player confirms but lacks the 4 action points the examination costs (field +0x194). A warning box appears. | `warned = 1` | `d2_ShowModalMessageBox` | `d2_RunMeisterpruefungDialog.c:124` |
| 6 | Dialog loop | confirm | `grade_ok` | Dialog loop | The player registers for the examination. 4 action points are deducted and the diploma action (type 0x26) is scheduled 2 hours ahead. gm_ModifyHealth(entity, -4), packet type 0x26 with time now plus 2 hours in field +0x28. | `sent = 1`<br>`close_requested = 1` | `gm_ModifyHealth` `gm_AddTime` `cm_SendCopyEntityData` | `d2_RunMeisterpruefungDialog.c:129` |
| 7 | Dialog loop | confirm |  | Dialog loop | The confirm button does nothing because the player is not ready. Ignored while the grade is below 1.0. |  |  | `d2_RunMeisterpruefungDialog.c:122` |
| 8 | Dialog loop | cancel | `grade_ok` | Dialog loop | The player declines the examination. | `close_requested = 1` |  | `d2_RunMeisterpruefungDialog.c:142` |
| 9 | Dialog loop | cancel |  | Dialog loop | The cancel button does nothing because the player is not ready. Only a right click closes. Ignored while the grade is below 1.0. |  |  | `d2_RunMeisterpruefungDialog.c:122` |
| 10 | Dialog loop | right-click |  | Dialog loop | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunMeisterpruefungDialog.c:146` |
| 11 | Dialog loop | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunMeisterpruefungDialog.c:150` |
| 12 | Dialog loop | frame |  | Dialog loop | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunMeisterpruefungDialog.c:121` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunMeisterpruefungDialog() | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `confirm` | Button action 2 | MEISTER_CONFIRM_ACTION. GOLD uses action 0. |
| `cancel` | Button action 1 | The player presses the decline button. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `exam_pending` | input | bool | 0 |  | he_StartHandlungSearch(2, 2, local slot, 0, 0x26) found a passed exam whose diploma is still on its way. |
| `grade_ok` | input | bool | 1 |  | gm_CalcActionCompletionTime(local slot) is at least 1.0. |
| `rank` | input | int | 3 | 1..8 | gm_GetOppositeStatIndex(occupation_code) + 1. 7 and above means no further title. |
| `points_ok` | input | bool | 1 |  | The player has at least 4 action points (slot field +0x194). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `page` | output | int | 0 | 0 = none, 1 = offer, text 0x15bf, 2 = exam already running, text 0x15bd, 3 = top rank reached, text 0x15be, 4 = progress gauge, text 0x15bc | Page chosen on entry. |
| `sent` | output | bool | 0 |  | Action 0x26 (HE_MEISTER_BESTANDEN, the diploma) was sent. |
| `warned` | output | bool | 0 |  | Message box with text 0x74 was shown because action points are missing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunMeisterpruefungDialog` | C source | RELOC | GOLDTL `0x005a02b0` | [`d2_RunMeisterpruefungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunMeisterpruefungDialog.c) |

## Notes

- The button handling does not look at the page. With a pending exam and a grade of at least 1.0 the confirm action still sends a second action 0x26; the same holds on the top rank page (rank 7 or more) when the grade is at least 1.0.
- GOLD 0x005970d0 was read (the function ends at 0x0059745f, 912 bytes; the 1296 byte inventory extent runs past it). Its 36 calls come in the same order as GOLDTL 0x005a02b0, with the GOLD counterparts d2_CenterTopLevelWindows, d2_UpdateWindowSpriteBounds, d2_ResetScreenInputState, gm_EstimateActionCompletion, d2_AddWindowSlider and d2_FreeWindowSlot. The confirm test is action 0 in GOLD (test ecx, ecx at 0x0059734d) and 2 in GOLDTL (0x005a052b), as MEISTER_CONFIRM_ACTION says. The machine holds for all three editions.
