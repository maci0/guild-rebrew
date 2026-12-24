# Goods plan table build

Generated from [`data/ai/ai-collect-building-goods-plan.json`](../../data/ai/ai-collect-building-goods-plan.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

ai_CollectBuildingGoodsPlan rebuilds the two planning tables for one building on every call: ai_ProductionGoodsPlans (goods the building can make, 0x58 bytes each, at most 0x20 listed) and ai_ResourceRequests (their ingredients, 0x40 bytes each, at most 0x80). It then fills in stock, goods on the way, running jobs, profit and rank.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-collect-building-goods-plan)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 12 | `ai_ProductionGoodsCount, ai_ResourceCount` |

Reviewed: a second reader compared every transition with the code.

![Goods plan table build](../../svg/ai/ai-collect-building-goods-plan.svg)

```mermaid
stateDiagram-v2
    state "Tables from last call" as s0
    state "Producible goods listed" as s1
    state "Ingredient requests built" as s2
    state "Special goods tagged" as s3
    state "Requests linked to plans" as s4
    state "Stock and capacity read" as s5
    state "Goods on the way added" as s6
    state "Running jobs added" as s7
    state "Ranked by profit" as s8
    [*] --> s0
    s0 --> s1: call
    s1 --> s2: step
    s2 --> s0: [distinct_ingredients ＞ 0x80]
    s2 --> s3: [building_class == 1]
    s2 --> s3: [building_class == 2]
    s2 --> s3
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s7: step
    s7 --> s8: step
    s8 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Tables from last call |  | initial | The tables hold whatever the last call for any Meister left. They are shared globals, valid only until the next call. |  |
| Producible goods listed |  | normal | Each good of the production list has a plan row with no ingredients linked, value -1e10, amounts 0, plan_index 0x21 (unranked) and flags 0. |  |
| Ingredient requests built |  | choice | Each distinct ingredient has one request row. The plan rows point at their up to four ingredient requests. |  |
| Special goods tagged |  | normal | Ingredients from fixed goods id lists carry class flags on the request and on the matching plan row. | [Goods plan class flags](ai-collect-building-goods-plan-class-flags.md) |
| Requests linked to plans |  | normal | A request whose good is also made here points at that plan row through parent_index. Bought ingredients keep -1. |  |
| Stock and capacity read |  | normal | Every plan and request row knows how much of its good lies in the craft store and how many more units of it the store can take (gm_eval_SlotVoll). |  |
| Goods on the way added |  | normal | Goods carried or ordered by the building's running trade actions (kind 0x0b) count toward plan amount and request allocated. |  |
| Running jobs added |  | normal | Running production style actions add their expected output to the allocated amount of the matching request. |  |
| Ranked by profit |  | normal | The plan rows are sorted so the most profitable good comes first. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Tables from last call | call |  | Producible goods listed | The plan table is emptied and refilled from the production list. Goods with quantity 1 or less are left out and the list stops at 0x20 rows. | `plan_count = min(producible_goods, 0x20)`<br>`request_count = 0`<br>`ranked = 0` | `gm_QueryEntities` `gm_NextEntityQueryMatch` | `ai_CollectBuildingGoodsPlan:15` |
| 1 | Producible goods listed | step |  | Ingredient requests built | The request table is emptied. Each recipe ingredient is looked up and appended when it is new. | `request_count = min(distinct_ingredients, 0x80)` |  | `ai_CollectBuildingGoodsPlan:37` |
| 2 | Ingredient requests built | automatic | `distinct_ingredients > 0x80` | Tables from last call | The request table is full at 0x80 rows. The function returns at once, leaving stock, rank and links unset for this call. |  |  | `ai_CollectBuildingGoodsPlan:50` |
| 3 | Ingredient requests built | automatic | `building_class == 1` | Special goods tagged | Category 0x0e, 0x08 or 0x20: ingredients 0x1c4 to 0x1c7, 0x2af and 0x2b0 get flags 0x24, ingredients 0x1c1 to 0x1c3 get 0x204. A missing plan row is appended with the same flags. | `plan_count += special_missing` |  | `ai_CollectBuildingGoodsPlan:72` |
| 4 | Ingredient requests built | automatic | `building_class == 2` | Special goods tagged | Category 0x1d or 0x1f: ingredients 0x225 to 0x227 and 0x293 to 0x295 get flags 0x404. A missing plan row is appended with the same flags. | `plan_count += special_missing` |  | `ai_CollectBuildingGoodsPlan:136` |
| 5 | Ingredient requests built | automatic |  | Special goods tagged | Other buildings have no special goods, so no class flag is set. |  |  | `ai_CollectBuildingGoodsPlan:168` |
| 6 | Special goods tagged | step |  | Requests linked to plans | Each request is matched by goods id against the plan rows. |  |  | `ai_CollectBuildingGoodsPlan:171` |
| 7 | Requests linked to plans | step |  | Stock and capacity read | Stock is read from the craft store. A request whose storage slot exists but is empty asks the game to clear that slot. |  | `gm_QueryEntities` `gm_GetMsgField` `gm_eval_SlotVoll` `cm_RequestClearLagerslot` | `ai_CollectBuildingGoodsPlan:177` |
| 8 | Stock and capacity read | step |  | Goods on the way added | For each kind 0x0b action of the building the carrier's cargo is added, except goods listed at +0xd0 of the action. The three ordered goods at +0xd6 with amounts at +0xdc are added too. |  | `he_StartHandlungSearch` `he_fn_Handlung` `gm_FindRecordById` `gm_CalcEntityInventoryStats` | `ai_CollectBuildingGoodsPlan:202` |
| 9 | Goods on the way added | step |  | Running jobs added | Running actions of kind 0x14 (categories 8 and 0x0e), 0x15 (category 8) and 0x8c (categories 0x1d and 0x1f) each add (1 + tech effect 0x0b / 100) * 7.5 to the allocated amount of their good. |  | `he_StartHandlungSearch` `he_fn_Handlung` `gm_GetBuildingTechEffect` | `ai_CollectBuildingGoodsPlan:250` |
| 10 | Running jobs added | step |  | Ranked by profit | The master learns which good earns most. ai_CalcProductionGoodProfit prices every plan row, and the rows are sorted by descending slope (+0x34). |  | `ai_CalcProductionGoodProfit` | `ai_CollectBuildingGoodsPlan:295` |
| 11 | Ranked by profit | step |  | Tables from last call | After the sort the request links are rebuilt, linked rows get flag 0x40 on both sides and every plan row stores its rank in plan_index. | `ranked = 1` |  | `ai_CollectBuildingGoodsPlan:309` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_CollectBuildingGoodsPlan(meister, prod, craft) | A Meister pass asks for a fresh plan table. |
| `step` | next phase | The function moves on to its next loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `producible_goods` | input | int | 3 | 0..40 | Entries in the building's production list with a quantity above 1. |
| `distinct_ingredients` | input | int | 4 | 0..140 | Different ingredient goods named by the recipes of those goods. |
| `building_class` | input | int | 0 | 0 = other category, 1 = category 0x0e, 0x08 or 0x20, 2 = category 0x1d (graveyard) or 0x1f | Building category group that decides which special goods are tagged. |
| `special_missing` | input | int | 0 | 0..9 | Special ingredient goods that have no plan row yet and get one appended. |
| `plan_count` | output | int | 0 |  | ai_ProductionGoodsCount: rows in ai_ProductionGoodsPlans. |
| `request_count` | output | int | 0 |  | ai_ResourceCount: rows in ai_ResourceRequests. |
| `ranked` | output | bool | 0 |  | The plan rows are sorted by profit and plan_index holds each row's rank. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_CollectBuildingGoodsPlan` | C source | RELOC | GOLDTL `0x004849b0` | [`ai_CollectBuildingGoodsPlan.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectBuildingGoodsPlan.c) |

## Sub-machines

- [Goods plan class flags](ai-collect-building-goods-plan-class-flags.md): Bits of ai_ProductionGoodsPlans[i].flags (+0x54) that describe what kind of good a plan row is, as opposed to the per pass marks 8 and 0x10. They are reset on every table build and set again by the build, by ai_RunResourceMaster and by ai_PlanGoodIngredients.

## Notes

- RELOC match, so the C source is the evidence.
- The rows appended for special goods (ai_CollectBuildingGoodsPlan:88,115,149) have no row limit, unlike the first loop's 0x20. ai_ProductionGoodsPlans has room for exactly 0x20 rows (GOLDTL 0x0100d0c0..0x0100dbc0); the next global is ai_TradeCartList at 0x0100dbc0. A building whose production list fills all 0x20 rows and also needs a special good that is not in the list would write past the table. Whether any building prototype comes that close depends on the prototype data, which is not in the repository.
- ai_CollectBuildingGoodsPlan:29 zeroes plan field +0x44 (unk_44), which ai-meister-trade-sell-quantity refers to.
- Special goods ids, from A_Obj.dat (lpObjektePROT, 0x41 bytes per object, name at +1) and English name text id*2+0x9a8 in Text_E_Objekte.res: 0x1c1 Toad Eye, 0x1c2 Bat's Blood, 0x1c3 Spider's Leg, 0x1c4 Lavender, 0x1c5 Jasmin, 0x1c6 Wild Rose, 0x1c7 Musk, 0x2af Flax, 0x2b0 Vegetable Dye; 0x225 Bone, 0x226 Skull, 0x227 Shroud; 0x293 Willow Wood, 0x294 Hare, 0x295 Rowan Berry. Known uses: the 0x1d group is fetched with action kind 0x8c in ai_PlanMasterProduction, and the first group (0x1c1 to 0x1c7, 0x2af, 0x2b0) is exempt from theft in a burglary (actions/action-einbruch).
- gm_eval_SlotVoll(store, good, 1000000) (RELOC, GOLDTL 0x0050e000, gm_eval_SlotVoll:1) returns how many more units of the good the store can take, at most 1000000: the free room of the slot that already holds the good, otherwise a full slot (gm_GetStorageSlotCapacity) when the store still has a free slot of the good's class, otherwise 0. Store bytes +0x1c and +0x1d are the slot limits: for a store of kind 0x2a +0x1c counts slots for raw goods (object kind 0x17, and 0x25 outside category 2 buildings) and +0x1d slots for the other goods; other stores use +0x1c for all slots. The constant in the job step is 7.5 (GOLDTL 0x00664124, read at 0x00485377) and the tech factor 0.01 (0x00662910).
