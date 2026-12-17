# Meister production planning pass

Generated from [`data/ai/ai-master-production.json`](../../data/ai/ai-master-production.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

One production planning pass of an AI Meister (workshop master), run from ai_EvaluateMeister. The pass rebuilds the goods plan table, chooses a product, plans its ingredients, removes marks that cannot run, counts workers and tasks, dispatches worker actions and ends with the trade pass. Graveyards use ai_PlanMasterProduction, raw material buildings use ai_RunResourceMaster; the other workshops run one of three functions with their own machines.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-master-production)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 17 | 33 | `ai_ProductionGoodsPlans[i].flags` |

Reviewed: a second reader compared every transition with the code.

![Meister production planning pass](../../svg/ai/ai-master-production.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for evaluation" as s0
    state "Pick pass by building" as s1
    state "Find the building's stores" as s2
    state "Build goods plan table" as s3
    state "Staff and upgrade upkeep" as s4
    state "Graveyard Meister chooses product" as s5
    state "Resource Meister chooses product" as s6
    state "Plan ingredient supply" as s7
    state "Drop marks that cannot run" as s8
    state "Count workers and tasks" as s9
    state "Anything to dispatch" as s10
    state "Dispatch worker actions" as s11
    state "Trade pass" as s12
    state "Ordinary workshop pass" as s13
    state "Pass for categories 0xe, 8, 0x20" as s14
    state "Pass for category 0x1f" as s15
    state "Weapon and armor requests" as s16
    [*] --> s0
    s0 --> s1: evaluate [eligible]
    s0 --> s0: evaluate
    s1 --> s2: [building_kind == 0]
    s1 --> s2: [building_kind == 1]
    s1 --> s16: [building_kind == 2]
    s1 --> s14: [building_kind == 5]
    s1 --> s15: [building_kind == 6]
    s1 --> s13: [building_kind == 4]
    s1 --> s0
    s13 --> s0: step
    s14 --> s0: step
    s15 --> s0: step
    s2 --> s3: [stores_found && building_kind == 0]
    s2 --> s3: [stores_found]
    s2 --> s0
    s3 --> s4: step [building_kind == 0]
    s3 --> s4: step
    s4 --> s5: step [building_kind == 0]
    s4 --> s6: step
    s5 --> s7: step [picked]
    s5 --> s8: step
    s6 --> s7: step [picked]
    s6 --> s8: step
    s7 --> s8: step [building_kind == 0]
    s7 --> s8: step
    s8 --> s9: step [building_kind == 0]
    s8 --> s9: step
    s9 --> s10: step
    s10 --> s12: [ctx_avail == 0 || ctx_want == 0]
    s10 --> s11
    s11 --> s12: step
    s16 --> s12: step
    s12 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for evaluation |  | initial | No production pass is running for this Meister (workshop master). The next ai_EvaluateMeister call may start one. |  |
| Pick pass by building |  | choice | The evaluation looks at the Meister's home building and chooses which planning function handles it. |  |
| Find the building's stores |  | choice | The pass looks up the production list and the craft store of the building. Without them nothing can be planned. |  |
| Build goods plan table |  | normal | The Meister (workshop master) takes stock of what the building can make and what it needs for that. ai_CollectBuildingGoodsPlan fills ai_ProductionGoodsPlans (one row per producible good) and ai_ResourceRequests (one row per ingredient) with stock, incoming amounts and a profit ranking. | [Goods plan table build](ai-collect-building-goods-plan.md) |
| Staff and upgrade upkeep |  | normal | Before choosing a product the Meister hires or manages workers, asks for building upgrades and may pay for a repair or a missing building extension (ai_BuyStallGoods). |  |
| Graveyard Meister chooses product |  | normal | The master of a graveyard (building category 0x1d) decides which good his workers make next. ai_PlanMasterProduction marks its plan row with flag 8. | [Graveyard Meister production pass](ai-plan-master-production.md) |
| Resource Meister chooses product |  | normal | The master of a raw material building (type category 2) decides what his workers mine, harvest or make next. ai_RunResourceMaster marks the plan rows with flag 8 or 0x10. | [Raw material Meister production pass](ai-run-resource-master.md) |
| Plan ingredient supply |  | normal | The master makes sure the chosen good will not lack ingredients. ai_PlanGoodIngredients walks its four ingredients and decides for each whether to make it here, buy it or flag it as urgent. | [Ingredient supply planning for one good](ai-plan-good-ingredients.md) |
| Drop marks that cannot run |  | normal | Plan rows keep flag 8 (produce now) only when every ingredient is in the store. Rows that need a fetch job get flag 0x10 instead. | [Goods plan flag 8: produce now](ai-master-production-flag-produce.md) |
| Count workers and tasks |  | normal | Blocked worker actions are cancelled, free workers are counted and the marked plan rows are counted as tasks. | [Task and worker count for dispatch](ai-master-production-task-count.md) |
| Anything to dispatch |  | choice | With no free worker or no task the pass goes straight to trading. |  |
| Dispatch worker actions |  | normal | Each marked plan row is handed to ai_DispatchMeisterAction with an action kind: 4 produce, 3 or 0x28 for crops, 8 fetch a missing crop, 0x8c for the graveyard's special goods. | [Meister action dispatch (ai_DispatchMeisterAction)](ai-meister-action-dispatch.md) |
| Trade pass |  | normal | The master sends his carts to buy the requested ingredients and sell finished goods. ai_MeisterCollectTrans and ai_MeisterTrade do this, and every pass ends here. | [AI Meister trade pass](ai-meister-trade.md) |
| Ordinary workshop pass |  | normal | An ordinary workshop gets its orders for goods, workers and carts. ai_UpdateMeisterBuilding runs the whole pass: product choice, ingredients, jobs and trade. | [Meister production pass, ordinary workshop (ai_UpdateMeisterBuilding)](ai-meister-building-update.md) |
| Pass for categories 0xe, 8, 0x20 |  | normal | A workshop that needs special goods, which its own workers must fetch, gets its orders. ai_StartMeisterProduction runs the whole pass for categories 0xe, 8 and 0x20. | [Meister production pass, categories 0xe, 8 and 0x20 (ai_StartMeisterProduction)](ai-meister-start-production.md) |
| Pass for category 0x1f |  | normal | A building of category 0x1f gets its orders for goods, workers and carts. ai_RunWorkshopMaster runs the whole pass. | [Meister production pass, category 0x1f (ai_RunWorkshopMaster)](ai-run-workshop-master.md) |
| Weapon and armor requests |  | normal | Guard, thief and robber Meister do not produce goods. ai_CollectGoodsResources lists weapons and armor as wanted goods so the trade pass can buy them. | [Weapon and armor request list](ai-collect-goods-resources.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for evaluation | evaluate | `eligible` | Pick pass by building | The master starts to plan the work of his building. ai_EvaluateMeister accepts him because it is past 06:30, gm_CanEvaluateMaster agrees and bit 0 (value 1) of his flag word +0x1b4 is set. | `ctx_want = 0`<br>`ctx_avail = 0`<br>`dispatch_ran = 0`<br>`trade_ran = 0` |  | `ai_EvaluateMeister.c:77` |
| 1 | Waiting for evaluation | evaluate |  | Waiting for evaluation | The Meister is not evaluated this tick: too early in the day, not allowed, or not AI controlled. |  |  | `ai_EvaluateMeister.c:84` |
| 2 | Pick pass by building | automatic | `building_kind == 0` | Find the building's stores | A graveyard (category 0x1d, among building type categories 1 and 4) is planned by ai_PlanMasterProduction. |  | `ai_PlanMasterProduction` | `ai_EvaluateMeister.c:117` |
| 3 | Pick pass by building | automatic | `building_kind == 1` | Find the building's stores | A raw material building (type category 2) is planned by ai_RunResourceMaster. |  | `ai_RunResourceMaster` | `ai_EvaluateMeister.c:127` |
| 4 | Pick pass by building | automatic | `building_kind == 2` | Weapon and armor requests | Guard house (category 0x13), thieves (4) and robbers (0x10) run their own ai_CalcMeister function, which calls ai_CollectGoodsResources before trading. |  | `ai_CalcMeisterWache` `ai_CalcMeisterDiebe` `ai_CalcMeisterRaeuber` | `ai_EvaluateMeister.c:132` |
| 5 | Pick pass by building | automatic | `building_kind == 5` | Pass for categories 0xe, 8, 0x20 | The building is a workshop (type category 1 or 4) of category 0xe, 8 or 0x20. |  | `ai_StartMeisterProduction` | `ai_EvaluateMeister.c:114` |
| 6 | Pick pass by building | automatic | `building_kind == 6` | Pass for category 0x1f | The building is a workshop of category 0x1f. |  | `ai_RunWorkshopMaster` | `ai_EvaluateMeister.c:120` |
| 7 | Pick pass by building | automatic | `building_kind == 4` | Ordinary workshop pass | Any other workshop of type category 1 or 4. |  | `ai_UpdateMeisterBuilding` | `ai_EvaluateMeister.c:123` |
| 8 | Pick pass by building | automatic |  | Waiting for evaluation | Banks (category 5) and warehouses (9) have their own master routines and do not produce; other buildings have none. |  | `ai_CalcMeisterBank` `ai_CalcMeisterLager` | `ai_EvaluateMeister.c:140` |
| 9 | Ordinary workshop pass | step |  | Waiting for evaluation | The workshop's pass is complete. |  |  | `ai_EvaluateMeister.c:123` |
| 10 | Pass for categories 0xe, 8, 0x20 | step |  | Waiting for evaluation | The workshop's pass is complete. |  |  | `ai_EvaluateMeister.c:114` |
| 11 | Pass for category 0x1f | step |  | Waiting for evaluation | The building's pass is complete. |  |  | `ai_EvaluateMeister.c:120` |
| 12 | Find the building's stores | automatic | `stores_found && building_kind == 0` | Build goods plan table | The graveyard has a production list (query type 0xff) and a craft store (0x2a), so the plan table is built. |  | `gm_QueryEntities` `ai_CollectBuildingGoodsPlan` | `0x004834e3` |
| 13 | Find the building's stores | automatic | `stores_found` | Build goods plan table | The raw material building has its production list, craft store and third store (query type 0xfe), so the plan table is built. |  | `gm_QueryEntities` `ai_CollectBuildingGoodsPlan` | `0x0047f73e` |
| 14 | Find the building's stores | automatic |  | Waiting for evaluation | A store record is missing. The function returns without planning or trading. |  |  | `0x004834b3` |
| 15 | Build goods plan table | step | `building_kind == 0` | Staff and upgrade upkeep | Graveyard upkeep: hire a worker, request slot and extension upgrades, pay for a repair or a missing extension, flag workers for training, send action 0x8f and update arriving workers. |  | `ai_TryHireWorker` `gm_TryAutoUpgradeBuildingSlots` `ai_RequestAusbauUpgrade` `ai_BuyStallGoods` `ai_FlagWorkerTrainingNeeded` `ai_SendAction0x8f` `gm_UpdateWorkerArrival` | `0x004834e9` |
| 16 | Build goods plan table | step |  | Staff and upgrade upkeep | Raw material building upkeep: goods that are ingredients of another local good get flag 4, then workers are managed, upgrades requested and a repair or missing extension paid for. |  | `ai_ManageMeisterWorkers` `gm_TryAutoUpgradeBuildingSlots` `ai_RequestAusbauUpgrade` `ai_BuyStallGoods` | `0x0047f7fd` |
| 17 | Staff and upgrade upkeep | step | `building_kind == 0` | Graveyard Meister chooses product | The graveyard Meister reads the hour and starts choosing a product. |  |  | `0x00483518` |
| 18 | Staff and upgrade upkeep | step |  | Resource Meister chooses product | The resource Meister runs his one time setup, takes over an existing kind 9 action and starts choosing a product. |  |  | `0x0047f81e` |
| 19 | Graveyard Meister chooses product | step | `picked` | Plan ingredient supply | A good was chosen. Its ingredient requests are planned and the good is remembered in f_1bc. |  | `ai_PlanGoodIngredients` | `0x004835b5` |
| 20 | Graveyard Meister chooses product | step |  | Drop marks that cannot run | No good qualifies. f_1bc is set to 0 and the pass continues with restocking only. |  |  | `0x00483b49` |
| 21 | Resource Meister chooses product | step | `picked` | Plan ingredient supply | A good was chosen by the owner's wish, the ranked scan or the fallback scan. Its ingredient requests are planned. |  | `ai_PlanGoodIngredients` | `0x0047fc59` |
| 22 | Resource Meister chooses product | step |  | Drop marks that cannot run | No good qualifies in any of the three scans. |  |  | `0x0047fd32` |
| 23 | Plan ingredient supply | step | `building_kind == 0` | Drop marks that cannot run | Graveyard: empty storage slots of goods not in production are cleared, cheap ingredients are restocked, then flag 8 is removed from rows with a missing ingredient or with class flag 0x400. |  | `ai_RequestProductionGoods` `ai_PlanResourceRestock` | `0x00483b79` |
| 24 | Plan ingredient supply | step |  | Drop marks that cannot run | Resource building: flag 8 is removed from rows with a missing ingredient. A crop (object kind 0x17) that is not in the store trades flag 8 for flag 0x10. |  |  | `0x0047fd6f` |
| 25 | Drop marks that cannot run | step | `building_kind == 0` | Count workers and tasks | Graveyard: blocked actions of kind 4 are cancelled; workers that are idle or on a kind 4 action are taken off it (he_AssignActionSlot with action 0) and counted; grave care (Grabpflege) is started. | `ctx_avail = free_workers`<br>`ctx_want = min(flagged_plans, free_workers)` | `ai_CancelBlockedActions` `he_AssignActionSlot` `ai_StartGrabpflege` | `0x00483cf1` |
| 26 | Drop marks that cannot run | step |  | Count workers and tasks | Resource building: blocked actions of kinds 4, 8 and 3 are cancelled; workers not on a kind 0x28 action are taken off their action (he_AssignActionSlot with action 0) and counted. | `ctx_avail = free_workers`<br>`ctx_want = min(flagged_plans, free_workers)` | `ai_CancelBlockedActions` `he_AssignActionSlot` | `0x0047fe45` |
| 27 | Count workers and tasks | step |  | Anything to dispatch | The task count is clamped to the worker count and both are stored in the action context. |  |  | `0x00483dd0` |
| 28 | Anything to dispatch | automatic | `ctx_avail == 0 \|\| ctx_want == 0` | Trade pass | No free worker or no marked plan row: nothing is dispatched. |  |  | `0x00483ddc` |
| 29 | Anything to dispatch | automatic |  | Dispatch worker actions | Workers and tasks exist, so the action context is filled in and the plan table is walked. | `dispatch_ran = 1` |  | `0x00483dea` |
| 30 | Dispatch worker actions | step |  | Trade pass | Every marked row was passed to ai_DispatchMeisterAction. The resource pass also clears empty storage slots here. |  | `ai_DispatchMeisterAction` `ai_RequestProductionGoods` | `0x00483e13` |
| 31 | Weapon and armor requests | step |  | Trade pass | The weapon and armor requests are sized, workers are armed and the trade pass buys what is missing. |  | `ai_PlanMeisterSupplies` `ai_ArmMeisterWorkers` `ai_MeisterCollectTrans` `ai_MeisterTrade` | `0x00480395` |
| 32 | Trade pass | step |  | Waiting for evaluation | Transports are collected and goods bought and sold. The pass is over until the next evaluation. | `trade_ran = 1` | `ai_MeisterCollectTrans` `ai_MeisterTrade` | `0x00483eda` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `evaluate` | ai_EvaluateMeister(meister) | The AI evaluates one Meister. |
| `step` | next phase | The pass moves on to its next phase inside the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `eligible` | input | bool | 1 |  | The clock is past 06:30, gm_CanEvaluateMaster accepts the Meister and bit 0 of his flag word +0x1b4 is set: the player allowed him to run the business (see character-script-flag). |
| `building_kind` | input | int | 0 | 0 = graveyard, category 0x1d, 1 = raw material building, type category 2, 2 = guard house, thieves or robbers, 3 = bank, warehouse or none, 4 = ordinary workshop, 5 = workshop of category 0xe, 8 or 0x20, 6 = category 0x1f | Which planning function ai_EvaluateMeister selects for the home building. |
| `stores_found` | input | bool | 1 |  | gm_QueryEntities found the production list and the store records of the building. |
| `picked` | input | bool | 1 |  | The choice phase found a good to produce. |
| `flagged_plans` | input | int | 1 | 0..8 | Number of flag 8 and flag 0x10 marks left in ai_ProductionGoodsPlans after pruning. |
| `free_workers` | input | int | 2 | 0..8 | Workers of the building that the pass may reassign. |
| `ctx_want` | output | int | 0 |  | Action context [5]: tasks to hand out, never more than the workers. |
| `ctx_avail` | output | int | 0 |  | Action context [6]: free workers. |
| `dispatch_ran` | output | bool | 0 |  | ai_DispatchMeisterAction was called in this pass. |
| `trade_ran` | output | bool | 0 |  | ai_MeisterTrade was called in this pass. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_EvaluateMeister` | C source | RELOC | GOLDTL `0x0047de50` | [`ai_EvaluateMeister.c`](../../../../src/Develop/DieGildeAddOn/game/ai_EvaluateMeister.c) |
| `ai_PlanMasterProduction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483480` | [`ai_PlanMasterProduction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c) |
| `ai_RunResourceMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047f6b0` | [`ai_RunResourceMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c) |
| `ai_CollectBuildingGoodsPlan` | C source | RELOC | GOLDTL `0x004849b0` | [`ai_CollectBuildingGoodsPlan.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectBuildingGoodsPlan.c) |
| `ai_PlanGoodIngredients` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004868d0` | [`ai_PlanGoodIngredients.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanGoodIngredients.c) |
| `ai_CollectGoodsResources` | C source | RELOC | GOLDTL `0x00485650` | [`ai_CollectGoodsResources.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectGoodsResources.c) |
| `ai_CalcMeisterWache` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00480330` | [`ai_CalcMeisterWache.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CalcMeisterWache.c) |

## Sub-machines

- [Goods plan flag 8: produce now](ai-master-production-flag-produce.md): Flag 8 in ai_ProductionGoodsPlans[i].flags marks the good a Meister will have produced in the current pass. The choice phase sets it, the prune step removes it when the store does not hold what is needed, and the dispatch loop turns each surviving mark into a worker action. The table build clears it on every pass.
- [Goods plan table build](ai-collect-building-goods-plan.md): ai_CollectBuildingGoodsPlan rebuilds the two planning tables for one building on every call: ai_ProductionGoodsPlans (goods the building can make, 0x58 bytes each, at most 0x20 listed) and ai_ResourceRequests (their ingredients, 0x40 bytes each, at most 0x80). It then fills in stock, goods on the way, running jobs, profit and rank.
- [Graveyard Meister production pass](ai-plan-master-production.md): ai_PlanMasterProduction is the pass for a Meister in a building of category 0x1d (graveyard). It keeps producing the good remembered in f_1bc while that works, otherwise follows the human owner's wish or picks a random producible good, then dispatches production (action 4) and the fetching of special goods (action 0x8c) and ends with the trade pass.
- [Ingredient supply planning for one good](ai-plan-good-ingredients.md): ai_PlanGoodIngredients walks the four ingredient slots of one goods plan row. Each used slot is routed by the kind of ingredient: a special good is only flagged as urgent, a good made in the same building is planned recursively, any other good gets a purchase quantity from a supplier. The function always returns 1.
- [Meister action dispatch (ai_DispatchMeisterAction)](ai-meister-action-dispatch.md): A workshop master (Meister) hands out one planned job to its idle workers. The action context names the job kind, the goods and how many workers the job should get. Four kinds build a group message themselves; mining, production and search jobs (3 Abbau, 4 Produktion, 8 Suchen) first look for an already running action of that kind for the same goods and either start a new one or attach free workers to the running one. Every call counts in ctx[7]; assigned workers count in ctx[8].
- [Meister production pass, categories 0xe, 8 and 0x20 (ai_StartMeisterProduction)](ai-meister-start-production.md): ai_StartMeisterProduction is the production pass of an AI Meister (workshop master) for a building of category 0xe, 8 or 0x20 (building names for these category ids were not looked up), called from ai_EvaluateMeister. The Meister keeps the product remembered at +0x1bc while it can still be made, otherwise follows the human owner's wish or picks a random producible good, then orders ingredients, hands tasks to free workers and ends with the trade pass.
- [Meister production pass, category 0x1f (ai_RunWorkshopMaster)](ai-run-workshop-master.md): ai_RunWorkshopMaster is the production pass of an AI Meister (workshop master) for a building of category 0x1f (the building name for this category id was not looked up), called from ai_EvaluateMeister. The Meister keeps the product remembered at +0x1bc while it can still be made, otherwise follows the human owner's wish or picks a random producible good, then orders ingredients, hands tasks to free workers and ends with the trade pass.
- [Meister production pass, ordinary workshop (ai_UpdateMeisterBuilding)](ai-meister-building-update.md): ai_UpdateMeisterBuilding is the production pass of an AI Meister (workshop master) for a building of building class 1 or 4 whose category is none of 0xe, 8, 0x20, 0x1d and 0x1f (the ordinary workshops), called from ai_EvaluateMeister. The Meister keeps the product remembered at +0x1bc while it can still be made, otherwise follows the human owner's wish or picks a random producible good, then orders ingredients, hands tasks to free workers and ends with the trade pass.
- [Raw material Meister production pass](ai-run-resource-master.md): ai_RunResourceMaster is the pass for a Meister in a building of type category 2 (raw material producers). It chooses the most profitable good that can be made, handles crops (object kind 0x17) through the store and through planting in category 0xb buildings, dispatches actions 8, 3, 4 and 0x28 and ends with the trade pass.
- [Task and worker count for dispatch](ai-master-production-task-count.md): Before dispatching, both passes count free workers and marked plan rows, clamp the task count to the worker count and store both in the action context ([5] and [6]). If either is 0 the dispatch loop is skipped and only the trade pass runs.
- [Weapon and armor request list](ai-collect-goods-resources.md): ai_CollectGoodsResources adds one ai_ResourceRequests row for every weapon and armor good the Meister of a guard house, thieves' or robbers' building should stock, then counts goods already on the way. The callers empty both planning tables first and run the trade pass afterwards.

## Notes

- Goods plan flags (ai_ProductionGoodsPlans[i].flags, +0x54) written by this pass: 8 produce now, 0x10 fetch job, 2 wanted as ingredient, 4 not a direct product, class bits 0x20, 0x40, 0x200, 0x400. Counters: ai_ProductionGoodsCount (0x100b0ac), ai_ResourceCount (0x100b0a8).
- Actions dispatched: graveyard pass 4 and 0x8c. Resource pass 8, 3, 4 and 0x28. Kinds 0x14 and 0x15 are not dispatched by the five functions covered here. ai_CollectBuildingGoodsPlan only counts running actions of kinds 0x14, 0x15 and 0x8c.
- Action context passed to ai_DispatchMeisterAction, nine ints: [0] action kind, [1] Meister entity, [2] goods plan row, [3] craft store record, [4] 0 in the graveyard pass and the third store record in the resource pass, [5] task count clamped to the worker count, [6] free worker count, [7] and [8] counters started at 0 for the dispatcher.
- ai_DispatchMeisterAction is documented as machine ai-meister-action-dispatch. The dispatch state links to it.
- ai_PlanMasterProduction, ai_RunResourceMaster and ai_PlanGoodIngredients are SIZE_MISMATCH. Their control flow was read from GOLDTL native code and agrees with the C source except for one jump in ai_RunResourceMaster (see ai-run-resource-master).
- The trade state links to ai-meister-trade. ai_CancelBlockedActions is listed in calls only.
- The resource pass can leave without trading when the scene record of a category 0xb building is missing (0x00480024). The top machine does not model that exit, ai-run-resource-master does.
- ai_CollectBuildingGoodsPlan is also called by ai_StartMeisterProduction, ai_RunWorkshopMaster and ai_UpdateMeisterBuilding (C call sites, not covered here).
- The call from ai_CalcMeisterWache was confirmed natively at 0x00480370. The calls from ai_CalcMeisterDiebe (0x0048144b) and ai_CalcMeisterRaeuber (0x00482407) are documented in ai-collect-goods-resources.
