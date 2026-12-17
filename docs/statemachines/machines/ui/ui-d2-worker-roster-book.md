# Worker roster book (GOLD)

Generated from [`data/ui/ui-d2-worker-roster-book.json`](../../data/ui/ui-d2-worker-roster-book.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

GOLD: the book in which the player manages the workers of a building, hires and fires them, sets wages and can hire Soeldner (mercenaries). It runs as a modal loop over a 3D book whose pages are turned with the arrow keys or the page buttons. On exit the wage gauges are sent to the server and the book closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-worker-roster-book)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 10 |  |

![Worker roster book (GOLD)](../../svg/ui/ui-d2-worker-roster-book.svg)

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
    s1 --> s1: page-action
    s1 --> s3: [close_requested]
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
| 0 | Book closed | enter |  | Book open | The book opens with its page forms. The set up code before the loop was not verified. |  | `d2_OpenBook` | `0x005aacd0` |
| 1 | Book open | right-click | `tutorial_allows_close` | Book open | The player right-clicks to put the book away. During the tutorial this is only accepted when the current lesson allows it. | `close_requested = 1` | `d2_CanCloseWindowDuringTutorial` | `0x005ab218` |
| 2 | Book open | right-click |  | Book open | The tutorial does not allow closing the book yet. The click is ignored. |  |  | `0x005ab218` |
| 3 | Book open | key-right |  | Book open | The player turns to the next pages. |  | `d2_TurnBookPagesForward` | `0x005ab218` |
| 4 | Book open | key-left |  | Book open | The player turns back to the previous pages. |  | `d2_TurnBookPagesBack` | `0x005ab218` |
| 5 | Book open | page-button |  | Book open | The player clicks a page corner. The book turns the pages with its animation. |  | `d2_HandleBookPageButton` `d2_UpdatePagedPanel` | `0x005ab218` |
| 6 | Book open | soeldner-button |  | Mercenary amount prompt | The player wants to hire mercenaries. The amount prompt opens on top of the book. |  | `d2_PromptSoeldnerAmountDialog` | `0x005ab4f7` |
| 7 | Mercenary amount prompt | prompt-closed |  | Book open | The prompt closed. What the book does with the amount (the code after 0x005ab4f7) was not verified. A credit move call exists in that region. |  | `cm_RequestMoveCredits` | `0x005ab4f7` |
| 8 | Book open | page-action |  | Book open | The player uses a button on a page. Hire and fire requests are sent to the server and the person slots are refreshed. Which button does what was not verified. |  | `cm_RequestCopyEntityData` `cm_SendCopyEntityData` `d2_PopulateBookActionGauge` | `0x005ab275` |
| 9 | Book open | automatic | `close_requested` | Book put away | The loop ends. The radio group is released, the two gauge values are sent as an attribute change, the tutorial is told, the book closes and the camera returns to the room. | `wages_sent = 1` | `d2_ClearRadioGroup` `cm_BeginPacketFieldDelta` `cm_RequestChangeAttribute` `d2_DispatchTutorialInput` `d2_CloseBook` `d3_EndCameraAndUiMode` | `0x005ac1ba` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenWorkerRosterBook(building) | The player clicks the roster book in a building. |
| `right-click` | Right mouse button released | The right button flag g_14673a0 is nonzero. |
| `key-right` | Right arrow key | Scancode 0xcd. |
| `key-left` | Left arrow key | Scancode 0xcb. |
| `page-button` | Page corner button | A button action handled by d2_HandleBookPageButton. |
| `soeldner-button` | Soeldner (mercenary) button | The button whose handler calls d2_PromptSoeldnerAmountDialog at 0x005ab4f7. |
| `prompt-closed` | Amount prompt returns | d2_PromptSoeldnerAmountDialog returned an amount or 0. |
| `page-action` | Other button on a page | Any other button action of the book pages (hire, fire, assign). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tutorial_allows_close` | input | bool | 1 |  | d2_CanCloseWindowDuringTutorial() returned 1. |
| `close_requested` | internal | int | 0 | 0..1 | Close flag at 0x6f22a0 (d2_DialogCloseRequested in GOLD). |
| `wages_sent` | output | bool | 0 |  | The two gauge values were sent with cm_RequestChangeAttribute on exit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenWorkerRosterBook` | native disassembly | SIZE_MISMATCH | GOLD `0x005aacd0` | [`d2_OpenWorkerRosterBook.c`](../../../../src/Develop/Units/d2.v1/d2_OpenWorkerRosterBook.c) |

## Sub-machines

- [Book page person slot state](ui-d2-book-action-gauge.md): A person slot on a book page (for example in the worker roster) shows who fills a post. Each refresh sets its state: busy while the building runs the related action, assigned when a person is in the slot, empty otherwise.

## Notes

- GOLD only (Europa1400Gold.exe, 5520 bytes). The C body is truncated and has status SIZE_MISMATCH, so this machine is read from native code.
- Verified natively: the loop frame 0x005ab218 to 0x005ac1b4 (right button test with d2_CanCloseWindowDuringTutorial, the calls fcn.005aaaf0, d2_UpdatePagedPanel and d2_HandleBookPageButton, scancodes 0xcd and 0xcb, the button action global 0xf8a668 and current element 0x5fe710), the call of d2_PromptSoeldnerAmountDialog at 0x005ab4f7, the calls of d2_PopulateBookActionGauge at 0x005abb12 and 0x005abb33, and the exit sequence from 0x005ac1ba to the tail jump into d3_EndCameraAndUiMode after d2_CloseBook at 0x005ac247.
- Unverified remainder: the set up code 0x005aacd0 to 0x005ab218 (form and page creation), and the branch conditions of the button handlers between 0x005ab275 and 0x005ac16d. For that range only the call sites named above are known. Which element id triggers which request, the guards on money and worker counts, and the use of the mercenary amount are not established.
- The exact instruction addresses of the key tests inside the loop were not recorded. Those transitions cite the loop start 0x005ab218.
