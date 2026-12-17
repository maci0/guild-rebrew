# Lager Meister city stock rebalance

Generated from [`data/ai/ai-rebalance-city-stock.json`](../../data/ai/ai-rebalance-city-stock.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

ai_RebalanceCityStock is the sale led trade routine of the Lager (warehouse) master. For every cart in ai_TradeCartList it sells the cart's load, loads the first goods plan and further matching plans as sale lines, lists purchases from the same trade partner, moves credits between town accounts and sends a kind 0x0b trade message.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-rebalance-city-stock)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 11 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Lager Meister city stock rebalance](../../svg/ai/ai-rebalance-city-stock.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Cart loop" as s1
    state "Check cart" as s2
    state "Send kind 0x10 message" as s3
    state "Sell the cart's load" as s4
    state "Load the first goods plan" as s5
    state "Load further goods plans" as s6
    state "List purchases" as s7
    state "Move credits for indexes 1..3" as s8
    state "Abort flag clear?" as s9
    state "Send kind 0x0b trade message" as s10
    [*] --> s0
    s0 --> s0: call [!first_plan_value_positive]
    s0 --> s0: call [first_plan_quantity == 0]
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
    s8 --> s9
    s9 --> s1: [abort_flag]
    s9 --> s10
    s10 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The warehouse master is not running this routine. |  |
| Cart loop |  | normal | Runs while cart_index is below ai_TradeCartCount. |  |
| Check cart |  | choice | The condition of the current cart decides whether it can go on a trip. |  |
| Send kind 0x10 message |  | normal | Type 0x10, +0x58 cart id, +0x64 = 5, +0x5c = 100 minus cart byte +0x12, time stamp plus 10 through gm_AddTime. Entry: `msg_type = 0x10`. |  |
| Sell the cart's load |  | normal | Every cart position with a nonzero quantity is sold with cm_SendSellObjekt(-1, cart inventory id, goods, quantity, town, season price). The integer season price of one unit is added to ai_spending_budget and the position is zeroed. |  |
| Load the first goods plan |  | normal | The cart is loaded with the good that is most worth selling. cm_SendSellObjekt(cart inventory, warehouse, plan 0 goods id, min(cart capacity, plan 0 field +0x4c), town, 0) moves it. The good becomes a sale line with the entity id of the plan's holder (+0x14) and occupies cart lane 0. |  |
| Load further goods plans |  | normal | Plans from index 1 are scanned while fewer than 3 sale lines exist and their float +0x34 is not above 0. A plan whose holder (+0x14) entity id equals the first purchase slot of the message (+0x70) and whose field +0x4c is nonzero is loaded into every empty cart lane with min(capacity, +0x4c), one sale line per lane. |  |
| List purchases |  | normal | The four totals are zeroed. Resource requests are scanned while fewer than 3 purchase lines exist and their float +0x20 is not above 0. A record whose supplier (+0x08) has the entity id of sale line 0's holder and whose field +0x34 is nonzero adds a purchase line with min(cart capacity, +0x34). For a supplier record whose first byte is 'G', quantity times price (+0x1c) is added to the total indexed by the supplier's field +0x65. |  |
| Move credits for indexes 1..3 |  | normal | Same step as in ai_MeisterTradeFernEinkauf: compare gm_QueryEntitySum with the total, move total * 9 / 8 in when short, move the surplus out when above twice the total, with the log tag "Fernhaendler" (long distance trader). |  |
| Abort flag clear? |  | choice | The trip is prepared. Only the global abort flag can still stop it. | [Trade message gate and per tick counter](ai-meister-trade-dispatch-counter.md) |
| Send kind 0x0b trade message |  | normal | The cart leaves to sell the surplus and to buy on the same trip. The trade message of kind 0x0b (HE_AI_WATCH_TRANSPORT) carries the cart id at +0x58, the first sale target or else the first purchase supplier at +0x5c, and the Meister entity id at +0x60. Entry: `msg_type = 0x0b`, `dispatched++`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `!first_plan_value_positive` | Idle | The best sale good has no positive value, so there is no reason to sell. | `ran = 0` |  | `0x0048cdda` |
| 1 | Idle | call | `first_plan_quantity == 0` | Idle | The best sale good has quantity zero; nothing to sell. | `ran = 0` |  | `0x0048cde6` |
| 2 | Idle | call |  | Cart loop | There is something worth selling; the master goes through its carts. | `cart_index = 0`<br>`msg_type = 0`<br>`msg_skip = 0`<br>`ran = 1` | `gm_CollectBuildingStock` | `0x0048cdff` |
| 3 | Cart loop | automatic | `cart_index >= cart_count` | Idle | Every cart of the warehouse is on its way, in repair or left at home, so the master is done. |  |  | `0x0048d5e8` |
| 4 | Cart loop | cart |  | Check cart | The next cart is looked at with an empty message. | `msg_type = 0`<br>`msg_skip = 0` |  | `0x0048ce18` |
| 5 | Check cart | automatic | `cart_byte12 < 0x21` | Send kind 0x10 message | The cart's condition is below 33: it is sent to repair (Objekt-Reparatur, action 0x10) instead of trading. |  |  | `0x0048ce34` |
| 6 | Check cart | automatic |  | Sell the cart's load | The cart is fit for a trip. It is marked to be skipped when more trade trips run than the town allows. | `msg_skip = active_trades > max_trades` | `he_CountActiveTradeActions` `ai_GetMaxActiveTradeActions` `gm_CalcEntityInventoryStats` `gm_QueryEntities` | `0x0048cefd` |
| 7 | Send kind 0x10 message | automatic |  | Cart loop | The repair is ordered; the next cart follows. | `cart_index++` | `gm_AddTime` `cm_SendCopyEntityData` | `0x0048cede` |
| 8 | Sell the cart's load | automatic |  | Load the first goods plan | The cart is empty and the proceeds are booked; it can be loaded again. |  | `gm_GetSeasonPrice` `cm_SendSellObjekt` | `0x0048d105` |
| 9 | Load the first goods plan | automatic |  | Load further goods plans | The best sale good is on board and fixes the trade partner. |  | `gm_GetStorageSlotCapacity` `cm_SendSellObjekt` | `0x0048d185` |
| 10 | Load further goods plans | automatic |  | List purchases | Further goods were considered for the rest of the cart. |  | `gm_GetStorageSlotCapacity` `cm_SendSellObjekt` | `0x0048d310` |
| 11 | List purchases | automatic |  | Move credits for indexes 1..3 | Up to three purchases from the same partner are listed and their cost per account is known. |  | `gm_GetStorageSlotCapacity` | `0x0048d3fb` |
| 12 | Move credits for indexes 1..3 | automatic |  | Abort flag clear? | The accounts hold enough credit for the purchases. |  | `gm_QueryEntitySum` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendTraceEnd` | `0x0048d525` |
| 13 | Abort flag clear? | automatic | `abort_flag` | Cart loop | The global abort flag is set, so the prepared trip is not sent. | `cart_index++` |  | `0x0048d5bd` |
| 14 | Abort flag clear? | automatic |  | Send kind 0x0b trade message | The trip is released; the message is filled in and sent. |  |  | `0x0048d5bf` |
| 15 | Send kind 0x0b trade message | automatic |  | Cart loop | The trade trip (action 0x0b, HE_AI_WATCH_TRANSPORT) is ordered and counted; the next cart follows. | `cart_index++` | `cm_SendCopyEntityData` | `0x0048d5c4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_RebalanceCityStock(o, req) | Called from ai_CalcMeisterLager. |
| `cart` | process next cart | One pass of the cart loop. In the game all passes run inside the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `first_plan_value_positive` | input | bool | 1 |  | Float at +0x34 of ai_ProductionGoodsPlans[0] (0x100d0f4) is above 0. |
| `first_plan_quantity` | input | int | 10 | 0..999 | Field +0x4c of ai_ProductionGoodsPlans[0] (0x100d10c). |
| `cart_count` | input | int | 2 | 0..16 | ai_TradeCartCount (0x100e74c). |
| `cart_byte12` | input | int | 100 | 0..100 | Unsigned byte +0x12 of the current cart. |
| `active_trades` | input | int | 0 | 0..64 | Result of he_CountActiveTradeActions. |
| `max_trades` | input | int | 5 | 5..16 | Result of ai_GetMaxActiveTradeActions. |
| `abort_flag` | input | bool | 0 |  | ai_MeisterTradeAbortFlag (0x100b0a4). |
| `cart_index` | internal | int | 0 |  | Loop index into ai_TradeCartList (0x100dbc0). |
| `msg_type` | output | int | 0 | 0 = none, 11 = 0x0b trade, 16 = 0x10 cart message | Byte +4 of the last message sent. |
| `msg_skip` | output | bool | 0 |  | Byte +0x9d of the trade message. |
| `dispatched` | output | int | 0 |  | ai_DispatchedTradeCount (0x772620). |
| `ran` | output | bool | 0 |  | The entry test passed. Native returns 1 after the cart loop (0x48d5ee) and 0 when the entry test fails (0x48d5fc); ai_CalcMeisterLager ignores the value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RebalanceCityStock` | native disassembly | NEAR_MATCHING | GOLDTL `0x0048cdb0` | [`ai_RebalanceCityStock.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RebalanceCityStock.c) |

