# Worker roster book

Generated from [`data/ui/ui-d2-worker-roster-book.json`](../../data/ui/ui-d2-worker-roster-book.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

The book in which the player manages the workers of a building, hires and fires them, sets wages and can hire Soeldner (mercenaries). It runs as a modal loop over a 3D book whose pages are turned with the arrow keys or the page buttons. On exit the wage gauges are sent to the server and the book closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-worker-roster-book)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 23 |  |

Reviewed: a second reader compared every transition with the code.

![Worker roster book](../../svg/ui/ui-d2-worker-roster-book.svg)

```mermaid
stateDiagram-v2
    state "Book closed" as s0
    state "Book open" as s1
    state "Mercenary amount prompt" as s2
    state "Book put away" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click [tutorial_allows_close]
    s1 --> s1: right-click
    s1 --> s1: key-right
    s1 --> s1: key-left
    s1 --> s1: page-button
    s1 --> s2: soeldner-button
    s2 --> s1: prompt-closed
    s1 --> s1: master-click
    s1 --> s1: page-action
    s1 --> s3: [close_requested]
    s1 --> s1: slot-click [slot_empty]
    s1 --> s1: slot-click [!slot_empty && slot_worker && promotable]
    s1 --> s1: slot-click [!slot_empty && slot_worker && !promotable]
    s1 --> s1: slot-click [!slot_empty && !slot_worker]
    s1 --> s1: search-click [selected_slot != -1 && search_running]
    s1 --> s1: search-click [selected_slot != -1 && !search_running]
    s1 --> s1: dismiss-click [selected_slot != -1 && confirmed]
    s1 --> s1: dismiss-click [selected_slot != -1 && !confirmed]
    s1 --> s1: promote-click [selected_slot != -1 && away]
    s1 --> s1: promote-click [selected_slot != -1 && !away && !years_check_of…]
    s1 --> s1: promote-click [selected_slot != -1 && !away && (years_check_of…]
    s1 --> s1: promote-click [selected_slot != -1 && !away && (years_check_of…]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Book closed |  | initial | The roster book lies closed in the room. |  |
| Book open |  | normal | The player sees two pages of the roster. Each frame the paged panel and the person slots are refreshed. |  |
| Mercenary amount prompt |  | normal | The prompt asks how much to spend on mercenaries. The book waits behind it. | [Soeldner (mercenary) amount prompt](ui-d2-soeldner-amount-prompt.md) |
| Book put away |  | final | The book is closed and the camera is back in the room. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Book closed | enter |  | Book open | The book opens. The building type record's category byte (table 0x7e3f30) selects page 1: Buch\Personalbuch_1_Diebesgilde for categories 4, 0x13 and 0x10, else Buch\Personalbuch_1, followed by pages 2 to 4 (0x005aad47 to 0x005aad9e). Page 1 gets the wage gauge (list item 3/2, range 50 to 150, value building +0x3d), for other categories a five step setting (list item 3/3, value +0x41, range 0 to 4, labels from 0x1440a78), the bonus option (text 0x1a20) and, except for categories 5 and 9, a gauge with the label text at 0x1440a74; for the thieves categories list items 3/3 and 3/1 are destroyed (0x005ab009 to 0x005ab044). Every page gets the heading 0x1a1d and "Page n" (0x1a37). Then one gauge per worker place (building type +0x231 plus +0x232, at most 12) is created on pages 2 to 4, two per row and two rows per page, all in one radio group with nothing selected (0x005ab0ae to 0x005ab1d6), and d2_InitWorkerOverlaySlots and d2_SetOverlayAnimation(0, 0) run before the loop. |  | `d2_OpenJournalBook` `d2_UpdatePagedPanel` `d2_DispatchTutorialInput` `gm_FormatEntityTitleAndName` `gm_FindBuildingOwner` `d2_SetElementValue` `d2_SetValueGaugeStepLabels` `d2_CreateGauge` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_InitWorkerOverlaySlots` `d2_SetOverlayAnimation` | `0x005aad9e` |
| 1 | Book open | right-click | `tutorial_allows_close` | Book open | The player right-clicks to put the book away. During the tutorial this is only accepted when the current lesson allows it. | `close_requested = 1` | `d2_CanCloseWindowDuringTutorial` | `0x005ab218` |
| 2 | Book open | right-click |  | Book open | The tutorial does not allow closing the book yet. The click is ignored. |  |  | `0x005ab218` |
| 3 | Book open | key-right |  | Book open | The player turns to the next pages. |  | `d2_TurnBookPagesForward` | `0x005ab218` |
| 4 | Book open | key-left |  | Book open | The player turns back to the previous pages. |  | `d2_TurnBookPagesBack` | `0x005ab218` |
| 5 | Book open | page-button |  | Book open | The player clicks a page corner. The book turns the pages with its animation. |  | `d2_HandleBookPageButton` `d2_UpdatePagedPanel` | `0x005ab218` |
| 6 | Book open | soeldner-button |  | Mercenary amount prompt | The player wants to pay the workers a bonus. The amount prompt opens on top of the book. |  | `d2_PromptSoeldnerAmountDialog` | `0x005ab4f7` |
| 7 | Mercenary amount prompt | prompt-closed |  | Book open | The prompt closed. For a nonzero amount that gm_CheckEntityStock finds in the player's purse (0x005ab549), every listed worker gets amount / workers through cm_RequestMoveCredits and cm_RequestCopyEntityData with a third of that share (log action pay_worker), the master the same (pay_meister), and the player's own cm_RequestMoveCredits pays the whole amount (0x005ab68b). Amount 0 or too little money sends nothing. |  | `cm_RequestMoveCredits` | `0x005ab4f7` |
| 8 | Book open | master-click |  | Book open | The player clicks the master place on page 1. The option texts of pages 2 to 4 are cleared. Without a master, and unless the gauge state byte is 2 (search already ordered), the option 0x1a22 offers a master search with the hire wage and the profession 0x130 plus building type +0x223 (button [esp+0x48]); with a master in state 1 the option 0x1a21 offers to dismiss him (button [esp+0x34]). |  | `gm_GetHireWage` `io_AppendText` `d2_GetWindowListItem` | `0x005ab3a5` |
| 9 | Book open | page-action |  | Book open | The player uses a button on a page. Verified handlers: a changed value of control [esp+0x50] is sent as entity field +0x3d (cm_RequestChangeAttribute, 0x005ab2d4); button [esp+0x48] (the master search option, see master-click) does nothing while the building has a master; when a kind 7 action of the building with byte +0xac at 0 already runs it only clears the options; otherwise it sends a kind 7 request (master search, actor -1 or the player character as for kind 6) and then shows text 0x1939 with the master profession (0x130 plus building type +0x223) through fcn.00521180, and sets the master gauge state byte to 2 (0x005ab6da to 0x005ab857); button [esp+0x34] asks for confirmation and sends kind 0x31 (HE_ENTLASSEN, dismiss) for the master (0x005ab876 to 0x005ab937). The person slots are then rebuilt and refreshed. |  | `cm_RequestCopyEntityData` `cm_SendCopyEntityData` `d2_PopulateBookActionGauge` | `0x005ab275` |
| 10 | Book open | automatic | `close_requested` | Book put away | The loop ends. The radio group is released, the two gauge values are sent as an attribute change, the tutorial is told, the book closes and the camera returns to the room. | `wages_sent = 1` | `d2_ClearRadioGroup` `cm_BeginPacketFieldDelta` `cm_RequestChangeAttribute` `d2_DispatchTutorialInput` `d3_CloseBookPagerDialog` `d3_EndCameraAndUiMode` | `0x005ac1ba` |
| 11 | Book open | slot-click | `slot_empty` | Book open | The player clicks an empty place. The option texts of pages 2 to 4 are cleared and the option "Spend %T to look for %u %3s" (0x1a22) appears with the hire wage from gm_GetHireWage and the profession text 0x20d plus building type +0x230. selected_slot holds the clicked place (0 stands for any index). | `selected_slot = 0` | `gm_GetHireWage` `io_AppendText` `d2_GetWindowListItem` | `0x005abc13` |
| 12 | Book open | slot-click | `!slot_empty && slot_worker && promotable` | Book open | The player clicks a worker of the lower profession. The options "Dismiss %1N4!" (0x1a21) and "Promote %1N4!" (0x1a25) appear. | `selected_slot = 0` | `io_AppendText` `d2_GetWindowListItem` | `0x005abc7f` |
| 13 | Book open | slot-click | `!slot_empty && slot_worker && !promotable` | Book open | The player clicks another worker. Only "Dismiss %1N4!" (0x1a21) appears. | `selected_slot = 0` | `io_AppendText` `d2_GetWindowListItem` | `0x005abc7f` |
| 14 | Book open | slot-click | `!slot_empty && !slot_worker` | Book open | The clicked place holds a person whose slot byte +0x18 is not 1. The options are cleared and none is offered. | `selected_slot = 0` |  | `0x005abc7f` |
| 15 | Book open | search-click | `selected_slot != -1 && search_running` | Book open | A worker search already runs for the building. The clicked place is added to it (dword +0xb0 + slot * 4 of that action set to 1), the options are cleared and the tutorial gets event 0x22. | `selected_slot = -1` | `he_StartHandlungSearch` `d2_DispatchTutorialInput` | `0x005abd3c` |
| 16 | Book open | search-click | `selected_slot != -1 && !search_running` | Book open | No search runs yet. A kind 6 action (worker search) is sent for the building with this place marked, byte +0x59 set to 1 and the profession byte from building type +0x230; the actor is -1 when gm_CheckEntityType accepts the building, else the player character. The options are cleared and the tutorial gets event 0x22. | `selected_slot = -1` | `he_StartHandlungSearch` `gm_CheckEntityType` `cm_SendCopyEntityData` `d2_DispatchTutorialInput` | `0x005abe0b` |
| 17 | Book open | dismiss-click | `selected_slot != -1 && confirmed` | Book open | The player confirms the yes/no popup (text pointer at 0x1440a98). The options are cleared and a kind 0x31 action (HE_ENTLASSEN, dismiss) is sent for the person in the selected place. | `selected_slot = -1` | `cm_SendCopyEntityData` | `0x005abf52` |
| 18 | Book open | dismiss-click | `selected_slot != -1 && !confirmed` | Book open | The player answers no. Nothing is sent and the options stay. |  |  | `0x005abe8b` |
| 19 | Book open | promote-click | `selected_slot != -1 && away` | Book open | The person is not in the building. The message 0x42c4 ("%1N3 must be in the building to be promoted!") is shown and nothing is sent. |  | `io_FormatTextBuffer` | `0x005abfb7` |
| 20 | Book open | promote-click | `selected_slot != -1 && !away && !years_check_off && years < 4` | Book open | The person has fewer than 4 years (+0x174). The message 0x1a27 ("The promotion requires %i years of apprenticeship!", with 4) is shown. |  | `io_FormatTextBuffer` | `0x005abff4` |
| 21 | Book open | promote-click | `selected_slot != -1 && !away && (years_check_off \|\| years >= 4) && confirmed` | Book open | The popup 0x1a28 (male, byte +9 is 0) or 0x1a29 (female) names the higher profession (building type +0x22f) and the old and new wage, both gm_GetTypeWageBase times building +0x3d times the factor at 0x5ece60. On yes a kind 0x32 action (promotion) is sent for the person with byte +0x36 set to 2, and the options are cleared. | `selected_slot = -1` | `gm_GetTypeWageBase` `io_FormatTextBuffer` `cm_SendCopyEntityData` | `0x005ac161` |
| 22 | Book open | promote-click | `selected_slot != -1 && !away && (years_check_off \|\| years >= 4) && !confirmed` | Book open | The player answers no to the promotion popup. Nothing is sent. |  | `gm_GetTypeWageBase` `io_FormatTextBuffer` | `0x005ac0dc` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_ShowPersonalbuch(building) | The player clicks the roster book in a building. |
| `right-click` | Right mouse button released | The right button flag g_14673a0 is nonzero. |
| `key-right` | Right arrow key | Scancode 0xcd. |
| `key-left` | Left arrow key | Scancode 0xcb. |
| `page-button` | Page corner button | A button action handled by d2_HandleBookPageButton. |
| `soeldner-button` | Pay bonus button | The pay button (element id in local [esp+0x58]). Its handler runs only when the book lists at least one worker and the sign bit of byte 0x6f23f8 is clear, and calls d2_PromptSoeldnerAmountDialog at 0x005ab4f7. |
| `prompt-closed` | Amount prompt returns | d2_PromptSoeldnerAmountDialog returned an amount or 0. |
| `master-click` | Master gauge clicked | d2_DialogButtonAction is set and the current element is the master gauge element [esp+0x160] (0x005ab39e). |
| `page-action` | Other button on a page | Any other button action of the book pages (hire, fire, assign). |
| `slot-click` | Person slot clicked | d2_DialogButtonAction is set and d2_CurrentElementId (0x5fe710) is the selection element (+4) of one of the 12 slot records (0x005abbb9 to 0x005abcf3). |
| `search-click` | Search option clicked | The current element is the search option [esp+0x28] (text 0x1a22) and a slot is selected (0x005abcf9). |
| `dismiss-click` | Dismiss option clicked | The current element is the dismiss option [esp+0x1c] (text 0x1a21), a slot is selected and the sign bit of byte 0x6f23f8 is clear (0x005abe58 to 0x005abe73). |
| `promote-click` | Promote option clicked | The current element is the promote option [esp+0x20] (text 0x1a25) and a slot is selected (0x005abf67). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tutorial_allows_close` | input | bool | 1 |  | d2_CanCloseWindowDuringTutorial() returned 1. |
| `close_requested` | internal | int | 0 | 0..1 | Close flag at 0x6f22a0 (d2_DialogCloseRequested in GOLD). |
| `wages_sent` | output | bool | 0 |  | The two gauge values were sent with cm_RequestChangeAttribute on exit. |
| `slot_empty` | input | bool | 0 |  | The clicked person slot (record at [esp+0x26c] + slot * 0x5c) holds no person. |
| `slot_worker` | input | bool | 1 |  | Byte +0x18 of the clicked slot record is 1, so the slot shows a dismissable worker. |
| `promotable` | input | bool | 0 |  | The person's byte +0x165 equals byte +0x230 of the building type record, the lower worker profession of this building. |
| `search_running` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, 6, 3, building id) finds a kind 6 action (worker search) of the building. |
| `away` | input | bool | 0 |  | The person has a scene object (+0x184) whose building field +0x2c is not this building. |
| `years` | input | int | 0 | 0.. | Person field +0x174, compared with 4 before a promotion. |
| `years_check_off` | input | bool | 0 |  | The dword 0x6f2448 is nonzero; then the years test is skipped. |
| `confirmed` | input | bool | 0 |  | The yes/no popup shown by fcn.00521180 returned nonzero. |
| `selected_slot` | internal | int | -1 | -1..11 | [esp+0x18], the person slot whose options are shown; -1 when none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowPersonalbuch` | native disassembly | RELOC | GOLD `0x005aacd0` | [`d2_gauge_controls.c`](../../../../src/Develop/Units/d2.v1/d2_gauge_controls.c) |

