# AI method 0x44 Blutrache (pick)

Generated from [`data/ai/ai-start-blutrache.json`](../../data/ai/ai-start-blutrache.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x44: declare a blood feud (Blutrache). It needs an owned category 0x1f building holding object 0x27c, a ranked rival, and up to four allies; an ally is kept only when its cost plus the running total reaches or exceeds the actor's action points (+0x194).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-blutrache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x44 Blutrache (pick)](../../svg/ai/ai-start-blutrache.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Preconditions" as s2
    state "Building with object 0x27c?" as s3
    state "Rival found?" as s4
    state "Target cost + 2 within action points?" as s5
    state "Eligible allies?" as s6
    state "Any ally selected?" as s7
    state "Selected (returns 0x44)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [flag_8 || x194 ＜ 5 || (action != 0x44 && action…]
    s2 --> s3
    s3 --> s1: [extensions == 0]
    s3 --> s4
    s4 --> s1: [!rival_found]
    s4 --> s5
    s5 --> s1: [target_cost + 2 ＞ x194]
    s5 --> s6
    s6 --> s1: [eligible == 0]
    s6 --> s7
    s7 --> s1: [joined == 0]
    s7 --> s8
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Preconditions |  | choice | A blood feud needs skill 0xe, at least 5 action points (+0x194), mask 8 at +0x1cc clear (ai_RunBlutrache sets it after a feud) and a top-level or own call. |  |
| Building with object 0x27c? |  | choice | The feud is declared from an own category 0x1f building that holds object 0x27c; the one with the most extensions is used. Its extension count is the largest office level difference allowed between the actor and an ally. |  |
| Rival found? |  | choice | The target is the current feud target when it passes filter 0xf00500, otherwise the first entity in the candidate ring whose score lies between 0 and a random 25..56 and that passes the filter. |  |
| Target cost + 2 within action points? |  | choice | Each participant costs points by office level. The target's cost plus 2 must fit the actor's points. |  |
| Eligible allies? |  | choice | Entities whose favor value gm_CalcEntityFavor(candidate, actor) lies between 25 and 75 and whose office level is close enough to the actor's are collected as possible allies, at most four. |  |
| Any ally selected? |  | choice | An ally is kept when its cost plus the running total is >= the actor's action points (+0x194) (comparison as written at line 225). |  |
| Selected (returns 0x44) | `0x44` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Preconditions | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBlutrache.c:136` |
| 1 | Rejected (returns 0) | start |  | Preconditions | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBlutrache.c:136` |
| 2 | Selected (returns 0x44) | start |  | Preconditions | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBlutrache.c:136` |
| 3 | Preconditions | automatic | `flag_8 \|\| x194 < 5 \|\| (action != 0x44 && action != 0) \|\| busy != 0 \|\| stat_level == 0 \|\| kind3` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CheckStatLevel` | `ai_StartBlutrache.c:167` |
| 4 | Preconditions | automatic |  | Building with object 0x27c? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartBlutrache.c:167` |
| 5 | Building with object 0x27c? | automatic | `extensions == 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_QueryEntities` `gm_CountBuildingExtensions` | `ai_StartBlutrache.c:189` |
| 6 | Building with object 0x27c? | automatic |  | Rival found? | This test is passed and the evaluation moves on to the next question. |  | `gm_QueryEntities` `gm_CountBuildingExtensions` | `ai_StartBlutrache.c:189` |
| 7 | Rival found? | automatic | `!rival_found` | Rejected (returns 0) | No entity passes the filter and the score limit, so the plan is dropped. | returns `0` | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartBlutrache.c:193` |
| 8 | Rival found? | automatic |  | Target cost + 2 within action points? | This test is passed and the evaluation moves on to the next question. |  | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartBlutrache.c:193` |
| 9 | Target cost + 2 within action points? | automatic | `target_cost + 2 > x194` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `amt_GetRoleLevel` | `ai_StartBlutrache.c:205` |
| 10 | Target cost + 2 within action points? | automatic |  | Eligible allies? | This test is passed and the evaluation moves on to the next question. |  | `amt_GetRoleLevel` | `ai_StartBlutrache.c:205` |
| 11 | Eligible allies? | automatic | `eligible == 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `ai_CollectEligibleEntities` | `ai_StartBlutrache.c:217` |
| 12 | Eligible allies? | automatic |  | Any ally selected? | This test is passed and the evaluation moves on to the next question. |  | `ai_CollectEligibleEntities` | `ai_StartBlutrache.c:217` |
| 13 | Any ally selected? | automatic | `joined == 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `amt_GetRoleLevel` | `ai_StartBlutrache.c:230` |
| 14 | Any ally selected? | automatic |  | Selected (returns 0x44) | The character will declare the blood feud together with the allies it found. primary = {type 7, +4 target id, +0xc ally 1, +8 ally 2, +0x10 total cost}; additional +0xc ally 3, +8 ally 4. | `participants = joined`<br>`ret = 0x44` | `amt_GetRoleLevel` | `ai_StartBlutrache.c:233` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBlutrache() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flag_8` | input | bool | 0 |  | Mask 8 of the byte at entity+0x1cc. ai_RunBlutrache sets it when the feud is carried out. |
| `x194` | input | int | 12 |  | Action points of the actor (field +0x194). |
| `action` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x44. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `stat_level` | input | int | 1 |  | gm_CheckStatLevel(entity, 0xe). |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `extensions` | input | int | 2 | 0.. | Largest gm_CountBuildingExtensions over own category 0x1f buildings that hold object 0x27c. 0 when none. Passed to ai_CollectEligibleEntities as the largest allowed office level difference between actor and ally. |
| `rival_found` | input | bool | 1 |  | ai_SelectRankedCandidates(mask 0xf00500, gm_RandomMod(0x20)+25) finds a target. |
| `target_cost` | input | int | 3 |  | amt_GetRoleLevel(target office byte +0x166) / 3 + 2. |
| `eligible` | input | int | 2 | 0..4 | ai_CollectEligibleEntities(4, filter, favor 25..75, extensions) result count: up to 4 entities whose favor value gm_CalcEntityFavor(candidate, actor) lies in 25..75 and whose office level differs from the actor's by at most extensions. The current feud target is taken first when it passes the filter. |
| `joined` | input | int | 1 | 0..4 | Number of eligible entities whose cost plus the running total is >= the action points at +0x194. |
| `participants` | output | int | 0 |  | Number of ally ids written to the two request records. |
| `ret` | output | int | 0 |  | Return value of ai_StartBlutrache. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBlutrache` | C source | RELOC | GOLDTL `0x004ab500` | [`ai_StartBlutrache.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBlutrache.c) |

## Notes

- Line numbers refer to the GOLDTL and GOLDDETL body (lines 136..247). The GOLD body (lines 23..127) is the same logic with g_entity_ptr, g_entity_type_table and ai_GatherEligibleEntities in place of lpGebaeudeINST, lpGebaeudePROT and ai_CollectEligibleEntities.
- Mask 8 at +0x1cc is the Blutrache counterpart of mask 0x10 used by Verfluchen. ai_RunBlutrache sets it (cm_RequestChangeBits(..., 0x1cc, 4, 8, 0), ai_RunBlutrache.c:49).
