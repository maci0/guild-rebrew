# New game: distribute talent points

Generated from [`data/ui/ui-d2-choose-talent-dialog.json`](../../data/ui/ui-d2-choose-talent-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Five talent bars with minus and plus buttons and a pool of 126 points in steps of 21. The accept item is enabled only when the pool is empty.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-talent-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 5 | 8 | `local v_len` |

Reviewed: a second reader compared every transition with the code.

![New game: distribute talent points](../../svg/ui/ui-d2-choose-talent-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Points left" as s1
    state "Pool empty" as s2
    state "Returned 1" as s3
    state "Returned 0" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-plus [pool == 21 && row_value ＜ 126]
    s1 --> s1: click-plus [row_value ＜ 126]
    s1 --> s1: click-minus [row_value ＞ row_min && pool ＜ 126]
    s2 --> s1: click-minus [row_value ＞ row_min]
    s2 --> s3: click-accept
    any_state --> s4: click-cancel
    any_state --> s4: right-click
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Points left |  | normal | Bars are redrawn after every plus or minus click. Minus is disabled at the minimum, plus at 126 or with an empty pool. |  |
| Pool empty |  | normal | Accept item enabled. |  |
| Returned 1 |  | final | Talent bytes go to the menu player setup at +0x50. Setup bytes 0 and 1 are mapped from the two favoured talent indexes. |  |
| Returned 0 |  | final | The player left without confirming the talents. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Points left | Before the form opens, the talent values in the global table at 0x7e1fd8 are zeroed, the two favoured talents (indexes in st[4] and st[5]) get 63 points each, and the result is written back. That written-back table is also the minimum the minus buttons compare with. | `pool = 126`<br>`accept_enabled = 0`<br>`ret = 0` | `d2_LoadForm` `d2_InitWindowBounds` `main_RunFrameLoop` | `0x0053b1b0` |
| 1 | Points left | click-plus | `pool == 21 && row_value < 126` | Pool empty | The player spends the last points. | `pool = 0`<br>`accept_enabled = 1` |  | `0x0053b5eb` |
| 2 | Points left | click-plus | `row_value < 126` | Points left | The player raises a talent by one step. | `pool -= 21` |  | `0x0053b5eb` |
| 3 | Points left | click-minus | `row_value > row_min && pool < 126` | Points left | The player lowers a talent and gets the points back. | `pool += 21` |  | `0x0053b61d` |
| 4 | Pool empty | click-minus | `row_value > row_min` | Points left | The player takes points back, so there is something to spend again. | `pool = 21`<br>`accept_enabled = 0` |  | `0x0053b61d` |
| 5 | Pool empty | click-accept |  | Returned 1 | The player confirms the distribution. | `ret = 1` |  | `0x0053b4e6` |
| 6 | any state | click-cancel |  | Returned 0 | The player presses the cancel button. |  |  | `0x0053b4fc` |
| 7 | any state | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  |  | `0x0053b2ab` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseTalentDialog() | The game calls this function. |
| `click-plus` | Plus button (action 0x51a) | The player clicks this control of the dialog. |
| `click-minus` | Minus button (action 0x519) | The player clicks this control of the dialog. |
| `click-accept` | Accept (action 2) | The player presses the accept button. d2_DialogButtonAction is 2 (0 in the GOLD build). |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `row_value` | input | int | 63 | 0..126 | Value of the talent whose button was clicked. |
| `row_min` | input | int | 0 | 0 = other talent, 63 = favoured talent | Starting value of the clicked talent, kept in the global table at 0x7e1fd8: 63 for the two favoured talents (126 if both indexes name the same talent), 0 for the others. Minus cannot take a talent below it. |
| `pool` | internal | int | 126 | 0..126 | Local v_len: unspent points. |
| `accept_enabled` | output | bool | 0 |  | d2_SetElementEnabled state of the accept item (text 0x1ae4). |
| `ret` | output | int | 0 |  | Return value: 1 when accepted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseTalentDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0053b1b0` | [`d2_RunChooseTalentDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseTalentDialog.c) |

## Notes

- The C body has status SIZE_MISMATCH in all three editions. Read from GoldTL 0x0053b1b0; it agrees with the C body.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Natively the plus test is only pool > 0 (0x0053b5eb) and the minus test is value above the minimum table entry (0x0053b61d). The limits of 126 are enforced by disabling the buttons during redraw (0x0053b44c).
- Enter (scancode 0x1c) also accepts, but only in a frame with a button action, and without testing the pool (0x0053b4eb).
- Accept mapping, jump tables 0x0053b688 and 0x0053b69c: favoured talent 0 to 4 gives setup byte 0 = 0x1c, 0x31, 4, 0x37, 0x10 and setup byte 1 = 0x1c, 0x25, 4, 0, 0x49.
- Loop flags 0x12d6. GOLD uses accept action 0.
