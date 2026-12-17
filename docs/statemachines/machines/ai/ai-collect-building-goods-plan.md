# Goods plan table build

Generated from [`data/ai/ai-collect-building-goods-plan.json`](../../data/ai/ai-collect-building-goods-plan.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

ai_CollectBuildingGoodsPlan rebuilds the two planning tables for one building on every call: ai_ProductionGoodsPlans (goods the building can make, 0x58 bytes each, at most 0x20 listed) and ai_ResourceRequests (their ingredients, 0x40 bytes each, at most 0x80). It then fills in stock, goods on the way, running jobs, profit and rank.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-collect-building-goods-plan)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 12 | `ai_ProductionGoodsCount, ai_ResourceCount` |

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
| Stock and capacity read |  | normal | Every plan and request row knows how much of its good lies in the craft store and the capacity figure from gm_eval_SlotVoll. |  |
| Goods on the way added |  | normal | Goods carried or ordered by the building's running trade actions (kind 0x0b) count toward plan amount and request allocated. |  |
| Running jobs added |  | normal | Running production style actions add their expected output to the allocated amount of the matching request. |  |
| Ranked by profit |  | normal | The plan rows are sorted so the most profitable good comes first. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Tables from last call | call |  | Producible goods listed | The plan table is emptied and refilled from the production list. Goods with quantity 1 or less are left out and the list stops at 0x20 rows. | `plan_count = min(producible_goods, 0x20)`<br>`request_count = 0`<br>`ranked = 0` | `gm_QueryEntities` `gm_NextEntityQueryMatch` | `ai_CollectBuildingGoodsPlan.c:70` |
| 1 | Producible goods listed | step |  | Ingredient requests built | The request table is emptied. Each recipe ingredient is looked up and appended when it is new. | `request_count = min(distinct_ingredients, 0x80)` |  | `ai_CollectBuildingGoodsPlan.c:92` |
| 2 | Ingredient requests built | automatic | `distinct_ingredients > 0x80` | Tables from last call | The request table is full at 0x80 rows. The function returns at once, leaving stock, rank and links unset for this call. |  |  | `ai_CollectBuildingGoodsPlan.c:105` |
| 3 | Ingredient requests built | automatic | `building_class == 1` | Special goods tagged | Category 0x0e, 0x08 or 0x20: ingredients 0x1c4 to 0x1c7, 0x2af and 0x2b0 get flags 0x24, ingredients 0x1c1 to 0x1c3 get 0x204. A missing plan row is appended with the same flags. | `plan_count += special_missing` |  | `ai_CollectBuildingGoodsPlan.c:127` |
| 4 | Ingredient requests built | automatic | `building_class == 2` | Special goods tagged | Category 0x1d or 0x1f: ingredients 0x225 to 0x227 and 0x293 to 0x295 get flags 0x404. A missing plan row is appended with the same flags. | `plan_count += special_missing` |  | `ai_CollectBuildingGoodsPlan.c:191` |
| 5 | Ingredient requests built | automatic |  | Special goods tagged | Other buildings have no special goods, so no class flag is set. |  |  | `ai_CollectBuildingGoodsPlan.c:223` |
| 6 | Special goods tagged | step |  | Requests linked to plans | Each request is matched by goods id against the plan rows. |  |  | `ai_CollectBuildingGoodsPlan.c:226` |
| 7 | Requests linked to plans | step |  | Stock and capacity read | Stock is read from the craft store. A request whose storage slot exists but is empty asks the game to clear that slot. |  | `gm_QueryEntities` `gm_GetMsgField` `gm_eval_SlotVoll` `cm_RequestClearLagerslot` | `ai_CollectBuildingGoodsPlan.c:232` |
| 8 | Stock and capacity read | step |  | Goods on the way added | For each kind 0x0b action of the building the carrier's cargo is added, except goods listed at +0xd0 of the action. The three ordered goods at +0xd6 with amounts at +0xdc are added too. |  | `he_StartHandlungSearch` `he_fn_Handlung` `gm_FindRecordById` `gm_CalcEntityInventoryStats` | `ai_CollectBuildingGoodsPlan.c:257` |
| 9 | Goods on the way added | step |  | Running jobs added | Running actions of kind 0x14 (categories 8 and 0x0e), 0x15 (category 8) and 0x8c (categories 0x1d and 0x1f) each add (1 + tech effect 0x0b / 100) * flt_7_5 to the allocated amount of their good. |  | `he_StartHandlungSearch` `he_fn_Handlung` `gm_GetBuildingTechEffect` | `ai_CollectBuildingGoodsPlan.c:305` |
| 10 | Running jobs added | step |  | Ranked by profit | The master learns which good earns most. ai_CalcProductionGoodProfit prices every plan row, and the rows are sorted by descending slope (+0x34). |  | `ai_CalcProductionGoodProfit` | `ai_CollectBuildingGoodsPlan.c:350` |
| 11 | Ranked by profit | step |  | Tables from last call | After the sort the request links are rebuilt, linked rows get flag 0x40 on both sides and every plan row stores its rank in plan_index. | `ranked = 1` |  | `ai_CollectBuildingGoodsPlan.c:364` |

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
- The rows appended for special goods (lines 143, 170, 204) are not checked against the 0x20 row limit that the first loop applies.
- Line 84 zeroes plan field +0x44 (unk_44), which ai-meister-trade-sell-quantity refers to.
- What the special goods ids are called in the game was not established here. The 0x1d group is fetched with action kind 0x8c in ai_PlanMasterProduction.
- flt_7_5 is a float constant whose value was not read. Its name suggests 7.5.
- gm_eval_SlotVoll is treated as a capacity figure because its result is stored in the capacity field. Its exact unit was not checked.
