# Soeldnerbuch dialog

Generated from [`data/ui/ui-d2-soeldnerbuch-dialog.json`](../../data/ui/ui-d2-soeldnerbuch-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal journal book for the Soeldner (mercenary) staff of a building. Up to twelve staff rows sit on book pages 2 to 4, four per page, each with a radio button. Selecting a row shows the buttons for that row: hire for an empty row, dismiss (and for some kinds of staff promote, text 0x1a25) for an occupied one. A bonus button on page 1 pays all staff. Every frame the rows are refilled from the building's object slots.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-soeldnerbuch-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 26 | `selected row (esp+0x1c) and the three button handles` |

Reviewed: a second reader compared every transition with the code.

![Soeldnerbuch dialog](../../svg/ui/ui-d2-soeldnerbuch-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "No row selected" as s1
    state "Row clicked" as s2
    state "Empty row selected" as s3
    state "Staff row selected" as s4
    state "Dismiss question" as s5
    state "Closed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: click-row
    s3 --> s2: click-row
    s4 --> s2: click-row
    s2 --> s3: [!row_occupied]
    s2 --> s4
    s3 --> s1: click-hire [hire_action_exists]
    s3 --> s1: click-hire
    s4 --> s5: click-dismiss
    s5 --> s1: [dismiss_yes]
    s5 --> s4
    s4 --> s1: click-special [special_kind && level_174 ≥ 4]
    s4 --> s4: click-special [special_kind]
    s4 --> s1: row-vacated
    s1 --> s1: click-bonus [!page_busy && staff_count ＞ 0 && bonus_amount ＞…]
    s3 --> s3: click-bonus [!page_busy && staff_count ＞ 0 && bonus_amount ＞…]
    s4 --> s4: click-bonus [!page_busy && staff_count ＞ 0 && bonus_amount ＞…]
    any_state --> s6: frame [close_requested]
    any_state --> any_state: key-right
    any_state --> any_state: key-left
    any_state --> any_state: click-page-forward
    any_state --> any_state: click-page-back
    s1 --> s1: right-click
    s3 --> s3: right-click
    s4 --> s4: right-click
    s1 --> s1: frame
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| No row selected |  | normal | The book is open and no staff row is chosen; no row buttons are shown. Frame mask 0x677c7. Book pages Buch\Soeldnerbuch_1 and Buch\Personalbuch_2 to _4. | [Soeldnerbuch row state](ui-d2-soeldnerbuch-dialog-row.md) |
| Row clicked |  | choice | The player clicked a row; the game decides which buttons that row gets. Part 2 of pages 1 to 3 is cleared, the three button handles are reset to -1 and the row becomes the selection. |  |
| Empty row selected |  | normal | A free position is chosen; the player sees the wage and can hire. Shows text 0x1a22 with the hire wage and the hire button. |  |
| Staff row selected |  | normal | An employed mercenary is chosen; the player can dismiss him or, for a fitting kind, promote him. Shows text 0x1a21 with the dismiss button, plus the promote button (text 0x1a25) when special_kind holds. |  |
| Dismiss question |  | choice | The player is asked whether the mercenary should really be dismissed. |  |
| Closed |  | final | The book is closed. d2_ClearRadioGroup when a group exists, d3_CloseBookPagerDialog, tail jump to d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | No row selected | The book opens with the names of the persons tied to the building and one row per staff position. Row count is min(12, prototype byte +0x231 + byte +0x232). Rows are placed two per line, two lines per page, starting on the second page (0x005b7aa5 to 0x005b7c61). | `sel = -1`<br>`sent = 0`<br>`msgbox = 0`<br>`close_requested = 0` | `d2_OpenJournalBook` `d2_UpdatePagedPanel` `gm_FormatEntityTitleAndName` `gm_FindBuildingOwner` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` `d2_AddElementToWindow` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_ShowTxt` `d2_SetOverlayAnimation` | `0x005b78f3` |
| 1 | No row selected | click-row |  | Row clicked | The player chooses a staff row. | `sel = clicked_row` |  | `0x005b82dd` |
| 2 | Empty row selected | click-row |  | Row clicked | The player chooses another staff row. | `sel = clicked_row` |  | `0x005b82dd` |
| 3 | Staff row selected | click-row |  | Row clicked | The player chooses another staff row. | `sel = clicked_row` |  | `0x005b82dd` |
| 4 | Row clicked | automatic | `!row_occupied` | Empty row selected | The chosen position is vacant, so the hire offer is shown. |  | `gm_GetHireWage` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b832c` |
| 5 | Row clicked | automatic |  | Staff row selected | The chosen position is filled, so the dismiss offer is shown. Needs row state 1. The promote button (text 0x1a25) is added after the compare at 0x005b83d3. |  | `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `0x005b838e` |
| 6 | Empty row selected | click-hire | `hire_action_exists` | No row selected | A hiring process already runs for this building; the position is added to it. Writes 1 to dword +0xb0 + 4 * row of the found action record. No packet is sent on this path. | `sent = 1`<br>`sel = -1` | `he_StartHandlungSearch` `d2_SetForm` `io_AppendText` | `0x005b844b` |
| 7 | Empty row selected | click-hire |  | No row selected | The player starts hiring for this position; the order goes to the server. Packet type 6, mode byte +0x36 = 1, +8 local entity id, +0xc building id, time = gm_GameTime, dword +0x5c + 4 * row = 1, byte +0x58 = 0x13, byte +0x59 = 0, dword +0x8c = -1 when gm_CheckEntityType(building) is nonzero, else the dword at +2 of the object at 0x7746cc. | `sent = 6`<br>`sel = -1` | `he_StartHandlungSearch` `gm_CheckEntityType` `cm_SendCopyEntityData` `d2_SetForm` `io_AppendText` | `0x005b850a` |
| 8 | Staff row selected | click-dismiss |  | Dismiss question | The player wants to dismiss the mercenary and is asked to confirm. |  | `d2_ShowModalMessageBox` | `0x005b8562` |
| 9 | Dismiss question | automatic | `dismiss_yes` | No row selected | The player confirmed; the dismissal is sent to the server. Packet type 0x31, mode 1, +8 local entity id, +0xc building id, +0x58 id of the row's entity, time = gm_GameTime. | `sent = 49`<br>`sel = -1` | `d2_SetForm` `io_AppendText` `cm_SendCopyEntityData` | `0x005b8701` |
| 10 | Dismiss question | automatic |  | Staff row selected | The player declined; the mercenary stays. |  |  | `0x005b856c` |
| 11 | Staff row selected | click-special | `special_kind && level_174 >= 4` | No row selected | The mercenary is promoted. Packet type 0x32, HE_BEFOERDERN (promote), mode 2, +8 local entity id, +0xc building id, +0x58 id of the row's entity. The page texts are not cleared on this path. | `sent = 50`<br>`sel = -1` | `cm_SendCopyEntityData` | `0x005b8685` |
| 12 | Staff row selected | click-special | `special_kind` | Staff row selected | The mercenary does not meet the requirement of 4 for a promotion and the player is told so. Text 0x1a27 with the value 4: 'The promotion requires %i years of apprenticeship!'. | `msgbox = 1` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005b8658` |
| 13 | Staff row selected | row-vacated |  | No row selected | The chosen mercenary is no longer employed here, so the choice is dropped. Runs only while a dismiss button exists. Handles are reset and part 2 of pages 1 to 3 is cleared. | `sel = -1` | `d2_SetForm` `io_AppendText` | `0x005b8276` |
| 14 | No row selected | click-bonus | `!page_busy && staff_count > 0 && bonus_amount > 0 && can_pay` | No row selected | The player pays a bonus that is split evenly among all staff; each share goes to a mercenary and the total leaves the player's money. share = amount / staff_count. For every row with an entity: cm_RequestMoveCredits(entity id, -1, town, converted share) and cm_RequestCopyEntityData(local id, entity id, share / 3, 0) inside a pay_worker log bracket. Then cm_RequestMoveCredits(-1, local id, town, converted amount) at 0x005b7e35. When the player cannot pay, gm_CheckEntityStock shows its not enough money message (text 0x75) and nothing is paid; a cancelled prompt (amount 0) also pays nothing. | `sent = 2` | `d2_PromptSoeldnerAmountDialog` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_RequestCopyEntityData` `cm_SendTraceEnd` | `0x005b7d10` |
| 15 | Empty row selected | click-bonus | `!page_busy && staff_count > 0 && bonus_amount > 0 && can_pay` | Empty row selected | The bonus is paid while a free position is chosen. | `sent = 2` |  | `0x005b7d10` |
| 16 | Staff row selected | click-bonus | `!page_busy && staff_count > 0 && bonus_amount > 0 && can_pay` | Staff row selected | The bonus is paid while a mercenary is chosen. | `sent = 2` |  | `0x005b7d10` |
| 17 | any state | frame | `close_requested` | Closed | The book closes after a right click. |  | `d2_ClearRadioGroup` `d3_CloseBookPagerDialog` `d3_EndCameraAndUiMode` | `0x005b8727` |
| 18 | any state | key-right |  | same state | The book turns one page forward. The row selection stays as it is. |  | `d2_TurnBookPagesForward` | `0x005b7cb9` |
| 19 | any state | key-left |  | same state | The book turns one page back. The row selection stays as it is. |  | `d2_TurnBookPagesBack` | `0x005b7cc6` |
| 20 | any state | click-page-forward |  | same state | The book turns one page forward. The row selection stays as it is. |  | `d2_HandleBookPageButton` `d2_TurnBookPagesForward` | `0x005b7cac` |
| 21 | any state | click-page-back |  | same state | The book turns one page back. The row selection stays as it is. |  | `d2_HandleBookPageButton` `d2_TurnBookPagesBack` | `0x005b7cac` |
| 22 | No row selected | right-click |  | No row selected | The player backs out with the right mouse button. Nothing is sent to the game. | `close_requested = 1` |  | `0x005b7c97` |
| 23 | Empty row selected | right-click |  | Empty row selected | The player backs out with the right mouse button. Nothing is sent to the game. | `close_requested = 1` |  | `0x005b7c97` |
| 24 | Staff row selected | right-click |  | Staff row selected | The player backs out with the right mouse button. Nothing is sent to the game. | `close_requested = 1` |  | `0x005b7c97` |
| 25 | No row selected | frame |  | No row selected | The book stays open; pages and staff rows are refreshed. |  | `d2_UpdatePagedPanel` `d2_HandleBookPageButton` `gm_CollectBuildingObjectSlots` | `0x005b8717` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSoeldnerbuchDialog(building, buildingId) | The player opens the staff book of a building that employs Soeldner (mercenaries). |
| `click-row` | Row radio button pressed | d2_CurrentElementId equals a row's selection element. |
| `click-hire` | Hire button pressed | Button created with text 0x1a22 ('Spend %T to look for ...') and the wage from gm_GetHireWage. |
| `click-dismiss` | Dismiss button pressed | Button created with text 0x1a21 ('Dismiss ...!'). |
| `click-special` | Promote button (text 0x1a25) pressed | The player presses the third button of a staff row to promote the person. Text 0x1a25 reads 'Promote ...!'. |
| `click-bonus` | Bonus button pressed | Button created with text 0x1a20 ('Pay every worker a bonus.') on page 1. |
| `row-vacated` | Selected staff member left the row | The per frame refill no longer finds an entity for the selected row. |
| `key-right` | Key scancode 0xcd | The player presses the right arrow key to turn the page forward. |
| `key-left` | Key scancode 0xcb | The player presses the left arrow key to turn the page back. |
| `click-page-forward` | Page button, action 0x767 | The player clicks the book's page forward button; d2_HandleBookPageButton sees d2_DialogButtonAction 0x767. |
| `click-page-back` | Page button, action 0x768 | The player clicks the book's page back button; d2_HandleBookPageButton sees d2_DialogButtonAction 0x768. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop while the dialog is open. The loop reports 0 once a close was requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `row_occupied` | input | bool | 0 |  | The clicked or selected row has an entity record this frame. |
| `special_kind` | input | bool | 0 |  | Byte +0x165 of the row's entity equals byte +0x230 of the building prototype, the building's apprentice job (Town Bailiff 0x14 for the town watch buildings in A_Geb.dat). Adds the promote button (text 0x1a25). |
| `level_174` | input | int | 0 | 0..8 | Dword +0x174 of the selected entity. Promotion needs at least 4. Text 0x1a27 and ui-relation-gauge show it as years of apprenticeship. |
| `staff_count` | input | int | 1 | 0..12 | gm_CollectBuildingObjectSlots result, used as the divisor of the bonus. |
| `bonus_amount` | input | int | 0 | 0..100000 | Result of d2_PromptSoeldnerAmountDialog, 0 when cancelled. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local slot, converted bonus, town) is nonzero. |
| `hire_action_exists` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, 6, 3, building id) found a running type 6 action for this building. |
| `dismiss_yes` | input | bool | 1 |  | d2_ShowModalMessageBox(text at 0x14abbf8, 1) returned nonzero. |
| `page_busy` | input | bool | 0 |  | Byte +0x270 of the book object is nonzero. Blocks the bonus button. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `sel` | internal | int | -1 | -1..11 | Selected row index or -1. |
| `clicked_row` | input | int | 0 | 0..11 | Row whose radio button was clicked. |
| `sent` | output | int | 0 | 0 = none, 1 = hire flag set in the existing type 6 action, 2 = bonus payments, 6 = packet type 6, sub type 0x13: hire for the row, 49 = packet type 0x31, HE_ENTLASSEN: dismiss, 50 = packet type 0x32, HE_BEFOERDERN: promote | Last command sent. |
| `msgbox` | output | bool | 0 |  | Message text 0x1a27 'The promotion requires %i years of apprenticeship!' with 4 was shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSoeldnerbuchDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005b7880` | [`d2_RunSoeldnerbuchDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSoeldnerbuchDialog.c) |

