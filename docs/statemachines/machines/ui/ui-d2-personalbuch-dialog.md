# Personalbuch dialog

Generated from [`data/ui/ui-d2-personalbuch-dialog.json`](../../data/ui/ui-d2-personalbuch-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Book dialog Personalbuch (staff book) of a workshop. It shows a manager gauge and up to twelve worker rows on book pages and refreshes them every frame from the building's object slots. The action button in window 2 depends on what was clicked last: hire a manager, fire the manager, or dismiss a worker. A bonus button pays all workers. Right click closes the book.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-personalbuch-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 58 | `window 2 action button (stack handles at esp+0x20, esp+0x38, esp+0x44) and sel` |

Reviewed: a second reader compared every transition with the code.

![Personalbuch dialog](../../svg/ui/ui-d2-personalbuch-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "No action offered" as s1
    state "Hire manager offered" as s2
    state "Fire manager offered" as s3
    state "Worker selected" as s4
    state "Closed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: enter
    any_state --> s5: frame [close_requested]
    s1 --> s1: right-click
    s1 --> s1: key-right
    s1 --> s1: key-left
    s1 --> s1: click-bonus [!page_turning && workers ＞ 0 && bonus_amount ＞ …]
    s1 --> s1: click-bonus
    s1 --> s1: frame
    s1 --> s2: click-manager-row [!page_turning && !manager_shown && manager_row_…]
    s1 --> s3: click-manager-row [!page_turning && manager_row_state == 1]
    s1 --> s1: click-manager-row [!page_turning]
    s1 --> s1: click-manager-row
    s1 --> s4: click-worker-row [row_occupied]
    s1 --> s1: click-worker-row
    s2 --> s2: right-click
    s2 --> s2: key-right
    s2 --> s2: key-left
    s2 --> s2: click-bonus [!page_turning && workers ＞ 0 && bonus_amount ＞ …]
    s2 --> s2: click-bonus
    s2 --> s2: frame
    s2 --> s2: click-manager-row [!page_turning && !manager_shown && manager_row_…]
    s2 --> s3: click-manager-row [!page_turning && manager_row_state == 1]
    s2 --> s1: click-manager-row [!page_turning]
    s2 --> s2: click-manager-row
    s2 --> s4: click-worker-row [row_occupied]
    s2 --> s1: click-worker-row
    s3 --> s3: right-click
    s3 --> s3: key-right
    s3 --> s3: key-left
    s3 --> s3: click-bonus [!page_turning && workers ＞ 0 && bonus_amount ＞ …]
    s3 --> s3: click-bonus
    s3 --> s3: frame
    s3 --> s2: click-manager-row [!page_turning && !manager_shown && manager_row_…]
    s3 --> s3: click-manager-row [!page_turning && manager_row_state == 1]
    s3 --> s1: click-manager-row [!page_turning]
    s3 --> s3: click-manager-row
    s3 --> s4: click-worker-row [row_occupied]
    s3 --> s1: click-worker-row
    s4 --> s4: right-click
    s4 --> s4: key-right
    s4 --> s4: key-left
    s4 --> s4: click-bonus [!page_turning && workers ＞ 0 && bonus_amount ＞ …]
    s4 --> s4: click-bonus
    s4 --> s2: click-manager-row [!page_turning && !manager_shown && manager_row_…]
    s4 --> s3: click-manager-row [!page_turning && manager_row_state == 1]
    s4 --> s1: click-manager-row [!page_turning]
    s4 --> s4: click-manager-row
    s4 --> s4: click-worker-row [row_occupied]
    s4 --> s1: click-worker-row
    s2 --> s2: click-hire [!page_turning && !owner_exists && !hire_pending]
    s2 --> s2: click-hire
    s3 --> s1: click-fire [manager_shown && confirm]
    s3 --> s3: click-fire
    s4 --> s1: click-dismiss [confirm]
    s4 --> s4: click-dismiss
    s4 --> s1: frame [!row_occupied]
    s4 --> s1: frame [manager_left]
    s4 --> s4: frame
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The staff book is not open. |  |
| No action offered |  | normal | The book is open and nothing is offered: the action area (window 2 on pages 1 to 3) is empty until the player clicks a manager or worker place. | [Personalbuch worker row state](ui-d2-personalbuch-dialog-row-state.md) |
| Hire manager offered |  | normal | The building has no manager and the book offers to hire one, showing the wage and profession (text 0x1a22). |  |
| Fire manager offered |  | normal | The book offers to fire the employed manager by name (text 0x1a21). |  |
| Worker selected |  | normal | A worker is selected and the book offers to dismiss that worker by name (text 0x413f). |  |
| Closed |  | final | The staff book is closed. Radio group cleared, book closed with d3_CloseBookPagerDialog, tail jump to d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | No action offered | The player opens the staff book of a workshop. Builds up to 12 worker rows (prototype bytes +0x231 plus +0x232), four per page on pages 2 to 4 of the book, and the manager gauge on page 1. | `close_requested = 0`<br>`bonus_paid = 0`<br>`hire_sent = 0`<br>`fire_sent = 0`<br>`worker_removed = 0` | `d2_OpenJournalBook` `d2_UpdatePagedPanel` `gm_FormatEntityTitleAndName` `gm_FindBuildingOwner` `d2_AddElementToWindow` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_ShowTxt` `d2_CreateGauge` `d2_InitWorkerOverlaySlots` `d2_SetOverlayAnimation` | `0x005b88b0` |
| 1 | any state | frame | `close_requested` | Closed | The book closes and the camera and UI return to the normal building view. |  | `d2_ClearRadioGroup` `d3_CloseBookPagerDialog` `d3_EndCameraAndUiMode` | `0x005b9948` |
| 2 | No action offered | right-click |  | No action offered | The player closes the staff book with the right mouse button; nothing is sent. | `close_requested = 1` |  | `0x005b8d50` |
| 3 | No action offered | key-right |  | No action offered | The player leafs forward through the book with the right arrow key. |  | `d2_TurnBookPagesForward` | `0x005b8d85` |
| 4 | No action offered | key-left |  | No action offered | The player leafs back through the book with the left arrow key. |  | `d2_TurnBookPagesBack` | `0x005b8d97` |
| 5 | No action offered | click-bonus | `!page_turning && workers > 0 && bonus_amount > 0 && can_afford` | No action offered | The player pays a bonus to the staff. Each occupied row gets amount / workers through cm_RequestMoveCredits(worker, -1) and cm_RequestCopyEntityData(local id, worker id, share / 3, 0), logged as pay_worker. Then the whole amount is taken from the local player. | `bonus_paid = bonus_amount` | `d2_RunBonusAmountDialog` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_RequestCopyEntityData` `cm_SendTraceEnd` | `0x005b8dda` |
| 6 | No action offered | click-bonus |  | No action offered | No bonus is paid: there are no workers, a page is turning, the player cancelled the amount dialog, or the player cannot afford the amount. |  |  | `0x005b8dd4` |
| 7 | No action offered | frame |  | No action offered | An idle frame: the book stays open, page buttons are served and the manager gauge and worker rows are refreshed from the building's current staff. |  | `d2_UpdatePagedPanel` `d2_HandleBookPageButton` `d2_UpdateWorkerOverlaySlots` `gm_CollectBuildingObjectSlots` `d2_UpdateGauge` `d2_ClearGauge` | `0x005b993e` |
| 8 | No action offered | click-manager-row | `!page_turning && !manager_shown && manager_row_state != 2` | Hire manager offered | The player clicks the empty manager place and is offered to hire one. Window 2 of pages 1 to 3 is cleared, then text 0x1a22 with the wage from gm_GetHireWage and the profession name (prototype byte +0x223 plus 0x130) creates the hire button. |  | `d2_SetForm` `io_AppendText` `gm_GetHireWage` `d2_GetWindowListItem` | `0x005b8feb` |
| 9 | No action offered | click-manager-row | `!page_turning && manager_row_state == 1` | Fire manager offered | The player clicks the employed manager and is offered to fire that person: text 0x1a21 with the manager's name creates the fire button. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b9064` |
| 10 | No action offered | click-manager-row | `!page_turning` | No action offered | The player clicks the manager place while neither hiring nor firing applies (for example a hire is already pending, gauge row state 2). The action area is cleared and nothing is offered. |  |  | `0x005b8fdf` |
| 11 | No action offered | click-manager-row |  | No action offered | A click on the manager place is ignored while a page turn animation is running (byte win+0x270). |  |  | `0x005b8da7` |
| 12 | No action offered | click-worker-row | `row_occupied` | Worker selected | The player selects an employed worker and is offered to dismiss that worker. sel = row index. Text 0x413f with the worker's name creates the dismiss button in window 2 of the row's page. Needs a record and row state 1. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b9845` |
| 13 | No action offered | click-worker-row |  | No action offered | The player selects a worker place that is empty or still being filled. The row becomes the selection but no action is offered. |  |  | `0x005b9801` |
| 14 | Hire manager offered | right-click |  | Hire manager offered | The player closes the staff book with the right mouse button; nothing is sent. | `close_requested = 1` |  | `0x005b8d50` |
| 15 | Hire manager offered | key-right |  | Hire manager offered | The player leafs forward through the book with the right arrow key. |  | `d2_TurnBookPagesForward` | `0x005b8d85` |
| 16 | Hire manager offered | key-left |  | Hire manager offered | The player leafs back through the book with the left arrow key. |  | `d2_TurnBookPagesBack` | `0x005b8d97` |
| 17 | Hire manager offered | click-bonus | `!page_turning && workers > 0 && bonus_amount > 0 && can_afford` | Hire manager offered | The player pays a bonus to the staff. Each occupied row gets amount / workers through cm_RequestMoveCredits(worker, -1) and cm_RequestCopyEntityData(local id, worker id, share / 3, 0), logged as pay_worker. Then the whole amount is taken from the local player. | `bonus_paid = bonus_amount` | `d2_RunBonusAmountDialog` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_RequestCopyEntityData` `cm_SendTraceEnd` | `0x005b8dda` |
| 18 | Hire manager offered | click-bonus |  | Hire manager offered | No bonus is paid: there are no workers, a page is turning, the player cancelled the amount dialog, or the player cannot afford the amount. |  |  | `0x005b8dd4` |
| 19 | Hire manager offered | frame |  | Hire manager offered | An idle frame: the book stays open, page buttons are served and the manager gauge and worker rows are refreshed from the building's current staff. |  | `d2_UpdatePagedPanel` `d2_HandleBookPageButton` `d2_UpdateWorkerOverlaySlots` `gm_CollectBuildingObjectSlots` `d2_UpdateGauge` `d2_ClearGauge` | `0x005b993e` |
| 20 | Hire manager offered | click-manager-row | `!page_turning && !manager_shown && manager_row_state != 2` | Hire manager offered | The player clicks the empty manager place and is offered to hire one. Window 2 of pages 1 to 3 is cleared, then text 0x1a22 with the wage from gm_GetHireWage and the profession name (prototype byte +0x223 plus 0x130) creates the hire button. |  | `d2_SetForm` `io_AppendText` `gm_GetHireWage` `d2_GetWindowListItem` | `0x005b8feb` |
| 21 | Hire manager offered | click-manager-row | `!page_turning && manager_row_state == 1` | Fire manager offered | The player clicks the employed manager and is offered to fire that person: text 0x1a21 with the manager's name creates the fire button. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b9064` |
| 22 | Hire manager offered | click-manager-row | `!page_turning` | No action offered | The player clicks the manager place while neither hiring nor firing applies (for example a hire is already pending, gauge row state 2). The action area is cleared and nothing is offered. |  |  | `0x005b8fdf` |
| 23 | Hire manager offered | click-manager-row |  | Hire manager offered | A click on the manager place is ignored while a page turn animation is running (byte win+0x270). |  |  | `0x005b8da7` |
| 24 | Hire manager offered | click-worker-row | `row_occupied` | Worker selected | The player selects an employed worker and is offered to dismiss that worker. sel = row index. Text 0x413f with the worker's name creates the dismiss button in window 2 of the row's page. Needs a record and row state 1. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b9845` |
| 25 | Hire manager offered | click-worker-row |  | No action offered | The player selects a worker place that is empty or still being filled. The row becomes the selection but no action is offered. |  |  | `0x005b9801` |
| 26 | Fire manager offered | right-click |  | Fire manager offered | The player closes the staff book with the right mouse button; nothing is sent. | `close_requested = 1` |  | `0x005b8d50` |
| 27 | Fire manager offered | key-right |  | Fire manager offered | The player leafs forward through the book with the right arrow key. |  | `d2_TurnBookPagesForward` | `0x005b8d85` |
| 28 | Fire manager offered | key-left |  | Fire manager offered | The player leafs back through the book with the left arrow key. |  | `d2_TurnBookPagesBack` | `0x005b8d97` |
| 29 | Fire manager offered | click-bonus | `!page_turning && workers > 0 && bonus_amount > 0 && can_afford` | Fire manager offered | The player pays a bonus to the staff. Each occupied row gets amount / workers through cm_RequestMoveCredits(worker, -1) and cm_RequestCopyEntityData(local id, worker id, share / 3, 0), logged as pay_worker. Then the whole amount is taken from the local player. | `bonus_paid = bonus_amount` | `d2_RunBonusAmountDialog` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_RequestCopyEntityData` `cm_SendTraceEnd` | `0x005b8dda` |
| 30 | Fire manager offered | click-bonus |  | Fire manager offered | No bonus is paid: there are no workers, a page is turning, the player cancelled the amount dialog, or the player cannot afford the amount. |  |  | `0x005b8dd4` |
| 31 | Fire manager offered | frame |  | Fire manager offered | An idle frame: the book stays open, page buttons are served and the manager gauge and worker rows are refreshed from the building's current staff. |  | `d2_UpdatePagedPanel` `d2_HandleBookPageButton` `d2_UpdateWorkerOverlaySlots` `gm_CollectBuildingObjectSlots` `d2_UpdateGauge` `d2_ClearGauge` | `0x005b993e` |
| 32 | Fire manager offered | click-manager-row | `!page_turning && !manager_shown && manager_row_state != 2` | Hire manager offered | The player clicks the empty manager place and is offered to hire one. Window 2 of pages 1 to 3 is cleared, then text 0x1a22 with the wage from gm_GetHireWage and the profession name (prototype byte +0x223 plus 0x130) creates the hire button. |  | `d2_SetForm` `io_AppendText` `gm_GetHireWage` `d2_GetWindowListItem` | `0x005b8feb` |
| 33 | Fire manager offered | click-manager-row | `!page_turning && manager_row_state == 1` | Fire manager offered | The player clicks the employed manager and is offered to fire that person: text 0x1a21 with the manager's name creates the fire button. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b9064` |
| 34 | Fire manager offered | click-manager-row | `!page_turning` | No action offered | The player clicks the manager place while neither hiring nor firing applies (for example a hire is already pending, gauge row state 2). The action area is cleared and nothing is offered. |  |  | `0x005b8fdf` |
| 35 | Fire manager offered | click-manager-row |  | Fire manager offered | A click on the manager place is ignored while a page turn animation is running (byte win+0x270). |  |  | `0x005b8da7` |
| 36 | Fire manager offered | click-worker-row | `row_occupied` | Worker selected | The player selects an employed worker and is offered to dismiss that worker. sel = row index. Text 0x413f with the worker's name creates the dismiss button in window 2 of the row's page. Needs a record and row state 1. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b9845` |
| 37 | Fire manager offered | click-worker-row |  | No action offered | The player selects a worker place that is empty or still being filled. The row becomes the selection but no action is offered. |  |  | `0x005b9801` |
| 38 | Worker selected | right-click |  | Worker selected | The player closes the staff book with the right mouse button; nothing is sent. | `close_requested = 1` |  | `0x005b8d50` |
| 39 | Worker selected | key-right |  | Worker selected | The player leafs forward through the book with the right arrow key. |  | `d2_TurnBookPagesForward` | `0x005b8d85` |
| 40 | Worker selected | key-left |  | Worker selected | The player leafs back through the book with the left arrow key. |  | `d2_TurnBookPagesBack` | `0x005b8d97` |
| 41 | Worker selected | click-bonus | `!page_turning && workers > 0 && bonus_amount > 0 && can_afford` | Worker selected | The player pays a bonus to the staff. Each occupied row gets amount / workers through cm_RequestMoveCredits(worker, -1) and cm_RequestCopyEntityData(local id, worker id, share / 3, 0), logged as pay_worker. Then the whole amount is taken from the local player. | `bonus_paid = bonus_amount` | `d2_RunBonusAmountDialog` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_RequestCopyEntityData` `cm_SendTraceEnd` | `0x005b8dda` |
| 42 | Worker selected | click-bonus |  | Worker selected | No bonus is paid: there are no workers, a page is turning, the player cancelled the amount dialog, or the player cannot afford the amount. |  |  | `0x005b8dd4` |
| 43 | Worker selected | click-manager-row | `!page_turning && !manager_shown && manager_row_state != 2` | Hire manager offered | The player clicks the empty manager place and is offered to hire one. Window 2 of pages 1 to 3 is cleared, then text 0x1a22 with the wage from gm_GetHireWage and the profession name (prototype byte +0x223 plus 0x130) creates the hire button. |  | `d2_SetForm` `io_AppendText` `gm_GetHireWage` `d2_GetWindowListItem` | `0x005b8feb` |
| 44 | Worker selected | click-manager-row | `!page_turning && manager_row_state == 1` | Fire manager offered | The player clicks the employed manager and is offered to fire that person: text 0x1a21 with the manager's name creates the fire button. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b9064` |
| 45 | Worker selected | click-manager-row | `!page_turning` | No action offered | The player clicks the manager place while neither hiring nor firing applies (for example a hire is already pending, gauge row state 2). The action area is cleared and nothing is offered. |  |  | `0x005b8fdf` |
| 46 | Worker selected | click-manager-row |  | Worker selected | A click on the manager place is ignored while a page turn animation is running (byte win+0x270). |  |  | `0x005b8da7` |
| 47 | Worker selected | click-worker-row | `row_occupied` | Worker selected | The player selects an employed worker and is offered to dismiss that worker. sel = row index. Text 0x413f with the worker's name creates the dismiss button in window 2 of the row's page. Needs a record and row state 1. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b9845` |
| 48 | Worker selected | click-worker-row |  | No action offered | The player selects a worker place that is empty or still being filled. The row becomes the selection but no action is offered. |  |  | `0x005b9801` |
| 49 | Hire manager offered | click-hire | `!page_turning && !owner_exists && !hire_pending` | Hire manager offered | The player orders the search for a manager. The server is asked to start a hire action (packet type 7) and a message box (text 0x1939) names the profession being sought. Packet type 7, byte +0x36 = 1, building id at +0xc, local entity id at +8, field +0x5c = -1 if gm_CheckEntityType(building) else sv_SelectedBuilding+2. Then message box text 0x1939 with the profession name. | `hire_sent = 1` | `gm_FindBuildingOwner` `he_StartHandlungSearch` `he_fn_Handlung` `gm_CheckEntityType` `cm_SendCopyEntityData` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005b91be` |
| 50 | Hire manager offered | click-hire |  | Hire manager offered | The hire click does nothing because a manager already exists or a hire is already under way. Ignored if gm_FindBuildingOwner returns a record, if an action of type 7 for this building has byte +0xac == 0, or during a page turn. |  |  | `0x005b90ce` |
| 51 | Fire manager offered | click-fire | `manager_shown && confirm` | No action offered | The player fires the manager after confirming the question. Confirmation text from 0x14abbf8. Packet type 0x31, byte +0x36 = 1, field +0x5c = entity id of the manager record. Window 2 is cleared, the fire handle, hA and sel are reset to -1. This check also runs during a page turn. | `fire_sent = 1` | `d2_ShowModalMessageBox` `cm_SendCopyEntityData` | `0x005b931b` |
| 52 | Fire manager offered | click-fire |  | Fire manager offered | The fire click has no effect: the manager is no longer shown or the player answered no to the confirmation. |  |  | `0x005b923e` |
| 53 | Worker selected | click-dismiss | `confirm` | No action offered | The player dismisses the selected worker after confirming. Confirmation text 0x4140 with the worker's name, then gm_ApplyEntityHealthDelta(worker, -1000), window 2 cleared, sel = -1. | `worker_removed = 1` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` `gm_ApplyEntityHealthDelta` | `0x005b9922` |
| 54 | Worker selected | click-dismiss |  | Worker selected | The player answered no to the dismissal question; the worker stays and remains selected. |  |  | `0x005b98eb` |
| 55 | Worker selected | frame | `!row_occupied` | No action offered | The selected worker left the building in the meantime, so the dismiss offer is withdrawn. The selected row lost its record: hA = -1, sel = -1, window 2 cleared. |  |  | `0x005b97a3` |
| 56 | Worker selected | frame | `manager_left` | No action offered | The manager leaves while a worker is selected. Clearing the manager gauge also sets the dismiss handle to -1, so the dismiss text stays on the page but clicking it does nothing until the player selects a worker row again. |  |  | `0x005b8f7e` |
| 57 | Worker selected | frame |  | Worker selected | An idle frame with a worker selected: the rows are refreshed and the dismiss offer stays. |  |  | `0x005b993e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunPersonalbuchDialog(building, winCtx) | The player opens the Personalbuch (staff book) in a workshop. |
| `right-click` | Right mouse button released | The player closes the book. |
| `key-right` | Scancode 0xcd | Right arrow key: next pages. |
| `key-left` | Scancode 0xcb | Left arrow key: previous pages. |
| `click-bonus` | Bonus button | The player clicks the line of text 0x413e on page 1, which starts a bonus payment to all workers. |
| `click-manager-row` | Manager gauge element | The player clicks the manager place on page 1 (the gauge's selection element). |
| `click-hire` | Hire button (text 0x1a22) | The player clicks the offer to hire a manager at the shown wage. |
| `click-fire` | Fire button (text 0x1a21) | The player clicks the offer to fire the named manager. |
| `click-worker-row` | Worker row element | The player clicks one of the up to twelve worker places (selection elements, resource 0x5db). |
| `click-dismiss` | Dismiss button (text 0x413f) | The player clicks the offer to dismiss the selected worker. |
| `frame` | main_RunFrameLoop returns | One rendered frame has passed (mask 0x677c7). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `page_turning` | input | bool | 0 |  | A page turn animation of the book is running (byte win+0x270 is nonzero). Most clicks are ignored meanwhile. |
| `workers` | input | int | 2 | 0..12 | Number of staff slots the building reported in the previous frame (nSlots from gm_CollectBuildingObjectSlots). The bonus is divided by this number. |
| `bonus_amount` | input | int | 0 | 0..100000 | The bonus sum the player entered in the amount dialog (d2_RunBonusAmountDialog); 0 means the player cancelled. |
| `can_afford` | input | bool | 1 |  | The player has enough money for the bonus (gm_CheckEntityStock). |
| `owner_exists` | input | bool | 0 |  | The building currently has the person that gm_FindBuildingOwner looks up (read here as its manager; see notes). |
| `manager_shown` | input | bool | 0 |  | A manager is displayed in the gauge on page 1. The manager gauge holds a record: the record from gm_FindBuildingOwner is not the local player's slot and its byte +8 is nonzero. |
| `manager_row_state` | input | int | 0 | 0..2 | Display state of the manager place: 0 empty, 1 employed, 2 presumably hire pending (same coding as the worker rows). Byte +0x20 of the gauge row, maintained by d2_UpdateGauge and d2_ClearGauge (not read here). |
| `hire_pending` | input | bool | 0 |  | A manager hire for this building is already in progress: he_StartHandlungSearch(2, 0, 7, 3, building id) found an action whose byte +0xac is 0. |
| `manager_left` | input | bool | 0 |  | In this frame the manager gauge held a person and gm_FindBuildingOwner no longer returns an active one, so d2_ClearGauge empties it (0x005b8f63-0x005b8f7e). That path also sets the dismiss button handle to -1. |
| `row_occupied` | input | bool | 1 |  | The clicked or selected worker place holds an employed worker (record present and row state 1). |
| `confirm` | input | bool | 1 |  | The player answered yes in the confirmation box. |
| `close_requested` | internal | bool | 0 |  | The book was asked to close (d2_DialogCloseRequested). |
| `bonus_paid` | output | int | 0 |  | Total bonus taken from the local player. |
| `hire_sent` | output | bool | 0 |  | A manager hire was requested from the server (packet type 7). |
| `fire_sent` | output | bool | 0 |  | The manager's dismissal was requested from the server (packet type 0x31). |
| `worker_removed` | output | bool | 0 |  | A worker was dismissed through gm_ApplyEntityHealthDelta(worker, -1000), which takes all health and removes the worker through the death action 0x72. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunPersonalbuchDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005b88b0` | [`d2_RunPersonalbuchDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunPersonalbuchDialog.c) |

## Sub-machines

- [Personalbuch worker row state](ui-d2-personalbuch-dialog-row-state.md): State byte of one worker row in the Personalbuch (offset +0x20 of the 0x5c byte row record). Every frame the dialog reassigns the building's object slots with occupation code 0 to rows and then sets each row to occupied, hire pending or empty.

## Notes

- GOLDTL status is SIZE_MISMATCH. All transitions were read from the GOLDTL listing 0x005b88b0 to 0x005b9979; the setup part 0x005b88b0 to 0x005b8d37 was only checked against the C body at the level of calls and loop bounds.
- Button handles are not invalidated when window 2 is cleared by another selection (only the fire handle is reset after firing). The states model the button that is currently displayed.
- During a page turn (byte win+0x270) the bonus, manager row and hire handling is skipped (0x005b8da7); the fire check, the row refresh and the worker row handling still run.
- gm_FindBuildingOwner (GOLDTL 0x0050dc90, RELOC) returns the first entity record of the 768 slots whose byte +0x164 is nonzero, whose dword +0x16c is this building and whose kind byte +2 is 1, 2, 6 or 7 (6 and 7 are the kinds of player characters). Byte +8 is the record's active/health byte (entity_record.h). The gauge row therefore shows such a person assigned to the workshop who is not the local player and is active; calling that person the manager follows the hire and fire texts and is an interpretation.
- gm_ApplyEntityHealthDelta(worker, -1000) brings the real health to zero or below, and that creates action 0x72 (HE_KILL_PLAYER). A dismissed worker is therefore removed by the same path as a dead character.
- GOLDDETL 0x0059b0b0 was read: its 1213 instructions equal GOLDTL after masking addresses (only trailing padding differs); the two label strings come from 0x1450b10 and 0x1450b34 as the C macros say.
- d2_ShowPersonalbuch (GOLDTL 0x005b6300, 5499 bytes, SIZE_MISMATCH; the workshop book the ledger assigns to this machine) was compared with its C body: the order of the 152 native calls equals the C call order apart from argument evaluation order, the duplicated main_RunFrameLoop loop test, the two d2_OpenJournalBook calls merged into one (form Buch\Personalbuch_1 or Buch\Personalbuch_1_Diebesgilde), the two io_FormatTextBuffer calls for texts 0x1a28 and 0x1a29 merged into one, and inline memset/strcpy; every immediate in the native body other than stack offsets and branch targets also occurs in the C.
