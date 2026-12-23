# Handelsroute (trade route) stop handler, kind 0x0b

Generated from [`data/actions/action-handelsroute-trade.json`](../../data/actions/action-handelsroute-trade.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0xb, a Handelsroute (trade route) for one cart. action_state stays 0; progress is held in the order lists of the record (up to three sell orders at +0xd0 with stops at +0xb8, up to three buy orders at +0xd6 with stops at +0xc4), the current stop at +0xb0, two pending command ids (+0xe8, +0xec) and a buy retry counter (+0xf0). Each call that finds the cart idle at its stop sells, or buys once all sell orders are done, then sends the cart to the stop of the next open order. With no orders left it unloads the cart and frees the record. Kind 0x0b is HE_AI_WATCH_TRANSPORT (the computer player watches a transport) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-handelsroute-trade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 28 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Handelsroute (trade route) stop handler, kind 0x0b](../../svg/actions/action-handelsroute-trade.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Route running" as s1
    state "-2 Restart requested" as s2
    state "Check orders" as s3
    state "Unload cart" as s4
    state "Sell phase" as s5
    state "Buy phase" as s6
    state "Buy retry" as s7
    state "Pick next stop" as s8
    state "Freed" as s9
    [*] --> s0
    s0 --> s9: start [duplicate]
    s0 --> s9: start [!duplicate && !cart_ok]
    s0 --> s1: start [!duplicate && cart_ok]
    s2 --> s1: tick
    s1 --> s2: restart
    s1 --> s1: tick [!cmd_done]
    s1 --> s9: tick [!cart_ok]
    s1 --> s1: tick [transport_active && transport_to_here]
    s1 --> s9: tick [transport_active && !transport_to_here]
    s1 --> s9: tick [!virtual_route && !can_trade]
    s1 --> s3: tick [virtual_route || can_trade]
    s3 --> s4: [sell_left == 0 && buy_left == 0]
    s3 --> s5: [sell_left ＞ 0]
    s3 --> s6: [sell_left == 0 && buy_left ＞ 0]
    s4 --> s1: [has_cargo_sink]
    s4 --> s9: [!has_cargo_sink]
    s5 --> s8: [sell_here]
    s5 --> s8: [!sell_here]
    s6 --> s8: [buy_here && item_in_stock && bought]
    s6 --> s7: [buy_here && item_in_stock && !bought && retries…]
    s6 --> s8: [buy_here && item_in_stock && !bought && retries…]
    s6 --> s8: [buy_here && !item_in_stock]
    s6 --> s8: [!buy_here]
    s7 --> s1: [before_20h]
    s7 --> s1: [!before_20h]
    s8 --> s1: [virtual_route]
    s8 --> s1: [!virtual_route && next_is_same_stop]
    s8 --> s1: [!virtual_route && !next_is_same_stop]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not yet run. |  |
| 0 Route running | `0` | normal | Waits between calls; +0x52 holds the next call time. |  |
| -2 Restart requested | `-2` | normal | The route lost its owner or was told to restart, and will go on in the city's name. -2 is set from outside. The next call writes 0 and sets the action subject to the city entity. |  |
| Check orders |  | choice | Same call: cart idle at its stop. |  |
| Unload cart |  | choice | No order left. |  |
| Sell phase |  | choice | At least one sell order is open. |  |
| Buy phase |  | choice | All sell orders are done. |  |
| Buy retry |  | choice | A buy order for this stop bought nothing and retries remain. |  |
| Pick next stop |  | choice | The trader decides where the cart goes next: first to sell, then to buy, then home. +0xb0 = stop of the first open sell order, else of the first open buy order, else the home building (+0x10). |  |
| Freed |  | final | The trade route has ended and the cart is free for another one. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `duplicate` | Freed | The cart already runs another trade route for this building, so the new route is discarded. |  | `he_StartHandlungSearch` `he_FreeAction` | `he_StartHandelsrouteTrade.c:33` |
| 1 | Created | start | `!duplicate && !cart_ok` | Freed | The cart for the route does not exist, so the trade route never starts. gm_FindRecordById(+0xac) fails. |  | `gm_FindRecordById` `he_FreeAction` | `he_StartHandelsrouteTrade.c:65` |
| 2 | Created | start | `!duplicate && cart_ok` | 0 Route running | The trade route begins and the cart leaves for its first stop. +0x52 = +0x44 + 1 minute, +0xe8 = +0xec = -1. A real route sends a kind 0xf transport request (code 2) from the home building (+0x10) to the first stop (+0xb0) and keeps the command id at +0xec; a virtual route adds 90 minutes instead. +0xf0 = 4 when the trader exists, else 0. | `transports += !virtual_route` | `gm_AddTime` `cm_SendCopyEntityData` `gm_LookupEntityRecordById` | `he_StartHandelsrouteTrade.c:61` |
| 3 | -2 Restart requested | tick |  | 0 Route running | The route now belongs to the city and carries on. action_state = 0, he_SetActionSubject(action, city entity). The same call then continues as in state 0. |  | `he_SetActionSubject` | `0x00573023` |
| 4 | 0 Route running | restart |  | -2 Restart requested | The owner of the route is no longer valid, or other code asks for a restart. -2 is written from outside; the route is not ended by it. |  |  | `0x00573005` |
| 5 | 0 Route running | tick | `!cmd_done` | 0 Route running | A pending command has not completed: retry in 1 minute. Completed ids are reset to -1. |  | `cm_GetCommandStatus` `gm_AddTime` | `0x0057307a` |
| 6 | 0 Route running | tick | `!cart_ok` | Freed | The cart or the current stop no longer exists, so the route ends. |  | `gm_ResolveEntityById` `he_FreeAction` | `0x005732c4` |
| 7 | 0 Route running | tick | `transport_active && transport_to_here` | 0 Route running | The cart is on its way to this stop: retry in 5 minutes. |  | `he_StartHandlungSearch` `gm_AddTime` | `0x005739f4` |
| 8 | 0 Route running | tick | `transport_active && !transport_to_here` | Freed | The cart is being moved elsewhere: free. |  | `he_FreeAction` | `0x005739e6` |
| 9 | 0 Route running | tick | `!virtual_route && !can_trade` | Freed | The cart may not trade at this stop, so the route ends. |  | `gm_CanTradeWithObject` `he_FreeAction` | `0x0057314c` |
| 10 | 0 Route running | tick | `virtual_route \|\| can_trade` | Check orders | Load the cart cargo object (type 0x1dd); the order count is min(its slot count, 3). |  | `gm_QueryEntities` | `0x0057316f` |
| 11 | Check orders | automatic | `sell_left == 0 && buy_left == 0` | Unload cart | No sell or buy order is left, so the cart is emptied at this stop. |  |  | `0x005731e5` |
| 12 | Check orders | automatic | `sell_left > 0` | Sell phase | Sell orders are handled before any buy order. |  |  | `0x005732df` |
| 13 | Check orders | automatic | `sell_left == 0 && buy_left > 0` | Buy phase | Budget = min(treasury of the trader's home building owner, trader ai_spending_budget). |  | `gm_GetSeasonTreasury` | `0x005734d6` |
| 14 | Unload cart | automatic | `has_cargo_sink` | 0 Route running | Move every cargo item into the stop storage with cm_SendSellObjekt at price 0; the last command id goes to +0xe8; retry in 5 minutes. The next idle call finds nothing to move and frees. |  | `gm_QueryEntities` `cm_SendSellObjekt` `gm_NextEntityQueryMatch` `gm_AddTime` | `0x005732bd` |
| 15 | Unload cart | automatic | `!has_cargo_sink` | Freed | The cart is empty and all orders are done, so the route is finished. +0xe8 is still -1. |  | `he_FreeAction` | `0x005732c4` |
| 16 | Sell phase | automatic | `sell_here` | Pick next stop | For each sell order of this stop: sell what fits into the stop storage (the city item holder when the stop prototype category is 0xa) at 0.9 of the season price, credit the trader budget, sell the remainder to target -1 at 0.8 (command id to +0xe8). The order entry is cleared even when the item or the storage is missing. | `sell_left--`<br>`sales++` | `gm_QueryEntities` `gm_FindCityItemHolder` `gm_GetMsgField` `gm_eval_SlotVoll` `gm_GetSeasonPrice` `cm_SendSellObjekt` | `0x00573415` |
| 17 | Sell phase | automatic | `!sell_here` | Pick next stop | No sell order for this stop. |  |  | `0x005734ac` |
| 18 | Buy phase | automatic | `buy_here && item_in_stock && bought` | Pick next stop | Price = season price * 1.1 at a category 0xa stop, else * the stop trade_price_multiplier. Quantity = min(order limit, stock above a quarter of the slot capacity, budget / price). cm_SendSellObjekt moves it into the cart (command id to +0xe8), the budget is reduced, the order entry is cleared. | `buy_left--`<br>`purchases++` | `gm_FindCityItemHolder` `gm_QueryEntities` `gm_GetSeasonPrice` `gm_GetStorageSlotCapacity` `gm_GetMsgField` `cm_SendSellObjekt` | `0x005736ec` |
| 19 | Buy phase | automatic | `buy_here && item_in_stock && !bought && retries > 0` | Buy retry | Nothing bought and +0xf0 is nonzero: the order stays open. |  |  | `0x00573797` |
| 20 | Buy phase | automatic | `buy_here && item_in_stock && !bought && retries == 0` | Pick next stop | Nothing bought and no retries: the order entry is cleared. | `buy_left--` |  | `0x00573799` |
| 21 | Buy phase | automatic | `buy_here && !item_in_stock` | Pick next stop | The stop storage has none of the ordered item: the order stays open (also when +0xf0 is 0) without using a retry or setting the retry flag. While it is the first open order, route choice picks this stop again and the cart retries every 5 minutes until stock appears. |  |  | `0x005735ed` |
| 22 | Buy phase | automatic | `!buy_here` | Pick next stop | No buy order names this stop; go on to choosing the next stop. |  |  | `0x005737a9` |
| 23 | Buy retry | automatic | `before_20h` | 0 Route running | The trader could not buy here and waits half an hour for a better chance. +0x52 += 0x1e minutes, +0xf0--. | `retries--` | `gm_AddTime` | `0x005737f2` |
| 24 | Buy retry | automatic | `!before_20h` | 0 Route running | It is too late in the day to keep waiting for the goods, so the next attempt gives up the order. Hour 0x14 (20:00) or later: +0x52 += 5 minutes, +0xf0 = 0. | `retries = 0` | `gm_AddTime` | `0x0057381a` |
| 25 | Pick next stop | automatic | `virtual_route` | 0 Route running | Virtual route: the next call comes 90 minutes later, no transport. |  | `gm_AddTime` | `0x005738e4` |
| 26 | Pick next stop | automatic | `!virtual_route && next_is_same_stop` | 0 Route running | The next order is at this stop: retry in 5 minutes. |  | `gm_AddTime` | `0x00573998` |
| 27 | Pick next stop | automatic | `!virtual_route && !next_is_same_stop` | 0 Route running | Request a kind 0xf action (code 2) that moves the cart from this stop to +0xb0; command id to +0xec; retry in 10 minutes. | `transports++` | `cm_SendCopyEntityData` `gm_AddTime` | `0x005739b0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartHandelsrouteTrade(action) | Start handler of kind 0xb. |
| `tick` | he_RunHandelsrouteTrade(action) | One call from the action scheduler. |
| `restart` | action_state = -2 | Code outside this function writes -2. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duplicate` | input | bool | 0 |  | Start only: another kind 0xb action of the same building (+0x10) uses the same cart (+0xac). |
| `cmd_done` | input | bool | 1 |  | The commands named by +0xe8 and +0xec are absent (-1) or completed. |
| `cart_ok` | input | bool | 1 |  | The cart object (+0xac) and the stop building (+0xb0) resolve. |
| `transport_active` | input | bool | 0 |  | A kind 0xf action of this house exists for the same cart (the cart is being moved). |
| `transport_to_here` | input | bool | 1 |  | That kind 0xf action has +0xb4 equal to this record's stop +0xb0. |
| `virtual_route` | input | bool | 0 |  | Byte +0xf1 is nonzero. Such routes skip the trade permission test and never send a transport. |
| `can_trade` | input | bool | 1 |  | gm_CanTradeWithObject(stop, cart) != 0. |
| `has_cargo_sink` | input | bool | 1 |  | Unload only: the stop has a storage object (type 0x2a or 0x116) and the cart holds goods, so a sell command was sent. |
| `sell_here` | input | bool | 1 |  | An open sell order names this stop. |
| `buy_here` | input | bool | 1 |  | An open buy order names this stop. |
| `bought` | input | bool | 1 |  | The buy quantity min(order limit, free stock, budget / price) was above 0. |
| `item_in_stock` | input | bool | 1 |  | Buy only: the stop storage holds an object of the ordered item (gm_QueryEntities on the storage children). |
| `before_20h` | input | bool | 1 |  | The hour word of gm_GameTime is below 0x14. |
| `next_is_same_stop` | input | bool | 0 |  | The stop chosen for the next order equals the current stop. |
| `sell_left` | internal | int | 1 | 0..3 | Open sell orders (nonzero item ids at +0xd0). Set by the creator; 1 is a simulator default. |
| `buy_left` | internal | int | 1 | 0..3 | Open buy orders (nonzero item ids at +0xd6). Set by the creator; 1 is a simulator default. |
| `retries` | internal | int | 4 | 0..4 | Byte +0xf0: buy retries left. he_StartHandelsrouteTrade sets 4 when the trader at +0xb4 exists, else 0. |
| `sales` | output | int | 0 |  | Sell orders executed. |
| `purchases` | output | int | 0 |  | Buy orders executed. |
| `transports` | output | int | 0 |  | Kind 0xf transport requests sent with cm_SendCopyEntityData. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHandelsrouteTrade` | native disassembly | RELOC | GOLDTL `0x00572ff0` | [`he_RunHandelsrouteTrade.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHandelsrouteTrade.c) |
| `he_StartHandelsrouteTrade` | C source | RELOC | GOLDTL `0x00572e40` | [`he_StartHandelsrouteTrade.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartHandelsrouteTrade.c) |
| `he_CountActiveTradeActions` | C source | RELOC | GOLDTL `0x0047d1e0` | [`he_CountActiveTradeActions.c`](../../../../src/Develop/DieGildeAddOn/game/he_CountActiveTradeActions.c) |

## Notes

- he_RunHandelsrouteTrade was SIZE_MISMATCH at the time in all editions. The branch structure, the calls and the writes to +0x70, +0xb0, +0xe8, +0xec and +0xf0 were read from the GOLDTL disassembly at 0x00572ff0 and agree with the C body in he_RunHandelsrouteTrade.c. The remainder was then checked instruction by instruction and also agrees: the sell block 0x005733b6-0x00573482 uses 0.9 (double 0x664128) and 0.8 (0x664108), both truncated to whole credits before use; the buy block 0x005735f3-0x0057377b uses 1.1 (0x664ef8) or the stop float at +0x49, quantity = min(order limit at +0xdc, stock - (slot capacity * item +0x1c) >> 2, budget / price) and not below 0; the kind 0xf request at 0x005738f7-0x005739b0 is a 0xf8 byte zeroed block with +4 = 0xf, +8 = house owner, +0xc = -1, +0x28 = gm_GameTime, +0x36 = 2, +0x58 = cart, +0x5c = this stop, +0x60 = next stop (+0xb0), +0xa0 = serial.
- Only action_state -2 and 0 are read. -1 is not handled: a record with -1 runs like state 0.
- The states without a value are phases inside one call (choice states); the function always returns to state 0 or frees the record.
- The order lists are folded into the counters sell_left and buy_left and the inputs sell_here and buy_here. One simulator call executes at most one order per phase; the native loop handles every order of the current stop in one call.
- The buy retry is taken when any buy order of the stop bought nothing, even if another order succeeded in the same call (flag at 0x00573797).
- he_CountActiveTradeActions counts kind 0xb records with +0xf1 == 0 (real routes); it is a reader and changes nothing.
- AI planners only read kind 0xb records of their home building, none writes one: ai_MeisterTrade.c:455, ai_MeisterTradeAllgemein.c:409, ai_CalcMeisterLager and ai_MeisterCollectTrans skip a cart whose +0xac already has a route; ai_CollectGoodsResources.c:104, ai_CollectBuildingGoodsPlan and ai_CollectThiefGoodsResources.c:296-323 add the cart stock not named at +0xd0 and the buy amounts at +0xd6/+0xdc to their plans.
- The kind 0xf action that moves the cart is he_RunTransport, outside this file set.
- GOLD 0x0056ac00 and GOLDDETL 0x00558f70 have the same size (2583 bytes) and status SIZE_MISMATCH. Both were disassembled: all 851 instructions equal GOLDTL apart from addresses and the CRT helper calls (_ftol, sprintf), and their constants 0.9, 0.8 and 1.1 have the same values.
- When the stop has no storage object (0x2a, 0x116 or the city item holder), the buy order is kept or cleared by the quantity of the previous order of the same call (0 for the first), the same local the native code tests at 0x0057377b.
