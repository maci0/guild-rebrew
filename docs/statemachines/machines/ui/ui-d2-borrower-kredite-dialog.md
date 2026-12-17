# Borrower loan list dialog

Generated from [`data/ui/ui-d2-borrower-kredite-dialog.json`](../../data/ui/ui-d2-borrower-kredite-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Read-only list of the active Kredite (loans) of one borrower at the Geldleihe (money lender). The rows are built once in the first frame; a right click closes the dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-borrower-kredite-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Borrower loan list dialog](../../svg/ui/ui-d2-borrower-kredite-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Rows pending" as s1
    state "Rows shown" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: frame
    s2 --> s3: right-click
    s1 --> s3: right-click
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Rows pending |  | normal | The refresh flag (esi) starts at 1. Form locations\geldleihe\geldleihe_kreditaufnehmen is loaded. |  |
| Rows shown |  | normal | Refresh flag is 0. Each row shows texts 0x18e0, 0x18e1 and 0x18e2 of one loan. |  |
| Closed |  | final | d2_DestroyForm, then d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Rows pending | The game calls the function, which starts this dialog. |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` | `0x005a4993` |
| 1 | Rows pending | frame |  | Rows shown | The first frame fills the list with the borrower's running loans. | `rows = loans` | `d2_CloseWindow` `d2_DestroyElement` `he_GetActiveKrediteByBorrower` `d2_AddElementToWindow` `d2_CreateChildWindow` | `0x005a4a19` |
| 2 | Rows shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005a4b65` |
| 3 | Rows pending | right-click |  | Closed | The player right clicks during the first frame. The rows are still built in that frame, then the close request ends the loop at the next frame. | `rows = loans` | `he_GetActiveKrediteByBorrower` `d2_AddElementToWindow` `d2_CreateChildWindow` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005a4b65` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunBorrowerKrediteDialog(owner, id) | The game calls this function. |
| `frame` | First loop frame | One more pass of the frame loop without player input. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `loans` | input | int | 2 | 0..9 | he_GetActiveKrediteByBorrower result, at most 9 rows. |
| `rows` | output | int | 0 |  | Child windows created, one per loan. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBorrowerKrediteDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005a4960` | [`d2_RunBorrowerKrediteDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBorrowerKrediteDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Status NEAR_MATCHING in GoldTL and GoldDETL. The transitions were read from GoldTL 0x005a4960 and agree with the C body.
- Nothing sets the refresh flag again after the first frame, so the list is never rebuilt while the dialog is open.
- If the first main_RunFrameLoop call already returns 0 (0x005a4a12), the form is destroyed without any row being built; the machine does not model that exit.
