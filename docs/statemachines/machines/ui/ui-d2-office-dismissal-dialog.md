# Office dismissal dialog

Generated from [`data/ui/ui-d2-office-dismissal-dialog.json`](../../data/ui/ui-d2-office-dismissal-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal confirmation for dismissing an office holder. Accept sends office action 1 with the target id (target+4), closes with code 3 and makes the function return 1. Cancel or a right click closes with code 1 and returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-office-dismissal-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Office dismissal dialog](../../svg/ui/ui-d2-office-dismissal-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s1: press-accept
    s1 --> s1: press-cancel [accept_code != 1]
    s1 --> s2: frame [close_requested != 0]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen and the function has not been called. |  |
| Dialog loop |  | normal | The player sees a yes or no confirmation before dismissing a person from office (Amt). Form s_6aaf90 (GOLD: string at 0x62be50), frame mask 0x677c7. Page 1 shows text 0x167c, page 2 text 0x167f with the local player's title (grade + 0x253 for gender 0, grade + 0x27b otherwise). |  |
| Closed |  | final | The confirmation is gone (d2_DestroyForm) and the function returns sent. After an accept d2_DialogCloseRequested is still 2, so the two dialog loops below close as well; after a cancel the player is back in the target picker. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The confirmation dialog opens and addresses the local player by title. | `close_requested = 0`<br>`sent = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` `d2_SetForm` `d2_InitWindowBounds` `io_AppendText` | `d2_RunOfficeDismissalDialog.c:59` |
| 1 | Dialog loop | right-click |  | Dialog loop | The player dismisses the question with the right mouse button; nothing is sent. | `close_requested = 1` |  | `d2_RunOfficeDismissalDialog.c:75` |
| 2 | Dialog loop | press-accept |  | Dialog loop | The player confirms and tries to have the named person removed from office. Office action 1 goes to amt_HandleOfficeAction (request x0 = 1 on the local player's entity slot), which rolls for success (random value above 0.3). The player loses 8 health either way. The caller only learns that the player confirmed, and close code 3 closes the dialogs below this one too. | `sent = 1`<br>`close_requested = 3` | `amt_HandleOfficeAction` | `d2_RunOfficeDismissalDialog.c:78` |
| 3 | Dialog loop | press-cancel | `accept_code != 1` | Dialog loop | The player presses the decline button; nothing is sent. | `close_requested = 1` |  | `d2_RunOfficeDismissalDialog.c:85` |
| 4 | Dialog loop | frame | `close_requested != 0` | Closed | An answer was given (or the frame loop closed the level for a cutscene or round end), so the dialog window is removed. main_RunFrameLoop decrements d2_DialogCloseRequested by one. |  | `d2_DestroyForm` | `d2_RunOfficeDismissalDialog.c:88` |
| 5 | Dialog loop | frame |  | Dialog loop | No answer yet; the dialog stays on screen. |  |  | `d2_RunOfficeDismissalDialog.c:88` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunOfficeDismissalDialog(target) | The game calls the function and the screen or dialog opens. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `press-accept` | Accept button | The player confirms. The dismissal is executed at once. d2_DialogButtonAction equals the accept code. |
| `press-cancel` | Button action 1 | The player declines. d2_DialogButtonAction is 1. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop has finished: input was read and the screen drawn. The loop reports whether the dialog should stay open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `accept_code` | input | int | 2 | 0 = GOLD, 2 = GOLDTL, GOLDDETL | d2_DialogButtonAction value of the accept button. 2 in GOLDTL and GOLDDETL, 0 in GOLD. |
| `close_requested` | internal | int | 0 | 0 = keep open, 1 = close this dialog, 3 = close this dialog and the two frame-loop levels below it | d2_DialogCloseRequested: number of frame-loop levels still to close. main_RunFrameLoop pops one level per call and decrements it, so 3 also ends the two dialog loops under this one (the target picker opened by d2_RunHighOfficePrivilegeDialog and the level below it). |
| `sent` | output | bool | 0 |  | The office action request with x0 = 1 was executed. Also the return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunOfficeDismissalDialog` | C source | RELOC | GOLDTL `0x005aa860` | [`d2_RunOfficeDismissalDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunOfficeDismissalDialog.c) |

## Notes

- GOLD differs through the REBREW_GOLD macros in the same file: accept code 0, form name at 0x62be50, g_slot_table, d2_UpdateWindowSpriteBounds and amt_ExecuteOfficeAction instead of amt_HandleOfficeAction.
- A right click in the same frame as the accept button is overwritten by the accept value because the right click test runs first.
- The C file lists GOLD and GOLDDETL addresses only. functions.tsv lists the GOLDTL function as RELOC.
