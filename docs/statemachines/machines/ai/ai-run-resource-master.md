# Raw material Meister production pass

Generated from [`data/ai/ai-run-resource-master.json`](../../data/ai/ai-run-resource-master.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

ai_RunResourceMaster is the pass for a Meister in a building of type category 2 (raw material producers). It chooses the most profitable good that can be made, handles crops (object kind 0x17) through the store and through planting in category 0xb buildings, dispatches actions 8, 3, 4 and 0x28 and ends with the trade pass.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-resource-master)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 14 | 29 | `ai_ProductionGoodsPlans[i].flags` |

Reviewed: a second reader compared every transition with the code.

![Raw material Meister production pass](../../svg/ai/ai-run-resource-master.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Find stores" as s1
    state "Plan built, intermediates marked" as s2
    state "One time setup checked" as s3
    state "Human owner" as s4
    state "Check the owner's wish" as s5
    state "Ranked scan" as s6
    state "Fallback scan" as s7
    state "Product decided" as s8
    state "Marks checked against stock" as s9
    state "Workers and tasks" as s10
    state "Planting check" as s11
    state "Dispatch actions" as s12
    state "Trade pass" as s13
    [*] --> s0
    s0 --> s1: call
    s1 --> s0: [!stores_found]
    s1 --> s2
    s2 --> s3: step [latch_10 || category_b]
    s2 --> s3: step [setup_item == 2]
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: [human_owner && wish_allowed]
    s4 --> s6: [human_owner]
    s4 --> s6
    s5 --> s8: [human_pick == 1]
    s5 --> s8: [human_pick == 2]
    s5 --> s6
    s6 --> s7: [scan_result == 1]
    s6 --> s7
    s7 --> s8: [fallback_result == 1]
    s7 --> s8: [fallback_result == 2]
    s7 --> s8
    s8 --> s9: step
    s9 --> s10: step
    s10 --> s13: [free_workers == 0 || want == 0]
    s10 --> s11
    s11 --> s12: [!category_b]
    s11 --> s12: [hour % 2 == 0]
    s11 --> s12: [latch_20]
    s11 --> s0: [!scene_ok]
    s11 --> s12
    s12 --> s13: step
    s13 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The pass is not active. The two latches in f_1c8 and f_1b4 keep their values between calls. |  |
| Find stores |  | choice | The three store records of the building are looked up. |  |
| Plan built, intermediates marked |  | normal | The plan table is built. Goods that are ingredients of another local good carry flag 4 and upkeep has run. |  |
| One time setup checked |  | normal | The Meister has run or skipped the setup that sends a kind 9 message once per Meister. | [Resource Meister setup latch](ai-run-resource-master-setup-latch.md) |
| Human owner |  | choice | A building whose owner slot has kind 6 lets the owner's production wish go first. |  |
| Check the owner's wish |  | choice | The wished good must be in the table, fit store levels and capacity and be wanted by the town market. |  |
| Ranked scan |  | choice | The plan rows are visited from most to least profitable, skipping rows with flag 4. |  |
| Fallback scan |  | choice | The rows ranked above the chosen one are checked for something worth preparing: a crop to fetch or ingredients to order. | [Goods plan flag 0x10: fetch job](ai-run-resource-master-flag-fetch.md) |
| Product decided |  | normal | The marks for this pass are set: flag 8 on the product, perhaps flag 0x10 on a crop. |  |
| Marks checked against stock |  | normal | Flag 8 survives only where the store really holds what is needed. |  |
| Workers and tasks |  | choice | The number of tasks and free workers decide whether anything is dispatched. |  |
| Planting check |  | choice | A category 0xb building plants its fields once in every odd hour. | [Field planting latch](ai-run-resource-master-plant-latch.md) |
| Dispatch actions |  | normal | The plan table is walked in rank order and each marked row is handed to ai_DispatchMeisterAction. | [Meister action dispatch (ai_DispatchMeisterAction)](ai-meister-action-dispatch.md) |
| Trade pass |  | normal | Transports are collected and ai_MeisterTrade buys ingredients and sells products. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | call |  | Find stores | The pass starts for one raw material Meister. | `flag8 = 0`<br>`flag10 = 0`<br>`want = 0`<br>`setup_message = 0`<br>`fields_planted = 0`<br>`action_8 = 0`<br>`action_3 = 0`<br>`action_28 = 0`<br>`action_4 = 0`<br>`trade_ran = 0` | `gm_QueryEntities` | `0x0047f6b0` |
| 1 | Find stores | automatic | `!stores_found` | Not running | One of the three store records is missing. The function returns without doing anything. |  |  | `0x0047f6e6` |
| 2 | Find stores | automatic |  | Plan built, intermediates marked | The plan table is built. Every plan row that an ingredient request points back to gets flag 4, as do all requests for the same good. Then workers are managed, upgrades requested (slot threshold 0xa, extension 0x19) and the stall restocked. |  | `ai_CollectBuildingGoodsPlan` `ai_ManageMeisterWorkers` `gm_TryAutoUpgradeBuildingSlots` `ai_RequestAusbauUpgrade` `ai_BuyStallGoods` | `0x0047f73e` |
| 3 | Plan built, intermediates marked | step | `latch_10 \|\| category_b` | One time setup checked | The setup already ran, or the building is category 0xb where it never runs. | `wish_allowed = 1` |  | `0x0047f950` |
| 4 | Plan built, intermediates marked | step | `setup_item == 2` | One time setup checked | The setup finds the entry it looks for and sends a kind 9 message naming the building, the production list and the third store. The latch is set. | `latch_10 = 1`<br>`setup_message = 1`<br>`wish_allowed = 1` | `gm_QueryEntities` `gm_NextEntityQueryMatch` `cm_SendCopyEntityData` | `0x0047f938` |
| 5 | Plan built, intermediates marked | step |  | One time setup checked | The setup finds no matching entry. The latch is set without a message, and the owner wish is ignored in this pass. | `latch_10 = 1`<br>`wish_allowed = 0` | `gm_QueryEntities` `gm_NextEntityQueryMatch` | `0x0047f890` |
| 6 | One time setup checked | step |  | Human owner | If the building already has a kind 9 action, the Meister is assigned to it unless he holds it already, and he will not be counted as a free worker. |  | `he_StartHandlungSearch` `he_AssignActionSlot` | `0x0047f96e` |
| 7 | Human owner | automatic | `human_owner && wish_allowed` | Check the owner's wish | The owner slot has kind 6, so the wished good is looked up in all 0x20 table rows. |  | `hp_PickWeightedProdItem` | `0x0047f9c3` |
| 8 | Human owner | automatic | `human_owner` | Ranked scan | The owner slot has kind 6 and hp_PickWeightedProdItem is called, but the setup left native register esi at 0, so the wish is ignored and the Meister decides alone. |  | `hp_PickWeightedProdItem` | `0x0047f9cd` |
| 9 | Human owner | automatic |  | Ranked scan | No human owner, so the Meister decides alone. |  |  | `0x0047f9c0` |
| 10 | Check the owner's wish | automatic | `human_pick == 1` | Product decided | The wished good can be produced now: a crop with a batch in the store, or a good with all ingredients. It gets flag 8, its ingredients are planned and the fallback scan is skipped. | `flag8 = 1` | `gm_FindCityItemHolder` `gm_eval_SlotVoll` `gm_QueryEntities` `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x0047fbdf` |
| 11 | Check the owner's wish | automatic | `human_pick == 2` | Product decided | The wished good lacks ingredients but can be supplied. Its ingredients are planned without flag 8 and the fallback scan is skipped. |  | `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x0047fc0a` |
| 12 | Check the owner's wish | automatic |  | Ranked scan | The wished good is not in the table or fails a check, so the Meister decides alone. |  |  | `0x0047f9ea` |
| 13 | Ranked scan | automatic | `scan_result == 1` | Fallback scan | The best ranked good that passes every check gets flag 8 and its ingredients are planned. A crop passes when the third store holds a batch, other goods when ai_CanProduceGood finds all ingredients. | `flag8 = 1` | `gm_FindCityItemHolder` `gm_eval_SlotVoll` `gm_QueryEntities` `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x0047fc4e` |
| 14 | Ranked scan | automatic |  | Fallback scan | No good can be produced from the current stock. |  |  | `0x0047fc37` |
| 15 | Fallback scan | automatic | `fallback_result == 1` | Product decided | A better ranked crop is not in the store. It gets flag 0x10 so a worker fetches it. | `flag10 = 1` |  | `0x0047fd3a` |
| 16 | Fallback scan | automatic | `fallback_result == 2` | Product decided | A better ranked good only lacks ingredients. They are planned for purchase, without flag 8. |  | `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x0047fd53` |
| 17 | Fallback scan | automatic |  | Product decided | The scan reached a row with flag 8 or the end of the table without finding anything to prepare. |  |  | `0x0047fd32` |
| 18 | Product decided | step |  | Marks checked against stock | Rows with flag 8 are checked. A crop in a category 0xb building also gets flag 0x10. A crop elsewhere without a batch in the store swaps flag 8 for 0x10. Another good loses flag 8 when an ingredient request holds less than the recipe amount. | `flag10 = flag10 \|\| (flag8 && crop && (category_b \|\| !crop_in_store))`<br>`flag8 = flag8 && (crop ? (category_b \|\| crop_in_store) : ingredients_in_store)` | `gm_QueryEntities` | `0x0047fd6f` |
| 19 | Marks checked against stock | step |  | Workers and tasks | Blocked actions of kinds 4, 8 and 3 are cancelled. Workers of the building not on a kind 0x28 action are released with he_AssignActionSlot and counted. Tasks are one per flag 8 row plus, outside category 0xb, one per flag 0x10 row, clamped to the worker count. | `want = min(flag8 + (category_b ? 0 : flag10), free_workers)` | `ai_CancelBlockedActions` `he_AssignActionSlot` | `0x0047fe45` |
| 20 | Workers and tasks | automatic | `free_workers == 0 \|\| want == 0` | Trade pass | No free worker or no task: only the trade pass runs. |  |  | `0x0047ff70` |
| 21 | Workers and tasks | automatic |  | Planting check | The action context is filled in: Meister, craft store, third store, task count, worker count, counters at 0. |  |  | `0x0047ff7e` |
| 22 | Planting check | automatic | `!category_b` | Dispatch actions | Buildings of other categories have no fields to plant. |  |  | `0x0047ffbf` |
| 23 | Planting check | automatic | `hour % 2 == 0` | Dispatch actions | Even hour: the planting latch is cleared so the next odd hour plants again. | `latch_20 = 0` |  | `0x0047ffed` |
| 24 | Planting check | automatic | `latch_20` | Dispatch actions | Odd hour, fields already planted in this hour. |  |  | `0x0047fffc` |
| 25 | Planting check | automatic | `!scene_ok` | Not running | The building has no scene record. The function returns at once, without dispatching and without trading. |  | `init_AllocateGebaeudeSceneSlot` | `0x00480024` |
| 26 | Planting check | automatic |  | Dispatch actions | Odd hour, not yet planted: a random crop from the plan table is planted on up to 4 free cells of the zone named PFLANZBAR (plantable), and the latch is set. If no crop is drawn only the latch is set. | `latch_20 = 1`<br>`fields_planted = 1` | `init_AllocateGebaeudeSceneSlot` `gm_RandomMod` `plt_FindPlantInfo` `plt_CheckZoneAvailability` `cm_SendChainRecordLookup` | `0x0048017b` |
| 27 | Dispatch actions | step |  | Trade pass | Per row: flag 0x10 outside category 0xb dispatches kind 8. Flag 8 dispatches kind 0x28 for a crop in category 0xb, kind 3 for a crop elsewhere and kind 4 for any other good. Then empty storage slots are cleared. | `action_8 = flag10 && !category_b`<br>`action_28 = flag8 && crop && category_b`<br>`action_3 = flag8 && crop && !category_b`<br>`action_4 = flag8 && !crop` | `ai_DispatchMeisterAction` `ai_RequestProductionGoods` | `0x0048019f` |
| 28 | Trade pass | step |  | Not running | The trade pass ends the function. | `trade_ran = 1` | `ai_MeisterCollectTrans` `ai_MeisterTrade` | `0x004802f0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_RunResourceMaster(meister) | ai_EvaluateMeister evaluates a raw material Meister. |
| `step` | next phase | The function moves on to its next phase. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stores_found` | input | bool | 1 |  | The building has a production list (0xff), a craft store (0x2a) and a third store (0xfe). |
| `category_b` | input | bool | 0 |  | The building prototype category is 0xb, the building type with plantable fields. |
| `setup_item` | input | int | 2 | 0 = no such entry, 1 = entries, none with field +0xe equal to 1, 2 = an entry with field +0xe equal to 1 | Result of the one time setup query for entries of class 4 and type 0x17 under the production list. |
| `human_owner` | input | bool | 0 |  | The owner's entity slot has kind 6, so hp_PickWeightedProdItem supplies a wished good. |
| `human_pick` | input | int | 0 | 0 = not in table or blocked, 1 = can be produced now, 2 = producible once ingredients arrive | Outcome of checking the owner's wished good. |
| `scan_result` | input | int | 1 | 0 = nothing producible, 1 = a good that can be produced now | Outcome of the ranked scan over rows without flag 4. |
| `fallback_result` | input | int | 0 | 0 = nothing, 1 = a crop that is not in the store, 2 = a good with missing ingredients | Outcome of the fallback scan over the rows ranked above the chosen one. |
| `crop` | input | bool | 0 |  | The chosen good has object kind 0x17, a raw material (see ai-run-resource-master-setup-latch for the list). In a category 0xb building it is planted and harvested (kind 0x28); elsewhere, for example ores and stone, it is mined (kind 3). The states call it a crop for short. |
| `crop_in_store` | input | bool | 1 |  | The third store holds at least one batch of the crop. |
| `ingredients_in_store` | input | bool | 1 |  | Every ingredient request of the chosen good holds at least the recipe amount. |
| `hour` | input | int | 9 | 0..23 | Current game hour. |
| `scene_ok` | input | bool | 1 |  | The building has a scene record with its field grid. |
| `free_workers` | input | int | 2 | 0..8 | Workers of the building not on a kind 0x28 action. The Meister himself is left out when he holds a kind 9 action. |
| `latch_10` | internal | bool | 0 |  | Bit 0x10 of meister->f_1c8: the one time setup ran. |
| `latch_20` | internal | bool | 0 |  | Bit 0x20 of meister->f_1b4: fields were planted in the current odd hour. |
| `wish_allowed` | internal | bool | 1 |  | Native register esi is nonzero, which the owner wish check requires. |
| `flag8` | internal | bool | 0 |  | Flag 8 on the chosen plan row: produce now. |
| `flag10` | internal | bool | 0 |  | Flag 0x10 on a plan row: the crop must be fetched first. |
| `want` | internal | int | 0 |  | Action context [5]: tasks, clamped to the free workers. |
| `setup_message` | output | bool | 0 |  | A kind 9 message was sent with cm_SendCopyEntityData. |
| `fields_planted` | output | bool | 0 |  | Planting orders were sent with cm_SendChainRecordLookup. |
| `action_8` | output | bool | 0 |  | Dispatched kind 8: fetch a crop that is not in the store. |
| `action_3` | output | bool | 0 |  | Dispatched kind 3: work a crop in a building without fields. |
| `action_28` | output | bool | 0 |  | Dispatched kind 0x28: work a crop in a category 0xb building. |
| `action_4` | output | bool | 0 |  | Dispatched kind 4: produce an ordinary good. |
| `trade_ran` | output | bool | 0 |  | ai_MeisterTrade was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunResourceMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047f6b0` | [`ai_RunResourceMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c) |

