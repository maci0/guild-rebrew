# AI Meister trade pass

Generated from [`data/ai/ai-meister-trade.json`](../../data/ai/ai-meister-trade.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

Trade logic of the AI Meister (workshop master) of one building. ai_MeisterTrade stages surplus goods for sale, runs a pricing pass once per odd game hour, then walks the building's trade carts: it empties each cart, loads goods to sell, lists up to three purchases and sends a kind 0x0b trade message. The Lager (warehouse) master uses ai_MeisterTradeFernEinkauf or ai_MeisterTradeFernEinkaufByRecipe instead, and ai_UpgradeMasterBuilding handles building upkeep purchases.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-trade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 21 | 36 |  |

Reviewed: a second reader compared every transition with the code.

![AI Meister trade pass](../../svg/ai/ai-meister-trade.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Check request type" as s1
    state "General trade (0x116)" as s2
    state "Stage surplus resources" as s3
    state "Odd hour and latch clear?" as s4
    state "Pricing pass" as s5
    state "Collect store lanes" as s6
    state "Mark store lanes" as s7
    state "Cart loop" as s8
    state "Check cart" as s9
    state "Send cart to repair (kind 0x10)" as s10
    state "Unload cart" as s11
    state "Route other store goods" as s12
    state "Load staged sell quantities" as s13
    state "List purchases" as s14
    state "Anything to send?" as s15
    state "Send kind 0x0b trade message" as s16
    state "Lager∶ pick trade routine" as s17
    state "Fern-Einkauf (long distance purchase)" as s18
    state "Rebalance city stock" as s19
    state "Building upkeep purchases" as s20
    [*] --> s0
    s0 --> s1: call-trade
    s1 --> s2: [request_type == 0x116]
    s1 --> s3
    s2 --> s0
    s3 --> s4
    s4 --> s5: [hour % 2 == 1 && !price_latch]
    s4 --> s6: [hour % 2 == 1]
    s4 --> s6
    s5 --> s6
    s6 --> s7
    s7 --> s8
    s8 --> s0: no-more-carts
    s8 --> s9: next-cart
    s9 --> s8: [!cart_for_this_building]
    s9 --> s10: [cart_byte12 ＜ 0x21]
    s9 --> s8: [unload_action_exists]
    s9 --> s11
    s10 --> s8
    s11 --> s12
    s12 --> s13
    s13 --> s14
    s14 --> s15
    s15 --> s8: [sale_lines + purchase_lines == 0]
    s15 --> s8: [abort_flag]
    s15 --> s16
    s16 --> s8
    s0 --> s17: call-lager-trade
    s17 --> s18: [lager_resource_count != 0 && lager_goods_count …]
    s17 --> s19: [lager_resource_count != 0 && lager_goods_count …]
    s17 --> s18: [lager_resource_count != 0]
    s17 --> s19: [lager_goods_count != 0]
    s17 --> s0
    s18 --> s0
    s19 --> s0
    s0 --> s20: call-buy-stall-goods
    s20 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | Between calls. price_latch and dispatched persist. |  |
| Check request type |  | choice | The request word decides whether this is the general trade variant (0x116) or the normal workshop trade. |  |
| General trade (0x116) |  | normal | The master trades by the general rules instead of the normal workshop rules. ai_MeisterTradeAllgemein runs the whole pass and its result is returned. | [AI Meister general trade (request type 0x116)](ai-meister-trade-allgemein.md) |
| Stage surplus resources |  | normal | For each ai_ResourceRequests record with (flags & 6) == 0 and (flags & 8) != 0 whose stock (+0x28) is above a third of gm_GetStorageSlotCapacity: sell quantity (+0x18) = stock, or stock / 2 when the home building prototype category is 0x16. |  |
| Odd hour and latch clear? |  | choice | Sale amounts are decided only once in every odd game hour; the latch remembers that it was done. | [Meister trade pricing latch (f_1b4 bit 0x200)](ai-meister-trade-price-latch.md) |
| Pricing pass |  | normal | The master decides how much of each finished good he wants to sell. The amounts go into the sell quantities (+0x44) in ai_ProductionGoodsPlans. | [Meister trade pricing pass](ai-meister-trade-price-pass.md) |
| Collect store lanes |  | normal | The master looks at what lies in the building's store. gm_CollectBuildingStock is called twice for the home building, with mode 1 and mode 0. |  |
| Mark store lanes |  | normal | For each resource request with (flags & 6) != 0 whose store object exists and has field +0x1c != 4, an attribute change sets it to 4. For home building categories 0x0b, 0x0c and 0x0d, each goods plan with (flags & 6) == 0 whose store object has field +0x1c != 0 gets it set to 0. |  |
| Cart loop |  | normal | Waits for the next object from gm_QueryEntities(home +0x5d, 3, 6, 4, 0x1d, 3, owner slot). |  |
| Check cart |  | choice | One cart of the query is examined: it must belong to this building, be in good condition and not be on a trip already. |  |
| Send cart to repair (kind 0x10) |  | normal | The cart is sent for repair (HE_REPARATUR) and does not trade this time. The message carries the cart id at +0x58 and the missing condition 100 - cart byte +0x12 at +0x5c, is due 10 time units later (gm_AddTime) and has +0x64 = 5. The loop then advances without the query resync. Entry: `msg_type = 0x10`. |  |
| Unload cart |  | normal | Every cart goods position is moved into the store or sold. | [Meister trade: unload one cart position](ai-meister-trade-cart-unload.md) |
| Route other store goods |  | normal | Store goods that appear in neither ai_ProductionGoodsPlans nor ai_ResourceRequests are loaded onto the cart as sale lines while fewer than 3 exist. A lane emptied this way is cleared with cm_RequestClearLagerslot. The pass runs over both collected lane sets. |  |
| Load staged sell quantities |  | normal | Goods plans with a sell quantity (+0x44), then resource requests with a sell quantity (+0x18), are loaded onto free or matching cart lanes. The limit of 3 sale lines is checked between plans, not between lanes of one plan (0x48adda). A resource good without a city holder (gm_FindCityItemHolder == 0) is sold directly and its quantity zeroed. | [Goods plan sell quantity (+0x44)](ai-meister-trade-sell-quantity.md) |
| List purchases |  | normal | Each resource request with requested (+0x14) != 0 and a supplier becomes a purchase line: goods id, supplier entity id, quantity min(cart capacity, requested). requested is zeroed. Stops at 3 lines. |  |
| Anything to send? |  | choice | The cart has been filled and its purchases listed. A trip is sent only with at least one line. | [Trade message gate and per tick counter](ai-meister-trade-dispatch-counter.md) |
| Send kind 0x0b trade message |  | normal | Message with type 0x0b, +0x58 cart id, +0x5c first sale target or else first purchase supplier, +0x60 Meister entity id. Entry: `msg_type = 0x0b`, `dispatched++`. |  |
| Lager: pick trade routine |  | choice | The warehouse master (Lager) compares what it lacks with what it has in excess to choose between buying and selling. |  |
| Fern-Einkauf (long distance purchase) |  | normal | The warehouse master sends carts mainly to buy goods it needs, and sells on the same trip. Entry: `routine = 3`. | [Lager Meister Fern-Einkauf (long distance purchase)](ai-meister-trade-fern-einkauf.md) |
| Rebalance city stock |  | normal | The warehouse master sends carts mainly to sell its surplus, and buys on the same trip. Entry: `routine = 4`. | [Lager Meister city stock rebalance](ai-rebalance-city-stock.md) |
| Building upkeep purchases |  | normal | The master pays for repairs of its building and buys a missing building component. Entry: `routine = 5`. | [AI Meister building upkeep purchases](ai-buy-stall-goods.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call-trade |  | Check request type | A workshop master starts its trade pass. | `msg_type = 0`<br>`msg_skip = 0`<br>`priced = 0`<br>`ret = 0`<br>`routine = 1` |  | `0x00489a70` |
| 1 | Check request type | automatic | `request_type == 0x116` | General trade (0x116) | The request asks for the general trade variant, which handles the whole pass. | `routine = 2` | `ai_MeisterTradeAllgemein` | `0x00489a82` |
| 2 | Check request type | automatic |  | Stage surplus resources | Normal workshop trade: begin by looking for surplus raw materials. |  |  | `0x00489a9d` |
| 3 | General trade (0x116) | automatic |  | Idle | The general variant has handled all carts. | `ret = 1`<br>returns `result of ai_MeisterTradeAllgemein` |  | `0x00489a8e` |
| 4 | Stage surplus resources | automatic |  | Odd hour and latch clear? | Every resource with stock above a third of its storage space is now up for sale. |  | `gm_GetStorageSlotCapacity` | `0x00489b20` |
| 5 | Odd hour and latch clear? | automatic | `hour % 2 == 1 && !price_latch` | Pricing pass | An odd hour whose pricing has not been done: decide what to sell. |  |  | `0x00489b48` |
| 6 | Odd hour and latch clear? | automatic | `hour % 2 == 1` | Collect store lanes | The pricing was already done in this odd hour; the amounts still stand. | `price_latch = 1` |  | `0x00489eaf` |
| 7 | Odd hour and latch clear? | automatic |  | Collect store lanes | Even hour: no pricing, and the latch is released for the next odd hour. | `price_latch = 0` |  | `0x00489ebd` |
| 8 | Pricing pass | automatic |  | Collect store lanes | Sale amounts are set and the latch blocks another pricing this hour. | `price_latch = 1`<br>`priced = 1` |  | `0x00489eaf` |
| 9 | Collect store lanes | automatic |  | Mark store lanes | The master knows what lies in the store. |  | `gm_CollectBuildingStock` | `0x00489eda` |
| 10 | Mark store lanes | automatic |  | Cart loop | The store lanes are marked as resource or goods lanes; the carts can be handled. |  | `gm_QueryEntities` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` | `0x0048a03a` |
| 11 | Cart loop | no-more-carts |  | Idle | The building has no more carts; the trade pass is over. | `ret = 1`<br>returns `1` |  | `0x0048a04a` |
| 12 | Cart loop | next-cart |  | Check cart | The next cart is looked at with an empty message. | `msg_type = 0`<br>`msg_skip = 0` |  | `0x0048b205` |
| 13 | Check cart | automatic | `!cart_for_this_building` | Cart loop | The cart belongs to another building of the owner and is left alone. |  |  | `0x0048a061` |
| 14 | Check cart | automatic | `cart_byte12 < 0x21` | Send cart to repair (kind 0x10) | The cart's condition is below 33: it is sent to repair (Objekt-Reparatur, action 0x10) instead of trading. |  |  | `0x0048a06b` |
| 15 | Check cart | automatic | `unload_action_exists` | Cart loop | The cart already has a running trade trip for this building; it is left alone. |  | `he_StartHandlungSearch` `he_fn_Handlung` | `0x0048a145` |
| 16 | Check cart | automatic |  | Unload cart | The cart is fit for a trip. It is marked to be skipped when more trade trips run than the town allows. | `msg_skip = active_trades > max_trades` | `he_CountActiveTradeActions` `ai_GetMaxActiveTradeActions` `gm_CalcEntityInventoryStats` | `0x0048a179` |
| 17 | Send cart to repair (kind 0x10) | automatic |  | Cart loop | The repair is ordered; the next cart follows. |  | `gm_AddTime` `cm_SendCopyEntityData` | `0x0048a118` |
| 18 | Unload cart | automatic |  | Route other store goods | The cart is empty; it can be filled with goods to sell. |  |  | `0x0048a83f` |
| 19 | Route other store goods | automatic |  | Load staged sell quantities | Goods the workshop neither makes nor needs are on the cart; next come the planned sales. |  | `cm_SendSellObjekt` `cm_RequestClearLagerslot` | `0x0048ac99` |
| 20 | Load staged sell quantities | automatic |  | List purchases | The planned sales are on the cart; next come the purchases. |  | `cm_SendSellObjekt` `gm_FindCityItemHolder` | `0x0048b006` |
| 21 | List purchases | automatic |  | Anything to send? | Up to three purchases are listed for the trip. |  |  | `0x0048b06d` |
| 22 | Anything to send? | automatic | `sale_lines + purchase_lines == 0` | Cart loop | Nothing was loaded and nothing is to be bought; the cart stays at home. |  |  | `0x0048b073` |
| 23 | Anything to send? | automatic | `abort_flag` | Cart loop | The global abort flag is set, so the prepared trip is not sent. |  |  | `0x0048b1a5` |
| 24 | Anything to send? | automatic |  | Send kind 0x0b trade message | The trip is released; the message is filled in and sent. |  |  | `0x0048b1a7` |
| 25 | Send kind 0x0b trade message | automatic |  | Cart loop | The trade trip (action 0x0b, HE_AI_WATCH_TRANSPORT) is ordered and counted; the next cart follows. |  | `cm_SendCopyEntityData` | `0x0048b1ac` |
| 26 | Idle | call-lager-trade |  | Lager: pick trade routine | The warehouse master starts its trade. | `routine = 0` |  | `ai_CalcMeisterLager:75` |
| 27 | Lager: pick trade routine | automatic | `lager_resource_count != 0 && lager_goods_count != 0 && lager_prefers_fern` | Fern-Einkauf (long distance purchase) | It needs goods and has surplus, and the comparison says buying is more urgent. |  | `ai_MeisterTradeFernEinkauf` | `ai_CalcMeisterLager:78` |
| 28 | Lager: pick trade routine | automatic | `lager_resource_count != 0 && lager_goods_count != 0` | Rebalance city stock | It needs goods and has surplus, and the comparison says selling is worth more. |  | `ai_MeisterTradeFernEinkaufByRecipe` | `ai_CalcMeisterLager:81` |
| 29 | Lager: pick trade routine | automatic | `lager_resource_count != 0` | Fern-Einkauf (long distance purchase) | The warehouse lacks goods and has no surplus, so its carts go out to buy. |  | `ai_MeisterTradeFernEinkauf` | `ai_CalcMeisterLager:85` |
| 30 | Lager: pick trade routine | automatic | `lager_goods_count != 0` | Rebalance city stock | The warehouse lacks nothing but has too much of some goods, so its carts go out to sell them. |  | `ai_MeisterTradeFernEinkaufByRecipe` | `ai_CalcMeisterLager:89` |
| 31 | Lager: pick trade routine | automatic |  | Idle | It neither needs nor has anything; no trade. |  |  | `ai_CalcMeisterLager:88` |
| 32 | Fern-Einkauf (long distance purchase) | automatic |  | Idle | The purchase trips are handled. |  |  | `ai_CalcMeisterLager:78` |
| 33 | Rebalance city stock | automatic |  | Idle | The sales trips are handled. |  |  | `ai_CalcMeisterLager:81` |
| 34 | Idle | call-buy-stall-goods |  | Building upkeep purchases | A building master checks repair and components during its pass. |  | `ai_UpgradeMasterBuilding` | `ai_UpgradeMasterBuilding:1` |
| 35 | Building upkeep purchases | automatic |  | Idle | The building has been repaired and completed as far as the master's budget and the goods on sale permit. The master returns to other work. |  |  | `ai_UpgradeMasterBuilding:176` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call-trade` | ai_MeisterTrade(o, bld) | One call from a building master routine. |
| `next-cart` | next cart found | gm_QueryEntities or gm_NextEntityQueryMatch returns another cart object of the home building. |
| `no-more-carts` | cart query returns 0 | The cart query is exhausted. |
| `call-lager-trade` | ai_CalcMeisterLager trade choice | The Lager (warehouse) master reaches its trade step. |
| `call-buy-stall-goods` | ai_UpgradeMasterBuilding(actor) | One call from a building master routine. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `request_type` | input | int | 0 | 278 = 0x116 general trade | Word at offset 0 of the second argument of ai_MeisterTrade. 0x116 hands the whole call to ai_MeisterTradeAllgemein. |
| `hour` | input | int | 7 | 0..23 | Low word of gm_GameTimeHour (0x7f4c04). |
| `price_latch` | internal | bool | 0 |  | Bit 0x200 of the Meister entity field +0x1b4. Set while the hour is odd, cleared on an even hour. |
| `cart_for_this_building` | input | bool | 1 |  | Cart field +0x1c equals the entity id of the Meister's home building. |
| `cart_byte12` | input | int | 100 | 0..100 | Condition of the cart in percent (object byte +0x12, the value he_RunObjektReparatur raises). Below 0x21 the cart is sent to repair instead of trading. |
| `unload_action_exists` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, 0xb, 3, building id) finds an action record whose field +0xac is this cart's entity id. |
| `active_trades` | input | int | 0 | 0..64 | Result of he_CountActiveTradeActions. |
| `max_trades` | input | int | 5 | 5..16 | Result of ai_GetMaxActiveTradeActions. |
| `sale_lines` | input | int | 0 | 0..3 | Sale lines loaded onto the cart in the route and load steps (message ids at +0x7c, at most 3). |
| `purchase_lines` | input | int | 1 | 0..3 | ai_ResourceRequests records with requested (+0x14) nonzero and a supplier (+0x08), at most 3 (message ids at +0x82). |
| `abort_flag` | input | bool | 0 |  | ai_MeisterTradeAbortFlag (0x100b0a4). Nonzero suppresses the kind 0x0b message. |
| `lager_resource_count` | input | int | 1 | 0..32 | ai_ResourceCount as seen by ai_CalcMeisterLager. |
| `lager_goods_count` | input | int | 1 | 0..32 | ai_ProductionGoodsCount as seen by ai_CalcMeisterLager. |
| `lager_prefers_fern` | input | bool | 1 |  | Result of the weighted comparison at ai_CalcMeisterLager:77 between the first resource request and the first goods plan. |
| `routine` | output | int | 0 | 0 = none, 1 = ai_MeisterTrade, 2 = ai_MeisterTradeAllgemein, 3 = ai_MeisterTradeFernEinkauf, 4 = ai_MeisterTradeFernEinkaufByRecipe, 5 = ai_UpgradeMasterBuilding | Trade routine that ran last. |
| `priced` | output | bool | 0 |  | The pricing pass ran in this call. |
| `msg_type` | output | int | 0 | 0 = none, 11 = 0x0b trade, 16 = 0x10 cart message | Byte +4 of the last 0xf8 byte message sent through cm_SendCopyEntityData for the current cart. |
| `msg_skip` | output | bool | 0 |  | Byte +0x9d of the trade message. Set when active_trades is above max_trades. |
| `dispatched` | output | int | 0 |  | ai_DispatchedTradeCount (0x772620), incremented after each kind 0x0b message. |
| `ret` | output | int | 0 |  | Return value of ai_MeisterTrade. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTrade` | native disassembly | RELOC | GOLDTL `0x00489a70` | [`ai_meister_ops.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister_ops.c) |
| `ai_CalcMeisterLager` | C source | RELOC | GOLDTL `0x00482f20` | [`ai_CalcMeisterLager.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CalcMeisterLager.c) |
| `ai_UpgradeMasterBuilding` | C source | RELOC | GOLDTL `0x00487470` | [`ai_meister_ops.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister_ops.c) |

## Sub-machines

- [AI Meister building upkeep purchases](ai-buy-stall-goods.md): ai_UpgradeMasterBuilding lets the AI Meister spend on the home building at game hours 7, 12 and 18, once per hour. It may pay for a repair (message kind 0x1c, HE_GEB_RENOVIEREN) when the building's condition value is low, then looks for a building component the prototype lists but the building lacks and buys it with a kind 2 message (HE_UPGRADE_DUMMY). A completed pass sets bit 8 of +0x1c8, which blocks later calls.
- [AI Meister general trade (request type 0x116)](ai-meister-trade-allgemein.md): ai_MeisterTradeAllgemein (general Meister trade) is the variant of the trade pass that ai_MeisterTrade delegates to when the request word is 0x116. It stages surplus resources, runs the pricing pass once per odd hour, then handles every trade cart of the home building: unload, load sale goods, list purchases, send a kind 0x0b trade message.
- [Goods plan sell quantity (+0x44)](ai-meister-trade-sell-quantity.md): Field +0x44 of an ai_ProductionGoodsPlans record: units of that good the Meister still wants to put on a trade cart. The goods plan collection zeroes it, the pricing pass sets it, and each cart load subtracts what fitted until it is 0 again.
- [Lager Meister city stock rebalance](ai-rebalance-city-stock.md): ai_MeisterTradeFernEinkaufByRecipe is the sale led trade routine of the Lager (warehouse) master. For every cart in ai_TradeCartList it sells the cart's load, loads the first goods plan and further matching plans as sale lines, lists purchases from the same trade partner, moves credits between town accounts and sends a kind 0x0b trade message.
- [Lager Meister Fern-Einkauf (long distance purchase)](ai-meister-trade-fern-einkauf.md): ai_MeisterTradeFernEinkauf is the purchase led trade routine of the Lager (warehouse) master. For every cart in ai_TradeCartList it sells the cart's load, lists up to three purchases starting with the first resource request, moves credits between town accounts to cover them, adds matching sale goods and sends a kind 0x0b trade message. It advances one cart per loop pass inside a single call.
- [Meister trade pricing latch (f_1b4 bit 0x200)](ai-meister-trade-price-latch.md): Bit 0x200 of the Meister entity field +0x1b4 limits the trade pricing pass to one run per odd game hour. ai_MeisterTrade and ai_MeisterTradeAllgemein test it on every call, set it while the hour is odd and clear it on an even hour.
- [Meister trade pricing pass](ai-meister-trade-price-pass.md): Three loops over ai_ProductionGoodsPlans that decide how much of each produced good the Meister offers for sale. They write the sell quantity (+0x44) of each goods plan: a margin sale, a Notverkauf (emergency sale) that tops the planned sales up to 32000, and a dump of lanes that are more than three quarters full. Runs once per odd game hour.
- [Meister trade: unload one cart position](ai-meister-trade-cart-unload.md): Decides what happens to one goods position of a returned trade cart. Goods the building uses as a resource go into a store lane that already holds them, else into an empty lane, else into a lane freed by selling its content. Whatever is left on the cart is sold at the season price and credited to the Meister's spending budget.
- [Trade message gate and per tick counter](ai-meister-trade-dispatch-counter.md): ai_DispatchedTradeCount counts the kind 0x0b trade messages the AI sent in the current game tick. All four trade functions check ai_MeisterTradeAbortFlag before sending, increment the counter after sending, and mark a message with the skip byte when the counted and running trade actions exceed the cap from ai_GetMaxActiveTradeActions.

## Notes

- The control skeleton of ai_MeisterTrade was read from GOLDTL 0x489a70 to 0x48b216: every branch, call target and global reference. The pricing pass's float comparisons were decoded too and agree with the C (see ai-meister-trade-price-pass).
- ai_MeisterTrade does not call ai_DispatchMeisterAction or ai_CancelBlockedActions and uses no action context array. It sends its results directly with cm_SendSellObjekt, cm_RequestClearLagerslot, cm_RequestChangeAttribute and cm_SendCopyEntityData.
- Goods tables: ai_ResourceRequests at 0x100b0c0 (0x40 bytes per record, count ai_ResourceCount at 0x100b0a8, flags at +0x3c) and ai_ProductionGoodsPlans at 0x100d0c0 (0x58 bytes per record, count ai_ProductionGoodsCount at 0x100b0ac, flags at +0x54). The trade functions only read the flags: mask 6 (bits 2 and 4) and bit 8 in the staging and pricing steps, bit 2 of a resource request in the cart unload. They write the sell quantity fields (+0x18 and +0x44) and zero requested (+0x14). The flag writers are outside this machine (ai_CollectBuildingGoodsPlan writes 0x24, 0x204, 0x404 and 0x40).
- Native direct callers of ai_MeisterTrade in GOLDTL, found by scanning for call instructions: ai_UpdateMeisterBuilding (0x47eb2e, 0x47eba1), ai_StartMeisterProduction (0x47f672, 0x47f691), ai_RunResourceMaster (0x4802f0, 0x480316), ai_CalcMeisterWache (0x480395), ai_CalcMeisterDiebe (0x4814cb), ai_CalcMeisterRaeuber (0x48242c), ai_PlanMasterProduction (0x483ee5, 0x483f04), ai_RunWorkshopMaster (0x484974, 0x484993). ai_UpgradeMasterBuilding is called from the same eight functions. ai_MeisterTradeFernEinkauf and ai_MeisterTradeFernEinkaufByRecipe are called only from ai_CalcMeisterLager (0x483168, 0x483175).
- Message kind 0x10 is HE_REPARATUR. Its handlers are he_StartReparatur (RELOC, he_StartReparatur:24), which sets the target condition to min(object +0x12 + message +0x5c, 100), and he_RunObjektReparatur (RELOC, he_RunObjektReparatur:21), which raises object byte +0x12 step by step up to that target (see actions/action-objekt-reparatur). Cart byte +0x12 is therefore the cart's condition in percent, and a cart below 33 is repaired to 100.
- GOLD (0x0048a4c0) and GOLDDETL (0x00478940) carry the same function at other addresses. Only the GOLDTL body was read.