## Sub-machines

- [Soeldnerbuch row state](ui-d2-soeldnerbuch-dialog-row.md): State byte +0x20 of each of the twelve row records in the Soeldnerbuch dialog. The per frame refill assigns building staff to rows, and the repaint pass creates or destroys the row's portrait, name label and relation gauge to match.

## Notes

- GOLDTL 0x005b7880 and GOLDDETL 0x0059a080 are SIZE_MISMATCH, so this machine was read from the GOLDTL listing. The C body was used for names only.
- The arrow keys and the page buttons are handled on every frame before the row logic (0x005b7ca6 to 0x005b7cd5) and work in every state. The helpers are RELOC: d2_HandleBookPageButton (0x00534c20) turns forward on action 0x767 and back on 0x768, d2_TurnBookPagesForward and d2_TurnBookPagesBack call d2_TurnBookPages(book, 2) and d2_TurnBookPages(book, -2). They change only the book record, not the selected row, which is a local of this function, so they are modeled as self transitions on every state.
- Verified instruction by instruction: 0x005b7c74 to 0x005b7e7f and 0x005b8252 to 0x005b8752. Read from the decompile and the call and branch list only: the setup 0x005b7880 to 0x005b7c74 and the row refill and repaint 0x005b7e7f to 0x005b8252.
- Action 0x32 is HE_BEFOERDERN (promote) in he_ActionNames. Entity field +0x174 is the years of apprenticeship (text 0x1a27) and byte +0x165 the job; button texts were read from the game's text data (key _MN_PERSONALBUCH_OPTIONEN).
- A hire click on a row that already shows the pending label sets the same flag again or sends another type 6 packet when the action no longer exists.
