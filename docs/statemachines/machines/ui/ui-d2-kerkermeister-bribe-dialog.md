# Kerkermeister bribe dialog

Generated from [`data/ui/ui-d2-kerkermeister-bribe-dialog.json`](../../data/ui/ui-d2-kerkermeister-bribe-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Kerkermeister menu loop](ui-d2-kerkermeister-menu.md)

Modal dialog that bribes the Kerkermeister (jailer, office type 0x11). Two prechecks can end it with a message box. In the loop the confirm button sends the money transfer and an action packet of type 0x39, HE_KERKER_MEISTER_BESTECHEN (bribe the jailer), then closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kerkermeister-bribe-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Kerkermeister bribe dialog](../../svg/ui/ui-d2-kerkermeister-bribe-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!office_found]
    s1 --> s4: [!holder_found]
    s1 --> s4: [already_running]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: confirm
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Prechecks |  | choice | The game checks that a jailer office exists, that someone holds it and that the player has no bribe already running. |  |
| Dialog loop |  | normal | The player sees the bribe form and chooses how much money to offer the jailer. Form locations\kerker\kerker_bestechen, frame mask 0x677c7. Control ctl1 holds the amount, initial 0x96, capped by the treasury. |  |
| Closed |  | final | The bribe dialog is gone and the camera returns to normal play. d2_DestroyForm and d3_EndCameraAndUiMode. |  |
| Rejected |  | final | The bribe could not be offered. At most a message box explained why. No form was loaded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The player chose to bribe the jailer. | `sent = 0`<br>`msgbox = 0`<br>`close_requested = 0` |  | `d2_RunKerkermeisterBribeDialog.c:68` |
| 1 | Prechecks | automatic | `!office_found` | Rejected | The town has no jailer office (type 0x11), so there is nobody to bribe and nothing is shown. |  |  | `d2_RunKerkermeisterBribeDialog.c:69` |
| 2 | Prechecks | automatic | `!holder_found` | Rejected | The jailer office is vacant. A message box tells the player and the attempt ends. | `msgbox = 1` | `d2_ShowModalMessageBox` `d3_EndCameraAndUiMode` | `d2_RunKerkermeisterBribeDialog.c:73` |
| 3 | Prechecks | automatic | `already_running` | Rejected | The player already has a bribe action (type 0x39) under way. A message box with text 0x19b6 names the jailer and the attempt ends. | `msgbox = 2` | `d2_ShowModalMessageBox` `d3_EndCameraAndUiMode` | `d2_RunKerkermeisterBribeDialog.c:79` |
| 4 | Prechecks | automatic |  | Dialog loop | All checks passed. The bribe form opens with an amount slider that runs from 0x96 units up to the player's money in units and starts at 0xfa (d2_SetElementValue stores minimum, maximum, then current value). |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d2_SetElementValue` | `d2_RunKerkermeisterBribeDialog.c:83` |
| 5 | Dialog loop | right-click |  | Dialog loop | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunKerkermeisterBribeDialog.c:94` |
| 6 | Dialog loop | confirm |  | Dialog loop | The player confirms the bribe. The chosen amount is moved to the jailer and a bribe action (type 0x39) is sent to the server. | `sent = 1`<br>`close_requested = 1` | `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `d2_RunKerkermeisterBribeDialog.c:97` |
| 7 | Dialog loop | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunKerkermeisterBribeDialog.c:116` |
| 8 | Dialog loop | frame |  | Dialog loop | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunKerkermeisterBribeDialog.c:116` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKerkermeisterBribeDialog(building) | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. |
| `confirm` | Button ctl2 pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the second list item. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `office_found` | input | bool | 1 |  | amt_FindOfficeSlotByType(0x11) found the office record. |
| `holder_found` | input | bool | 1 |  | gm_LookupEntityRecordById found the office holder. |
| `already_running` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, 0x39, 2, local slot) found an action of type 0x39 by this player. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `sent` | output | bool | 0 |  | The bribe packet and credit move were sent. |
| `msgbox` | output | int | 0 | 0 = none, 1 = txt_TextEntries[0x19b5] text, 2 = text 0x19b6 | Message box shown by a failed precheck. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKerkermeisterBribeDialog` | C source | RELOC | GOLDTL `0x005ad000` | [`d2_RunKerkermeisterBribeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunKerkermeisterBribeDialog.c) |
