# AI Meister general trade (request type 0x116)

Generated from [`data/ai/ai-meister-trade-allgemein.json`](../../data/ai/ai-meister-trade-allgemein.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

ai_MeisterTradeAllgemein (general Meister trade) is the variant of the trade pass that ai_MeisterTrade delegates to when the request word is 0x116. It stages surplus resources, runs the pricing pass once per odd hour, then handles every trade cart of the home building: unload, load sale goods, list purchases, send a kind 0x0b trade message.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-trade-allgemein)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 14 | 22 |  |

![AI Meister general trade (request type 0x116)](../../svg/ai/ai-meister-trade-allgemein.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Stage surplus resources" as s1
    state "Odd hour and latch clear?" as s2
    state "Pricing pass" as s3
    state "Collect store lanes" as s4
    state "Cart loop" as s5
    state "Check cart" as s6
    state "Send kind 0x10 message" as s7
    state "Unload cart" as s8
    state "Route other store goods" as s9
    state "Load staged sell quantities" as s10
    state "List purchases" as s11
    state "Anything to send?" as s12
    state "Send kind 0x0b trade message" as s13
    [*] --> s0
    s0 --> s1: call
    s1 --> s2
    s2 --> s3: [hour % 2 == 1 && !price_latch]
    s2 --> s4: [hour % 2 == 1]
    s2 --> s4
    s3 --> s4
    s4 --> s5
    s5 --> s0: no-more-carts
    s5 --> s6: next-cart
    s6 --> s5: [!cart_for_this_building]
    s6 --> s7: [cart_byte12 ＜ 0x21]
    s6 --> s5: [unload_action_exists]
    s6 --> s8
    s7 --> s5
    s8 --> s9
    s9 --> s10
    s10 --> s11
    s11 --> s12
    s12 --> s5: [sale_lines + purchase_lines == 0]
    s12 --> s5: [abort_flag]
    s12 --> s13
    s13 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No general trade pass is running for this building. |  |
| Stage surplus resources |  | normal | For each ai_ResourceRequests record with (flags & 6) == 0 and (flags & 8) != 0 whose stock (+0x28) is above gm_GetStorageSlotCapacity / 3: sell quantity (+0x18) = stock. |  |
| Odd hour and latch clear? |  | choice | Sale amounts are decided only once in every odd game hour; the latch remembers that it was done. | [Meister trade pricing latch (f_1b4 bit 0x200)](ai-meister-trade-price-latch.md) |
| Pricing pass |  | normal | The master decides how much of each produced good it offers for sale, by margin, need of money and full storage. | [Meister trade pricing pass](ai-meister-trade-price-pass.md) |
| Collect store lanes |  | normal | One gm_CollectBuildingStock call with mode 0, then the first cart query. |  |
| Cart loop |  | normal | Waits for the next object from gm_QueryEntities(home +0x5d, 3, 6, 4, 0x1d, 3, owner slot). |  |
| Check cart |  | choice | One cart of the query is examined: it must belong to this building, be in good condition and not be on a trip already. |  |
| Send kind 0x10 message |  | normal | Same message as in ai_MeisterTrade: type 0x10, +0x58 cart id, +0x64 = 5, +0x5c = 100 minus cart byte +0x12. Entry: `msg_type = 0x10`. |  |
| Unload cart |  | normal | Goods brought back are put into the store, or sold when the workshop has no use or room for them. | [Meister trade: unload one cart position](ai-meister-trade-cart-unload.md) |
| Route other store goods |  | normal | Store goods found in neither goods table are loaded onto the cart as sale lines while fewer than 3 exist. An emptied lane is cleared with cm_RequestClearLagerslot. |  |
| Load staged sell quantities |  | normal | Goods plan sell quantities (+0x44), then resource request sell quantities (+0x18). A resource good without a city holder is sold directly. | [Goods plan sell quantity (+0x44)](ai-meister-trade-sell-quantity.md) |
| List purchases |  | normal | Resource requests with requested (+0x14) != 0 and a supplier become purchase lines, at most 3. requested is zeroed. |  |
| Anything to send? |  | choice | The cart has been filled and its purchases listed. A trip is only worth sending when there is at least one line. | [Trade message gate and per tick counter](ai-meister-trade-dispatch-counter.md) |
| Send kind 0x0b trade message |  | normal | The cart leaves on a trade trip (Handelsroute) with up to three goods to sell and three to buy. Entry: `msg_type = 0x0b`, `dispatched++`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Stage surplus resources | A master starts the general trade pass. | `msg_type = 0`<br>`msg_skip = 0`<br>`priced = 0`<br>`ret = 0` |  | `0x0048b22c` |
| 1 | Stage surplus resources | automatic |  | Odd hour and latch clear? | Every resource with stock above a third of its storage space is now up for sale. |  | `gm_GetStorageSlotCapacity` | `0x0048b28f` |
| 2 | Odd hour and latch clear? | automatic | `hour % 2 == 1 && !price_latch` | Pricing pass | An odd hour whose pricing has not been done: decide what to sell. |  |  | `0x0048b2ba` |
| 3 | Odd hour and latch clear? | automatic | `hour % 2 == 1` | Collect store lanes | The pricing was already done in this odd hour; the amounts still stand. | `price_latch = 1` |  | `0x0048b5d2` |
| 4 | Odd hour and latch clear? | automatic |  | Collect store lanes | Even hour: no pricing, and the latch is released for the next odd hour. | `price_latch = 0` |  | `0x0048b5e6` |
| 5 | Pricing pass | automatic |  | Collect store lanes | Sale amounts are set and the latch blocks another pricing this hour. | `price_latch = 1`<br>`priced = 1` |  | `0x0048b5d2` |
| 6 | Collect store lanes | automatic |  | Cart loop | The master knows what lies in the store; the carts can be handled. |  | `gm_CollectBuildingStock` `gm_QueryEntities` | `0x0048b620` |
| 7 | Cart loop | no-more-carts |  | Idle | Every cart of the building was handled; the pass ends. | `ret = 1`<br>returns `1` |  | `0x0048b630` |
| 8 | Cart loop | next-cart |  | Check cart | The next cart is looked at with an empty message. | `msg_type = 0`<br>`msg_skip = 0` |  | `0x0048c58f` |
| 9 | Check cart | automatic | `!cart_for_this_building` | Cart loop | The cart belongs to another building of the owner and is left alone. |  |  | `0x0048b647` |
| 10 | Check cart | automatic | `cart_byte12 < 0x21` | Send kind 0x10 message | The cart's condition is below 33: it is sent to repair (Objekt-Reparatur, action 0x10) instead of trading. |  |  | `0x0048b651` |
| 11 | Check cart | automatic | `unload_action_exists` | Cart loop | The cart already has a running trade trip for this building; it is left alone. |  | `he_StartHandlungSearch` `he_fn_Handlung` | `0x0048b72b` |
| 12 | Check cart | automatic |  | Unload cart | The cart is fit for a trip. It is marked to be skipped when more trade trips run than the town allows. | `msg_skip = active_trades > max_trades` | `he_CountActiveTradeActions` `ai_GetMaxActiveTradeActions` `gm_CalcEntityInventoryStats` | `0x0048b75d` |
| 13 | Send kind 0x10 message | automatic |  | Cart loop | The repair is ordered; the next cart follows. |  | `gm_AddTime` `cm_SendCopyEntityData` | `0x0048b6fe` |
| 14 | Unload cart | automatic |  | Route other store goods | The cart is empty; it can be filled with goods to sell. |  |  | `0x0048be0d` |
| 15 | Route other store goods | automatic |  | Load staged sell quantities | Goods the workshop neither makes nor needs are on the cart; next come the planned sales. |  | `cm_SendSellObjekt` `cm_RequestClearLagerslot` | `0x0048c024` |
| 16 | Load staged sell quantities | automatic |  | List purchases | The cart holds up to three goods to sell; next come the purchases. |  | `cm_SendSellObjekt` `gm_FindCityItemHolder` | `0x0048c376` |
| 17 | List purchases | automatic |  | Anything to send? | Up to three purchases are listed for the trip. |  |  | `0x0048c3f7` |
| 18 | Anything to send? | automatic | `sale_lines + purchase_lines == 0` | Cart loop | Nothing was loaded and nothing is to be bought; the cart stays at home. |  |  | `0x0048c3fd` |
| 19 | Anything to send? | automatic | `abort_flag` | Cart loop | The global abort flag is set, so the prepared trip is not sent. |  |  | `0x0048c52f` |
| 20 | Anything to send? | automatic |  | Send kind 0x0b trade message | The trip is released; the message is filled in and sent. |  |  | `0x0048c531` |
| 21 | Send kind 0x0b trade message | automatic |  | Cart loop | The trade trip (action 0x0b, HE_AI_WATCH_TRANSPORT) is ordered and counted; the next cart follows. |  | `cm_SendCopyEntityData` | `0x0048c536` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_MeisterTradeAllgemein(o, bld) | Called from ai_MeisterTrade at 0x489a8e. |
| `next-cart` | next cart found | The cart query returns another object. |
| `no-more-carts` | cart query returns 0 | The query for the building's carts finds no further cart; the trade pass ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 7 | 0..23 | Low word of gm_GameTimeHour (0x7f4c04). |
| `price_latch` | internal | bool | 0 |  | Bit 0x200 of the Meister entity field +0x1b4. |
| `cart_for_this_building` | input | bool | 1 |  | Cart field +0x1c equals the entity id of the home building. |
| `cart_byte12` | input | int | 100 | 0..100 | Unsigned byte +0x12 of the cart object. |
| `unload_action_exists` | input | bool | 0 |  | An action record found by he_StartHandlungSearch(2, 0, 0xb, 3, building id) has this cart's entity id at +0xac. |
| `active_trades` | input | int | 0 | 0..64 | Result of he_CountActiveTradeActions. |
| `max_trades` | input | int | 5 | 5..16 | Result of ai_GetMaxActiveTradeActions. |
| `sale_lines` | input | int | 0 | 0..3 | Sale lines loaded onto the cart. |
| `purchase_lines` | input | int | 1 | 0..3 | Resource requests with requested (+0x14) nonzero and a supplier. |
| `abort_flag` | input | bool | 0 |  | ai_MeisterTradeAbortFlag (0x100b0a4). |
| `priced` | output | bool | 0 |  | The pricing pass ran in this call. |
| `msg_type` | output | int | 0 | 0 = none, 11 = 0x0b trade, 16 = 0x10 cart message | Byte +4 of the last message sent for the current cart. |
| `msg_skip` | output | bool | 0 |  | Byte +0x9d of the trade message. |
| `dispatched` | output | int | 0 |  | ai_DispatchedTradeCount (0x772620). |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTradeAllgemein` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0048b220` | [`ai_MeisterTradeAllgemein.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTradeAllgemein.c) |

## Findings

Native code differs from the recovered C source here.

- ai_MeisterTradeAllgemein.c clears the sent flag before the purchase list. Native code does not: the flag at [esp+0x24] is set by cart loads (0x48bfb3, 0x48c12c, 0x48c336) and by purchase lines (0x48c3de), so a cart with sale lines only is still sent.
- ai_MeisterTradeAllgemein.c:327 compares with a quarter of the storage slot capacity before the emergency sale. The native threshold is capacity * 3 / 4 (0x48b541).

## Notes

- The control skeleton was read from GOLDTL 0x48b220 to 0x48c5a0: branches, call targets, global references and constant stores. Arithmetic between the branches was read only where a threshold is quoted.
- Differences from ai_MeisterTrade seen in the native code: the surplus step has no halving for building category 0x16 (plain store at 0x48b276), there is no store lane marking step, gm_CollectBuildingStock is called once, and the route step runs over one lane set.
- GOLD holds the function at 0x0048bc70 and GOLDDETL at 0x0047a0f0. Only the GOLDTL body was read.
