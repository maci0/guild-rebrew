# Schwarzes Brett (notice board) dialog: take down a pamphlet

Generated from [`data/ui/ui-d2-schwarzes-brett-dialog.json`](../../data/ui/ui-d2-schwarzes-brett-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

The player reads the Schwarzes Brett (public notice board) and can take down pamphlets. It lists up to 4 running pamphlet campaigns (action kind 0x35, HE_PAMPHLET) with a button each. Pressing a button costs 2 action points: the action gets the current game time as its due time and is sent with cm_SendSetHE and state -1, which ends it. The list is rebuilt every 500 game ticks. A right click closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-schwarzes-brett-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Schwarzes Brett (notice board) dialog: take down a pamphlet](../../svg/ui/ui-d2-schwarzes-brett-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Board loop" as s1
    state "Waiting for command status" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: refresh-due
    s1 --> s1: right-click
    s1 --> s2: accept [picked ＜ rows_shown && action_exists && points_…]
    s1 --> s1: accept
    s2 --> s1: command-done [cmd_ok]
    s2 --> s1: command-done
    s1 --> s3: frame [close_requested]
    s1 --> s1: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Board loop |  | normal | The player sees up to four pamphlets, each with a button to take it down. Form misc\pamphlet_brett, header text 0x1912, frame mask 0x677c7. Each entry uses two windows: description text 0x1913 with variant 0x1916 + n, and button text 0x1914. Unused rows are hidden. |  |
| Waiting for command status |  | normal | The player takes down a pamphlet; the game waits for the server to confirm it. Frames with mask 0x677c7 until cm_GetCommandStatus is nonzero. |  |
| Closed |  | final | The notice board is removed and the camera and UI return to normal play. d2_DestroyForm and d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Board loop | The board opens and is filled on its first frame. The refresh time starts at the current tick, so the first loop pass rebuilds the list. | `rows_shown = 0`<br>`accepted = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` `d2_SetForm` `io_AppendText` | `0x005c114c` |
| 1 | Board loop | refresh-due |  | Board loop | The board is brought up to date, so pamphlets added or ended in the meantime appear or vanish. Clears the handle and id arrays, sets the next refresh to ticks + 500, fills rows (loop 0x5c11e5 to 0x5c12ca) and hides the rest (0x5c12fc to 0x5c1334). | `rows_shown = entries` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_LookupEntityRecordById` `io_AppendText` `d2_GetWindowListItem` `d2_SetSlotVisibility` | `0x005c1188` |
| 2 | Board loop | right-click |  | Board loop | The player dismisses the dialog with the right mouse button. Nothing is sent. | `close_requested = 1` |  | `0x005c1340` |
| 3 | Board loop | accept | `picked < rows_shown && action_exists && points_ok` | Waiting for command status | The player takes down a pamphlet and has the action points for it. Its due time is set to the current game time and state -1 is sent to the server, which ends the campaign. Row match at 0x5c136d, action lookup at 0x5c1390, blocker check at 0x5c13bd, game time copy to action+0x52, send at 0x5c13f5. |  | `he_StartHandlungSearch` `d2_CheckActionBlocker` `cm_SendSetHE` | `0x005c13c7` |
| 4 | Board loop | accept |  | Board loop | The pamphlet is gone in the meantime, so nothing happens, or the player lacks the 2 action points, in which case d2_CheckActionBlocker shows its message box (text 0x74). Nothing is sent and the board stays open. |  | `he_StartHandlungSearch` `d2_CheckActionBlocker` `d2_ShowModalMessageBox` | `0x005c139c` |
| 5 | Waiting for command status | command-done | `cmd_ok` | Board loop | The server accepted. Taking down the pamphlet costs the player 2 action points, and the board is refreshed at once. gm_ModifyHealth(local entity, -2) at 0x5c1449. The refresh time is set to the current tick, so the list is rebuilt on the next pass. | `accepted++` | `cm_GetCommandStatus` `gm_ModifyHealth` | `0x005c142c` |
| 6 | Waiting for command status | command-done |  | Board loop | The server refused. The board is refreshed and nothing is charged. |  |  | `0x005c142c` |
| 7 | Board loop | frame | `close_requested` | Closed | The close request takes effect: the form is removed and the caller continues. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005c146f` |
| 8 | Board loop | frame |  | Board loop | Nothing was decided in this frame, so the dialog stays open. |  |  | `0x005c1465` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSchwarzesBrettDialog() | The player reads the Schwarzes Brett (public notice board). |
| `refresh-due` | Refresh time reached | The stored tick value is not above gm_GameTicks. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `accept` | Button of a row pressed | The player presses the button of one pamphlet. d2_DialogButtonAction and the current element id are not -1 and the id matches a stored row handle. |
| `command-done` | cm_GetCommandStatus is nonzero or the command id is -1 | The server answered the request to end the pamphlet campaign. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entries` | input | int | 2 | 0..4 | Number of pamphlet actions (kind 0x35) with state >= 0 whose character record exists, capped at 4. |
| `picked` | input | int | 0 | 0..3 | Row of the pressed button. |
| `action_exists` | input | bool | 1 |  | he_StartHandlungSearch(1, 1, id) still finds the action. |
| `points_ok` | input | bool | 1 |  | d2_CheckActionBlocker(local slot, 2) is nonzero. |
| `cmd_ok` | input | bool | 1 |  | cm_GetCommandStatus returns 1 after the wait. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `rows_shown` | output | int | 0 |  | Rows visible after the last rebuild. |
| `accepted` | output | int | 0 |  | Number of pamphlets taken down (2 action points each). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSchwarzesBrettDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005c1110` | [`d2_RunSchwarzesBrettDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSchwarzesBrettDialog.c) |

## Notes

- SIZE_MISMATCH in GOLDDETL and GOLDTL, no GOLD row. All transitions were read from the GOLDTL listing and decompile of 0x005c1110 (890 bytes).
- The row loop stops after 4 stored rows (byte offset 0x10 at 0x5c11e5). When 4 rows were filled the hide pass is skipped (0x5c12d7).
- A right click is tested first and skips the button handling of that frame.
