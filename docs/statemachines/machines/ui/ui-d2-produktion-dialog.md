# Produktion dialog

Generated from [`data/ui/ui-d2-produktion-dialog.json`](../../data/ui/ui-d2-produktion-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal workshop production dialog (form Handel\Handel_PRODUKTION) that assigns workers to type 4 production actions, one per ware row. Its state is the worker selection: with no worker selected a row button selects the idle workers already producing that ware, with workers selected a row button runs the order checks and assigns them. A right click first clears the selection and closes only when nothing is selected and the tutorial allows it. The scroll page is restored from building+0x59 on the first frame and saved there on close.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-produktion-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 21 | `worker table 0x7e30d0, selected field +0x10` |

Reviewed: a second reader compared every transition with the code.

![Produktion dialog](../../svg/ui/ui-d2-produktion-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Owner check" as s1
    state "Room lookups" as s2
    state "Open, no worker selected" as s3
    state "Open, workers selected" as s4
    state "Order checks" as s5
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
    s4 --> s5: press-ware [rows ＞ 0]
    s5 --> s3: order-assigned
    s5 --> s4: order-refused
    s4 --> s3: right-click
    s3 --> s3: right-click [tutorial_can_close]
    s3 --> s3: right-click
    s3 --> s3: new-ware [rows ＜ 16]
    s4 --> s4: new-ware [rows ＜ 16]
    s3 --> s6: frame [close_requested]
    s3 --> s2: frame [first_frame]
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
| Open, no worker selected |  | normal | The dialog is on screen and no worker is picked. Clicking a ware picks the workers on it. Frame mask 0x677c7. Each frame recomputes per row the producible amount from the four ingredient stocks and the current stock, then redraws rows and worker grids. |  |
| Open, workers selected |  | normal | One or more workers are picked. The next ware the player clicks becomes their job. |  |
| Order checks |  | normal | The production order of the player is being checked. Runs inside the press-ware handler of one frame. | [Produktion dialog order checks](ui-d2-produktion-dialog-order.md) |
| Closed |  | final | The screen is gone and control returns to the caller. d2_DestroyForm, d2_RestoreHudAfterDialog, d2_DispatchTutorialInput(0x1f, 0, 1, 0). Returns 0. |  |
| Aborted |  | final | The dialog broke off in the middle of a frame because the building is no longer complete. Returns 0 from inside the loop. The form is not destroyed on this path. |  |
| Rejected |  | final | The dialog never appeared because a precondition failed. Owner blocked. No form was loaded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Owner check | The player opens the production dialog of a workshop to tell workers what to make. | `rows = 0`<br>`first_frame = 1`<br>`close_requested = 0`<br>`page_saved = 0`<br>`orders = 0` | `d2_CheckOwnerBlocked` | `0x005944ea` |
| 1 | Owner check | automatic | `owner_blocked` | Rejected | The owner may not act right now, so the dialog does not open. |  |  | `0x005944f4` |
| 2 | Owner check | automatic |  | Room lookups | The dialog appears with the player bar, the list of producible wares and its scrollbar. The tutorial is told that dialog 0x1f opened. d2_InitPlayerBar mode is 2 for building category 0x1e, else 0. Header text 0xb7. The panel frame id depends on the category: 0x72f for 0x13, 4, 0x10. 0x70f for 8, 0xe. 0x713 for 6. 0x717 for 0x16, 0xd, 0xc, 0xb. 0x70b otherwise. |  | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_CenterDialogWindows` `d2_InitPlayerBar` `d2_SetForm` `io_AppendText` `d2_ResetBuildingUiSlots` `d2_DrawPanelFrame` `d2_CreateWindowScrollbar` `d2_SetOverlayAnimation` | `0x0059450d` |
| 3 | Room lookups | automatic | `!rooms_ok` | Aborted | The building lost its workshop or store room, for example because it was destroyed. The function gives up at once. Exits at 0x0059467b or 0x0059469b. |  |  | `0x0059467b` |
| 4 | Room lookups | automatic |  | Open, no worker selected | The building still has its rooms, so the frame goes on to handle input. |  |  | `0x005946a1` |
| 5 | Open, no worker selected | select-worker |  | Open, workers selected | The player picked a worker portrait. From now on a ware click means a production order. |  |  | `0x005946d6` |
| 6 | Open, no worker selected | press-ware | `rows > 0 && workers_on_ware` | Open, workers selected | With nobody picked, clicking a ware picks every worker who already produces it, a shortcut to move a whole team. Sets byte +0x188 of each matching entity record to 1. Workers with slot flag 0x800 are skipped (0x0059475a). |  |  | `0x00594779` |
| 7 | Open, no worker selected | press-ware |  | Open, no worker selected | The player clicked a ware nobody produces. Nothing is picked. |  |  | `0x00594721` |
| 8 | Open, workers selected | press-ware | `rows > 0` | Order checks | The player orders the picked workers to produce this ware. The order is checked before it is accepted. |  | `gm_eval_SlotVoll` | `0x005947c0` |
| 9 | Order checks | order-assigned |  | Open, no worker selected | The order went through. The workers start on the ware and the selection is cleared. Every selected worker is assigned and deselected. | `orders++` | `he_AssignActionSlot` | `0x005949e8` |
| 10 | Order checks | order-refused |  | Open, workers selected | The order was refused (store full or ingredients missing). The workers stay picked so the player can choose another ware. |  | `d2_ShowModalMessageBox` | `0x005947de` |
| 11 | Open, workers selected | right-click |  | Open, no worker selected | The first right click only drops the worker selection. The dialog stays open. Clears byte +0x188 of every listed worker (loop 0x00594a75 to 0x00594a95). |  |  | `0x00594a79` |
| 12 | Open, no worker selected | right-click | `tutorial_can_close` | Open, no worker selected | With nobody picked, the right click closes the dialog and ends the camera and UI mode. | `close_requested = 1` | `d2_CanCloseWindowDuringTutorial` `d3_EndCameraAndUiMode` | `0x00594aa3` |
| 13 | Open, no worker selected | right-click |  | Open, no worker selected | The tutorial wants the player to finish a step first, so the right click does not close the dialog. |  | `d2_CanCloseWindowDuringTutorial` | `0x00594aa1` |
| 14 | Open, no worker selected | new-ware | `rows < 16` | Open, no worker selected | A ware the workshop can make shows up for the first time and gets its own row. | `rows++` |  | `0x00594b06` |
| 15 | Open, workers selected | new-ware | `rows < 16` | Open, workers selected | A ware the workshop can make shows up for the first time and gets its own row. | `rows++` |  | `0x00594b06` |
| 16 | Open, no worker selected | frame | `close_requested` | Closed | The player closed the dialog. The list position is remembered in the building for next time. building+0x59 = (window scroll + window offset) / row step. | `page_saved = 1` | `d2_SetForm` `d2_DestroyForm` `d2_RestoreHudAfterDialog` `d2_DispatchTutorialInput` | `0x00594dad` |
| 17 | Open, no worker selected | frame | `first_frame` | Room lookups | On the first frame the ware list jumps back to where the player left it last time. Window offset = row step * saved page, once, before the first main_RunFrameLoop call. | `scroll_page = saved_page`<br>`first_frame = 0` |  | `0x00594d37` |
| 18 | Open, no worker selected | frame |  | Room lookups | The dialog stays open and the next frame starts with the room check. |  |  | `0x00594d79` |
| 19 | Open, workers selected | frame | `!rooms_ok` | Room lookups | The dialog stays open, but the building is about to fail its room check. | `first_frame = 0` |  | `0x00594d79` |
| 20 | Open, workers selected | frame |  | Open, workers selected | The dialog stays open with the workers still picked. | `first_frame = 0` |  | `0x00594d79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunProduktionDialog(building) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `select-worker` | A worker gets selected | Set outside this function. The loop only reads the selected field of the worker table. |
| `press-ware` | Ware row button pressed | d2_DialogButtonAction is not -1, he_ActivePromptActorId equals the form id and d2_CurrentElementId equals field +0x34 of a row. |
| `order-assigned` | Order sub machine ends in assigned | The order checks passed and the picked workers now produce the ware. |
| `order-refused` | Order sub machine ends in refused | The order checks failed and the player was told why. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's usual way to back out of a dialog. |
| `new-ware` | Query finds a ware not yet listed | gm_QueryEntities(room+0x14, 1, 5) returns an item with quantity above 1 whose type is not in the row list. |
| `frame` | main_RunFrameLoop returns | One frame of the modal loop has been drawn and its input collected. Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) is nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `rooms_ok` | input | bool | 1 |  | Both gm_QueryEntities lookups on building+0x5d succeed each frame: (2, 6, 0, 0xff) and (2, 6, 0, 0x2a). |
| `workers_on_ware` | input | bool | 1 |  | At least one listed worker has an assigned action of type 4 in this building for the row's ware and does not have bit 0x800 in slot field +0x1c8. |
| `tutorial_can_close` | input | bool | 1 |  | d2_CanCloseWindowDuringTutorial() == 1. |
| `saved_page` | input | int | 0 | 0..15 | Signed byte building+0x59, the scroll page stored at the last close. |
| `rows` | internal | int | 0 | 0..16 | Number of ware rows in the row table at 0x779160 (0x58 bytes each). |
| `first_frame` | internal | bool | 1 |  | Local flag at esp+0x2c. The scroll offset is restored once. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `scroll_page` | output | int | 0 |  | Window scroll offset divided by the row step (window fields 0x1016198 and 0x10161b4). |
| `page_saved` | output | bool | 0 |  | building+0x59 was written on close. |
| `orders` | output | int | 0 |  | Number of completed worker assignments. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunProduktionDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005944d0` | [`d2_RunProduktionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunProduktionDialog.c) |

