# AI method 0x28 Drohen (pick)

Generated from [`data/ai/ai-start-drohen.json`](../../data/ai/ai-start-drohen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x28: threaten someone (Drohen). Entities without a residence first get one through a sub-method, a residence without object 0x15 buys it, and with a target chosen a failed skill roll delegates to a preparation sub-method.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-drohen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x28 Drohen (pick)](../../svg/ai/ai-start-drohen.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "a2 == 0?" as s2
    state "Residence and object 0x15?" as s3
    state "Target chosen?" as s4
    state "Delegate to sub-method" as s5
    state "Selected (returns 0x28 or sub-method id)" as s6
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s6 --> s2: start
    s2 --> s1: [a2 != 0]
    s2 --> s3
    s3 --> s5: [!has_home && !kind3]
    s3 --> s1: [kind3 && !flag_4]
    s3 --> s5: [has_home && !kind3 && !has_0x15]
    s3 --> s4
    s4 --> s1: [!target_ok]
    s4 --> s6: [roll_ok]
    s4 --> s5
    s5 --> s6: [sub_ret != 0]
    s5 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| a2 == 0? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Residence and object 0x15? |  | choice | Threatening is done from the residence with object 0x15. Actors without a residence get one first; entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead) needs mask 4 at +0x1e8 instead. |  |
| Target chosen? |  | choice | The victim is chosen and the actor's skill is measured against it. |  |
| Delegate to sub-method |  | choice | The actor lacks a prerequisite, so the callback asks the method table for another method that provides it. |  |
| Selected (returns 0x28 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | a2 == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDrohen.c:14` |
| 1 | Rejected (returns 0) | start |  | a2 == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDrohen.c:14` |
| 2 | Selected (returns 0x28 or sub-method id) | start |  | a2 == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDrohen.c:14` |
| 3 | a2 == 0? | automatic | `a2 != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartDrohen.c:94` |
| 4 | a2 == 0? | automatic |  | Residence and object 0x15? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartDrohen.c:27` |
| 5 | Residence and object 0x15? | automatic | `!has_home && !kind3` | Delegate to sub-method | Request {type 5, a 4, b 1} with request code 1: get a residence. |  |  | `ai_StartDrohen.c:35` |
| 6 | Residence and object 0x15? | automatic | `kind3 && !flag_4` | Rejected (returns 0) | A character of kind 3 cannot threaten anyone without mask 4 at +0x1e8, which stands in for a residence with object 0x15. See lines 42 and 47. | returns `0` |  | `ai_StartDrohen.c:43` |
| 7 | Residence and object 0x15? | automatic | `has_home && !kind3 && !has_0x15` | Delegate to sub-method | Buy request {type 2, object 0x15, 1, f 0.44} for {type 4, residence id, 1}, request code 1. |  | `gm_QueryEntities` | `ai_StartDrohen.c:59` |
| 8 | Residence and object 0x15? | automatic |  | Target chosen? | The actor is equipped and chooses a victim. |  | `gm_QueryEntities` | `ai_StartDrohen.c:68` |
| 9 | Target chosen? | automatic | `!target_ok` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `ai_SelectDrohenTarget` | `ai_StartDrohen.c:69` |
| 10 | Target chosen? | automatic | `roll_ok` | Selected (returns 0x28 or sub-method id) | The skill roll succeeds, so the threat itself is selected. | `ret = 0x28`<br>returns `0x28` | `gm_CalcSkillDuelScore` `gm_RandomFloat01` `ai_SelectDrohenTarget` | `ai_StartDrohen.c:75` |
| 11 | Target chosen? | automatic |  | Delegate to sub-method | Request {type 4, a 3, b 1, f 0.0} with request code 0. |  | `ai_SelectDrohenTarget` `gm_CalcSkillDuelScore` `gm_RandomFloat01` | `ai_StartDrohen.c:83` |
| 12 | Delegate to sub-method | automatic | `sub_ret != 0` | Selected (returns 0x28 or sub-method id) | The character first gets what it lacks: a residence, object 0x15 or, after a failed skill roll, a preparation for the threat. The records are copied at lines 37, 61 or 85. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartDrohen.c:36` |
| 13 | Delegate to sub-method | automatic |  | Rejected (returns 0) | No method can provide the prerequisite right now, so the plan is dropped for this turn. | returns `0` | `ai_SelectBestMethod` | `ai_StartDrohen.c:40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartDrohen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `a2` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `has_home` | input | bool | 1 |  | entity+0x170 is set. |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `flag_4` | input | bool | 0 |  | Mask 4 of the byte at entity+0x1e8 (needed by kind 3 entities). |
| `has_0x15` | input | bool | 1 |  | The residence contains object 0x15. |
| `sub_ret` | input | int | 16 |  | Return value of ai_SelectBestMethod(0x28, ...). |
| `target_ok` | input | bool | 1 |  | ai_SelectDrohenTarget returns nonzero. |
| `roll_ok` | input | bool | 1 |  | gm_RandomFloat01() + gm_CalcSkillDuelScore(actor, target, 4) >= 1.0. |
| `ret` | output | int | 0 |  | Return value of ai_StartDrohen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartDrohen` | C source | RELOC | GOLDTL `0x0049c880` | [`ai_StartDrohen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartDrohen.c) |
