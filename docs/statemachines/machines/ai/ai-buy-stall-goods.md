# AI Meister building upkeep purchases

Generated from [`data/ai/ai-buy-stall-goods.json`](../../data/ai/ai-buy-stall-goods.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

ai_UpgradeMasterBuilding lets the AI Meister spend on the home building at game hours 7, 12 and 18, once per hour. It may pay for a repair (message kind 0x1c, HE_GEB_RENOVIEREN) when the building's condition value is low, then looks for a building component the prototype lists but the building lacks and buys it with a kind 2 message (HE_UPGRADE_DUMMY). A completed pass sets bit 8 of +0x1c8, which blocks later calls.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-buy-stall-goods)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![AI Meister building upkeep purchases](../../svg/ai/ai-buy-stall-goods.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Owner state and bit 8" as s1
    state "Repair needed and affordable?" as s2
    state "Pay for repair" as s3
    state "Search missing component" as s4
    state "Holder present and affordable?" as s5
    state "Buy component" as s6
    state "Set done bit" as s7
    [*] --> s0
    s0 --> s0: call [done]
    s0 --> s0: call [hour != 7 && hour != 0xc && hour != 0x12]
    s0 --> s0: call [hour_latch]
    s0 --> s1: call
    s1 --> s0: [owner_state != 6 && owner_state != 7]
    s1 --> s0: [!f1b4_bit8]
    s1 --> s2
    s2 --> s3: [condition ＜ roll + 0x4b && budget * 3 ＞ repair_…]
    s2 --> s4
    s3 --> s4
    s4 --> s0: [!missing_component]
    s4 --> s5
    s5 --> s6: [holder_found && budget ＞ component_price * 3]
    s5 --> s7
    s6 --> s7
    s7 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The master is not checking its building. |  |
| Owner state and bit 8 |  | choice | The routine spends only for buildings of human players (owner state 6 or 7) whose master has bit 8 of +0x1b4 set, presumably the permission to do so. | [Upkeep purchase hour latch (f_1b4 bit 0x400)](ai-buy-stall-goods-hour-latch.md) |
| Repair needed and affordable? |  | choice | The master compares the building's condition with a random threshold of 75 to 94 and the cost with three quarters of its budget. |  |
| Pay for repair |  | normal | Message kind 0x1c with +0x58 building id and +0x5c = 100 minus building byte +0x5c, between cm_SendLogAction and cm_SendTraceEnd with the tag in str_renovieren. cm_RequestMoveCredits(-1, owner id, town, cost) moves the money and the owner's table entry field +0x44 grows by the cost. Entry: `msg_repair = 1`, `budget -= repair_cost`. |  |
| Search missing component |  | choice | Two passes over the prototype's component list (BUILDING_PROTOTYPE.components, low 15 bits are an object id). A component whose object prototype type is 2 or 6 becomes cand. Any other component counts as found when gm_QueryEntities(home +0x5d, 2, 6, 0, id) returns 0, in pass one only while cand differs from its start value 0xfd, in pass two (cand restarted at 0) only while cand equals 0xfd. |  |
| Holder present and affordable? |  | choice | A missing component was found. It is bought only when the building holds the placeholder item it replaces (cand) and the budget is above three times its price. |  |
| Buy component |  | normal | Message kind 2 with +0x58 object id, +0x5c the holder's field +2 and +0x64 = 1, between cm_SendLogAction and cm_SendTraceEnd with the tag in str_upgrade_meister_ai. cm_RequestMoveCredits(-1, owner id, town, price) moves the money and the owner's table entry field +0x40 grows by the price. Entry: `msg_component = 1`, `budget -= component_price`. |  |
| Set done bit |  | normal | The master has finished its building purchases for this round. Entry: `done = 1`. | [Upkeep purchase done bit (f_1c8 bit 8)](ai-buy-stall-goods-done-flag.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `done` | Idle | The purchases of this round are done already. |  |  | `ai_UpgradeMasterBuilding:24` |
| 1 | Idle | call | `hour != 7 && hour != 0xc && hour != 0x12` | Idle | Not a purchase hour; the hour latch is released. | `hour_latch = 0` |  | `ai_UpgradeMasterBuilding:29` |
| 2 | Idle | call | `hour_latch` | Idle | The check already ran in this hour. |  |  | `ai_UpgradeMasterBuilding:32` |
| 3 | Idle | call |  | Owner state and bit 8 | One of the three purchase hours: the check starts. | `hour_latch = 1`<br>`budget = budget_in`<br>`msg_repair = 0`<br>`msg_component = 0` |  | `ai_UpgradeMasterBuilding:36` |
| 4 | Owner state and bit 8 | automatic | `owner_state != 6 && owner_state != 7` | Idle | The building belongs to a computer player or nobody; nothing is bought here. |  |  | `ai_UpgradeMasterBuilding:38` |
| 5 | Owner state and bit 8 | automatic | `!f1b4_bit8` | Idle | The master lacks the permission bit; nothing is bought. |  |  | `ai_UpgradeMasterBuilding:41` |
| 6 | Owner state and bit 8 | automatic |  | Repair needed and affordable? | The master may spend; repair comes first. |  |  | `ai_UpgradeMasterBuilding:44` |
| 7 | Repair needed and affordable? | automatic | `condition < roll + 0x4b && budget * 3 > repair_cost * 4` | Pay for repair | The building is worn and the master can afford the repair (the code tests budget * 0.75 > cost in floats). |  | `gm_GetEntityMood` `gm_RandomMod` `gm_CalculateGebaeudeValue` | `ai_UpgradeMasterBuilding:50` |
| 8 | Repair needed and affordable? | automatic |  | Search missing component | The building is in order or the repair is too expensive. |  |  | `ai_UpgradeMasterBuilding:78` |
| 9 | Pay for repair | automatic |  | Search missing component | The repair (Gebaeude reparieren) is ordered and paid. |  | `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` `gm_GetEntityTableEntry` | `ai_UpgradeMasterBuilding:75` |
| 10 | Search missing component | automatic | `!missing_component` | Idle | The building has all its components. The done bit is not set, so the next purchase hour checks again. |  |  | `ai_UpgradeMasterBuilding:136` |
| 11 | Search missing component | automatic |  | Holder present and affordable? | A component the building type should have is missing. |  | `gm_QueryEntities` | `ai_UpgradeMasterBuilding:140` |
| 12 | Holder present and affordable? | automatic | `holder_found && budget > component_price * 3` | Buy component | The building holds the placeholder and the extension is affordable. |  | `eval_ObjektPreis2Credits` | `ai_UpgradeMasterBuilding:143` |
| 13 | Holder present and affordable? | automatic |  | Set done bit | The building holds no placeholder for the extension, or the extension costs a third of the budget or more; the master does not try again this round. The price is looked up whenever the placeholder exists. |  | `eval_ObjektPreis2Credits` | `ai_UpgradeMasterBuilding:176` |
| 14 | Buy component | automatic |  | Set done bit | The component is ordered and paid. |  | `gm_GetEntityTableEntry` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_UpgradeMasterBuilding:173` |
| 15 | Set done bit | automatic |  | Idle | The master has dealt with the repair and the missing component of its building and goes back to other work. The done bit keeps it from spending again this round. |  |  | `ai_UpgradeMasterBuilding:176` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_UpgradeMasterBuilding(actor) | One call from a building master routine. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 7 | 0..23 | Low word of gm_GameTimeHour. |
| `owner_state` | input | int | 6 | 0..10 | entity_state of the building owner's entity record. Only 6 and 7 continue. |
| `f1b4_bit8` | input | bool | 1 |  | Bit 8 of the Meister field +0x1b4. |
| `condition` | input | int | 60 | 0..100 | Condition of the home building in percent (building byte +0x5c, condition_percent), read through gm_GetEntityMood. 100 is a new building. |
| `roll` | input | int | 10 | 0..19 | gm_RandomMod(0x14). |
| `budget_in` | input | int | 2000 | 0..100000 | ai_spending_budget (+0x1b8) at the call. |
| `repair_cost` | input | int | 128 | 128..100000 | max(128, gm_CalculateGebaeudeValue(home, 100) * 0.005 * 0.005). |
| `missing_component` | input | bool | 1 |  | The search found a building extension id (component of a kind other than 2 or 6) the building does not hold. |
| `holder_found` | input | bool | 1 |  | gm_QueryEntities(home +0x5d, 1, 0, cand) returns an object: the building still holds the placeholder item cand that the extension replaces. |
| `component_price` | input | int | 300 | 0..100000 | eval_ObjektPreis2Credits(found, 100) as integer. |
| `hour_latch` | internal | bool | 0 |  | Bit 0x400 of +0x1b4. |
| `done` | internal | bool | 0 |  | Bit 8 of +0x1c8. |
| `budget` | output | int | 0 |  | ai_spending_budget after the call. |
| `msg_repair` | output | bool | 0 |  | A kind 0x1c message was sent. |
| `msg_component` | output | bool | 0 |  | A kind 2 message was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_UpgradeMasterBuilding` | C source | RELOC | GOLDTL `0x00487470` | [`ai_meister_ops.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister_ops.c) |

## Sub-machines

- [Upkeep purchase done bit (f_1c8 bit 8)](ai-buy-stall-goods-done-flag.md): Bit 8 of the Meister entity field +0x1c8 is tested at the top of ai_UpgradeMasterBuilding and set when a pass reaches the component purchase step. While it is set every call returns at once.
- [Upkeep purchase hour latch (f_1b4 bit 0x400)](ai-buy-stall-goods-hour-latch.md): Bit 0x400 of the Meister entity field +0x1b4 lets ai_UpgradeMasterBuilding run its purchase logic once in each of the game hours 7, 12 and 18. The bit is set on the first call in such an hour and cleared by a call in another hour while the done bit 8 of +0x1c8 is clear.

## Notes

- The function is byte matched (RELOC) in GOLD, GOLDTL and GOLDDETL, so the C body is the evidence. The three editions differ only in the entity table base address.
- The header comment in the C file describes a trade partner pick for a market stall. The code does not do that; this machine follows the code.
- The purchase is a building extension (Ausbau). The prototype's component list holds placeholder items (object kind 2 or 6, cand) and the extension items (other kinds, found). The kind 2 message carries the extension id at +0x58 and the instance id of the placeholder the building holds at +0x5c (gm_QueryEntities(list, 1, 0, cand)). Its handler he_RunUpgradeDummy (RELOC, GOLDTL 0x0055c270) waits for the due time and swaps that placeholder for the extension with cm_SendSellObjekt; results 0x1f9 Grave (small), 0x1fd Grave (medium) and 0x201 Vault activate graveyard sections 1 to 3 and 0x12d Regulars' Table sends a kind 0x2a message (he_RunUpgradeDummy:45-81). The names were read from the object prototype data (A_Obj.dat) and the game's text data.
- The second search pass also returns at ai_UpgradeMasterBuilding:111 when the prototype has no components.
- gm_GetEntityMood (EXACT, GOLDTL 0x0050bfe0) returns the signed byte at +0x5c, which for a building is condition_percent (BUILDING_RECORD:47, set to 100 by gm_AllocGebaeude:51 and raised by half the missing amount by cm_ExGebUpgrade:30). So the repair runs when the condition in percent is below 75 + gm_RandomMod(20), and the repair message asks for the missing 100 - condition points.