## Sub-machines

- [Book page person slot state](ui-d2-book-action-gauge.md): A person slot on a book page (for example in the worker roster) shows who fills a post. Each refresh sets its state: busy while the building runs the related action, assigned when a person is in the slot, empty otherwise.

## Notes

- This machine was read from the GOLD code of d2_ShowPersonalbuch, and its instruction addresses are those of GOLD. d2_gauge_controls.c holds one body for all four clients: GOLD 0x005aacd0, GOLDDE 0x005aab80, GOLDTL 0x005b6300 and GOLDDETL 0x00598b00.
- Verified natively: the loop frame 0x005ab218 to 0x005ac1b4 (right button test with d2_CanCloseWindowDuringTutorial, the calls d2_UpdateWorkerOverlaySlots, d2_UpdatePagedPanel and d2_HandleBookPageButton, scancodes 0xcd and 0xcb, the button action global 0xf8a668 and current element 0x5fe710), the call of d2_PromptSoeldnerAmountDialog at 0x005ab4f7, the calls of d2_PopulateBookActionGauge at 0x005abb12 and 0x005abb33, and the exit sequence from 0x005ac1ba to the tail jump into d3_EndCameraAndUiMode after d3_CloseBookPagerDialog at 0x005ac247.
- Verified natively since: the handlers 0x005ab275 to 0x005ab97e (field +0x3d update, pay button with stock check and per worker share, kind 7 request, master dismissal with kind 0x31) and the person slot rebuild 0x005ab97e to 0x005abb33. Despite the prompt function's name, the amount is a bonus paid to the listed workers and the master (log actions pay_worker and pay_meister), not a mercenary hire. The set up code 0x005aacd0 to 0x005ab218 and the slot handlers 0x005abba3 to 0x005ac16d were read since and are modelled by the enter, slot-click, search-click, dismiss-click and promote-click transitions.
- While byte +0x270 of the book record is nonzero (a page turn is running), the frame skips every button handler from 0x005ab275 to 0x005ab97e, including the master and pay buttons; the person slot handlers after 0x005ab97e still run.
- On exit the five step setting (field +0x41) and the wage gauge (field +0x3d) are read with d2_GetControlValue and appended with cm_AppendPacketFieldDelta before cm_RequestChangeAttribute (0x005ac1d0 to 0x005ac230).
- The exact instruction addresses of the key tests inside the loop were not recorded. Those transitions cite the loop start 0x005ab218.
- d2_ShowModalMessageBox (GOLD 0x00521180) shows a text popup; its second argument is 1 or 0 for a yes/no popup whose result is tested, and 4 for a plain message. The texts come from Text_M40_Personalbuch: 0x1a20 bonus, 0x1a21 dismiss, 0x1a22 search, 0x1a25 promote, 0x1a27 years, 0x1a28 and 0x1a29 promotion question.
