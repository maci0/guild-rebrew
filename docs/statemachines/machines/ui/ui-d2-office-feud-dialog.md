# Office feud dialog

Generated from [`data/ui/ui-d2-office-feud-dialog.json`](../../data/ui/ui-d2-office-feud-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal confirmation for winning the favour of an office group (Amt). The function name says feud, but the action it sends raises the relation between the player and the holders of the group. Accept sends office action 4 with the argument and closes with code 2. Cancel or a right click closes with code 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-office-feud-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Office feud dialog](../../svg/ui/ui-d2-office-feud-dialog.svg)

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
| Dialog loop |  | normal | The player sees a yes or no confirmation before trying to win over all holders of an office group (Amt). Form s_6aaf90 (GOLD: string at 0x62be50), frame mask 0x677c7. Page 1 shows text 0x1674, page 2 text 0x1677 with the local player's title (grade + 0x253 for gender 0, grade + 0x27b otherwise). |  |
| Closed |  | final | The confirmation is gone (d2_DestroyForm). After an accept d2_DialogCloseRequested is still 1, so the chamber menu (d2_RunAmtChamberMenu) that opened it closes on its next frame; after a cancel the player is back in that menu. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The confirmation dialog opens and addresses the local player by title. | `close_requested = 0`<br>`sent = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` `d2_SetForm` `d2_InitWindowBounds` `io_AppendText` | `d2_RunOfficeFeudDialog.c:53` |
| 1 | Dialog loop | right-click |  | Dialog loop | The player dismisses the question with the right mouse button; nothing is sent. | `close_requested = 1` |  | `d2_RunOfficeFeudDialog.c:69` |
| 2 | Dialog loop | press-accept |  | Dialog loop | The player confirms and tries to win the favour of the chosen office group. Office action 4 is sent with the caller's argument, the same code as in the discord dialog (request x0 = 4 on the local player's entity slot). For this guild master amt_HandleOfficeAction rolls for success (random value above 0.3) and then raises the relation to the holders. The player loses 8 health either way. Close code 2 also closes the chamber menu. | `sent = 1`<br>`close_requested = 2` | `amt_HandleOfficeAction` | `d2_RunOfficeFeudDialog.c:72` |
| 3 | Dialog loop | press-cancel | `accept_code != 1` | Dialog loop | The player presses the decline button; nothing is sent. | `close_requested = 1` |  | `d2_RunOfficeFeudDialog.c:78` |
| 4 | Dialog loop | frame | `close_requested != 0` | Closed | An answer was given (or the frame loop closed the level for a cutscene or round end), so the dialog window is removed. main_RunFrameLoop decrements d2_DialogCloseRequested by one. |  | `d2_DestroyForm` | `d2_RunOfficeFeudDialog.c:81` |
| 5 | Dialog loop | frame |  | Dialog loop | No answer yet; the dialog stays on screen. |  |  | `d2_RunOfficeFeudDialog.c:81` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunOfficeFeudDialog(a1) | The game calls the function and the screen or dialog opens. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `press-accept` | Accept button | The player confirms. The office action is executed at once on the local player's dynasty record. d2_DialogButtonAction equals the accept code. |
| `press-cancel` | Button action 1 | The player declines. d2_DialogButtonAction is 1. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop has finished: input was read and the screen drawn. The loop reports whether the dialog should stay open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `accept_code` | input | int | 2 | 0 = GOLD, 2 = GOLDTL, GOLDDETL | d2_DialogButtonAction value of the accept button. 2 in GOLDTL and GOLDDETL, 0 in GOLD. |
| `close_requested` | internal | int | 0 | 0 = keep open, 1 = close this dialog, 2 = close this dialog and d2_RunAmtChamberMenu below it | d2_DialogCloseRequested: number of frame-loop levels still to close. main_RunFrameLoop pops one level per call and decrements it, so 2 also ends the chamber menu that opened this dialog. |
| `sent` | output | bool | 0 |  | The office action request with x0 = 4 was executed.  |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunOfficeFeudDialog` | C source | RELOC | GOLDTL `0x005aaae0` | [`d2_RunOfficeFeudDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunOfficeFeudDialog.c) |

## Notes

- GOLD differs through the REBREW_GOLD macros in the same file: accept code 0, form name at 0x62be50, g_slot_table, d2_UpdateWindowSpriteBounds and amt_ExecuteOfficeAction instead of amt_HandleOfficeAction.
- A right click in the same frame as the accept button is overwritten by the accept value because the right click test runs first.
- The C file lists GOLD and GOLDDETL addresses only. functions.tsv lists the GOLDTL function as RELOC.
- Only the guild master of grade 0x20 reaches this dialog. For that grade amt_HandleOfficeAction raises relations, see machine amt-zunft-office-action. The name feud is misleading.
