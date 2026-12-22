# New cart purchase dialog

Generated from [`data/ui/ui-d2-new-cart-dialog.json`](../../data/ui/ui-d2-new-cart-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Offers three cart types (object types 0x134 to 0x136) as radio options. The confirm button shows name and price of the current choice; confirming checks the money, asks a yes/no question and then pays and requests the cart.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-new-cart-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![New cart purchase dialog](../../svg/ui/ui-d2-new-cart-dialog.svg)

```mermaid
stateDiagram-v2
    state "Cart count check" as s0
    state "Message 0xf1∶ already 3 carts" as s1
    state "Returned without a form" as s2
    state "Form open" as s3
    state "Yes/no box 0xd9" as s4
    state "Form destroyed" as s5
    [*] --> s0
    s0 --> s1: call [carts ≥ 3]
    s1 --> s2: ok
    s0 --> s3: call
    s3 --> s3: opt0
    s3 --> s3: opt1
    s3 --> s3: opt2
    s3 --> s4: btn-buy [fundsOk]
    s3 --> s3: btn-buy
    s4 --> s5: answer [yes]
    s4 --> s3: answer [!yes]
    s3 --> s5: rmb
    s2 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Cart count check |  | initial | The player wants to buy a cart for a business; a business may own at most three. |  |
| Message 0xf1: already 3 carts |  | normal | The player is told that the business already has the maximum of three carts. |  |
| Returned without a form |  | final | No purchase is possible, so the dialog is not shown. |  |
| Form open |  | normal | Text 0xd8, confirm text 0xda refreshed every frame with eval_ObjektPreis2Credits(choice + 0x134, 100). Loop flags 0x677c7. Option clicks arrive as button actions 0x5e2 to 0x5e4. |  |
| Yes/no box 0xd9 |  | normal | The player is asked to confirm the purchase of the chosen cart at the shown price. |  |
| Form destroyed |  | final | d2_DestroyForm and d2_ClearRadioGroup. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Cart count check | call | `carts >= 3` | Message 0xf1: already 3 carts | The business already owns three carts, so the purchase is refused with a message. |  | `gm_CollectEntityCarts` `d2_ShowModalMessageBox` | `d2_ShowNewCartDialog.c:60` |
| 1 | Message 0xf1: already 3 carts | ok |  | Returned without a form | The player closes the message. |  |  | `d2_ShowNewCartDialog.c:63` |
| 2 | Cart count check | call |  | Form open | Fewer than three carts exist, so the three cart types are offered. | `choice = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` `d2_GetWindowListItem` `d2_DrawPanelFrame` `d2_CreateRadioGroup` `d2_SelectRadioGroup` | `d2_ShowNewCartDialog.c:65` |
| 3 | Form open | opt0 |  | Form open | The player selects the first cart type. | `choice = 0` |  | `d2_ShowNewCartDialog.c:83` |
| 4 | Form open | opt1 |  | Form open | The player selects the second cart type. | `choice = 1` |  | `d2_ShowNewCartDialog.c:83` |
| 5 | Form open | opt2 |  | Form open | The player selects the third cart type. | `choice = 2` |  | `d2_ShowNewCartDialog.c:83` |
| 6 | Form open | btn-buy | `fundsOk` | Yes/no box 0xd9 | The player can pay for the chosen cart and is asked to confirm. |  | `eval_ObjektPreis2Credits` `gm_CheckEntityStock` `main_GetLanguage` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_ShowNewCartDialog.c:96` |
| 7 | Form open | btn-buy |  | Form open | Not enough money: nothing visible happens in this function. |  | `eval_ObjektPreis2Credits` `gm_CheckEntityStock` | `d2_ShowNewCartDialog.c:97` |
| 8 | Yes/no box 0xd9 | answer | `yes` | Form destroyed | The player confirms: the price is moved from the player to the town, added to the player table entry field +0x50, the cart of the chosen type is requested for the business and the dialog closes. | `bought = 0x134 + choice` | `cm_RequestTransferCurrencyNoKill` `gm_GetEntityTableEntry` `cm_SendSellObjekt` `d2_DestroyForm` `d2_ClearRadioGroup` | `d2_ShowNewCartDialog.c:111` |
| 9 | Yes/no box 0xd9 | answer | `!yes` | Form open | The player answers no and returns to the cart selection. |  |  | `d2_ShowNewCartDialog.c:110` |
| 10 | Form open | rmb |  | Form destroyed | The player right clicks to leave without buying. |  | `d2_DestroyForm` `d2_ClearRadioGroup` | `d2_ShowNewCartDialog.c:139` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `opt0` | Option 0 clicked | The player clicks the first cart type. |
| `opt1` | Option 1 clicked | The player clicks the second cart type. |
| `opt2` | Option 2 clicked | The player clicks the third cart type. |
| `btn-buy` | Confirm button (action 2) | The player presses the button that shows the cart name and price. |
| `answer` | Yes/no box answered | The player answers the yes/no message box. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `carts` | input | int | 0 | 0..3 | gm_CollectEntityCarts(building, 0). |
| `choice` | internal | int | 0 | 0..2 | Chosen option 0 to 2. |
| `fundsOk` | input | bool | 1 |  | gm_CheckEntityStock(player, price, town) != 0. |
| `yes` | input | bool | 1 |  | d2_ShowModalMessageBox(text 0xd9, 0x101) != 0. |
| `bought` | output | int | 0 |  | Object type requested, 0 for none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowNewCartDialog` | C source | RELOC | GOLDTL `0x005b9980` | [`d2_ShowNewCartDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowNewCartDialog.c) |

## Notes

- The confirm action code is 0 in GOLD and 2 in GOLDTL and GOLDDETL. GOLDDETL (0x0059c180) has status NEAR_MATCHING; GOLDTL and GOLD match, so the C body was used.
