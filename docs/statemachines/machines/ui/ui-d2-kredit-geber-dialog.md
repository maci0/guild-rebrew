# Kreditgeber dialog

Generated from [`data/ui/ui-d2-kredit-geber-dialog.json`](../../data/ui/ui-d2-kredit-geber-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal lender dialog of the Geldleihe (money lender). A dirty flag makes the loop rebuild the borrower list. The bottom button opens the Kreditfreigabe (credit release) dialog, a borrower row opens that borrower's loans and marks the list dirty again.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kredit-geber-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 | `first` |

Reviewed: a second reader compared every transition with the code.

![Kreditgeber dialog](../../svg/ui/ui-d2-kredit-geber-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "List dirty" as s1
    state "List shown" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s3: frame [close_requested]
    s1 --> s2: frame
    s2 --> s2: right-click
    s2 --> s2: click-freigabe
    s2 --> s1: click-row [rows ＞ 0]
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| List dirty | `first = 1` | normal | The borrower list is out of date and will be rebuilt on the next frame. The next frame clears window 2, collects borrowers, sorts them by name and appends one row per borrower (text 0x18df) or text 0x48d when there are none. |  |
| List shown | `first = 0` | normal | The lender sees one row per borrower with the number of loans and the sum lent. | [Kreditfreigabe dialog](ui-d2-kredit-freigabe-dialog.md) |
| Closed |  | final | The lender dialog is gone and the camera returns to normal play. d2_DestroyForm and d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | List dirty | The owner of a Geldleihe (money lender) opens the lender overview. | `rows = 0`<br>`opened = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_CreateWindowScrollbar` `d2_CreateButtonRow` | `d2_RunKreditGeberDialog.c:77` |
| 1 | List dirty | right-click |  | List dirty | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunKreditGeberDialog.c:102` |
| 2 | List dirty | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunKreditGeberDialog.c:101` |
| 3 | List dirty | frame |  | List shown | The list is rebuilt: all loans given by this building are grouped by borrower and sorted by name. Text 0x48d is shown when nobody owes money. | `rows = borrowers` | `he_GetActiveKrediteByLender` `gm_LookupEntityRecordById` `gm_SortEntitiesByName` `io_AppendText` | `d2_RunKreditGeberDialog.c:105` |
| 4 | List shown | right-click |  | List shown | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunKreditGeberDialog.c:102` |
| 5 | List shown | click-freigabe |  | List shown | The lender presses the bottom button to set interest and lending capital in the Kreditfreigabe dialog. | `opened = 1` | `d2_RunKreditFreigabeDialog` | `d2_RunKreditGeberDialog.c:158` |
| 6 | List shown | click-row | `rows > 0` | List dirty | The lender clicks a borrower to see that borrower's loans. Loans may change there, so the list is marked out of date. | `opened = 2` | `d2_RunBorrowerKrediteDialog` | `d2_RunKreditGeberDialog.c:163` |
| 7 | List shown | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunKreditGeberDialog.c:101` |
| 8 | List shown | frame |  | List shown | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunKreditGeberDialog.c:101` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKreditGeberDialog(building) | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `click-freigabe` | Bottom button pressed | d2_DialogButtonAction is 2 (0 in GOLD) and d2_CurrentElementId is the button row created with d2_KreditButtonText. |
| `click-row` | Borrower row pressed | d2_DialogButtonAction is 2 (0 in GOLD) and d2_CurrentElementId is one of the listed row items. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `borrowers` | input | int | 2 | 0..16 | Distinct borrowers found through he_GetActiveKrediteByLender. |
| `rows` | internal | int | 0 |  | Rows currently listed (count). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_RunKreditFreigabeDialog, 2 = d2_RunBorrowerKrediteDialog | Last sub dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKreditGeberDialog` | C source | RELOC | GOLDTL `0x005a4e00` | [`d2_RunKreditGeberDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunKreditGeberDialog.c) |

## Sub-machines

- [Kreditfreigabe dialog](ui-d2-kredit-freigabe-dialog.md): Modal credit release dialog of the Geldleihe (money lender). Two controls set the interest value (building field +0x65) and the capital kept in the building. Accept moves the difference between owner and building and writes the field, then closes.

## Notes

- GOLD accepts button action 0 instead of 2 (KREDIT_ACCEPT) and uses d2_DrawPanelFrame, d2_GetFormWindow and d2_CreateWindowScrollbar. Addresses: GOLD 0x0059bc20, GOLDDE 0x0059bad0, GOLDTL 0x005a4e00 and GOLDDETL 0x00589b10.
- The loop calls main_RunFrameLoop before the first rebuild, so the list appears after the first frame.
- In the dirty state the rebuild and the button test run in the same frame. A button press in that frame is tested against the fresh rows.
