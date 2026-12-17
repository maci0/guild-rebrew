# Graveyard Meister production pass

Generated from [`data/ai/ai-plan-master-production.json`](../../data/ai/ai-plan-master-production.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

ai_PlanMasterProduction is the pass for a Meister in a building of category 0x1d (graveyard). It keeps producing the good remembered in f_1bc while that works, otherwise follows the human owner's wish or picks a random producible good, then dispatches production (action 4) and the fetching of special goods (action 0x8c) and ends with the trade pass.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-plan-master-production)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 14 | 25 | `meister->f_1bc, meister->f_1b4 & 0x100` |

Reviewed: a second reader compared every transition with the code.

![Graveyard Meister production pass](../../svg/ai/ai-plan-master-production.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Find stores" as s1
    state "Upkeep done" as s2
    state "Check the hour" as s3
    state "Try remembered product" as s4
    state "Human owner" as s5
    state "Check the owner's wish" as s6
    state "Random scan, ingredients in stock" as s7
    state "Random scan, ingredients missing" as s8
    state "Product decided" as s9
    state "Marks checked against stock" as s10
    state "Workers and tasks" as s11
    state "Dispatch actions" as s12
    state "Trade pass" as s13
    [*] --> s0
    s0 --> s1: call
    s1 --> s0: [!stores_found]
    s1 --> s2
    s2 --> s3: step
    s3 --> s4: [hour != 8 && hour != 13]
    s3 --> s5: [!latch_100]
    s3 --> s4: [f_1bc != 0]
    s3 --> s5
    s4 --> s9: [f_1bc != 0 && remembered_ok]
    s4 --> s5
    s5 --> s6: [human_owner]
    s5 --> s7
    s6 --> s9: [human_pick == 1]
    s6 --> s9: [human_pick == 2]
    s6 --> s7
    s7 --> s9: [scan_result == 1]
    s7 --> s8
    s8 --> s9: [scan_result == 2]
    s8 --> s9
    s9 --> s10: step
    s10 --> s11: step
    s11 --> s13: [free_workers == 0 || ctx_want == 0]
    s11 --> s12
    s12 --> s13: step
    s13 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The pass is not active. f_1bc and bit 0x100 keep their values between calls. |  |
| Find stores |  | choice | The production list and craft store of the building are looked up. |  |
| Upkeep done |  | normal | The plan table is built and the routine jobs are done: hiring, slot upgrade (threshold 0x4b), extension upgrade (0x19), stall goods, worker training, action 0x8f, arriving workers. |  |
| Check the hour |  | choice | At hour 8 and hour 13 the Meister reconsiders his product once. At other hours he tries to keep it. | [Product reset latch at hours 8 and 13](ai-plan-master-hour-latch.md) |
| Try remembered product |  | choice | The plan table is searched for the good stored in f_1bc. |  |
| Human owner |  | choice | A building whose owner slot has kind 6 lets the owner's production wish go first. |  |
| Check the owner's wish |  | choice | The wished good must be in the table, fit the store levels and capacity, and be wanted by the town market. |  |
| Random scan, ingredients in stock |  | choice | A shuffled order of all 32 table indices (0 to 0x1f) is made, and its first ai_ProductionGoodsCount entries are visited, looking for a good that can be produced right now. With fewer than 32 rows this visits only a random subset of the current rows and also rows beyond the count, which still hold data of an earlier table build. |  |
| Random scan, ingredients missing |  | choice | The same shuffled index list is tried again (same subset, possibly stale rows), now accepting goods whose ingredients still have to be bought. |  |
| Product decided |  | normal | f_1bc holds the product for this pass, or 0 when nothing can be made. |  |
| Marks checked against stock |  | normal | Flag 8 survives only on rows whose ingredients are all in the store. Special goods that run short carry flag 0x10. |  |
| Workers and tasks |  | choice | The number of marked rows and of free workers decide whether anything is dispatched. |  |
| Dispatch actions |  | normal | The plan table is walked in rank order and each marked row is handed to ai_DispatchMeisterAction. | [Meister action dispatch (ai_DispatchMeisterAction)](ai-meister-action-dispatch.md) |
| Trade pass |  | normal | Transports are collected and ai_MeisterTrade buys ingredients and sells products. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | call |  | Find stores | The pass starts for one graveyard Meister. | `flag8 = 0`<br>`flag10 = 0`<br>`log = 0`<br>`ctx_want = 0`<br>`action_4 = 0`<br>`action_8c = 0`<br>`trade_ran = 0` | `gm_QueryEntities` | `0x00483480` |
| 1 | Find stores | automatic | `!stores_found` | Not running | The production list or the craft store is missing. The function returns without doing anything. |  |  | `0x004834b3` |
| 2 | Find stores | automatic |  | Upkeep done | Both stores exist, so the plan table is built and upkeep runs. |  | `ai_CollectBuildingGoodsPlan` `ai_TryHireWorker` `gm_TryAutoUpgradeBuildingSlots` `ai_RequestAusbauUpgrade` `ai_BuyStallGoods` `ai_FlagWorkerTrainingNeeded` `ai_SendAction0x8f` `gm_UpdateWorkerArrival` | `0x004834e3` |
| 3 | Upkeep done | step |  | Check the hour | The game hour is read to decide whether the product is kept. |  |  | `0x00483518` |
| 4 | Check the hour | automatic | `hour != 8 && hour != 13` | Try remembered product | Any hour other than 8 and 13: the hour latch is cleared and the remembered product is tried first. | `latch_100 = 0` |  | `0x00483535` |
| 5 | Check the hour | automatic | `!latch_100` | Human owner | First pass in hour 8 or 13: the remembered product is forgotten and the latch is set, so a fresh choice is made. | `f_1bc = 0`<br>`latch_100 = 1` |  | `0x00483642` |
| 6 | Check the hour | automatic | `f_1bc != 0` | Try remembered product | Later pass in the same hour 8 or 13 with a product already chosen: it is tried again. |  |  | `0x00483654` |
| 7 | Check the hour | automatic |  | Human owner | Later pass in hour 8 or 13 with no product: a fresh choice is made. |  |  | `0x0048365e` |
| 8 | Try remembered product | automatic | `f_1bc != 0 && remembered_ok` | Product decided | The remembered good can still be produced. Its row gets flag 8 and its ingredients are planned. | `flag8 = 1` | `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x004835ab` |
| 9 | Try remembered product | automatic |  | Human owner | The remembered good is gone from the table, does not fit or lacks ingredients. A fresh choice is made. |  |  | `0x004835dd` |
| 10 | Human owner | automatic | `human_owner` | Check the owner's wish | The owner slot has kind 6 and a wished good was returned. |  | `hp_PickWeightedProdItem` | `0x00483607` |
| 11 | Human owner | automatic |  | Random scan, ingredients in stock | No human owner or no wish, so the Meister decides alone. |  |  | `0x00483600` |
| 12 | Check the owner's wish | automatic | `human_pick == 1` | Product decided | The wished good can be produced with the ingredients in stock. Flag 8 is set and the good is remembered. | `flag8 = 1`<br>`f_1bc = candidate_good`<br>`log = 1` | `gm_FindCityItemHolder` `gm_eval_SlotVoll` `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x0048380a` |
| 13 | Check the owner's wish | automatic | `human_pick == 2` | Product decided | The wished good lacks ingredients but can be supplied. Its ingredients are planned without flag 8, so nothing is produced this pass. | `f_1bc = candidate_good`<br>`log = 2` | `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x004837cb` |
| 14 | Check the owner's wish | automatic |  | Random scan, ingredients in stock | The wished good is not in the table or fails a check, so the Meister decides alone. |  |  | `0x00483858` |
| 15 | Random scan, ingredients in stock | automatic | `scan_result == 1` | Product decided | A good passes every check with ingredients in stock. Rows with class flag 0x400 are skipped, and goods of object kind 0x17 or 0x25 are skipped once 5 or more are in stock. | `flag8 = 1`<br>`f_1bc = candidate_good`<br>`log = 3` | `gm_RandomMod` `gm_FindCityItemHolder` `gm_eval_SlotVoll` `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x00483a96` |
| 16 | Random scan, ingredients in stock | automatic |  | Random scan, ingredients missing | No good can be produced from the current stock. |  |  | `0x00483994` |
| 17 | Random scan, ingredients missing | automatic | `scan_result == 2` | Product decided | A good passes the checks when missing ingredients are ignored. Its ingredients are planned for purchase and the good is remembered, without flag 8. | `f_1bc = candidate_good`<br>`log = 4` | `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x00483af8` |
| 18 | Random scan, ingredients missing | automatic |  | Product decided | Nothing can be produced at all. The remembered product is cleared. | `f_1bc = 0` |  | `0x00483b49` |
| 19 | Product decided | step |  | Marks checked against stock | Empty slots of goods not in production are cleared and cheap ingredients restocked. Flag 8 is removed where an ingredient request holds less than the recipe amount and from rows with class flag 0x400. A special request with flags 0x400 and 0x10 puts flag 0x10 on its plan row. | `flag8 = flag8 && ingredients_in_store`<br>`flag10 = special_short` | `ai_RequestProductionGoods` `ai_PlanResourceRestock` | `0x00483b79` |
| 20 | Marks checked against stock | step |  | Workers and tasks | Blocked kind 4 actions are cancelled. Every worker of the building who is idle or on a kind 4 action is released with he_AssignActionSlot and counted. Grave care (Grabpflege) is started. Rows with flag 8 and rows with flag 0x10 are counted and clamped to the worker count. | `ctx_want = min(flag8 + flag10, free_workers)` | `ai_CancelBlockedActions` `he_AssignActionSlot` `ai_StartGrabpflege` | `0x00483cf1` |
| 21 | Workers and tasks | automatic | `free_workers == 0 \|\| ctx_want == 0` | Trade pass | No free worker or no marked row: only the trade pass runs. |  |  | `0x00483ddc` |
| 22 | Workers and tasks | automatic |  | Dispatch actions | The action context is filled in: Meister, craft store, task count, worker count, counters at 0. |  |  | `0x00483dea` |
| 23 | Dispatch actions | step |  | Trade pass | A row with flags 0x10 and 0x400 is dispatched as kind 0x8c. A row without 0x10 but with 8 is dispatched as kind 4. A row with 0x10 and no 0x400 is skipped. | `action_8c = flag10`<br>`action_4 = flag8` | `ai_DispatchMeisterAction` | `0x00483e13` |
| 24 | Trade pass | step |  | Not running | The trade pass ends the function. | `trade_ran = 1` | `ai_MeisterCollectTrans` `ai_MeisterTrade` | `0x00483eda` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_PlanMasterProduction(meister) | ai_EvaluateMeister evaluates a graveyard Meister. |
| `step` | next phase | The function moves on to its next phase. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stores_found` | input | bool | 1 |  | The building has a production list (query type 0xff) and a craft store (0x2a). |
| `hour` | input | int | 9 | 0..23 | Current game hour (word at 0x7f4c04). |
| `remembered_ok` | input | bool | 1 |  | The remembered good is still in the plan table, its capacity covers one batch and ai_CanProduceGood confirms all ingredients are in stock. |
| `human_owner` | input | bool | 0 |  | The owner's entity slot has kind 6 and hp_PickWeightedProdItem returns a good. The log texts call this the human player's wish. |
| `human_pick` | input | int | 0 | 0 = not in table or blocked, 1 = producible, all ingredients in stock, 2 = producible once ingredients arrive | Outcome of checking the owner's wished good. |
| `scan_result` | input | int | 1 | 0 = nothing producible, 1 = a good with all ingredients in stock, 2 = only goods with missing ingredients | Outcome of the two random order scans over the first ai_ProductionGoodsCount entries of a shuffle of all 32 table indices. |
| `candidate_good` | input | int | 300 | 1..1023 | Goods id of the good that the wish or the scan settles on. |
| `ingredients_in_store` | input | bool | 1 |  | Every ingredient request of the chosen good holds at least the recipe amount. |
| `special_short` | input | bool | 0 |  | A request for a special good (class flag 0x400) carries flag 0x10 from ai_PlanGoodIngredients and has a plan row. |
| `free_workers` | input | int | 2 | 0..8 | Workers of the building that are idle or on a kind 4 action. |
| `latch_100` | internal | bool | 0 |  | Bit 0x100 of meister->f_1b4: the product was already reset in this hour 8 or hour 13. |
| `f_1bc` | internal | int | 0 |  | meister->f_1bc: goods id of the product the Meister last settled on, 0 for none. |
| `flag8` | internal | bool | 0 |  | Flag 8 on the chosen plan row: produce now. |
| `flag10` | internal | bool | 0 |  | Flag 0x10 on the plan row of a short special good: fetch it. |
| `log` | output | int | 0 | 0 = no message, 1 = Produktion von %s starten, da Humanplayer es so will., 2 = Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will, 3 = Produktion von %s starten, 4 = Produktion von %s starten obwohl Rohstoffe fehlen | Debug text formatted with sprintf for the chosen good. The buffer is not shown anywhere in this function. |
| `ctx_want` | output | int | 0 |  | Action context [5]: marked plan rows, clamped to the free workers. |
| `action_4` | output | bool | 0 |  | ai_DispatchMeisterAction was called with kind 4 (produce the good). |
| `action_8c` | output | bool | 0 |  | ai_DispatchMeisterAction was called with kind 0x8c (fetch a special good). |
| `trade_ran` | output | bool | 0 |  | ai_MeisterTrade was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_PlanMasterProduction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483480` | [`ai_PlanMasterProduction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c) |

## Sub-machines

- [Meister grave care trigger (Grabpflege)](ai-meister-grabpflege-latch.md): Three times a day (hours 7, 12 and 18) every Meister (workshop manager) that ai_PlanMasterProduction reaches tries once to start grave care (Grabpflege, action 0x8d) in his building; only a building with object 0x1f8 and a grave slot below the threshold gets one. Mask 0x800 at entity+0x1b4 latches the hour so the attempt runs only once per trigger hour.
- [Product reset latch at hours 8 and 13](ai-plan-master-hour-latch.md): Bit 0x100 of the Meister's flag word f_1b4 makes the graveyard Meister drop his remembered product (f_1bc) exactly once when the clock reaches hour 8 and once at hour 13. In all other hours the bit is cleared and the remembered product is kept as long as it can be produced.

## Notes

- SIZE_MISMATCH in GOLDTL. The whole function (0x00483480 to 0x00483f16) was read natively. Branch structure, flag writes and dispatch conditions agree with the C source.
- Action context passed to ai_DispatchMeisterAction, nine ints: [0] action kind, [1] Meister entity, [2] goods plan row, [3] craft store record, [4] 0 in the graveyard pass and the third store record in the resource pass, [5] task count clamped to the worker count, [6] free worker count, [7] and [8] counters started at 0 for the dispatcher.
- ai_DispatchMeisterAction is documented as machine ai-meister-action-dispatch. The dispatch state links to it.
- Checks shared by the wish and both scans: craft store bytes +0x1c and +0x1d must reach plan fields min_1 (+0x1c) and min_2 (+0x20) (native compares at 0x00483711, 0x004838fc and 0x004839fd), plan capacity must cover one batch (object prototype +0x36), gm_FindCityItemHolder must return a holder and gm_eval_SlotVoll for that holder must reach batch plus the plan's stock. min_1 and min_2 are only ever written 0 (ai_CollectBuildingGoodsPlan.c:78, 79 and the appended rows, GOLDTL 0x00484a2f, 0x00484a35, 0x00484d3f, 0x00484d45); no other C file or SIZE_MISMATCH native of the Meister planning writes them, so the level check always passes. Store bytes +0x1c and +0x1d are the store's slot limits (gm_eval_SlotVoll, spiel.c:7462).
- ai_PlanGoodIngredients can set flag 8 on further rows (locally made ingredients), so more than one kind 4 action can be dispatched in a pass. The simulation tracks one chosen row and one special row.
- The scans shuffle the indices 0 to 0x1f with 32 swaps against gm_RandomMod(0x20) (0x00483858 to 0x0048388b) but stop after ai_ProductionGoodsCount entries (0x0048398e, 0x00483a8b). Each current row is therefore examined only with probability count / 32, and indices at or above the count select rows that ai_CollectBuildingGoodsPlan did not rebuild for this building (it resets only the count, ai_CollectBuildingGoodsPlan.c:70), so a stale row can be chosen and get flag 8 and f_1bc. A stale row at or above the count is outside the prune, count and dispatch loops (they run to ai_ProductionGoodsCount), so its flag 8 starts no action. The C body (ai_PlanMasterProduction.c:212 to 264) does the same.
- The owner wish search covers all 0x20 table rows (up to 0x100dbc0), not only ai_ProductionGoodsCount rows (0x0048362a).
- When the Meister's building is the one shown in the debug view (ai_MeisterDebugState.owner), up to 4 plan rows and their requests are copied to debug buffers (0x00483c22, 0x00483e3c). This has no effect on planning and is left out of the states.
- With f_1bc equal to 0 the native code still searches the table for goods id 0 and finds nothing. The guard f_1bc != 0 stands for that.