## Sub-machines

- [Field planting latch](ai-run-resource-master-plant-latch.md): Bit 0x20 of meister->f_1b4 limits planting in a category 0xb building to one round per odd game hour. Passes in even hours clear the bit. The check is only reached when the pass has free workers and tasks.
- [Goods plan flag 0x10: fetch job](ai-run-resource-master-flag-fetch.md): Flag 0x10 in ai_ProductionGoodsPlans[i].flags marks a good that a worker must go and get before it can be used. The resource pass sets it for crops (object kind 0x17) and dispatches action 8. The graveyard pass sets it for special goods (class flag 0x400) and dispatches action 0x8c. The table build clears it on every pass.
- [Resource Meister setup latch](ai-run-resource-master-setup-latch.md): Bit 0x10 of meister->f_1c8 records that a raw material Meister outside category 0xb has run his setup step. The step looks for a raw material entry (object kind 0x17) with quantity (+0xe) equal to 1 under the production list and, if one exists, sends a single kind 9 message. The round change clears the bit, so the search is ordered once per round.

## Notes

- SIZE_MISMATCH in GOLDTL. The whole function (0x0047f6b0 to 0x00480328) was read natively.
- Action context passed to ai_DispatchMeisterAction, nine ints: [0] action kind, [1] Meister entity, [2] goods plan row, [3] craft store record, [4] 0 in the graveyard pass and the third store record in the resource pass, [5] task count clamped to the worker count, [6] free worker count, [7] and [8] counters started at 0 for the dispatcher.
- ai_DispatchMeisterAction is documented as machine ai-meister-action-dispatch. The dispatch state links to it.
- Checks shared by the wish and the scans: craft store bytes +0x1c and +0x1d must reach plan fields min_1 (+0x1c) and min_2 (+0x20) (native compares at 0x0047fafa), plan capacity must cover one batch (object prototype +0x36), gm_FindCityItemHolder must return a holder and gm_eval_SlotVoll for that holder must reach batch plus the plan's stock. min_1 and min_2 are only ever written 0 (ai_CollectBuildingGoodsPlan.c:79, 80 and the appended rows, GOLDTL 0x00484a2f, 0x00484a35, 0x00484d3f, 0x00484d45); no other C file or SIZE_MISMATCH native of the Meister planning writes them, so the level check always passes. Store bytes +0x1c and +0x1d are the store's slot limits (gm_eval_SlotVoll, spiel.c:7702).
- Action kind 9 is HE_NEUE_VORKOMMEN_SUCHEN (search for new deposits), see the actions slice. The setup message has type byte 9 and byte +0x36 set to 1.
- The planting loop chooses the crop with up to 4 * ai_ProductionGoodsCount random draws and stops at the first row of object kind 0x17 (0x0048008f). The zone index is the last of 8 zone names that contains PFLANZBAR. If none matches, the variable keeps the production list record pointer stored in the same stack slot at 0x0047f6e2; no grid cell byte can equal it, so nothing is planted but the latch is still set.
- ai_PlanGoodIngredients can set flag 8 on further rows, so several kind 4 actions can be dispatched in one pass. The simulation tracks one chosen row.
- When the Meister's building is the one shown in the debug view (ai_MeisterDebugState.owner), the worker count and up to 4 dispatched plan rows are copied to debug buffers (0x0047ff05, 0x004802b9). Left out of the states.
- The action kinds are 3 HE_ABBAU (mining), 4 HE_PRODUKTION, 8 HE_VORKOMMEN_SUCHEN (search a deposit) and 0x28 HE_ERNTEN (harvest a plant), see ai-meister-action-dispatch.
