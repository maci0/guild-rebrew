# AI method 0x2e Buergermeister (pick)

Generated from [`data/ai/ai-start-buergermeister.json`](../../data/ai/ai-start-buergermeister.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x2e: the mayor (Buergermeister, office code 0xf) develops the town's category 1 buildings from the town funds. When a city statistic exceeds a limit derived from the mayor's float at +0x100 he upgrades or builds one, otherwise he has the most damaged one repaired.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-buergermeister)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 20 |  |

![AI method 0x2e Buergermeister (pick)](../../svg/ai/ai-start-buergermeister.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Mayor at top level?" as s2
    state "Town hall with funds found?" as s3
    state "Grow the town or maintain it?" as s4
    state "What to build?" as s5
    state "Funds cover 40% of the value?" as s6
    state "Repair the worst building?" as s7
    state "Selected (returns 0x2e or sub-method id)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [a0 != 0 || a2 != 0 || office != 0xf]
    s2 --> s3
    s3 --> s1: [!hall_found]
    s3 --> s4
    s4 --> s5: [grow]
    s4 --> s7: [worst ＜ 100]
    s4 --> s1
    s5 --> s6: [free_other]
    s5 --> s6: [free_type2]
    s5 --> s1: [funds ＜ price * 12 / 10]
    s5 --> s1: [!site_ok]
    s5 --> s8
    s6 --> s1: [funds ＜ price * 4 / 10]
    s6 --> s8
    s7 --> s1: [worst - rnd32 ＞ 0x41]
    s7 --> s8: [repair_ret != 0]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Mayor at top level? |  | choice | Only the mayor acts here, and only from the top-level decision loop. |  |
| Town hall with funds found? |  | choice | The town funds are kept in object 0x115 of the hall. |  |
| Grow the town or maintain it? |  | choice | A city statistic (index 3 of the summary, meaning not established) is compared with a limit derived from the float at actor+0x100. |  |
| What to build? |  | choice | Preference: upgrade a plain building to type 2, else a type 2 building to type 3, else build a new type 1 building. |  |
| Funds cover 40% of the value? |  | choice | An upgrade is paid when the town funds reach 40% of the target type's value. |  |
| Repair the worst building? |  | choice | The most damaged building is repaired when its condition minus a random 0..31 is below 0x42. Repair level 50, 30 or 10 follows the condition. |  |
| Selected (returns 0x2e or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Mayor at top level? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0049d300` |
| 1 | Rejected (returns 0) | start |  | Mayor at top level? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0049d300` |
| 2 | Selected (returns 0x2e or sub-method id) | start |  | Mayor at top level? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0049d300` |
| 3 | Mayor at top level? | automatic | `a0 != 0 \|\| a2 != 0 \|\| office != 0xf` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x0049d300` |
| 4 | Mayor at top level? | automatic |  | Town hall with funds found? | This test is passed and the evaluation moves on to the next question. |  |  | `0x0049d300` |
| 5 | Town hall with funds found? | automatic | `!hall_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetGuildHall` `gm_QueryEntities` `gm_SumQueryEntryValues` | `0x0049d300` |
| 6 | Town hall with funds found? | automatic |  | Grow the town or maintain it? | The funds are read and all 0x100 building records are scanned for category 1 buildings. |  | `gm_GetCityStatsSummary` | `0x0049d300` |
| 7 | Grow the town or maintain it? | automatic | `grow` | What to build? | The statistic exceeds the limit, so the mayor wants more or bigger buildings. |  |  | `0x0049d300` |
| 8 | Grow the town or maintain it? | automatic | `worst < 100` | Repair the worst building? | No growth is wanted and a damaged building exists. |  | `gm_RandomMod` | `0x0049d300` |
| 9 | Grow the town or maintain it? | automatic |  | Rejected (returns 0) | No growth is wanted and nothing is damaged. | returns `0` |  | `0x0049d300` |
| 10 | What to build? | automatic | `free_other` | Funds cover 40% of the value? | A plain building is free and becomes type 2. | `target_type = 2` | `gm_GetTypeProductValue` | `0x0049d300` |
| 11 | What to build? | automatic | `free_type2` | Funds cover 40% of the value? | A type 2 building is free and becomes type 3. | `target_type = 3` | `gm_GetTypeProductValue` | `0x0049d300` |
| 12 | What to build? | automatic | `funds < price * 12 / 10` | Rejected (returns 0) | A new building needs funds of 1.2 times its value (float at 0x664198, value taken from the C constant flt_1_2), which the town lacks. | `target_type = 1`<br>returns `0` | `gm_GetTypeProductValue` | `0x0049d300` |
| 13 | What to build? | automatic | `!site_ok` | Rejected (returns 0) | The town cannot grow, because there is no site for a new building. The mayor drops the plan for this turn. | `target_type = 1`<br>returns `0` | `ai_PrepareBuildSite` | `0x0049d300` |
| 14 | What to build? | automatic |  | Selected (returns 0x2e or sub-method id) | A new type 1 building is ordered on the prepared site. | `target_type = 1`<br>`ret = 0x2e`<br>returns `0x2e` |  | `0x0049d300` |
| 15 | Funds cover 40% of the value? | automatic | `funds < price * 4 / 10` | Rejected (returns 0) | The town funds are too low for the upgrade. | returns `0` |  | `0x0049d300` |
| 16 | Funds cover 40% of the value? | automatic |  | Selected (returns 0x2e or sub-method id) | The mayor will have a building of the town upgraded from the town funds. order = {type 4, target type, 1}, {type 4, building id, 1}. | `ret = 0x2e`<br>returns `0x2e` |  | `0x0049d300` |
| 17 | Repair the worst building? | automatic | `worst - rnd32 > 0x41` | Rejected (returns 0) | The damage is not bad enough this time. | returns `0` |  | `0x0049d300` |
| 18 | Repair the worst building? | automatic | `repair_ret != 0` | Selected (returns 0x2e or sub-method id) | The repair method accepts the job, paid from the town funds. | `ret = repair_ret` | `ai_SelectBestMethod` | `0x0049d300` |
| 19 | Repair the worst building? | automatic |  | Rejected (returns 0) | The repair method refuses, for example because the funds do not cover the cost. | returns `0` |  | `0x0049d300` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBuergermeister() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `a0` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `a2` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `office` | input | int | 15 |  | Entity byte +0x166. Must be 0xf. |
| `hall_found` | input | bool | 1 |  | gm_GetGuildHall(1) returns the hall that holds fund object 0x115. |
| `funds` | input | int | 200000 |  | Value of fund object 0x115. |
| `grow` | input | bool | 0 |  | (float at actor+0x100 - 2.0) * 0.4 < city_stats[3]. The decision to grow the town. |
| `free_other` | input | bool | 0 |  | A category 1 building of a type other than 2 and 3 exists with flag bits 0x45 clear. |
| `free_type2` | input | bool | 0 |  | A type 2 building exists with flag bits 0x45 clear. |
| `price` | input | int | 100000 |  | gm_GetTypeProductValue of the target type (2, 3 or 1). |
| `site_ok` | input | bool | 1 |  | ai_PrepareBuildSite(0, actor, 1, ...) returns nonzero. |
| `worst` | input | int | 100 | 0..100 | Lowest condition byte among category 1 buildings below 0x50 with flag bits 0x45 clear. 100 when none. |
| `rnd32` | input | int | 0 | 0..31 | gm_RandomMod(0x20). |
| `repair_ret` | input | int | 15 |  | Return value of ai_SelectBestMethod(0xf, actor, 0, ...). |
| `target_type` | output | int | 0 | 1 = 1 new building, 2 = 2 upgrade, 3 = 3 upgrade | Building type written to the order. |
| `ret` | output | int | 0 |  | Return value of ai_StartBuergermeister. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBuergermeister` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0049d300` | [`ai_StartBuergermeister.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBuergermeister.c) |

## Findings

Native code differs from the recovered C source here.

- The C body tests the growth condition the other way round (ai_StartBuergermeister.c:84, buf[3] <= limit). The native code at 0x0049d421..0x0049d43c takes the growth branch when the limit is below city_stats[3]. The machine follows the native code.

## Notes

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. The transitions were read from the GOLDTL disassembly and decompile at 0x0049d300.
- Constants 0x662a48 (2.0), 0x664360 (0.4), 0x6628d8 (0.4) and 0x664198 (1.2) carry the values named in the C file; they were not read from the data section.
