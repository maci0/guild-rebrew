# AI method 0x17 Sabotieren (pick)

Generated from [`data/ai/ai-start-sabotieren.json`](../../data/ai/ai-start-sabotieren.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x17: sabotage a rival building (Sabotieren). After the residence and object 0x14 preparation it picks a building through the feud target or the favor filter, prices the job, and either delegates to a preparation sub-method on a failed skill roll or selects the sabotage when no blocking action is active.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-sabotieren)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 11 | 22 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x17 Sabotieren (pick)](../../svg/ai/ai-start-sabotieren.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "busy == 0?" as s2
    state "Residence and object 0x14?" as s3
    state "Delegate to sub-method" as s4
    state "Law 0x18 deterrent roll?" as s5
    state "Incoming request empty?" as s6
    state "Target building?" as s7
    state "Cost within 44% of treasury?" as s8
    state "Skill roll" as s9
    state "Selected (returns 0x17 or sub-method id)" as s10
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s10 --> s2: start
    s2 --> s1: [busy != 0]
    s2 --> s3
    s3 --> s4: [!has_home && !kind3]
    s3 --> s1: [kind3 && !flag_2]
    s3 --> s4: [!kind3 && !has_0x14]
    s3 --> s5
    s4 --> s10: [sub_ret != 0]
    s4 --> s1
    s5 --> s1: [law6 != 0 && rnd4 == 0 && !feud]
    s5 --> s6
    s6 --> s1: [out1_kind != 0]
    s6 --> s7
    s7 --> s1: [!target_ok]
    s7 --> s8
    s8 --> s1: [treasury * 44 / 100 ＜ cost]
    s8 --> s9
    s9 --> s4: [!roll_ok]
    s9 --> s1: [!unblocked]
    s9 --> s10
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| busy == 0? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Residence and object 0x14? |  | choice | Sabotage is planned from the residence with object 0x14. Actors without a residence get one first; entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead) needs mask 2 at +0x1e8 instead. |  |
| Delegate to sub-method |  | choice | The actor lacks a prerequisite, so the callback asks the method table for another method that provides it. |  |
| Law 0x18 deterrent roll? |  | choice | When law 0x18 is in force (its field 6 is the penalty level) the actor shies away one time in four, unless it has a feud target. |  |
| Incoming request empty? |  | choice | The target is chosen here, so a preset request is refused. |  |
| Target building? |  | choice | The victim's building is a building of the feud target or, failing that, a building of another owner the actor likes little (favor at most 19..50). The actor must have no action 0x88 running against that owner (0x88 lies beyond the he_ActionNames table, so it has no name). |  |
| Cost within 44% of treasury? |  | choice | The price is 5% of the building value plus 2% of the actor's wealth, halved with privilege 0x1b. The actor spends at most 44% of its treasury. |  |
| Skill roll |  | choice | The actor's skill is measured against the owner's. A failed roll makes the actor prepare first. |  |
| Selected (returns 0x17 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSabotieren.c:56` |
| 1 | Rejected (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSabotieren.c:56` |
| 2 | Selected (returns 0x17 or sub-method id) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSabotieren.c:56` |
| 3 | busy == 0? | automatic | `busy != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` | `gm_GetSeasonTreasury` | `ai_StartSabotieren.c:72` |
| 4 | busy == 0? | automatic |  | Residence and object 0x14? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartSabotieren.c:74` |
| 5 | Residence and object 0x14? | automatic | `!has_home && !kind3` | Delegate to sub-method | Empty request, request code 1. |  |  | `ai_StartSabotieren.c:81` |
| 6 | Residence and object 0x14? | automatic | `kind3 && !flag_2` | Rejected (returns 0) | A kind 3 entity without mask 2 at +0x1e8 cannot sabotage. | returns `0` |  | `ai_StartSabotieren.c:90` |
| 7 | Residence and object 0x14? | automatic | `!kind3 && !has_0x14` | Delegate to sub-method | Buy request {type 2, object 0x14, 1, f 0.22} for {type 4, residence id, 1}, request code 1. |  | `gm_QueryEntities` | `ai_StartSabotieren.c:101` |
| 8 | Residence and object 0x14? | automatic |  | Law 0x18 deterrent roll? | The actor is equipped. The law is consulted. |  | `gm_GetLawEntry` | `ai_StartSabotieren.c:108` |
| 9 | Delegate to sub-method | automatic | `sub_ret != 0` | Selected (returns 0x17 or sub-method id) | The character first gets what it lacks: a residence, object 0x14 or, after a failed skill roll, a preparation for the sabotage. The records are copied at lines 83, 103 or 151. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartSabotieren.c:82` |
| 10 | Delegate to sub-method | automatic |  | Rejected (returns 0) | No method can provide the prerequisite right now, so the plan is dropped for this turn. | returns `0` |  | `ai_StartSabotieren.c:86` |
| 11 | Law 0x18 deterrent roll? | automatic | `law6 != 0 && rnd4 == 0 && !feud` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_RandomMod` | `ai_StartSabotieren.c:109` |
| 12 | Law 0x18 deterrent roll? | automatic |  | Incoming request empty? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartSabotieren.c:109` |
| 13 | Incoming request empty? | automatic | `out1_kind != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartSabotieren.c:112` |
| 14 | Incoming request empty? | automatic |  | Target building? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartSabotieren.c:112` |
| 15 | Target building? | automatic | `!target_ok` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `ai_FindEntityInFavorRange` `gm_ResolveEntityById` `he_HasNoActiveAction0x88` | `ai_StartSabotieren.c:120` |
| 16 | Target building? | automatic |  | Cost within 44% of treasury? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartSabotieren.c:120` |
| 17 | Cost within 44% of treasury? | automatic | `treasury * 44 / 100 < cost` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CalculateGebaeudeValue` `gm_CalcPersonWealth` `gm_CheckPrivilege` | `ai_StartSabotieren.c:140` |
| 18 | Cost within 44% of treasury? | automatic |  | Skill roll | This test is passed and the evaluation moves on to the next question. |  | `gm_CalcSkillDuelScore` `gm_RandomFloat01` | `ai_StartSabotieren.c:141` |
| 19 | Skill roll | automatic | `!roll_ok` | Delegate to sub-method | Request {type 0xe, a 2, b 1, f 0}, request code 0. |  |  | `ai_StartSabotieren.c:149` |
| 20 | Skill roll | automatic | `!unblocked` | Rejected (returns 0) | Another event or action already affects the target, so sabotage is pointless now. | returns `0` | `he_HasNoActiveEvent04b` `he_HasNoActiveAction0x2e` `he_HasNoActiveAction0x62` `he_HasNoActiveAction0x88` | `ai_StartSabotieren.c:156` |
| 21 | Skill roll | automatic |  | Selected (returns 0x17 or sub-method id) | The character will have the rival's building sabotaged. out1 = {type 4, building id, 1, d cost, f law6 * 2 + 1}. | `ret = 0x17`<br>returns `0x17` |  | `ai_StartSabotieren.c:170` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartSabotieren() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `has_home` | input | bool | 1 |  | entity+0x170 is set. |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `flag_2` | input | bool | 0 |  | Mask 2 of the byte at entity+0x1e8 (needed by kind 3 entities). |
| `has_0x14` | input | bool | 1 |  | The residence contains object 0x14. |
| `sub_ret` | input | int | 16 |  | Return value of ai_SelectBestMethod(0x17, ...). |
| `law6` | input | int | 0 |  | Field 6 of law entry 0x18. |
| `rnd4` | input | int | 1 | 0..3 | gm_RandomMod(4). |
| `feud` | input | bool | 0 |  | ai_FeudTargetEntity is set. |
| `out1_kind` | input | int | 0 |  | Type byte of the incoming first record. Must be 0. |
| `target_ok` | input | bool | 1 |  | A target building is found (feud target kind 4 0..100, else kind 6 0..gm_RandomMod(0x20)+19, filter 0x344015/1), resolves, has an owner and no active action 0x88 against it. |
| `cost` | input | int | 1000 |  | 0.05 * building value + 0.02 * actor wealth, halved with privilege 0x1b. |
| `treasury` | input | int | 10000 |  | gm_GetSeasonTreasury(entity, active town). |
| `roll_ok` | input | bool | 1 |  | gm_CalcSkillDuelScore(entity, owner, 2) + gm_RandomFloat01() >= 1.0. |
| `unblocked` | input | bool | 1 |  | No active action 0x4b (HE_FURCHT_EINFLOESSEN), action 0x2e (HE_DROHEN), action 0x62 (HE_SCHUTZGELD) and action 0x88 on the target. |
| `ret` | output | int | 0 |  | Return value of ai_StartSabotieren. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartSabotieren` | C source | RELOC | GOLDTL `0x00499090` | [`ai_StartSabotieren.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartSabotieren.c) |

## Notes

- The C file annotates GOLDTL and GOLDDETL. GOLD.ai_StartSabotieren.c is the GOLD edition variant (GOLD 0x00499650).
