# AI method 0xf Repair Building (pick)

Generated from [`data/ai/ai-start-repair-building.json`](../../data/ai/ai-start-repair-building.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0xf: repair a building. With an empty request it picks the own building in worst condition below a random limit and budgets 95% of the treasury. With a preset building request (type 4) it only prices the repair against the caller's budget.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-repair-building)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0xf Repair Building (pick)](../../svg/ai/ai-start-repair-building.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Request type" as s2
    state "Building below rnd + 0x23?" as s3
    state "Preset building repairable?" as s4
    state "Selected (returns 0xf)" as s5
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s5 --> s2: start
    s2 --> s3: [req_type == 0]
    s2 --> s4: [req_type == 4]
    s2 --> s1
    s3 --> s1: [worst ≥ rnd36 + 0x23]
    s3 --> s1: [cost == 0 || cost ＞ treasury * 95 / 100]
    s3 --> s5
    s4 --> s1: [!preset_found]
    s4 --> s1: [preset_flags5]
    s4 --> s1: [cost == 0 || cost ＞ budget]
    s4 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Request type |  | choice | Either the actor chooses what to repair, or the caller names the building. |  |
| Building below rnd + 0x23? |  | choice | The actor's most damaged building is repaired when its condition is below a random limit between 35 and 70 percent and the repair fits 95% of the treasury. |  |
| Preset building repairable? |  | choice | The named building must exist, must have no bit of mask 5 set in its state flags at +0x5a (meaning of these bits not established), and the repair must fit the caller's budget. |  |
| Selected (returns 0xf) | `0xf` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Request type | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblGebaeudeRenovieren:1` |
| 1 | Rejected (returns 0) | start |  | Request type | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblGebaeudeRenovieren:1` |
| 2 | Selected (returns 0xf) | start |  | Request type | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblGebaeudeRenovieren:1` |
| 3 | Request type | automatic | `req_type == 0` | Building below rnd + 0x23? | No building is named, so the actor inspects its own. |  | `gm_RandomMod` | `am_PssblGebaeudeRenovieren:12` |
| 4 | Request type | automatic | `req_type == 4` | Preset building repairable? | The caller named the building to repair. |  |  | `am_PssblGebaeudeRenovieren:46` |
| 5 | Request type | automatic |  | Rejected (returns 0) | The request is of a type this method does not serve. | returns `0` |  | `am_PssblGebaeudeRenovieren:61` |
| 6 | Building below rnd + 0x23? | automatic | `worst >= rnd36 + 0x23` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `am_PssblGebaeudeRenovieren:61` |
| 7 | Building below rnd + 0x23? | automatic | `cost == 0 \|\| cost > treasury * 95 / 100` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetSeasonTreasury` `amt_CalcBuildingRepairCost` | `am_PssblGebaeudeRenovieren:61` |
| 8 | Building below rnd + 0x23? | automatic |  | Selected (returns 0xf) | The character will have its most damaged building repaired. request = {type 4, building id, 1, percent, f cost}, treasury request = {type 7, entity id, budget, d 1}. | `percent = worst < 50 ? 50 : 30`<br>`ret = 0xf`<br>returns `0xf` |  | `am_PssblGebaeudeRenovieren:32` |
| 9 | Preset building repairable? | automatic | `!preset_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `am_PssblGebaeudeRenovieren:61` |
| 10 | Preset building repairable? | automatic | `preset_flags5` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `am_PssblGebaeudeRenovieren:50` |
| 11 | Preset building repairable? | automatic | `cost == 0 \|\| cost > budget` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `amt_CalcBuildingRepairCost` | `am_PssblGebaeudeRenovieren:57` |
| 12 | Preset building repairable? | automatic |  | Selected (returns 0xf) | Only request+0x14 (cost) is written. | `ret = 0xf`<br>returns `0xf` |  | `am_PssblGebaeudeRenovieren:54` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | am_PssblGebaeudeRenovieren() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `req_type` | input | int | 0 | 0 = choose, 4 = preset | Type byte of the repair request: 0 = choose, 4 = building preset. |
| `worst` | input | int | 40 | 0..100 | Lowest condition byte +0x5c among own buildings (owner word +0x25, flags 0x45 clear, category bit in 0x7c43b4). 100 when none. |
| `rnd36` | input | int | 0 | 0..35 | gm_RandomMod(0x24). |
| `treasury` | input | int | 10000 |  | gm_GetSeasonTreasury(entity, active town). |
| `cost` | input | int | 500 |  | amt_CalcBuildingRepairCost(building, percent). |
| `preset_found` | input | bool | 1 |  | Preset path: a building with the requested id exists. |
| `preset_flags5` | input | bool | 0 |  | Preset path: the building has a bit of mask 5 set in its state flags at +0x5a. |
| `budget` | input | int | 10000 |  | Preset path: treasury_request+8 (unsigned). |
| `percent` | output | int | 0 |  | Repair percent written to request+0x10 (choose path). |
| `ret` | output | int | 0 |  | Return value of am_PssblGebaeudeRenovieren. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `am_PssblGebaeudeRenovieren` | C source | EXACT | GOLDTL `0x004976e0` | [`ai_methoden.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_methoden.c) |

## Notes

- The first and third arguments are unused, so the callback also answers the nested calls (parent id 0xf, request code 0) from am_PssblBaumeister, am_PssblBuergermeister, am_PssblBuergermeisterKerker, am_PssblBuergermeisterRathaus and ai_StartUpgradeZunft, which preset the building and repair percent and pass a budget in treasury_request+8 (ai_StartUpgradeZunft: the value of guild fund object 0x142).
