# Ingredient supply planning for one good

Generated from [`data/ai/ai-plan-good-ingredients.json`](../../data/ai/ai-plan-good-ingredients.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

ai_PlanGoodIngredients walks the four ingredient slots of one goods plan row. Each used slot is routed by the kind of ingredient: a special good is only flagged as urgent, a good made in the same building is planned recursively, any other good gets a purchase quantity from a supplier. The function always returns 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-plan-good-ingredients)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![Ingredient supply planning for one good](../../svg/ai/ai-plan-good-ingredients.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Look at ingredient slot" as s1
    state "Route by ingredient kind" as s2
    state "Special good" as s3
    state "Made in this building" as s4
    state "Plan the ingredient's own ingredients" as s5
    state "Bought good" as s6
    state "Choose supplier and quantity" as s7
    state "Slot handled" as s8
    [*] --> s0
    s0 --> s1: call
    s1 --> s8: [!slot_used]
    s1 --> s2
    s2 --> s3: [ingredient_class == 2]
    s2 --> s4: [ingredient_class == 1]
    s2 --> s6
    s3 --> s8: [parent_low && request_low]
    s3 --> s8
    s4 --> s5: [parent_low]
    s4 --> s8
    s5 --> s8
    s6 --> s8: [!request_low]
    s6 --> s7
    s7 --> s8: [supplier_kind == 1]
    s7 --> s8: [supplier_kind == 2]
    s7 --> s8
    s8 --> s1: next-ingredient [slot ＜ 3]
    s8 --> s0: next-ingredient
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | No product is being examined. |  |
| Look at ingredient slot |  | choice | The slot holds either a request index or -1 for an unused ingredient. |  |
| Route by ingredient kind |  | choice | The request is marked as wanted and inherits the product's rank. Then the goods id decides the branch. | [Ingredient priority rank](ai-plan-good-ingredients-priority-rank.md) |
| Special good |  | choice | The ingredient is one of 15 special goods. It is never bought here, only flagged when stock runs low. |  |
| Made in this building |  | choice | The ingredient has its own plan row. That row is marked as wanted and inherits the rank. |  |
| Plan the ingredient's own ingredients |  | choice | The same function runs for the plan row that makes the ingredient, so a whole production chain is planned. |  |
| Bought good |  | choice | The ingredient is not made here. It is ordered only when stock plus goods on the way fall below four recipe amounts. |  |
| Choose supplier and quantity |  | choice | Every supplier of the good is examined. The Meister's own building, raw material buildings, suppliers without a holder slot and suppliers with less than one recipe amount are skipped. |  |
| Slot handled |  | normal | The slot is finished. The loop waits to move to the next one. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | call |  | Look at ingredient slot | Planning starts at the first ingredient slot. | `slot = 0`<br>`request_wanted = 0`<br>`request_urgent = 0`<br>`maker_wanted = 0`<br>`maker_produce = 0`<br>`recursed = 0`<br>`order_mode = 0` |  | `0x004868d0` |
| 1 | Look at ingredient slot | automatic | `!slot_used` | Slot handled | The recipe does not use this slot. |  |  | `0x004868f3` |
| 2 | Look at ingredient slot | automatic |  | Route by ingredient kind | The request's rank (state_30) becomes the lower of its own and the product's plan_index, and request flag 2 is set. | `request_wanted = 1` |  | `0x00486919` |
| 3 | Route by ingredient kind | automatic | `ingredient_class == 2` | Special good | The goods id is 0x1c1 to 0x1c7, 0x2af, 0x2b0, 0x225 to 0x227 or 0x293 to 0x295. |  |  | `0x00486922` |
| 4 | Route by ingredient kind | automatic | `ingredient_class == 1` | Made in this building | The request points at a plan row, so the good is made in this building. That row gets flag 2 and the lower rank. | `maker_wanted = 1` |  | `0x00486a3a` |
| 5 | Route by ingredient kind | automatic |  | Bought good | The request has no plan row (parent_index is -1). |  |  | `0x00486a10` |
| 6 | Special good | automatic | `parent_low && request_low` | Slot handled | The building's own supply of the special good is low and so is the request: the request gets flag 0x10. | `request_urgent = 1` |  | `0x004869d8` |
| 7 | Special good | automatic |  | Slot handled | Enough of the special good is on hand or on the way. |  |  | `0x004869b0` |
| 8 | Made in this building | automatic | `parent_low` | Plan the ingredient's own ingredients | The ingredient's own stock is low. If its capacity exceeds one batch it is marked for production (flag 8), and its ingredients are planned in turn. | `maker_produce = parent_capacity_ok`<br>`recursed = 1` | `ai_PlanGoodIngredients` | `0x00486a96` |
| 9 | Made in this building | automatic |  | Slot handled | Enough of the ingredient is in stock or on the way, so nothing more is planned for it. |  |  | `0x00486a5d` |
| 10 | Plan the ingredient's own ingredients | automatic |  | Slot handled | The ingredient will be made in this building, and its own ingredients are planned too. The nested call has returned. |  |  | `0x00486aa2` |
| 11 | Bought good | automatic | `!request_low` | Slot handled | Stock plus goods on the way cover four recipe amounts. |  |  | `0x00486acb` |
| 12 | Bought good | automatic |  | Choose supplier and quantity | The good is short, so the list of its suppliers is collected. |  | `gm_CollectItemSuppliers` | `0x00486ad2` |
| 13 | Choose supplier and quantity | automatic | `supplier_kind == 1` | Slot handled | A building of the same owner supplies the good. The request asks for its full capacity. | `order_mode = 1` | `gm_GetBuildingTypeCategory` | `0x00486b71` |
| 14 | Choose supplier and quantity | automatic | `supplier_kind == 2` | Slot handled | A foreign supplier is used. The quantity is what the product needs, at least half the capacity minus goods on the way, at most capacity minus goods on the way minus 1, capped by budget (+0x1b8) divided by price and by the supplier's limit. It is taken only if it reaches one recipe amount and exceeds the current request. | `order_mode = 2` | `gm_GetBuildingTypeCategory` | `0x00486c1a` |
| 15 | Choose supplier and quantity | automatic |  | Slot handled | No supplier passes the filters, so the request quantity stays as it was. |  |  | `0x00486af6` |
| 16 | Slot handled | next-ingredient | `slot < 3` | Look at ingredient slot | The loop moves to the next ingredient slot. | `slot++` |  | `0x004869f7` |
| 17 | Slot handled | next-ingredient |  | Not running | All four slots are handled. The function returns 1. |  |  | `0x00486a00` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_PlanGoodIngredients(meister, plan) | A product was chosen and its ingredients must be secured. |
| `next-ingredient` | next slot | The loop moves to the next of the four ingredient slots. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_used` | input | bool | 1 |  | The current ingredient slot of the plan row holds a request index (not -1). |
| `ingredient_class` | input | int | 0 | 0 = bought, request parent_index is -1, 1 = made in this building, 2 = special good, one of 15 fixed ids | How the ingredient is obtained. |
| `parent_low` | input | bool | 1 |  | For the plan row that makes the ingredient: (amount + stock) * 4 is below capacity. |
| `parent_capacity_ok` | input | bool | 1 |  | That plan row's capacity is above the good's batch size (object prototype +0x36). |
| `request_low` | input | bool | 1 |  | Request stock plus allocated is below four times the recipe amount. |
| `supplier_kind` | input | int | 2 | 0 = no usable supplier, 1 = building of the same owner, 2 = foreign supplier | Best supplier found by gm_CollectItemSuppliers after the filters. |
| `slot` | internal | int | 0 | 0..3 | Ingredient slot being examined, 0 to 3. |
| `request_wanted` | output | bool | 0 |  | Request flag 2: the ingredient is needed for a chosen product. |
| `request_urgent` | output | bool | 0 |  | Request flag 0x10: a special ingredient is running low. The graveyard pass turns it into a kind 0x8c job. |
| `maker_wanted` | output | bool | 0 |  | Flag 2 on the plan row that makes the ingredient. |
| `maker_produce` | output | bool | 0 |  | Flag 8 on the plan row that makes the ingredient: produce it in this pass. |
| `recursed` | output | bool | 0 |  | The function called itself for the plan row that makes the ingredient. |
| `order_mode` | output | int | 0 | 0 = unchanged, 1 = full capacity from own building, 2 = budget limited quantity | How the purchase quantity (request field requested, +0x14) was set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_PlanGoodIngredients` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004868d0` | [`ai_PlanGoodIngredients.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanGoodIngredients.c) |

## Sub-machines

- [Ingredient priority rank](ai-plan-good-ingredients-priority-rank.md): Each ingredient request carries a rank in state_30 (+0x30), and each plan row one in plan_index (+0x48). A table build resets it. ai_PlanGoodIngredients then lowers it to the rank of the best ranked product that needs the ingredient, so lower numbers mean a more profitable consumer.

## Notes

- SIZE_MISMATCH in GOLDTL. Every branch above was read from native code at 0x004868d0 and agrees with the C source.
- The supplier loop does not stop at the first usable supplier. Each one overwrites the request's supplier pointer (0x00486b5b), so the last usable supplier in ai_SupplyCandidates stays recorded.
- The special branch reads the plan row through the request's parent_index without testing for -1 (0x0048698b). It relies on ai_CollectBuildingGoodsPlan having appended a plan row for special goods.
- The needed quantity for a foreign supplier uses the product's capacity field (+0x40) halved, with a minimum of 1, as the multiplier of the recipe amount (0x00486b85).
- The GOLD build of this function is 880 bytes against 870 in GOLDTL and GOLDDETL. The GOLD difference was not examined.
