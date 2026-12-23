# Meister production pass, category 0x1f (ai_RunWorkshopMaster)

Generated from [`data/ai/ai-run-workshop-master.json`](../../data/ai/ai-run-workshop-master.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

ai_RunWorkshopMaster is the production pass of an AI Meister (workshop master) for a building of category 0x1f (the building name for this category id was not looked up), called from ai_EvaluateMeister. The Meister keeps the product remembered at +0x1bc while it can still be made, otherwise follows the human owner's wish or picks a random producible good, then orders ingredients, hands tasks to free workers and ends with the trade pass.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-workshop-master)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 22 |  |

Reviewed: a second reader compared every transition with the code.

![Meister production pass, category 0x1f (ai_RunWorkshopMaster)](../../svg/ai/ai-run-workshop-master.svg)

```mermaid
stateDiagram-v2
    state "Not in a pass" as s0
    state "Production list and craft store present?" as s1
    state "Plan table and routine jobs" as s2
    state "Reconsider the product?" as s3
    state "Remembered product still producible?" as s4
    state "Human owner's wish?" as s5
    state "Random producible good?" as s6
    state "Product chosen, order materials" as s7
    state "Ingredients really in store?" as s8
    state "Workers and tasks?" as s9
    state "Hand out tasks" as s10
    state "Trade pass" as s11
    [*] --> s0
    s0 --> s1: pass
    s1 --> s0: [!has_stores]
    s1 --> s2
    s2 --> s3
    s3 --> s5: [(hour == 8 || hour == 0xd) && !latch]
    s3 --> s4: [hour == 8 || hour == 0xd]
    s3 --> s4
    s4 --> s7: [remembered && kept_ok]
    s4 --> s5
    s5 --> s7: [owner_human && wish_ok && wish_full]
    s5 --> s7: [owner_human && wish_ok && wish_short]
    s5 --> s6
    s6 --> s7: [scan_full]
    s6 --> s7: [scan_short]
    s6 --> s7
    s7 --> s8
    s8 --> s9: [marked == 1 && !stock_ok]
    s8 --> s9
    s9 --> s11: [workers == 0 || (marked == 0 && other_rows == 0)]
    s9 --> s10
    s10 --> s11
    s11 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not in a pass |  | initial | The pass is not running. The remembered product (+0x1bc) and bit 0x100 keep their values between passes. |  |
| Production list and craft store present? |  | choice | Both records are looked up in the building inventory. Without them the building cannot produce. |  |
| Plan table and routine jobs |  | choice | The goods plan table is rebuilt and the routine jobs are done: workers are hired or dismissed, building slots are upgraded automatically (threshold 0x4b), an extension (Ausbau) is requested (threshold 0x19) and stall goods are bought. | [Goods plan table build](ai-collect-building-goods-plan.md) |
| Reconsider the product? |  | choice | At hour 8 and hour 13 the Meister drops his remembered product once and chooses afresh. At other hours he tries to keep it. |  |
| Remembered product still producible? |  | choice | The plan table is searched for the remembered good. It is kept when capacity allows a batch and the ingredients are on hand. |  |
| Human owner's wish? |  | choice | When a human player owns the building, the good the player set as preferred product goes first, even if ingredients still have to be bought. |  |
| Random producible good? |  | choice | The 32 table indices 0..0x1f are shuffled and the first ai_ProductionGoodsCount entries of that order are visited, first for a good that can be made right now, then for one whose ingredients must still be bought. A row is eligible when the craft store levels (bytes +0x1c and +0x1d) reach the plan's two minimum levels, the plan capacity covers one batch (object prototype +0x36), a town holder for the good exists (gm_FindCityItemHolder) and has room for one batch plus the planned stock (gm_eval_SlotVoll). Rows with flag 0x400 (special goods of this building type) are never chosen as product. Goods of object kind 0x17 or 0x25 are skipped once 5 are in stock. Because the indices come from all 32 slots, a pass can miss valid rows and can visit rows at or above ai_ProductionGoodsCount, which hold data left from an earlier plan build. |  |
| Product chosen, order materials |  | choice | The product id for this pass is stored at +0x1bc (0 when nothing can be made). Ingredient purchases are requested and the restocking of raw materials is planned. |  |
| Ingredients really in store? |  | choice | The produce mark (flag 8) survives only on rows whose four ingredient requests are covered by the store. Rows with flag 0x400 lose the mark as well, and a resource request flagged 0x400 and 0x10 puts flag 0x10 on its plan row. |  |
| Workers and tasks? |  | choice | Blocked worker actions are cancelled, then free workers are counted (employees who are idle or in action 4) and given an action slot. Tasks are the rows marked 8 or 0x10, at most one per worker. |  |
| Hand out tasks |  | choice | Every marked plan row is handed to ai_DispatchMeisterAction, which sends the workers to do it. |  |
| Trade pass |  | choice | Finished transports are collected and the Meister buys ingredients and sells products through the building's carts. | [AI Meister trade pass](ai-meister-trade.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not in a pass | pass |  | Production list and craft store present? | A new pass starts for this Meister. | `choice = 0`<br>`dispatched = 0`<br>`marked = 0` | `gm_QueryEntities` | `0x00483f47` |
| 1 | Production list and craft store present? | automatic | `!has_stores` | Not in a pass | The building has no production list or no craft store, so the pass ends at once. |  |  | `0x00483f53` |
| 2 | Production list and craft store present? | automatic |  | Plan table and routine jobs | Both records exist and the pass goes on. |  |  | `0x00483f7a` |
| 3 | Plan table and routine jobs | automatic |  | Reconsider the product? | With the plan table built, the Meister turns to the product choice. |  | `ai_CollectBuildingGoodsPlan` `ai_ManageMeisterWorkers` `gm_TryAutoUpgradeBuildingSlots` `ai_RequestAusbauUpgrade` `ai_BuyStallGoods` | `0x00483f83` |
| 4 | Reconsider the product? | automatic | `(hour == 8 \|\| hour == 0xd) && !latch` | Human owner's wish? | First pass in hour 8 or 13: the remembered product is dropped and the latch is set so that this happens once per hour. | `latch = 1`<br>`remembered = 0` |  | `0x004840d0` |
| 5 | Reconsider the product? | automatic | `hour == 8 \|\| hour == 0xd` | Remembered product still producible? | A later pass in the same hour: the product chosen earlier in this hour is tried again. |  |  | `0x004840e2` |
| 6 | Reconsider the product? | automatic |  | Remembered product still producible? | Any other hour: the latch is cleared and the Meister tries to keep his product. | `latch = 0` |  | `0x00483fc3` |
| 7 | Remembered product still producible? | automatic | `remembered && kept_ok` | Product chosen, order materials | The remembered product can still be made, so the row is marked for production and its ingredients are planned. | `marked = 1`<br>`choice = 1` | `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x00484039` |
| 8 | Remembered product still producible? | automatic |  | Human owner's wish? | There is no remembered product or it cannot be made now, so a new one is chosen. |  |  | `0x0048406b` |
| 9 | Human owner's wish? | automatic | `owner_human && wish_ok && wish_full` | Product chosen, order materials | The player's preferred good can be made now. The debug text reads 'Produktion von %s starten, da Humanplayer es so will' (start production because the human player wants it). | `marked = 1`<br>`remembered = 1`<br>`choice = 2` | `hp_PickWeightedProdItem` `gm_FindCityItemHolder` `gm_eval_SlotVoll` `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x00484298` |
| 10 | Human owner's wish? | automatic | `owner_human && wish_ok && wish_short` | Product chosen, order materials | The player's preferred good lacks ingredients. It is still chosen and its ingredients are planned, but the row is not marked for production in this pass. | `remembered = 1`<br>`choice = 3` | `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x00484259` |
| 11 | Human owner's wish? | automatic |  | Random producible good? | No player wish applies, so the Meister decides himself. The 32 table indices are shuffled. |  | `gm_RandomMod` | `0x004842f6` |
| 12 | Random producible good? | automatic | `scan_full` | Product chosen, order materials | A good that sells and can be made right now is found and marked for production. | `marked = 1`<br>`remembered = 1`<br>`choice = 4` | `gm_FindCityItemHolder` `gm_eval_SlotVoll` `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x00484426` |
| 13 | Random producible good? | automatic | `scan_short` | Product chosen, order materials | Only a good with missing ingredients is found ('obwohl Rohstoffe fehlen', although raw materials are missing). It becomes the product and its ingredients are ordered. | `remembered = 1`<br>`choice = 5` | `ai_CanProduceGood` `ai_PlanGoodIngredients` | `0x0048469a` |
| 14 | Random producible good? | automatic |  | Product chosen, order materials | Nothing can be produced. The remembered product is cleared. | `remembered = 0`<br>`choice = 0` |  | `0x00484590` |
| 15 | Product chosen, order materials | automatic |  | Ingredients really in store? | Purchases for the missing ingredients are requested and restocking is planned. |  | `ai_RequestProductionGoods` `ai_PlanResourceRestock` | `0x0048459e` |
| 16 | Ingredients really in store? | automatic | `marked == 1 && !stock_ok` | Workers and tasks? | An ingredient is short in the store, so the produce mark is removed and nothing is produced from this row in this pass. | `marked = 0` |  | `0x004845f3` |
| 17 | Ingredients really in store? | automatic |  | Workers and tasks? | The marks stand as they are. |  |  | `0x004845c0` |
| 18 | Workers and tasks? | automatic | `workers == 0 \|\| (marked == 0 && other_rows == 0)` | Trade pass | No free worker or no task: nothing is dispatched and only the trade pass runs. |  | `ai_CancelBlockedActions` `he_AssignActionSlot` | `0x0048486b` |
| 19 | Workers and tasks? | automatic |  | Hand out tasks | There are workers and tasks. The task count is clamped to the number of workers. |  | `ai_CancelBlockedActions` `he_AssignActionSlot` | `0x00484879` |
| 20 | Hand out tasks | automatic |  | Trade pass | A row with flags 0x10 and 0x400 is dispatched as action kind 0x8c (fetching special goods). A row with flag 0x10 but not 0x400 is skipped, even when it also carries flag 8. A row with flag 8 and no 0x10 is dispatched as production (action kind 4). | `dispatched = marked + other_rows` | `ai_DispatchMeisterAction` | `0x004848a2` |
| 21 | Trade pass | automatic |  | Not in a pass | The pass ends with the trade pass and returns to ai_EvaluateMeister. |  | `ai_MeisterCollectTrans` `ai_MeisterTrade` | `0x00484969` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | ai_RunWorkshopMaster() | ai_EvaluateMeister runs the Meister of this building, once per AI tick after 06:30. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_stores` | input | bool | 1 |  | The building inventory holds both the production list (entity kind query 0xff) and the craft store (0x2a). |
| `hour` | input | int | 9 | 0..23 | gm_GameTimeHour. |
| `kept_ok` | input | bool | 1 |  | The remembered good is in the plan table, its capacity covers one batch and ai_CanProduceGood(.., 1) accepts it (ingredients on hand). |
| `owner_human` | input | bool | 0 |  | The entity that owns the building has kind 6 (a human player's character). |
| `wish_ok` | input | bool | 0 |  | hp_PickWeightedProdItem returns a good that is in the plan table and passes the market checks. |
| `wish_full` | input | bool | 1 |  | ai_CanProduceGood(.., 1) accepts the wished good: ingredients are on hand. |
| `wish_short` | input | bool | 1 |  | ai_CanProduceGood(.., 0) accepts the wished good: producible once ingredients are bought. |
| `scan_full` | input | bool | 1 |  | The shuffled scan finds a good that passes the market checks and ai_CanProduceGood(.., 1). |
| `scan_short` | input | bool | 1 |  | The second shuffled scan finds a good that passes the market checks and ai_CanProduceGood(.., 0). |
| `workers` | input | int | 2 | 0..10 | Number of free employees of the building counted by the worker scan. |
| `other_rows` | input | int | 0 | 0..4 | Plan rows carrying flag 0x10 after planning. |
| `stock_ok` | input | bool | 1 |  | All four ingredient requests of the marked row hold at least the amount one batch needs. |
| `latch` | internal | bool | 0 |  | Bit 0x100 of the Meister flags at +0x1b4: the product was already reset in the current hour 8 or 13. |
| `remembered` | internal | bool | 1 |  | The remembered product id at +0x1bc is not 0. |
| `marked` | internal | int | 0 | 0..1 | 1 while the chosen plan row carries flag 8 (produce in this pass). |
| `choice` | output | int | 0 | 0 = nothing to produce, 1 = remembered product kept, 2 = owner's wish, 3 = owner's wish, ingredients missing, 4 = random good, 5 = random good, ingredients missing | How the product of this pass was chosen. |
| `dispatched` | output | int | 0 |  | Number of calls to ai_DispatchMeisterAction. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunWorkshopMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483f20` | [`ai_RunWorkshopMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunWorkshopMaster.c) |

## Notes

- Status is SIZE_MISMATCH in GOLD, GOLDTL and GOLDDETL. Branch structure, call order, flag masks and action kinds were read from the GOLDTL decompile at 0x00483f20 and agree with ai_RunWorkshopMaster.c.
- Checked in the GOLDTL native code of ai_RunWorkshopMaster, matching the C: when ai_MeisterDebugState.owner (0x0100dc20) is the building, up to 4 plan rows are copied to ai_TrackedMeisterGoodsPlans (0x0100dc60) with their linked request rows to 0x0100df20 (0x00484669..0x00484783); the worker scan walks the 768 entity slots (0x007f4ca2 to 0x0085a0a2, stride 0x21c) and counts a slot when byte +8 is above 0, the id word is not 0xffff, kind +2 is not 0x0a, +0x16c equals the building, byte +0x165 is set, +0x184 is set and its +0x2c equals the building id (+1) (0x0048479a..0x00484818); this variant counts a worker only when it has no current action or one of kind 4 (0x004847e1..0x004847ee), then stores the count in ai_MeisterHelperCount (0x0100dc34) for the debug building; each dispatched row is copied to ai_MeisterDebugProdRecords (0x0100ddc0) while fewer than 4 are stored (0x004848de..0x00484948). The snapshots do not change the planning.
- ai_PlanGoodIngredients can mark further rows with flag 8 (locally made ingredients), so more than one production task can be dispatched. The simulation tracks one chosen row.
- The owner wish search covers all 0x20 table rows. The scans visit ai_ProductionGoodsCount entries of a shuffle of all 32 slot indices (0x004842e6..0x00484319, loop bound 0x0048447b), so they may test stale rows beyond the current table and skip current ones. ai_CollectBuildingGoodsPlan writes only rows below the count (ai_CollectBuildingGoodsPlan.c:73).
- The parent machine ai-master-production and the linked machines ai-collect-building-goods-plan and ai-meister-trade were written by the other part of this slice.
- Action 0x8c is handled in ai_DispatchMeisterAction.c:197.
- The hour latch works as in ai-meister-building-update-hour-latch.
