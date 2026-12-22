# AI method 0x1a ApsSparen (pick)

Generated from [`data/ai/ai-start-aps-sparen.json`](../../data/ai/ai-start-aps-sparen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x1a: save action points (APs sparen). It asks for the best other method under parent id 0x1a and keeps plain saving (0x1a) when that method would cost effect type 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-aps-sparen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x1a ApsSparen (pick)](../../svg/ai/ai-start-aps-sparen.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "busy == 0?" as s2
    state "Sub-method result" as s3
    state "Selected (returns 0x1a or sub-method id)" as s4
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s4 --> s2: start
    s2 --> s1: [busy != 0]
    s2 --> s3
    s3 --> s4: [sub_ret == 0]
    s3 --> s4: [costs_type0]
    s3 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| busy == 0? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Sub-method result |  | choice | The callback asks ai_SelectBestMethod for the best scoring other method (skipping the saved method and methods already on the active stack) and looks at what that method costs. When 0x1a is itself already active, the nested search returns 0 at once. |  |
| Selected (returns 0x1a or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartApsSparen.c:21` |
| 1 | Rejected (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartApsSparen.c:21` |
| 2 | Selected (returns 0x1a or sub-method id) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartApsSparen.c:21` |
| 3 | busy == 0? | automatic | `busy != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartApsSparen.c:30` |
| 4 | busy == 0? | automatic |  | Sub-method result | This test is passed and the evaluation moves on to the next question. |  | `ai_SelectBestMethod` | `ai_StartApsSparen.c:38` |
| 5 | Sub-method result | automatic | `sub_ret == 0` | Selected (returns 0x1a or sub-method id) | No other method wants the points, so the actor simply saves them. | `ret = 0x1a`<br>returns `0x1a` |  | `ai_StartApsSparen.c:55` |
| 6 | Sub-method result | automatic | `costs_type0` | Selected (returns 0x1a or sub-method id) | The best other method has a negative effect of type 0 in effects[] or other_effects[], so the actor saves instead of spending on it. The output records are left as the caller passed them. | `ret = 0x1a`<br>returns `0x1a` |  | `ai_StartApsSparen.c:43` |
| 7 | Sub-method result | automatic |  | Selected (returns 0x1a or sub-method id) | out1, out2 take the sub-method records. | `ret = sub_ret` |  | `ai_StartApsSparen.c:53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartApsSparen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `sub_ret` | input | int | 0 |  | Return value of ai_SelectBestMethod(0x1a, entity, 0, ...). |
| `costs_type0` | input | bool | 0 |  | The chosen method has an effect or other_effect entry of type 0 with a negative value. |
| `ret` | output | int | 0 |  | Return value of ai_StartApsSparen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartApsSparen` | C source | RELOC | GOLDTL `0x00499cc0` | [`ai_StartApsSparen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartApsSparen.c) |

## Notes

- With busy == 0 the callback never returns 0. The run callback of 0x1a is cm_RunApsSparen, outside this slice.
