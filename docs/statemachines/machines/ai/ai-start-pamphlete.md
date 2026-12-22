# AI method 0x29 Pamphlete (pick)

Generated from [`data/ai/ai-start-pamphlete.json`](../../data/ai/ai-start-pamphlete.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x29: spread pamphlets (Pamphlete) against someone. Same preparation as Drohen: get a residence, buy object 0x15, then pick the target.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-pamphlete)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x29 Pamphlete (pick)](../../svg/ai/ai-start-pamphlete.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "busy == 0?" as s2
    state "Flag 0x100 roll passed?" as s3
    state "Residence and object 0x15?" as s4
    state "Delegate to sub-method" as s5
    state "Target chosen?" as s6
    state "Selected (returns 0x29 or sub-method id)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [busy != 0]
    s2 --> s3
    s3 --> s1: [flag_100 && rnd4 != 0]
    s3 --> s4
    s4 --> s5: [!has_home && !kind3]
    s4 --> s1: [kind3 && !flag_4]
    s4 --> s5: [!kind3 && !has_0x15]
    s4 --> s6
    s5 --> s7: [sub_ret != 0]
    s5 --> s1
    s6 --> s7: [target_ok]
    s6 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| busy == 0? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Flag 0x100 roll passed? |  | choice | Flag 0x100 at +0x1e8 (meaning not established) makes the actor hold back three times out of four. |  |
| Residence and object 0x15? |  | choice | Pamphlets are made at the residence with object 0x15. Actors without a residence get one first; entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead) needs mask 4 at +0x1e8 instead. |  |
| Delegate to sub-method |  | choice | The actor lacks a prerequisite, so the callback asks the method table for another method that provides it. |  |
| Target chosen? |  | choice | The victim of the pamphlets is chosen. |  |
| Selected (returns 0x29 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartPamphlete.c:24` |
| 1 | Rejected (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartPamphlete.c:24` |
| 2 | Selected (returns 0x29 or sub-method id) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartPamphlete.c:24` |
| 3 | busy == 0? | automatic | `busy != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartPamphlete.c:32` |
| 4 | busy == 0? | automatic |  | Flag 0x100 roll passed? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartPamphlete.c:32` |
| 5 | Flag 0x100 roll passed? | automatic | `flag_100 && rnd4 != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_RandomMod` | `ai_StartPamphlete.c:36` |
| 6 | Flag 0x100 roll passed? | automatic |  | Residence and object 0x15? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartPamphlete.c:40` |
| 7 | Residence and object 0x15? | automatic | `!has_home && !kind3` | Delegate to sub-method | Request {type 5, a 4, b 1} under parent id 0x28, request code 1. |  |  | `ai_StartPamphlete.c:47` |
| 8 | Residence and object 0x15? | automatic | `kind3 && !flag_4` | Rejected (returns 0) | A kind 3 entity without mask 4 at +0x1e8 cannot spread pamphlets. | returns `0` |  | `ai_StartPamphlete.c:56` |
| 9 | Residence and object 0x15? | automatic | `!kind3 && !has_0x15` | Delegate to sub-method | Buy request {type 2, object 0x15, 1, f 0.44} for {type 4, residence id, 1} under parent id 0x29, request code 1. |  | `gm_QueryEntities` | `ai_StartPamphlete.c:67` |
| 10 | Residence and object 0x15? | automatic |  | Target chosen? | The actor is equipped and chooses a victim. |  |  | `ai_StartPamphlete.c:74` |
| 11 | Delegate to sub-method | automatic | `sub_ret != 0` | Selected (returns 0x29 or sub-method id) | The character first gets what it lacks: a residence, or object 0x15 to make pamphlets with. The records are copied at lines 48 or 68. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartPamphlete.c:48` |
| 12 | Delegate to sub-method | automatic |  | Rejected (returns 0) | No method can provide the prerequisite right now, so the plan is dropped for this turn. | returns `0` |  | `ai_StartPamphlete.c:52` |
| 13 | Target chosen? | automatic | `target_ok` | Selected (returns 0x29 or sub-method id) | A victim was found and the pamphlet campaign is selected. | `ret = 0x29`<br>returns `0x29` | `ai_SelectPamphletTarget` | `ai_StartPamphlete.c:77` |
| 14 | Target chosen? | automatic |  | Rejected (returns 0) | ai_SelectPamphletTarget refuses: the actor has no action point left (+0x194 < 1), no ranked candidate is found, he_CountEntityActions or he_HasNoActiveAction0x88 rejects the candidate, more than 3 actions already concern the candidate, or a random roll below count * 0.25 fails. | returns `0` |  | `ai_StartPamphlete.c:81` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartPamphlete() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `flag_100` | input | bool | 0 |  | Mask 0x100 of entity+0x1e8. |
| `rnd4` | input | int | 0 | 0..3 | gm_RandomMod(4), read when bit 0x100 is set. |
| `has_home` | input | bool | 1 |  | entity+0x170 is set. |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `flag_4` | input | bool | 0 |  | Mask 4 of the byte at entity+0x1e8 (needed by kind 3 entities). |
| `has_0x15` | input | bool | 1 |  | The residence contains object 0x15. |
| `sub_ret` | input | int | 16 |  | Return value of ai_SelectBestMethod. |
| `target_ok` | input | bool | 1 |  | ai_SelectPamphletTarget returns nonzero. |
| `ret` | output | int | 0 |  | Return value of ai_StartPamphlete. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartPamphlete` | C source | RELOC | GOLDTL `0x0049cb20` | [`ai_StartPamphlete.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartPamphlete.c) |

## Notes

- The residence request uses parent id 0x28 (Drohen), not 0x29 (line 46).
- functions.tsv also lists a GOLD address 0x0049d0e0; the C file annotates GOLDTL and GOLDDETL.
