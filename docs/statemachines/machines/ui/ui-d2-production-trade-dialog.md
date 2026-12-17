# Production trade dialog

Generated from [`data/ui/ui-d2-production-trade-dialog.json`](../../data/ui/ui-d2-production-trade-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog (form Handel\Handel_PRODUKTION) that assigns workers of a building to type 3 actions, one per ware row. Its state is the worker selection: with no worker selected a row button selects the workers already on that ware, with workers selected a row button assigns them to that ware. A right click first clears the selection and only closes the dialog when nothing is selected.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-production-trade-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 19 | `worker table 0x7e30d0, selected field +0x10` |

Reviewed: a second reader compared every transition with the code.

![Production trade dialog](../../svg/ui/ui-d2-production-trade-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Owner check" as s1
    state "Room lookups" as s2
    state "Open, no worker selected" as s3
    state "Open, workers selected" as s4
    state "Waiting for the request result" as s5
    state "Closed" as s6
    state "Aborted" as s7
    state "Rejected" as s8
    [*] --> s0
    s0 --> s1: enter
    s1 --> s8: [owner_blocked]
    s1 --> s2
    s2 --> s7: [!rooms_ok]
    s2 --> s3
    s3 --> s4: select-worker
    s3 --> s4: press-ware [rows ＞ 0 && workers_on_ware]
    s3 --> s3: press-ware
    s4 --> s3: press-ware [rows ＞ 0 && action_exists]
    s4 --> s5: press-ware [rows ＞ 0]
    s5 --> s3: command-done
    s4 --> s3: right-click
    s3 --> s3: right-click
    s3 --> s3: new-ware [rows ＜ 16]
    s4 --> s4: new-ware [rows ＜ 16]
    s3 --> s6: frame [close_requested]
    s3 --> s2: frame
    s4 --> s2: frame [!rooms_ok]
    s4 --> s4: frame
    s6 --> [*]
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| Owner check |  | choice | A building whose owner is blocked from acting cannot be managed, so the dialog may refuse to open. |  |
| Room lookups |  | choice | The dialog makes sure the building still has the rooms it works with. Repeated at the top of every frame. |  |
| Open, no worker selected |  | normal | The dialog is on screen and no worker is picked. Clicking a ware picks the workers on it. Frame mask 0x677c7. Each frame refreshes stock and capacity per row, the row count label, the stock rows and the worker grids. |  |
| Open, workers selected |  | normal | One or more workers are picked. The next ware the player clicks becomes their job. |  |
| Waiting for the request result |  | normal | The game has been asked to create the job. The dialog idles until the answer arrives. Inner loop main_RunFrameLoop(0, 0x20007) until cm_GetCommandStatus is nonzero, then cm_GetCommandResult gives the action record. |  |
| Closed |  | final | The dialog is gone and the normal HUD is back. Returns 0. |  |
| Aborted |  | final | The dialog broke off in the middle of a frame because the building is no longer complete. Returns 0 from inside the loop. The form is not destroyed on this path. |  |
| Rejected |  | final | The dialog never appeared because a precondition failed. Owner blocked. No form was loaded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Owner check | The player opens the dialog that puts workers of a building on trade jobs, one job per ware. | `rows = 0`<br>`close_requested = 0`<br>`request_sent = 0`<br>`assigned = 0`<br>`form_destroyed = 0` | `d2_CheckOwnerBlocked` | `0x0059ba52` |
| 1 | Owner check | automatic | `owner_blocked` | Rejected | The owner may not act right now, so the dialog does not open. |  |  | `0x0059ba5c` |
| 2 | Owner check | automatic |  | Room lookups | The dialog appears with the player bar, the ware list and its scrollbar. Header text 0xca, panel frame 0x70b to 0x742, scrollbar at 0x270, 0x15e. |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_InitPlayerBar` `d2_SetForm` `io_AppendText` `d2_ResetBuildingUiSlots` `d2_DrawPanelFrame` `d2_CreateWindowScrollbar` | `0x0059ba6b` |
| 3 | Room lookups | automatic | `!rooms_ok` | Aborted | The building lost one of the rooms the dialog needs, for example because it was destroyed. The function gives up at once. Exits at 0x0059bb5f, 0x0059bb7f or 0x0059bb9e. |  |  | `0x0059bb5f` |
| 4 | Room lookups | automatic |  | Open, no worker selected | The building still has its rooms, so the frame goes on to handle input. |  |  | `0x0059bba4` |
| 5 | Open, no worker selected | select-worker |  | Open, workers selected | The player picked a worker portrait. From now on a ware click means an order. |  |  | `0x0059bbdf` |
| 6 | Open, no worker selected | press-ware | `rows > 0 && workers_on_ware` | Open, workers selected | With nobody picked, clicking a ware picks every worker who already works on it, a shortcut to move a whole team. Sets byte +0x188 of each matching entity record to 1. |  |  | `0x0059bc70` |
| 7 | Open, no worker selected | press-ware |  | Open, no worker selected | The player clicked a ware nobody works on. Nothing is picked. |  |  | `0x0059bc1f` |
| 8 | Open, workers selected | press-ware | `rows > 0 && action_exists` | Open, no worker selected | A job for this ware already runs, so the picked workers join it. A worker voice acknowledges the order. Every selected worker is assigned to the found action and deselected. Field +0x70 of the action is set to 1 if it was 0. | `assigned++` | `d3snd_PlayWorkerOrderVoice` `he_StartHandlungSearch` `he_fn_Handlung` `he_AssignActionSlot` | `0x0059bcbd` |
| 9 | Open, workers selected | press-ware | `rows > 0` | Waiting for the request result | No job for this ware runs yet, so the game is asked to create one before the workers can join it. Request: type byte 3, owner entity id, building id, game time, byte +0x36 = 1, ware id at +0x58, building id at +0x64, ids of the 0xfe and 0x2a objects at +0x68 and +0x6c. | `request_sent = 1` | `d3snd_PlayWorkerOrderVoice` `he_StartHandlungSearch` `cm_SendCopyEntityData` `cm_GetCommandStatus` | `0x0059bd74` |
| 10 | Waiting for the request result | command-done |  | Open, no worker selected | The new job exists. The picked workers join it and the selection is cleared. | `assigned++` | `cm_GetCommandResult` `he_AssignActionSlot` | `0x0059bda1` |
| 11 | Open, workers selected | right-click |  | Open, no worker selected | The first right click only drops the worker selection. The dialog stays open. Clears byte +0x188 of every listed worker. |  |  | `0x0059be67` |
| 12 | Open, no worker selected | right-click |  | Open, no worker selected | With nobody picked, the right click closes the dialog and ends the camera and UI mode. | `close_requested = 1` | `d3_EndCameraAndUiMode` | `0x0059be72` |
| 13 | Open, no worker selected | new-ware | `rows < 16` | Open, no worker selected | A ware the building can deal in shows up for the first time and gets its own row. | `rows++` |  | `0x0059beee` |
| 14 | Open, workers selected | new-ware | `rows < 16` | Open, workers selected | A ware the building can deal in shows up for the first time and gets its own row. | `rows++` |  | `0x0059beee` |
| 15 | Open, no worker selected | frame | `close_requested` | Closed | The player closed the dialog. The form is removed and the HUD restored. | `form_destroyed = 1` | `d2_DestroyForm` `d2_RestoreHudAfterDialog` | `0x0059bfd4` |
| 16 | Open, no worker selected | frame |  | Room lookups | The dialog stays open and the next frame starts with the room check. |  |  | `0x0059bfd6` |
| 17 | Open, workers selected | frame | `!rooms_ok` | Room lookups | The dialog stays open, but the building is about to fail its room check. |  |  | `0x0059bfd6` |
| 18 | Open, workers selected | frame |  | Open, workers selected | The dialog stays open with the workers still picked. |  |  | `0x0059bfd6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunProductionTradeDialog(building) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `select-worker` | A worker gets selected | Set outside this function. The loop only reads the selected field of the worker table, which the per frame grid refresh keeps in step with the entity records. |
| `press-ware` | Ware row button pressed | d2_DialogButtonAction is not -1, he_ActivePromptActorId equals the form id and d2_CurrentElementId equals field +0x34 of a row. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's usual way to back out of a dialog. |
| `new-ware` | Query finds a ware not yet listed | gm_QueryEntities(room+0x14, 1, 4, 0x17) returns an item with quantity above 1 whose type is not in the row list. |
| `command-done` | cm_GetCommandStatus returns nonzero | The game answers the request that was sent, so its result can be read. |
| `frame` | main_RunFrameLoop returns | One frame of the modal loop has been drawn and its input collected. Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) is nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `rooms_ok` | input | bool | 1 |  | All three gm_QueryEntities lookups on building+0x5d succeed each frame: (2, 6, 0, 0xff), (1, 0, 0xfe) and (2, 6, 0, 0x2a). |
| `workers_on_ware` | input | bool | 1 |  | At least one listed worker has an assigned action of type 3 in this building whose ware id (+0xac) equals the row's ware. |
| `action_exists` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, 3, 3, building id) finds a type 3 action for the row's ware. |
| `rows` | internal | int | 0 | 0..16 | panel_count, the number of ware rows in d2_ProductionPanels (0x58 bytes each). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `request_sent` | output | bool | 0 |  | A type 3 request was sent with cm_SendCopyEntityData. |
| `assigned` | output | int | 0 |  | Number of assignments made through he_AssignActionSlot rounds. |
| `form_destroyed` | output | bool | 0 |  | d2_DestroyForm and d2_RestoreHudAfterDialog ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunProductionTradeDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0059ba40` | [`d2_RunProductionTradeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunProductionTradeDialog.c) |

## Notes

- GOLDTL and GOLDDETL are SIZE_MISMATCH. All transitions were read from the GOLDTL listing 0x0059ba40 to 0x0059bff5. The control flow of the C body agrees with it.
- The whole listing was read. No part is unverified.
- The selection test reads the worker table field +0x10, the selection writes go to byte +0x188 of the entity record (0x7f4e28 + slot * 0x21c). The model treats both as one selection state.
- The row limit is the address compare against 0x7796e0 at 0x0059bedd, which is 16 rows of 0x58 bytes from 0x779160.
- The press-ware handler loops over all rows, so it acts once per row whose button id matches. In the wait-command path the result of cm_GetCommandResult is used without a null check (0x0059bdf4).
- GOLDDETL 0x00580ce0 (1462 bytes) has the same instruction sequence as GOLDTL 0x0059ba40. Only absolute addresses differ (form name string, entity table, window margins, globals), so the machine holds for both editions.
