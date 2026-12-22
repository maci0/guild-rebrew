# AI method 0x3d Graveyard Owner (pick)

Generated from [`data/ai/ai-start-graveyard-owner.json`](../../data/ai/ai-start-graveyard-owner.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x3d: the owner of a graveyard uses one of four graveyard actions. All four planners run; a random start index then picks the first planner that produced a plan.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-graveyard-owner)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x3d Graveyard Owner (pick)](../../svg/ai/ai-start-graveyard-owner.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Parent 0 or 0x3d?" as s3
    state "Not kind 3?" as s4
    state "Has stat 0xd?" as s5
    state "Graveyard found?" as s6
    state "Planner k has a plan?" as s7
    state "Selected (returns 0x3d)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [a3 != 0]
    s2 --> s3
    s3 --> s1: [a1 != 0x3d && a1 != 0]
    s3 --> s4
    s4 --> s1: [kind3]
    s4 --> s5
    s5 --> s1: [stat_level == 0]
    s5 --> s6
    s6 --> s1: [!target_found]
    s6 --> s7
    s7 --> s8: [n ＞ 0 && ((k == 0 && res0) || (k == 1 && res1) …]
    s7 --> s7: [n ＞ 1]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Parent 0 or 0x3d? |  | choice | The method serves only itself (0x3d) and the top-level loop. |  |
| Not kind 3? |  | choice | The method is not available to entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead). |  |
| Has stat 0xd? |  | choice | The actor needs stat 0xd, the skill of the graveyard trade. |  |
| Graveyard found? |  | choice | The actor's graveyard building is found through the favor filter. |  |
| Planner k has a plan? |  | choice | The four graveyard plans are tried in turn from a random start until one is feasible. |  |
| Selected (returns 0x3d) | `0x3d` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`plan = -1` |  | `ai_StartGraveyardOwner.c:43` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`plan = -1` |  | `ai_StartGraveyardOwner.c:43` |
| 2 | Selected (returns 0x3d) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`plan = -1` |  | `ai_StartGraveyardOwner.c:43` |
| 3 | Top-level call? | automatic | `a3 != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartGraveyardOwner.c:60` |
| 4 | Top-level call? | automatic |  | Parent 0 or 0x3d? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartGraveyardOwner.c:60` |
| 5 | Parent 0 or 0x3d? | automatic | `a1 != 0x3d && a1 != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartGraveyardOwner.c:63` |
| 6 | Parent 0 or 0x3d? | automatic |  | Not kind 3? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartGraveyardOwner.c:63` |
| 7 | Not kind 3? | automatic | `kind3` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartGraveyardOwner.c:66` |
| 8 | Not kind 3? | automatic |  | Has stat 0xd? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartGraveyardOwner.c:66` |
| 9 | Has stat 0xd? | automatic | `stat_level == 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CheckStatLevel` | `ai_StartGraveyardOwner.c:69` |
| 10 | Has stat 0xd? | automatic |  | Graveyard found? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartGraveyardOwner.c:69` |
| 11 | Graveyard found? | automatic | `!target_found` | Rejected (returns 0) | No suitable target exists among the entities the actor knows, so the plan is dropped. | returns `0` | `ai_FindEntityInFavorRange` `gm_ResolveEntityById` | `ai_StartGraveyardOwner.c:73` |
| 12 | Graveyard found? | automatic |  | Planner k has a plan? | The graveyard exists. All four planners are asked what they could do. | `k = rnd4`<br>`n = 4` | `ai_FindGraveyardTargets` `ai_PlanGraveyardAction0x90` `ai_PlanHauchDesVerfalls` `ai_PlanDeathPact` `gm_RandomMod` | `ai_StartGraveyardOwner.c:80` |
| 13 | Planner k has a plan? | automatic | `n > 0 && ((k == 0 && res0) \|\| (k == 1 && res1) \|\| (k == 2 && res2) \|\| (k == 3 && res3))` | Selected (returns 0x3d) | This planner has a feasible plan and its request records are returned. | `plan = k`<br>`ret = 0x3d`<br>returns `0x3d` |  | `ai_StartGraveyardOwner.c:86` |
| 14 | Planner k has a plan? | automatic | `n > 1` | Planner k has a plan? | This planner has nothing, so the next one is tried. | `n--`<br>`k = (k + 1) % 4` |  | `ai_StartGraveyardOwner.c:91` |
| 15 | Planner k has a plan? | automatic |  | Rejected (returns 0) | None of the four graveyard actions is feasible. | returns `0` |  | `ai_StartGraveyardOwner.c:94` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartGraveyardOwner() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `a3` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `a1` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x3d. |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `stat_level` | input | int | 1 |  | gm_CheckStatLevel(entity index, 0xd). |
| `target_found` | input | bool | 1 |  | ai_FindEntityInFavorRange(kind 4, filter 0x20000000/0, 0..100) finds a building that resolves. |
| `res0` | input | bool | 1 |  | ai_FindGraveyardTargets result. |
| `res1` | input | bool | 0 |  | ai_PlanGraveyardAction0x90 result. |
| `res2` | input | bool | 0 |  | ai_PlanHauchDesVerfalls result. |
| `res3` | input | bool | 0 |  | ai_PlanDeathPact result. |
| `rnd4` | input | int | 0 | 0..3 | gm_RandomMod(4): start index. |
| `k` | internal | int | 0 |  | Current planner index. |
| `n` | internal | int | 0 |  | Remaining probes. |
| `plan` | output | int | -1 | 0 = ai_FindGraveyardTargets, 1 = ai_PlanGraveyardAction0x90, 2 = ai_PlanHauchDesVerfalls, 3 = ai_PlanDeathPact | Index of the chosen planner, -1 for none. |
| `ret` | output | int | 0 |  | Return value of ai_StartGraveyardOwner. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartGraveyardOwner` | C source | RELOC | GOLDTL `0x0048fc30` | [`ai_StartGraveyardOwner.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartGraveyardOwner.c) |

## Notes

- The C file annotates GOLD 0x00490680 and GOLDDETL; functions.tsv lists GOLDTL 0x0048fc30 and GOLDDETL 0x0047eb00.
