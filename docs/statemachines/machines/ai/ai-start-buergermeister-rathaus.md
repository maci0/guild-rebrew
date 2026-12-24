# AI method 0x31 Buergermeister Rathaus (pick)

Generated from [`data/ai/ai-start-buergermeister-rathaus.json`](../../data/ai/ai-start-buergermeister-rathaus.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x31: the mayor (Buergermeister, office code 0xf) maintains the town hall (Rathaus). Same order as the Kerker callback: repair, missing upgrade, then extension from type 0x24 to 0x25 or 0x25 to 0x26, paid from object 0x115 of the building.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-buergermeister-rathaus)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x31 Buergermeister Rathaus (pick)](../../svg/ai/ai-start-buergermeister-rathaus.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Mayor with empty request?" as s2
    state "Nested call only with drive 6 or 7?" as s3
    state "Town hall found?" as s4
    state "Repair needed?" as s5
    state "Missing upgrade?" as s6
    state "Extend to next type?" as s7
    state "Selected (returns 0x31 or sub-method id)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [q != 0 || office != 0xf || out1_type != 0]
    s2 --> s3
    s3 --> s1: [a0 != 0 && drive != 7 && drive != 6]
    s3 --> s4
    s4 --> s1: [!target_found]
    s4 --> s5
    s5 --> s8: [needs_repair && repair_ret != 0]
    s5 --> s6
    s6 --> s8: [upgrade_found && upgrade_ret != 0]
    s6 --> s7
    s7 --> s1: [flags_41]
    s7 --> s1: [btype != 0x24 && btype != 0x25]
    s7 --> s1: [!stat_roll_ok]
    s7 --> s1: [!affordable]
    s7 --> s8
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Mayor with empty request? |  | choice | Only the mayor (office code 0xf) acts here, and only when no request was preset. |  |
| Nested call only with drive 6 or 7? |  | choice | When another method asks, the mayor only cooperates while one of two drives (6 or 7) is the current one. The drive names are not established. |  |
| Town hall found? |  | choice | A random building of category 15 (mask 0x8000) that has an owner, is not flagged 1 at +0x5a and has a scene object is picked by ai_FindEntityInFavorRange; the method name says this is the town hall (Rathaus). |  |
| Repair needed? |  | choice | Building without flag 4 at +0x5a and condition below gm_RandomMod(0x40)+0x25. Request: {type 4, building id, 1, d 50/30/10 for condition < 0x21, < 0x42, else} and {type 1, treasury object id, treasury value, d 1}. |  |
| Missing upgrade? |  | choice | Request {type 2, item, 1} and {type 1 container or type 4 building, 1, f 0.44}. |  |
| Extend to next type? |  | choice | With nothing to repair or furnish the mayor may enlarge the building to its next size when the town is large enough and the town funds (object 0x115) cover 40% of the price. |  |
| Selected (returns 0x31 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Mayor with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBuergermeisterRathaus.c:43` |
| 1 | Rejected (returns 0) | start |  | Mayor with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBuergermeisterRathaus.c:43` |
| 2 | Selected (returns 0x31 or sub-method id) | start |  | Mayor with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBuergermeisterRathaus.c:43` |
| 3 | Mayor with empty request? | automatic | `q != 0 \|\| office != 0xf \|\| out1_type != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartBuergermeisterRathaus.c:62` |
| 4 | Mayor with empty request? | automatic |  | Nested call only with drive 6 or 7? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartBuergermeisterRathaus.c:62` |
| 5 | Nested call only with drive 6 or 7? | automatic | `a0 != 0 && drive != 7 && drive != 6` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartBuergermeisterRathaus.c:65` |
| 6 | Nested call only with drive 6 or 7? | automatic |  | Town hall found? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartBuergermeisterRathaus.c:65` |
| 7 | Town hall found? | automatic | `!target_found` | Rejected (returns 0) | No owned category 15 building (filter kind 2, mask 0x8000) was found in the building records, or its id does not resolve, so the plan is dropped. | returns `0` | `ai_FindEntityInFavorRange` `gm_ResolveEntityById` | `ai_StartBuergermeisterRathaus.c:70` |
| 8 | Town hall found? | automatic |  | Repair needed? | The town hall exists and its funds are read. |  | `gm_QueryEntities` `gm_SumQueryEntryValues` `ai_FindEntityInFavorRange` `gm_ResolveEntityById` | `ai_StartBuergermeisterRathaus.c:77` |
| 9 | Repair needed? | automatic | `needs_repair && repair_ret != 0` | Selected (returns 0x31 or sub-method id) | Sub-method under parent id 0xf, request code 0. | `ret = repair_ret` | `gm_RandomMod` `ai_SelectBestMethod` | `ai_StartBuergermeisterRathaus.c:95` |
| 10 | Repair needed? | automatic |  | Missing upgrade? | No repair is due, or the repair method refused it. The building is checked for a missing upgrade next. |  | `ai_FindMissingBuildingUpgrade` `gm_RandomMod` `ai_SelectBestMethod` | `ai_StartBuergermeisterRathaus.c:103` |
| 11 | Missing upgrade? | automatic | `upgrade_found && upgrade_ret != 0` | Selected (returns 0x31 or sub-method id) | Sub-method under parent id 0x15, request code 1. | `ret = upgrade_ret` | `ai_SelectBestMethod` | `ai_StartBuergermeisterRathaus.c:119` |
| 12 | Missing upgrade? | automatic |  | Extend to next type? | No upgrade is missing, or the purchase method refused it. Enlarging the building is considered next. |  | `ai_SelectBestMethod` | `ai_StartBuergermeisterRathaus.c:126` |
| 13 | Extend to next type? | automatic | `flags_41` | Rejected (returns 0) | The building has flags 0x41 at +0x5a set (meaning not established) and is not enlarged. | returns `0` |  | `ai_StartBuergermeisterRathaus.c:155` |
| 14 | Extend to next type? | automatic | `btype != 0x24 && btype != 0x25` | Rejected (returns 0) | The town hall is already at its largest size. | returns `0` |  | `ai_StartBuergermeisterRathaus.c:141` |
| 15 | Extend to next type? | automatic | `!stat_roll_ok` | Rejected (returns 0) | The town statistic plus a random bonus is below the size threshold. | returns `0` | `gm_GetCityStatsSummary` `gm_RandomMod` | `ai_StartBuergermeisterRathaus.c:131` |
| 16 | Extend to next type? | automatic | `!affordable` | Rejected (returns 0) | The town funds cannot cover 40% of the price. | returns `0` | `gm_GetTypeProductValue` | `ai_StartBuergermeisterRathaus.c:155` |
| 17 | Extend to next type? | automatic |  | Selected (returns 0x31 or sub-method id) | The mayor will have the town hall enlarged to its next size. out1 = {type 4, next type, 1, d 0}, out2 = {type 4, building id, 1, d 0}. | `next_type = btype + 1`<br>`ret = 0x31`<br>returns `0x31` | `gm_GetCityStatsSummary` `gm_RandomMod` `gm_GetTypeProductValue` | `ai_StartBuergermeisterRathaus.c:144` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBuergermeisterRathaus() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `q` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `office` | input | int | 15 |  | Entity byte +0x166. Must be 0xf. |
| `out1_type` | input | int | 0 |  | Type byte of the incoming first record. Must be 0. |
| `a0` | input | int | 0 |  | First argument (parent method id). |
| `drive` | input | int | 7 |  | entity.current_drive_id. |
| `target_found` | input | bool | 1 |  | ai_FindEntityInFavorRange(kind 2, filter 0x8000/0, 0..100) finds the building and it resolves. |
| `needs_repair` | input | bool | 0 |  | Target building lacks flag 4 at +0x5a and its condition byte is below gm_RandomMod(0x40)+0x25. |
| `repair_ret` | input | int | 15 |  | Return value of ai_SelectBestMethod(0xf, actor, 0, ...). |
| `upgrade_found` | input | bool | 0 |  | ai_FindMissingBuildingUpgrade returns nonzero. |
| `upgrade_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod(0x15, actor, 1, ...). |
| `flags_41` | input | bool | 0 |  | Target building has flag bits 0x41 at +0x5a. |
| `btype` | input | int | 36 | 36 = 0x24, 37 = 0x25 | Target building type byte. |
| `stat_roll_ok` | input | bool | 1 |  | Type 0x24: gm_RandomMod(0x200) + city_stats[6] >= 1250. Type 0x25: gm_RandomMod(0x400) + city_stats[6] >= 5000. |
| `affordable` | input | bool | 1 |  | 0.4 * gm_GetTypeProductValue(next type) <= fund value. |
| `next_type` | output | int | 0 | 37 = 0x25, 38 = 0x26 | Building type written to out1.a. |
| `ret` | output | int | 0 |  | Return value of ai_StartBuergermeisterRathaus. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBuergermeisterRathaus` | C source | RELOC | GOLDTL `0x0049d930` | [`ai_StartBuergermeisterRathaus.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBuergermeisterRathaus.c) |

## Notes

- ai_StartBuergermeisterRathaus: GOLD 0x0049def0, GOLDDE 0x0049def0, GOLDTL 0x0049d930 and GOLDDETL 0x0048c360.
- The result of gm_QueryEntities for object 0x115 is dereferenced without a null check (line 76).
