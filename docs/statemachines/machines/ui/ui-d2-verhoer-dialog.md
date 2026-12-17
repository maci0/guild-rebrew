# Verhoer (interrogation) privilege dialog

Generated from [`data/ui/ui-d2-verhoer-dialog.json`](../../data/ui/ui-d2-verhoer-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

An office holder has another office holder interrogated and gets a hold over him for a day. It sends action 0x45, HE_ERPRESSUNG (blackmail), with a nonzero mode at +0xb4: for 24 hours instead of 96 the target counts as blackmailed and the holder can use the target's privileges. The mode is 1 here. Non player entities decide without UI and return a status code. The player picks a target from office group 4, then confirms in a two button dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-verhoer-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Verhoer (interrogation) privilege dialog](../../svg/ui/ui-d2-verhoer-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Player or AI" as s1
    state "AI decision" as s2
    state "Player flag check" as s3
    state "Office list target picker" as s4
    state "Confirm dialog open" as s5
    state "Returned" as s6
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [!is_player]
    s1 --> s3
    s2 --> s6: [flag100]
    s2 --> s6: [action_points ＜ 4]
    s2 --> s6: [!target_ok]
    s2 --> s6
    s3 --> s6: [flag100]
    s3 --> s4
    s4 --> s6: [!picked]
    s4 --> s5
    s5 --> s5: ok [blocker_ok]
    s5 --> s5: ok
    s5 --> s5: cancel
    s5 --> s5: right-click
    s5 --> s6: [close_requested]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Player or AI |  | choice | The same handler serves the human player and computer dynasties. Only the human player gets dialogs. |  |
| AI decision |  | choice | A computer controlled office holder decides on its own whether to order the Verhoer (interrogation). |  |
| Player flag check |  | choice | The player may only order one interrogation at a time. Flag 0x100 on the character marks a running interrogation or blackmail. |  |
| Office list target picker |  | choice | The player chooses whom to interrogate from the list of office holders in office group 4. |  |
| Confirm dialog open |  | normal | The player sees a scroll with OK and cancel asking to confirm the interrogation of the picked person. |  |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Player or AI | A character uses the interrogation privilege of its office. |  |  | `d2_OpenVerhoerDialog.c:52` |
| 1 | Player or AI | automatic | `!is_player` | AI decision | The character is not the human player, so the decision is made without any UI. |  |  | `d2_OpenVerhoerDialog.c:52` |
| 2 | Player or AI | automatic |  | Player flag check | The character is the human player, so the dialog path is taken. |  |  | `d2_OpenVerhoerDialog.c:69` |
| 3 | AI decision | automatic | `flag100` | Returned | The computer character already has an interrogation or blackmail running (flag 0x100), so the request is refused. | `ret = 0x20` |  | `d2_OpenVerhoerDialog.c:53` |
| 4 | AI decision | automatic | `action_points < 4` | Returned | The computer character has fewer than the 4 action points the interrogation costs, so the request is refused. | `ret = 0x20` |  | `d2_OpenVerhoerDialog.c:56` |
| 5 | AI decision | automatic | `!target_ok` | Returned | The requested target does not exist or is not a valid person. The caller is told there is no target. | `ret = 0x60` | `gm_LookupEntityRecordById` | `d2_OpenVerhoerDialog.c:59` |
| 6 | AI decision | automatic |  | Returned | All checks pass. The computer character's interrogation order is sent. | `ret = 0x10` | `amt_SendAction0x45` | `d2_OpenVerhoerDialog.c:66` |
| 7 | Player flag check | automatic | `flag100` | Returned | The player already has an interrogation or blackmail running. A message box says so and the handler reports that it is blocked. | `ret = 0x81` | `d2_ShowModalMessageBox` | `d2_OpenVerhoerDialog.c:71` |
| 8 | Player flag check | automatic |  | Office list target picker | The player may use the privilege. The office list opens so a target can be picked. |  | `d2_RunOfficeListDialog` | `d2_OpenVerhoerDialog.c:78` |
| 9 | Office list target picker | automatic | `!picked` | Returned | The player left the office list without picking anyone. Nothing is ordered. | `ret = 2` |  | `d2_OpenVerhoerDialog.c:79` |
| 10 | Office list target picker | automatic |  | Confirm dialog open | The player picked a target. The confirm scroll appears. | `ret = 2` | `d2_LoadForm` `d2_GetWindowListItem` | `d2_OpenVerhoerDialog.c:82` |
| 11 | Confirm dialog open | ok | `blocker_ok` | Confirm dialog open | The player presses OK and has the 4 action points. The interrogation order is sent and the game waits until the server has processed it. | `ret = 0x91`<br>`close_requested = 1` | `amt_SendAction0x45` `cm_GetCommandStatus` `cm_StepCommandQueue` | `d2_OpenVerhoerDialog.c:92` |
| 12 | Confirm dialog open | ok |  | Confirm dialog open | The player presses OK with fewer than 4 action points. d2_CheckActionBlocker shows message 0x74, nothing is sent and the dialog stays open. |  | `d2_CheckActionBlocker` | `d2_OpenVerhoerDialog.c:92` |
| 13 | Confirm dialog open | cancel |  | Confirm dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenVerhoerDialog.c:100` |
| 14 | Confirm dialog open | right-click |  | Confirm dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenVerhoerDialog.c:104` |
| 15 | Confirm dialog open | automatic | `close_requested` | Returned | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` | `d2_OpenVerhoerDialog.c:107` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenVerhoerDialog(e, request) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `ok` | OK button pressed | The player presses the button that confirms the choice. |
| `cancel` | Cancel button pressed | The player presses the button that backs out without ordering anything. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity type byte e+2 is 6, the human player's character. |
| `flag100` | input | bool | 0 |  | Dword e+0x1c8 has mask 0x100 set: the character already blackmails or interrogates somebody. |
| `action_points` | input | int | 4 | 0.. | Action points of the acting character (dword +0x194), compared with the cost of 4. |
| `target_ok` | input | bool | 1 |  | The requested target record exists and its byte +0x166 is nonzero. |
| `picked` | input | bool | 1 |  | d2_RunOfficeListDialog(4, ...) returned a target. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(e, 4) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `ret` | output | int | 0 | 2 = 0x02 no dialog result, 16 = 0x10 AI sent, 32 = 0x20 AI refused, 96 = 0x60 no target, 129 = 0x81 blocked, 145 = 0x91 player sent | Return code for the privilege system: tells it whether the interrogation was ordered, refused or had no target. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenVerhoerDialog` | C source | RELOC | GOLDTL `0x005db460` | [`d2_OpenVerhoerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenVerhoerDialog.c) |
