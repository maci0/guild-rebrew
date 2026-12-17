# Lager Meister Fern-Einkauf (long distance purchase)

Generated from [`data/ai/ai-meister-trade-fern-einkauf.json`](../../data/ai/ai-meister-trade-fern-einkauf.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

ai_MeisterTradeFernEinkauf is the purchase led trade routine of the Lager (warehouse) master. For every cart in ai_TradeCartList it sells the cart's load, lists up to three purchases starting with the first resource request, moves credits between town accounts to cover them, adds matching sale goods and sends a kind 0x0b trade message. It advances one cart per loop pass inside a single call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-trade-fern-einkauf)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Lager Meister Fern-Einkauf (long distance purchase)](../../svg/ai/ai-meister-trade-fern-einkauf.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Cart loop" as s1
    state "Check cart" as s2
    state "Send kind 0x10 message" as s3
    state "Sell the cart's load" as s4
    state "List purchases" as s5
    state "Move credits for indexes 1..3" as s6
    state "Add sale goods" as s7
    state "Abort flag clear?" as s8
    state "Send kind 0x0b trade message" as s9
    [*] --> s0
    s0 --> s0: call [!first_request_value_positive]
    s0 --> s0: call [first_request_quantity == 0]
    s0 --> s1: call
    s1 --> s0: [cart_index ≥ cart_count]
    s1 --> s2: cart
    s2 --> s3: [cart_byte12 ＜ 0x21]
    s2 --> s4
    s3 --> s1
    s4 --> s5
    s5 --> s6
    s6 --> s7
    s7 --> s8
    s8 --> s1: [abort_flag]
    s8 --> s9
    s9 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The warehouse master is not running this routine. |  |
| Cart loop |  | normal | Runs while cart_index is below ai_TradeCartCount. |  |
| Check cart |  | choice | The condition of the current cart decides whether it can go on a trip. |  |
| Send kind 0x10 message |  | normal | Type 0x10, +0x58 cart id, +0x64 = 5, +0x5c = 100 minus cart byte +0x12, time stamp plus 10 through gm_AddTime. Entry: `msg_type = 0x10`. |  |
| Sell the cart's load |  | normal | Every cart position with a nonzero quantity is sold with cm_SendSellObjekt(-1, cart inventory id, goods, quantity, town, season price). The integer season price of one unit is added to ai_spending_budget and the position is zeroed. |  |
| List purchases |  | normal | If ai_ResourceRequests[0] has a goods id, purchase line 0 is that good from its supplier (+0x08) with quantity min(cart capacity, first request quantity). Further records are scanned while their float +0x20 is not above 0 and fewer than 3 lines exist: a record with the same supplier entity id, nonzero +0x34 and a supplier adds a line with min(cart capacity, +0x34). For a supplier record whose first byte is 'G', quantity times price (+0x1c) is added to a total indexed by the supplier's field +0x65. |  |
| Move credits for indexes 1..3 |  | normal | For index 1 to 3: have = gm_QueryEntitySum(owner record field at 0x7f4e18, index). If have is below the total, total * 9 / 8 is moved to that index and 1.03 times the amount is taken with index gm_ActiveTownIndex. Else if have is above twice the total, the surplus have minus total * 9 / 8 is moved the other way. Each case is wrapped in cm_SendLogAction and cm_SendTraceEnd with the tag "Fernhaendler" (long distance trader). |  |
| Add sale goods |  | normal | While fewer than 3 sale lines exist, goods plans are scanned while their float +0x34 is not above 0. A plan whose holder (+0x14) has the entity id of purchase line 0's supplier and whose field +0x4c is nonzero is loaded into every empty cart lane with cm_SendSellObjekt(cart inventory, warehouse, goods, min(capacity, +0x4c), town, 0), one sale line per lane. |  |
| Abort flag clear? |  | choice | The trip is prepared. Only the global abort flag can still stop it. | [Trade message gate and per tick counter](ai-meister-trade-dispatch-counter.md) |
| Send kind 0x0b trade message |  | normal | The cart leaves to buy and sell goods in another town. The trade message of kind 0x0b (HE_AI_WATCH_TRANSPORT) carries the cart id at +0x58, the first sale target or else the first purchase supplier at +0x5c, and the Meister entity id at +0x60. Entry: `msg_type = 0x0b`, `dispatched++`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `!first_request_value_positive` | Idle | The most wanted resource has no positive value, so there is no reason to buy. | `ret = 0`<br>returns `0` |  | `0x0048c5da` |
| 1 | Idle | call | `first_request_quantity == 0` | Idle | The most wanted resource is needed in quantity zero; nothing to buy. | `ret = 0`<br>returns `0` |  | `0x0048c5e6` |
| 2 | Idle | call |  | Cart loop | There is something worth buying; the master goes through its carts. | `cart_index = 0`<br>`msg_type = 0`<br>`msg_skip = 0`<br>`ret = 0` | `gm_CollectBuildingStock` | `0x0048c5ff` |
| 3 | Cart loop | automatic | `cart_index >= cart_count` | Idle | Every cart of the warehouse is on its way, in repair or left at home, so the master is done. The routine returns 1. | `ret = 1`<br>returns `1` |  | `0x0048cd93` |
| 4 | Cart loop | cart |  | Check cart | The next cart is looked at with an empty message. | `msg_type = 0`<br>`msg_skip = 0` |  | `0x0048c620` |
| 5 | Check cart | automatic | `cart_byte12 < 0x21` | Send kind 0x10 message | The cart's condition is below 33: it is sent to repair (Objekt-Reparatur, action 0x10) instead of trading. |  |  | `0x0048c63c` |
| 6 | Check cart | automatic |  | Sell the cart's load | The cart is fit for a trip. It is marked to be skipped when more trade trips run than the town allows. | `msg_skip = active_trades > max_trades` | `he_CountActiveTradeActions` `ai_GetMaxActiveTradeActions` `gm_CalcEntityInventoryStats` `gm_QueryEntities` | `0x0048c705` |
| 7 | Send kind 0x10 message | automatic |  | Cart loop | The repair is ordered; the next cart follows. | `cart_index++` | `gm_AddTime` `cm_SendCopyEntityData` | `0x0048c6e6` |
| 8 | Sell the cart's load | automatic |  | List purchases | The cart is empty and the proceeds are booked; now the shopping list is made. |  | `gm_GetSeasonPrice` `cm_SendSellObjekt` | `0x0048c90d` |
| 9 | List purchases | automatic |  | Move credits for indexes 1..3 | Up to three purchases from one supplier are listed and their cost per account is known. |  | `gm_GetStorageSlotCapacity` | `0x0048ca4c` |
| 10 | Move credits for indexes 1..3 | automatic |  | Add sale goods | The accounts hold enough credit for the purchases; the cart's free room is used for sales. |  | `gm_QueryEntitySum` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendTraceEnd` | `0x0048cb76` |
| 11 | Add sale goods | automatic |  | Abort flag clear? | Goods the same trade partner wants are on board. |  | `gm_GetStorageSlotCapacity` `cm_SendSellObjekt` | `0x0048ccd6` |
| 12 | Abort flag clear? | automatic | `abort_flag` | Cart loop | The global abort flag is set, so the prepared trip is not sent. | `cart_index++` |  | `0x0048cd68` |
| 13 | Abort flag clear? | automatic |  | Send kind 0x0b trade message | The trip is released; the message is filled in and sent. |  |  | `0x0048cd6a` |
| 14 | Send kind 0x0b trade message | automatic |  | Cart loop | The trade trip (action 0x0b, HE_AI_WATCH_TRANSPORT) is ordered and counted; the next cart follows. | `cart_index++` | `cm_SendCopyEntityData` | `0x0048cd6f` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_MeisterTradeFernEinkauf(meister, warehouse) | Called from ai_CalcMeisterLager. |
| `cart` | process next cart | One pass of the cart loop. In the game all passes run inside the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `first_request_value_positive` | input | bool | 1 |  | Float at +0x20 of ai_ResourceRequests[0] (0x100b0e0) is above 0. |
| `first_request_quantity` | input | int | 10 | 0..999 | Field +0x34 of ai_ResourceRequests[0] (0x100b0f4). |
| `cart_count` | input | int | 2 | 0..16 | ai_TradeCartCount (0x100e74c). |
| `cart_byte12` | input | int | 100 | 0..100 | Unsigned byte +0x12 of the current cart. |
| `active_trades` | input | int | 0 | 0..64 | Result of he_CountActiveTradeActions. |
| `max_trades` | input | int | 5 | 5..16 | Result of ai_GetMaxActiveTradeActions. |
| `abort_flag` | input | bool | 0 |  | ai_MeisterTradeAbortFlag (0x100b0a4). |
| `cart_index` | internal | int | 0 |  | Loop index into ai_TradeCartList (0x100dbc0). |
| `msg_type` | output | int | 0 | 0 = none, 11 = 0x0b trade, 16 = 0x10 cart message | Byte +4 of the last message sent. |
| `msg_skip` | output | bool | 0 |  | Byte +0x9d of the trade message. |
| `dispatched` | output | int | 0 |  | ai_DispatchedTradeCount (0x772620). |
| `ret` | output | int | 0 |  | Return value: 0 when the entry test fails, else 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTradeFernEinkauf` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0048c5b0` | [`ai_MeisterTradeFernEinkauf.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTradeFernEinkauf.c) |

## Notes

- The control skeleton was read from GOLDTL 0x48c5b0 to 0x48cdad: branches, call targets, global references and constant stores. The credit amounts (9 / 8, 1.03) and the argument order of cm_RequestMoveCredits are taken from the reconstructed C; natively only the calls and the two comparisons at 0x48ca7d and 0x48cadf were confirmed.
- Unlike ai_MeisterTrade this routine has no sent flag: every cart that passes the byte +0x12 test gets a kind 0x0b message unless the abort flag is set.
- The purchase line count is reset for each cart (0x48c924). The sale line count at [esp+0x14] is zeroed once at entry (0x48c5cd) and written back at 0x48ccd2, so it carries over from cart to cart and a later cart adds no sale lines once it reaches 3.
- The cart position loop also searches ai_ResourceRequests for the goods id (0x48c7c6 to 0x48c7e2) but the result is not used by any later branch.
- The index 1..3 in the credit step is a town region index, the same kind of value as gm_ActiveTownIndex: gm_QueryEntitySum(stock, k) (RELOC, spiel.c:6096) sums the money objects whose type is the currency word of entry k of gm_TownRegionTable (stride 0x2f4), and gm_AmountToUnits converts with the same entry. The purchase totals are summed per currency from the supplier building's +0x65 field. So the step is a currency exchange: when the warehouse holds too little of town k's currency it receives 9/8 of the need in that currency and pays 1.03 times that number in the active town's currency; with more than twice the need it changes the surplus back.
- GOLDDETL holds the function at 0x0047b480. Only the GOLDTL body was read.
