# Meister trade: unload one cart position

Generated from [`data/ai/ai-meister-trade-cart-unload.json`](../../data/ai/ai-meister-trade-cart-unload.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

Decides what happens to one goods position of a returned trade cart. Goods the building uses as a resource go into a store lane that already holds them, else into an empty lane, else into a lane freed by selling its content. Whatever is left on the cart is sold at the season price and credited to the Meister's spending budget.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-trade-cart-unload)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 7 | 13 |  |

![Meister trade: unload one cart position](../../svg/ai/ai-meister-trade-cart-unload.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between positions" as s0
    state "Pick target" as s1
    state "Add to lane with same goods" as s2
    state "Fill an empty lane" as s3
    state "Sell a lane, then fill it" as s4
    state "Anything left on the cart?" as s5
    state "Sell the rest from the cart" as s6
    [*] --> s0
    s0 --> s1: position
    s1 --> s0: [goods_id == 0]
    s1 --> s5: [!resource_flag2]
    s1 --> s2: [store_has_goods]
    s1 --> s3: [store_has_empty_lane]
    s1 --> s4: [swap_lane_found]
    s1 --> s5
    s2 --> s5
    s3 --> s5
    s4 --> s5
    s5 --> s6: [left != 0]
    s5 --> s0
    s6 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between positions |  | initial | The unload loop is between two goods positions of the cart. |  |
| Pick target |  | choice | One goods position of the cart is examined: does the workshop need the good, and where is room for it? |  |
| Add to lane with same goods |  | normal | Amount is min(quantity, lane capacity minus lane stock). No transfer is sent when the amount is 0. Entry: `moved = min(left, room)`, `left -= moved`. |  |
| Fill an empty lane |  | normal | Amount is min(quantity, gm_GetStorageSlotCapacity). The lane takes the goods id. Entry: `moved = min(left, room)`, `left -= moved`. |  |
| Sell a lane, then fill it |  | normal | The whole content of the found lane is sold with cm_SendSellObjekt(-1, building, lane goods, lane quantity, town, season price). The integer season price of one unit is added to ai_spending_budget. Then min(quantity, capacity) of the cart goods is moved into the lane. Entry: `lane_sold = 1`, `moved = min(left, room)`, `left -= moved`. |  |
| Anything left on the cart? |  | choice | Checks whether part of the good could not be stored. |  |
| Sell the rest from the cart |  | normal | Fake-Verkauf aus Auto (pretend sale from the cart). The integer season price of one unit is added to ai_spending_budget and the cart position is zeroed. Entry: `cart_sold = left`, `left = 0`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between positions | position |  | Pick target | The next goods position of the returned cart is taken up. | `left = qty`<br>`moved = 0`<br>`lane_sold = 0`<br>`cart_sold = 0` |  | `0x0048a218` |
| 1 | Pick target | automatic | `goods_id == 0` | Between positions | Nothing lies in this position of the cart, so nothing is unloaded. The next position follows. |  |  | `0x0048a21e` |
| 2 | Pick target | automatic | `!resource_flag2` | Anything left on the cart? | The workshop does not need this good (no resource request, or its bit 2 is clear); it will be sold. |  |  | `0x0048a299` |
| 3 | Pick target | automatic | `store_has_goods` | Add to lane with same goods | The store already keeps this good; the delivery is added there. |  |  | `0x0048a2bf` |
| 4 | Pick target | automatic | `store_has_empty_lane` | Fill an empty lane | The good is new to the store and an empty lane takes it. |  |  | `0x0048a3cc` |
| 5 | Pick target | automatic | `swap_lane_found` | Sell a lane, then fill it | The store is full, but one lane holds something the workshop does not need. |  |  | `0x0048a514` |
| 6 | Pick target | automatic |  | Anything left on the cart? | The good is needed but there is no room at all. |  |  | `0x0048a4de` |
| 7 | Add to lane with same goods | automatic |  | Anything left on the cart? | As much as fits was added to the lane. |  | `cm_SendSellObjekt` | `0x0048a36b` |
| 8 | Fill an empty lane | automatic |  | Anything left on the cart? | As much as fits was put into the empty lane. |  | `gm_GetStorageSlotCapacity` `cm_SendSellObjekt` | `0x0048a475` |
| 9 | Sell a lane, then fill it | automatic |  | Anything left on the cart? | The old content was sold and the delivery took its place. |  | `gm_GetSeasonPrice` `cm_SendSellObjekt` `gm_GetStorageSlotCapacity` | `0x0048a6be` |
| 10 | Anything left on the cart? | automatic | `left != 0` | Sell the rest from the cart | Part of the good is still on the cart and gets sold. |  |  | `0x0048a71f` |
| 11 | Anything left on the cart? | automatic |  | Between positions | The store took the whole delivery, so nothing has to be sold from the cart. The next position follows. |  |  | `0x0048a81a` |
| 12 | Sell the rest from the cart | automatic |  | Between positions | The rest is sold and the cart position is empty. |  | `gm_GetSeasonPrice` `cm_SendSellObjekt` | `0x0048a7e0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `position` | next cart position | The unload loop reaches the next of the cart's goods positions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `goods_id` | input | int | 1 | 0..1000 | Goods id of the cart position. 0 means the position is empty. |
| `qty` | input | int | 10 | 0..999 | Quantity on the cart position. |
| `resource_flag2` | input | bool | 1 |  | An ai_ResourceRequests record with this goods id exists and has flags bit 2 set. |
| `store_has_goods` | input | bool | 0 |  | A collected store lane already holds this goods id. |
| `store_has_empty_lane` | input | bool | 1 |  | A collected store lane has goods id 0. |
| `swap_lane_found` | input | bool | 0 |  | A store lane holds goods whose resource request record has bit 2 clear, or has field +0x30 greater than field +0x30 of this goods' record. |
| `room` | input | int | 20 | 0..999 | Free room of the chosen lane: capacity minus stock for a lane that holds the goods, gm_GetStorageSlotCapacity otherwise. |
| `left` | internal | int | 0 |  | Quantity still on the cart position. |
| `moved` | output | int | 0 |  | Quantity moved into the store with cm_SendSellObjekt(building, cart inventory, id, amount, town, 0). |
| `lane_sold` | output | bool | 0 |  | A store lane was sold off to make room. |
| `cart_sold` | output | int | 0 |  | Quantity sold straight from the cart with cm_SendSellObjekt(-1, building, id, amount, town, season price). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTrade` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00489a70` | [`ai_MeisterTrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c) |
| `ai_MeisterTradeAllgemein` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0048b220` | [`ai_MeisterTradeAllgemein.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTradeAllgemein.c) |

## Findings

Native code differs from the recovered C source here.

- ai_MeisterTrade.c leaves the unload step after the first store path (goto next_auto). Natively all three store paths fall through to the leftover check at 0x48a71b.
- The third store loop of ai_MeisterTrade.c tests other conditions than the native code at 0x48a4ec to 0x48a529.

## Notes

- Read from GOLDTL 0x48a218 to 0x48a835 (ai_MeisterTrade). ai_MeisterTradeAllgemein holds the same block at 0x48b7e1 to 0x48be07 with the same branch layout; its lane search, capacity and sale calls were matched by the filtered skeleton, not instruction by instruction.
- The budget credit is the season price of one unit, not price times quantity: the result of gm_GetSeasonPrice is added to +0x1b8 at 0x48a62e and 0x48a7f9.
- The store lane arrays are the local copy filled by gm_CollectBuildingStock, so the choices follow the amounts already planned in this call, not the live store.
