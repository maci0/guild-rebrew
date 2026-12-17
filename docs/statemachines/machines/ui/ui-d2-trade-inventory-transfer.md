# Trade panel: moving goods by click

Generated from [`data/ui/ui-d2-trade-inventory-transfer.json`](../../data/ui/ui-d2-trade-inventory-transfer.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Handel/Transport panel (carts, storage and trade)](ui-d2-trade-inventory-panel.md)

What one click in the trade panel does with the amounts the player has picked up. Goods can sit in three places (storage, cart cargo, character inventory); the place holding picked amounts is the source and the clicked place is the target.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-trade-inventory-transfer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 8 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![Trade panel: moving goods by click](../../svg/ui/ui-d2-trade-inventory-transfer.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for a click" as s0
    state "Storage to cart" as s1
    state "Storage to inventory" as s2
    state "Inventory to storage" as s3
    state "Inventory to cart" as s4
    state "Cart to storage" as s5
    state "Cart to inventory" as s6
    state "Refused with a message" as s7
    [*] --> s0
    s0 --> s7: click-cart [cartBusy]
    s0 --> s7: click-cart [storagePicked && !cartPicked && !deliver && !fr…]
    s0 --> s1: click-cart [storagePicked && !cartPicked]
    s0 --> s0: click-cart [!storagePicked && !invPicked && !cartPicked]
    s0 --> s4: click-cart [invPicked]
    s0 --> s3: click-storage [invPicked && free]
    s0 --> s7: click-storage [invPicked]
    s0 --> s7: click-inventory [storagePicked && !invPicked && !cartPicked && !…]
    s0 --> s2: click-inventory [storagePicked && !invPicked && !cartPicked]
    s0 --> s0: click-storage [cartPicked && !priced && !free]
    s0 --> s7: click-storage [cartPicked && !accepted]
    s0 --> s5: click-storage [cartPicked]
    s0 --> s6: click-inventory [cartPicked && !invPicked && (priced || free)]
    s1 --> s0: done
    s2 --> s0: done
    s3 --> s0: done
    s4 --> s0: done
    s5 --> s0: done
    s6 --> s0: done
    s7 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a click |  | initial | The player may pick amounts with the item controls and then click a target. |  |
| Storage to cart |  | normal | Picked storage goods are loaded on the clicked cart by ob_TransportFromLager. |  |
| Storage to inventory |  | normal | Picked storage goods go into the character inventory. |  |
| Inventory to storage |  | normal | Picked inventory goods are put into the storage, as much as fits (gm_eval_SlotVoll). |  |
| Inventory to cart |  | normal | Picked inventory goods are loaded on the clicked cart, as much as fits. |  |
| Cart to storage |  | normal | Picked cart cargo is unloaded into the storage; at a market or counter this is a sale. |  |
| Cart to inventory |  | normal | Picked cart cargo goes into the character inventory, limited by gm_CheckInventoryCapacity. |  |
| Refused with a message |  | normal | The click cannot be carried out and the player is told why. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a click | click-cart | `cartBusy` | Refused with a message | An occupied cart cannot be loaded or marked; the banner txt_TradeInventoryBannerText appears. |  | `d2_ShowStatusBanner` | `0x005bc314` |
| 1 | Waiting for a click | click-cart | `storagePicked && !cartPicked && !deliver && !free` | Refused with a message | Banner 0xee with the building name: the player has no right to move goods of this building. |  | `io_FormatTextBuffer` `d2_ShowStatusBanner` | `0x005bc363` |
| 2 | Waiting for a click | click-cart | `storagePicked && !cartPicked` | Storage to cart | The picked storage goods are loaded on the cart. One time in four the level bonus is passed as multiplier, otherwise 1.0. | `moved++` | `gm_QueryEntities` `d2_ClearSelectedControl` `gm_RandomFloat01` `ob_TransportFromLager` | `0x005bc370` |
| 3 | Waiting for a click | click-cart | `!storagePicked && !invPicked && !cartPicked` | Waiting for a click | With nothing picked up, clicking a cart marks or unmarks it for the cart buttons. |  |  | `0x005bc3fa` |
| 4 | Waiting for a click | click-cart | `invPicked` | Inventory to cart | The picked inventory goods are loaded on the cart, which also becomes marked. Native requires d2_DialogButtonAction != -1 (esi, loaded at 0x005bc182) and a held left button; see findings. | `moved++` | `gm_GetSeasonPrice` `gm_eval_SlotVoll` `cm_SendSellObjekt` | `0x005bc700` |
| 5 | Waiting for a click | click-storage | `invPicked && free` | Inventory to storage | In the own building the picked inventory goods are stored, if the storage accepts the good and has room. | `moved++` | `gm_GetSeasonPrice` `gm_eval_SlotVoll` `cm_SendSellObjekt` | `0x005bc494` |
| 6 | Waiting for a click | click-storage | `invPicked` | Refused with a message | Message box 0xef: inventory goods cannot be put into a storage that is not the player's own. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005bc5c1` |
| 7 | Waiting for a click | click-inventory | `storagePicked && !invPicked && !cartPicked && !deliver && !free` | Refused with a message | Banner 0xee: the player may not take goods out of this building. |  | `io_FormatTextBuffer` `d2_ShowStatusBanner` | `0x005bc625` |
| 8 | Waiting for a click | click-inventory | `storagePicked && !invPicked && !cartPicked` | Storage to inventory | The picked storage goods go to the character, with the same one in four bonus rule as for carts. | `moved++` | `d2_ClearSelectedControl` `gm_RandomFloat01` `ob_TransportFromLager` `io_ClearInputState` | `0x005bc632` |
| 9 | Waiting for a click | click-storage | `cartPicked && !priced && !free` | Waiting for a click | The storage neither buys nor belongs to the player, so the picked cart amounts are only reset. |  | `ResetDisplayCounters` `io_ClearInputState` | `0x005bcacf` |
| 10 | Waiting for a click | click-storage | `cartPicked && !accepted` | Refused with a message | Message box 0xeb with the name of the good: this storage does not take that good. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005bca90` |
| 11 | Waiting for a click | click-storage | `cartPicked` | Cart to storage | Every free cart unloads its picked cargo, as much as the storage holds. Price per unit: 0 in the own building, 0.9 times the season price at the market, season price times the building factor (float +0x49) elsewhere, and the season price of the counter town for import and export. If the lucky bonus would add at least one currency unit, the price is multiplied, banner 0xed shows the extra gain and a voice plays. The tutorial can veto each good (events 0x28 in stall mode, 0x26 in cart mode). | `moved++` | `gm_GetSeasonPrice` `gm_eval_SlotVoll` `gm_ConvertUnitsToAmount` `d2_DispatchTutorialEvent` `d2_DispatchTutorialInput` `cm_SendSellObjekt` `d2_ShowStatusBanner` `sb_PlayVoice` | `0x005bc240` |
| 12 | Waiting for a click | click-inventory | `cartPicked && !invPicked && (priced \|\| free)` | Cart to inventory | Picked cargo of every free cart goes to the character, as much as the character can carry, at price 0. | `moved++` | `gm_CheckInventoryCapacity` `cm_SendSellObjekt` `ResetDisplayCounters` `io_ClearInputState` | `0x005bcb82` |
| 13 | Storage to cart | done |  | Waiting for a click | The load order is sent; the grid is refreshed next frame. |  |  | `0x005bc1d7` |
| 14 | Storage to inventory | done |  | Waiting for a click | The inventory counters are zeroed and the click is consumed. |  |  | `0x005bc1d7` |
| 15 | Inventory to storage | done |  | Waiting for a click | The moved inventory controls are reset. |  |  | `0x005bc1d3` |
| 16 | Inventory to cart | done |  | Waiting for a click | The moved inventory controls are reset. |  |  | `0x005bc1d7` |
| 17 | Cart to storage | done |  | Waiting for a click | All counters are cleared and the click is consumed. |  | `ResetDisplayCounters` `io_ClearInputState` | `0x005bcacf` |
| 18 | Cart to inventory | done |  | Waiting for a click | All counters are cleared and the click is consumed. |  |  | `0x005bcd16` |
| 19 | Refused with a message | done |  | Waiting for a click | The message is shown and nothing moved. |  |  | `0x005bc1d3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `click-cart` | Click a cart | The player clicks the picture of a cart in the list. |
| `click-storage` | Click the storage side | The player clicks into the panel window holding the storage grid. |
| `click-inventory` | Click the inventory window | The player clicks into the inventory window of the character. |
| `done` | Transfer handled | The commands are sent and the frame goes on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `storagePicked` | input | bool | 0 |  | Frame field v38: amounts are picked in the storage grid. |
| `cartPicked` | input | bool | 0 |  | has_cart_selection: amounts are picked on cart cargo places. |
| `invPicked` | input | bool | 0 |  | has_active_item_slots: amounts are picked in the character inventory. |
| `free` | input | bool | 1 |  | The storage is the player's own (v4c). |
| `deliver` | input | bool | 0 |  | The player may deliver to this storage (v3c). |
| `priced` | input | bool | 0 |  | Transfers are sales at a price (v40). |
| `cartBusy` | input | bool | 0 |  | The clicked cart is occupied (cart byte +0x20, mask 1). |
| `accepted` | input | bool | 1 |  | The storage accepts this good: no filter object 0xff exists or it lists the good. |
| `lucky` | input | bool | 0 |  | gm_RandomFloat01() < 0.25: this transfer gets the level bonus of the player as a price multiplier. |
| `moved` | output | int | 0 |  | Transfers started in this visit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTradeInventoryPanel` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005ba910` | [`d2_RunTradeInventoryPanel.c`](../../../../src/Develop/Units/d2.v1/d2_RunTradeInventoryPanel.c) |

## Findings

Native code differs from the recovered C source here.

- d2_RunTradeInventoryPanel.c:1452 skips the inventory to cart transfer when f.v3c (the deliver flag, only ever 0 or 1) is -1; native GOLDTL 0x005bc700 compares esi, which holds d2_DialogButtonAction loaded at 0x005bc182, with -1, so the transfer needs a dialog button action on the cart. The function is SIZE_MISMATCH.

## Notes

- Reversed from the native GOLDTL code (status SIZE_MISMATCH); src references are native addresses. The C body in the repository mirrors the native control flow and was used as a reading aid.
- The three picked flags are inferred names: v38 is the result of the storage grid sync functions, has_cart_selection comes from the cart cargo controls and has_active_item_slots from d2_UpdateActiveItemSlots.
- Cart clicks arrive as dialog button actions on the cart control; storage and inventory clicks are tested through d2_HoveredWindow with io_LeftButtonClicked or io_LeftButtonPressed. The cart to inventory case tests the current element against the inventory window id at 0x6abb00.
- cm_SendSellObjekt is called as (target, source, good, amount, town, price) in the other three calls of the C mirror. The native cart to inventory call (0x005bcc4b to 0x005bcc71) passes (local player entity, id of the cart's entity of type 0x1dd from gm_QueryEntities(cart +0x14, 1, 0, 0x1dd), good, amount after gm_CheckInventoryCapacity, town, 0), and so does the C mirror.
- In cart to storage, a refused good shows its message and the loop continues with the next cargo place, so one click can both move and refuse.
- Each cargo control stands for the good given by its image id (control +8) minus 0xdf: the cart list sets the image to good + 0xdf (0x005bba82, 0x005bbb57, 0x005bbd5e) and the transfers subtract 0xdf again (0x005bc2c0, 0x005bcbf1, 0x005bcf2b).
