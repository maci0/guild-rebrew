# Goods plan flag 8: produce now

Generated from [`data/ai/ai-master-production-flag-produce.json`](../../data/ai/ai-master-production-flag-produce.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

Flag 8 in ai_ProductionGoodsPlans[i].flags marks the good a Meister will have produced in the current pass. The choice phase sets it, the prune step removes it when the store does not hold what is needed, and the dispatch loop turns each surviving mark into a worker action. The table build clears it on every pass.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-master-production-flag-produce)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 13 | `ai_ProductionGoodsPlans[i].flags & 8` |

Reviewed: a second reader compared every transition with the code.

![Goods plan flag 8: produce now](../../svg/ai/ai-master-production-flag-produce.svg)

```mermaid
stateDiagram-v2
    state "Not in production" as s0
    state "Produce now" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: collect
    s0 --> s1: choose [graveyard]
    s0 --> s1: choose
    s0 --> s1: needed-as-ingredient
    s1 --> s0: prune [graveyard && special]
    s1 --> s0: prune [graveyard && !ingredients_in_store]
    s1 --> s0: prune [!graveyard && crop && !category_b && !crop_in_s…]
    s1 --> s0: prune [!graveyard && !crop && !ingredients_in_store]
    s1 --> s1: prune
    s1 --> s1: dispatch [graveyard]
    s1 --> s1: dispatch [crop && category_b]
    s1 --> s1: dispatch [crop]
    s1 --> s1: dispatch
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not in production | `0` | initial | The good is not marked. ai_RequestProductionGoods clears its storage slot if the stock is 0. |  |
| Produce now | `8` | normal | The good is marked for production in this pass and counts as one task. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | collect |  | Not in production | Every pass starts from a fresh row without marks. | `fetch_instead = 0`<br>`action = 0` |  | `ai_CollectBuildingGoodsPlan.c:86` |
| 1 | Not in production | choose | `graveyard` | Produce now | Graveyard pass: remembered product (0x004835ab, 0x004836de), owner wish (0x00483811) or random scan (0x00483aad). |  |  | `0x004835ab` |
| 2 | Not in production | choose |  | Produce now | Resource pass: owner wish (0x0047fbdf) or ranked scan (0x0047fc4e). |  |  | `0x0047fbdf` |
| 3 | Not in production | needed-as-ingredient |  | Produce now | A chosen product needs this good, its stock is under a quarter of capacity and capacity exceeds one batch. |  |  | `0x00486a87` |
| 4 | Produce now | prune | `graveyard && special` | Not in production | Graveyard pass: special goods are never produced with action 4, so the mark is removed. |  |  | `0x00483bde` |
| 5 | Produce now | prune | `graveyard && !ingredients_in_store` | Not in production | Graveyard pass: an ingredient request holds less than the recipe amount. |  |  | `0x00483bac` |
| 6 | Produce now | prune | `!graveyard && crop && !category_b && !crop_in_store` | Not in production | Resource pass: the crop is not in the store, so it must be fetched first. The mark becomes flag 0x10. | `fetch_instead = 1` |  | `0x0047fdf9` |
| 7 | Produce now | prune | `!graveyard && !crop && !ingredients_in_store` | Not in production | Resource pass: an ingredient request holds less than the recipe amount. |  |  | `0x0047fe1e` |
| 8 | Produce now | prune |  | Produce now | The store holds everything, so the mark stays. |  |  | `0x0047fe2a` |
| 9 | Produce now | dispatch | `graveyard` | Produce now | Graveyard pass: kind 4 is dispatched, unless the same row also has flag 0x10. | `action = 4` | `ai_DispatchMeisterAction` | `0x00483e74` |
| 10 | Produce now | dispatch | `crop && category_b` | Produce now | Resource pass, crop in a category 0xb building: kind 0x28 is dispatched. | `action = 0x28` | `ai_DispatchMeisterAction` | `0x00480236` |
| 11 | Produce now | dispatch | `crop` | Produce now | Resource pass, crop in another building: kind 3 is dispatched. | `action = 3` | `ai_DispatchMeisterAction` | `0x00480228` |
| 12 | Produce now | dispatch |  | Produce now | Resource pass, ordinary good: kind 4 is dispatched. | `action = 4` | `ai_DispatchMeisterAction` | `0x00480270` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `collect` | plan table build | ai_CollectBuildingGoodsPlan recreates the row with flags 0. |
| `choose` | chosen as product | The choice phase of either pass settles on this good with everything in stock. |
| `needed-as-ingredient` | needed by a chosen product | ai_PlanGoodIngredients finds this locally made good running low. |
| `prune` | prune step | The pass checks its marks against the store. |
| `dispatch` | dispatch loop | The pass walks the plan table and dispatches actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `graveyard` | input | bool | 0 |  | The graveyard pass (ai_PlanMasterProduction) is running, otherwise the resource pass. |
| `special` | input | bool | 0 |  | The plan row has class flag 0x400. |
| `crop` | input | bool | 0 |  | The good has object kind 0x17. |
| `category_b` | input | bool | 0 |  | The building prototype category is 0xb. |
| `crop_in_store` | input | bool | 1 |  | The third store holds a batch of the crop. |
| `ingredients_in_store` | input | bool | 1 |  | Every ingredient request holds at least the recipe amount. |
| `fetch_instead` | output | bool | 0 |  | The prune step replaced the mark with flag 0x10. |
| `action` | output | int | 0 | 0 = none, 3 = kind 3, 4 = kind 4, 40 = kind 0x28 | Action kind dispatched for the row. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_PlanMasterProduction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483480` | [`ai_PlanMasterProduction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c) |
| `ai_RunResourceMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047f6b0` | [`ai_RunResourceMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c) |
| `ai_PlanGoodIngredients` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004868d0` | [`ai_PlanGoodIngredients.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanGoodIngredients.c) |
| `ai_CollectBuildingGoodsPlan` | C source | RELOC | GOLDTL `0x004849b0` | [`ai_CollectBuildingGoodsPlan.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectBuildingGoodsPlan.c) |

## Notes

- The prune loops test all four ingredient slots through the stock field of ai_ResourceRequests (0x100b0e8) indexed by the slot value, without skipping unused slots that hold -1 (0x00483ba4, 0x0047fe16). The C source does the same.
- In a category 0xb building a chosen crop keeps flag 8 and also gets flag 0x10 (0x0047fdb9).
- Reader outside the two passes: ai_RequestProductionGoods.c tests flag 8 before clearing an empty storage slot. Other Meister functions (ai_StartMeisterProduction, ai_RunWorkshopMaster, ai_UpdateMeisterBuilding) are outside this assignment.