## Findings

Native code differs from the recovered C source here.

- ai_RebalanceCityStock.c:90 declares the function void and returns nothing (lines 115, 118, 379); native GOLDTL returns 1 after the cart loop (0x0048d5ee) and 0 when the entry test fails (0x0048d5fc). The callers in ai_CalcMeisterLager.c (lines 145 and 153) ignore the value, so game behaviour is the same.

## Notes

- The control skeleton was read from GOLDTL 0x48cdb0 to 0x48d602: branches, call targets, global references and constant stores. The credit amounts (9 / 8, 1.03), the argument order of cm_RequestMoveCredits are taken from the reconstructed C.
- The more-sales step reads the first purchase slot (+0x70) at 0x48d1fa. That slot is set to -1 at the start of each cart pass (0x48cf0b to 0x48cf30) and purchase lines are written only later (from 0x48d333), so the test compares the holder id with -1. The purchase step reads the first sale slot (+0x64) at 0x48d361.
- Both line counters are zeroed once at entry (sale lines at [esp+0x1c], purchase lines at [esp+0x18], 0x48cdcd and 0x48cdd1) and never reset inside the cart loop, so they carry over from cart to cart. The first-sale step still writes a sale line for each cart.
- The debug format strings used here are the ones naming ai_MeisterTradeFernEinkauf (0x67e918 and 0x67e8c0); the function has no strings of its own.
- Every cart that passes the byte +0x12 test gets a kind 0x0b message unless the abort flag is set. There is no sent flag.
- GOLD holds the function at 0x0048d800 and GOLDDETL at 0x0047bc80. Only the GOLDTL body was read.
