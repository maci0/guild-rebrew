# Profession select dialog

Generated from [`data/ui/ui-d2-profession-select-dialog.json`](../../data/ui/ui-d2-profession-select-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog that lets a character of type 6 pick one of 15 profession buttons (ids 0x5a2 to 0x5b0). A left click on a button is refused while a type 0x26 action of the local player runs. Otherwise the choice is checked against the action point cost (4 for an available profession, 8 for a locked slot), confirmed in a message box and sent as a level change plus an action point charge. It returns 0x10 after a confirmed change, else 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-profession-select-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Profession select dialog](../../svg/ui/ui-d2-profession-select-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Type check" as s1
    state "Dialog loop" as s2
    state "Evaluate click" as s3
    state "Confirm message box" as s4
    state "Closed" as s5
    state "Rejected" as s6
    [*] --> s0
    s0 --> s1: enter
    s1 --> s6: [!type_is_6]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: left-click [busy]
    s2 --> s3: left-click
    s3 --> s2: [!is_button]
    s3 --> s2: [is_current || !can_pay]
    s3 --> s4
    s4 --> s2: [confirm_yes]
    s4 --> s2
    s2 --> s5: frame [close_requested]
    s2 --> s2: frame
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| Type check |  | choice | Only a character of type 6 may use this dialog. Which character class type 6 is, is not established here. |  |
| Dialog loop |  | normal | The dialog is on screen and waits for the player's choice. Frame mask 0x657c7. Fifteen buttons in a 5 by 3 grid. The button of the current profession is disabled, empty slots show an icon from the icon table. |  |
| Evaluate click |  | choice | The game works out what the player's click means. The form group is hidden with d2_SetGroupVisibility(dialog, 0) while the click is evaluated, and shown again afterwards. |  |
| Confirm message box |  | choice | The player is asked to confirm the change and its price. Text 0x1d37 with the cost and the profession name, message box type 1. |  |
| Closed |  | final | The screen is gone and control returns to the caller. d2_DestroyForm and d2_DispatchTutorialInput(9, 0, 1, 0). |  |
| Rejected |  | final | The dialog never appeared because a precondition failed. Actor type is not 6. Returns 0 without opening the form. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Type check | The player asks to change a character's profession. | `result = 0`<br>`cost = 0`<br>`close_requested = 0` |  | `d2_RunProfessionSelectDialog.c:94` |
| 1 | Type check | automatic | `!type_is_6` | Rejected | The character is not of the required type, so no dialog appears. |  |  | `d2_RunProfessionSelectDialog.c:220` |
| 2 | Type check | automatic |  | Dialog loop | The dialog appears with one button per profession slot. The tutorial is told that dialog 9 opened. |  | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `gm_CheckStatLevel` `d2_AddElementToWindow` `d2_SetControlText` `d2_SetElementEnabled` | `d2_RunProfessionSelectDialog.c:97` |
| 3 | Dialog loop | right-click |  | Dialog loop | The player backs out with the right mouse button. The profession stays as it is. | `close_requested = 1` |  | `d2_RunProfessionSelectDialog.c:157` |
| 4 | Dialog loop | left-click | `busy` | Dialog loop | The player's character is in the middle of a profession change already, so the click is refused and a message names the current profession. Message box type 4 with text 0x15bd naming the current profession. |  | `he_StartHandlungSearch` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunProfessionSelectDialog.c:161` |
| 5 | Dialog loop | left-click |  | Evaluate click | The player clicked something in the dialog. The buttons are hidden while the click is worked out. |  | `d2_SetGroupVisibility` | `d2_RunProfessionSelectDialog.c:181` |
| 6 | Evaluate click | automatic | `!is_button` | Dialog loop | The click was not on a profession button. Nothing happens. |  | `d2_SetGroupVisibility` | `d2_RunProfessionSelectDialog.c:187` |
| 7 | Evaluate click | automatic | `is_current \|\| !can_pay` | Dialog loop | The player clicked the profession the character already has, or cannot afford the action points. Nothing happens. |  | `gm_CheckStatLevel` `d2_CheckActionBlocker` `d2_SetGroupVisibility` | `d2_RunProfessionSelectDialog.c:191` |
| 8 | Evaluate click | automatic |  | Confirm message box | The player picked a new profession and can afford it. A message box asks for confirmation and shows the price in action points. An empty slot resolves its profession through gm_GetRangeStatId(index + 1, 1). |  | `gm_CheckStatLevel` `gm_GetRangeStatId` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunProfessionSelectDialog.c:200` |
| 9 | Confirm message box | automatic | `confirm_yes` | Dialog loop | The player confirmed. The new profession and the action point cost are sent to the game and the dialog closes. | `cost = slot_has_prof ? 4 : 8`<br>`result = 0x10`<br>`close_requested = 1` | `cm_RequestSetEntityLevel` `cm_RequestModifyHealth` `d2_SetGroupVisibility` | `d2_RunProfessionSelectDialog.c:202` |
| 10 | Confirm message box | automatic |  | Dialog loop | The player declined. The dialog stays open for another choice. |  | `d2_SetGroupVisibility` | `d2_RunProfessionSelectDialog.c:207` |
| 11 | Dialog loop | frame | `close_requested` | Closed | The choice is made or the player backed out. The form is removed and the tutorial is told that dialog 9 closed. |  | `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_RunProfessionSelectDialog.c:156` |
| 12 | Dialog loop | frame |  | Dialog loop | Nothing was decided this frame. The dialog stays up. |  |  | `d2_RunProfessionSelectDialog.c:156` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunProfessionSelectDialog(actor) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's usual way to back out of a dialog. |
| `left-click` | Left button pressed on an element | io_LeftButtonPressed is set and d2_CurrentElementId is not -1. |
| `frame` | main_RunFrameLoop returns | One frame of the modal loop has been drawn and its input collected. Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type_is_6` | input | bool | 1 |  | Byte actor+2 equals 6. |
| `busy` | input | bool | 0 |  | he_StartHandlungSearch(2, 2, local slot, 0, 0x26) found a running action. |
| `is_button` | input | bool | 1 |  | d2_DialogButtonAction is one of 0x5a2 to 0x5b1 (loop index 0 to 0xf). |
| `slot_has_prof` | input | bool | 1 |  | gm_CheckStatLevel(actor, index + 1) is nonzero for the clicked button. Cost is 4 if set, 8 if not. |
| `is_current` | input | bool | 0 |  | The clicked profession equals byte actor+0x164 (the current profession). |
| `can_pay` | input | bool | 1 |  | d2_CheckActionBlocker(actor, cost) is nonzero. |
| `confirm_yes` | input | bool | 1 |  | d2_ShowModalMessageBox(text 0x1d37, 1) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `cost` | output | int | 0 |  | Action points charged through cm_RequestModifyHealth (sent as a negative delta). |
| `result` | output | int | 0 | 0 = no change, 0x10 = profession changed | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunProfessionSelectDialog` | C source | RELOC | GOLDTL `0x005d97f0` | [`d2_RunProfessionSelectDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunProfessionSelectDialog.c) |

## Notes

- The source comment describes the buttons as stat gauges, while the request sent is cm_RequestSetEntityLevel with the value from gm_CheckStatLevel. The function name says profession. The model keeps the function name's reading and records the cost and the sent requests as the code has them.
- The setup loop creates 15 buttons (index 0 to 14), the click loops test index 0 to 0xf, so one more id (0x5b1) is accepted than is created.
- The right click test and the left click test run in the same frame after main_RunFrameLoop returned nonzero. GOLDDETL uses other absolute addresses for the form name, format string and icon table.