## Sub-machines

- [Produktion dialog order checks](ui-d2-produktion-dialog-order.md): Decision chain run when a ware row button is pressed while workers are selected in the Produktion dialog. It checks storage room and the four ingredients, looks for a running type 4 action for the ware, otherwise asks the tutorial and sends a new production request and waits for its result, then assigns the selected workers.

## Notes

- GOLDTL and GOLDDETL are SIZE_MISMATCH. Transitions were read from the GOLDTL listing 0x005944d0 to 0x00594dd6. Every compare, branch and call of the listing was checked against the C body and agrees with it.
- The per row stock arithmetic at 0x00594b3b to 0x00594c82 (minimum over four ingredients, times the batch size at ware prototype +0x36) was checked only at the level of its calls and branches. It does not change dialog state.
- The selection test reads the worker table field +0x10, the selection writes go to byte +0x188 of the entity record (0x7f4e28 + slot * 0x21c). The model treats both as one selection state.
- A missing room exits with return 0 and skips d2_DestroyForm, d2_RestoreHudAfterDialog and the closing d2_DispatchTutorialInput.
- The source comment calls this the town trade dialog. The form name and the type 4 action requests show it is the workshop production dialog.
- GOLDDETL 0x00579f90 (2311 bytes) has the same instruction sequence as GOLDTL 0x005944d0. Only absolute addresses differ (the three message texts, window fields, globals), so the machine holds for both editions.
