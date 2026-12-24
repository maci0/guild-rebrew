# AI method 0x25 Spionage (pick)

Generated from [`data/ai/ai-start-spionage.json`](../../data/ai/ai-start-spionage.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x25: spy on a rival (Spionage). It picks a ranked target, prices the job from both parties' wealth and a random factor, and rejects when the price exceeds 22% of the treasury or a spying action is already active.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-spionage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x25 Spionage (pick)](../../svg/ai/ai-start-spionage.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Target found?" as s3
    state "Price within 22% of treasury?" as s4
    state "No spying action active?" as s5
    state "Selected (returns 0x25)" as s6
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s6 --> s2: start
    s2 --> s1: [zero != 0]
    s2 --> s3
    s3 --> s1: [!target_found]
    s3 --> s4
    s4 --> s1: [treasury * 22 / 100 ＜ price]
    s4 --> s5
    s5 --> s1: [active]
    s5 --> s6
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Target found? |  | choice | The target is the feud target when it passes filter 0xf00500, otherwise the next candidate of the entity ring whose score lies between 0 and the random limit 10..34 (ai_SelectRankedCandidates). |  |
| Price within 22% of treasury? |  | choice | The spy's fee is 0.5% of both parties' wealth times a random factor. The actor spends at most 22% of its treasury. |  |
| No spying action active? |  | choice | Only one spying action (action 0x18, HE_SPIONAGE) may run per actor. |  |
| Selected (returns 0x25) | `0x25` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSpionage.c:23` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSpionage.c:23` |
| 2 | Selected (returns 0x25) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSpionage.c:23` |
| 3 | Top-level call? | automatic | `zero != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` | `gm_RandomMod` `gm_GetSeasonTreasury` | `ai_StartSpionage.c:36` |
| 4 | Top-level call? | automatic |  | Target found? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartSpionage.c:36` |
| 5 | Target found? | automatic | `!target_found` | Rejected (returns 0) | No suitable target exists among the entities the actor knows, so the plan is dropped. | returns `0` | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartSpionage.c:39` |
| 6 | Target found? | automatic |  | Price within 22% of treasury? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartSpionage.c:39` |
| 7 | Price within 22% of treasury? | automatic | `treasury * 22 / 100 < price` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CalcPersonWealth` | `ai_StartSpionage.c:47` |
| 8 | Price within 22% of treasury? | automatic |  | No spying action active? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartSpionage.c:47` |
| 9 | No spying action active? | automatic | `active` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `he_StartHandlungSearch` | `ai_StartSpionage.c:50` |
| 10 | No spying action active? | automatic |  | Selected (returns 0x25) | The character will have the rival spied on. out1 = {type 7, target id, 1, +0x10 price}, out2 is zeroed. | `ret = 0x25` |  | `ai_StartSpionage.c:53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartSpionage() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `zero` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `target_found` | input | bool | 1 |  | ai_SelectRankedCandidates(mask 0xf00500, gm_RandomMod(0x19)+10) finds a target. |
| `price` | input | int | 500 |  | (0.005 * wealth(actor) + 0.005 * wealth(target)) * (gm_RandomMod(3) * 0.33 + 1). |
| `treasury` | input | int | 10000 |  | gm_GetSeasonTreasury(actor, active town). |
| `active` | input | bool | 0 |  | An active action 0x18 of the actor exists. |
| `ret` | output | int | 0 |  | Return value of ai_StartSpionage. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartSpionage` | C source | RELOC | GOLDTL `0x0049bfa0` | [`ai_StartSpionage.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartSpionage.c) |

## Notes

- ai_StartSpionage: GOLD 0x0049c560, GOLDDE 0x0049c570, GOLDTL 0x0049bfa0 and GOLDDETL 0x0048a9e0. The first argument is not tested.
