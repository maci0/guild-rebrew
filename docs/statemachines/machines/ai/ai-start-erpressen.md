# AI method 0x2c Erpressen (pick)

Generated from [`data/ai/ai-start-erpressen.json`](../../data/ai/ai-start-erpressen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x2c: blackmail someone (Erpressen). It presets privilege id 4 in the request and lets ai_SelectPrivTarget validate it and choose the target.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-erpressen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x2c Erpressen (pick)](../../svg/ai/ai-start-erpressen.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "k == 0?" as s2
    state "ai_SelectPrivTarget" as s3
    state "Selected (returns 0x2c)" as s4
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s4 --> s2: start
    s2 --> s1: [k != 0]
    s2 --> s3
    s3 --> s4: [target_ok]
    s3 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| k == 0? |  | choice | Entry test: a nonzero request code is refused. The parent method id is not tested here; it is forwarded to ai_SelectPrivTarget, which ignores it. |  |
| ai_SelectPrivTarget |  | choice | The privilege selector checks that the actor holds this privilege and chooses the victim. |  |
| Selected (returns 0x2c) | `0x2c` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | k == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartErpressen.c:20` |
| 1 | Rejected (returns 0) | start |  | k == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartErpressen.c:20` |
| 2 | Selected (returns 0x2c) | start |  | k == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartErpressen.c:20` |
| 3 | k == 0? | automatic | `k != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartErpressen.c:37` |
| 4 | k == 0? | automatic |  | ai_SelectPrivTarget | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartErpressen.c:28` |
| 5 | ai_SelectPrivTarget | automatic | `target_ok` | Selected (returns 0x2c) | The actor holds the privilege and a victim was found. | `ret = 0x2c`<br>returns `0x2c` | `ai_SelectPrivTarget` | `ai_StartErpressen.c:34` |
| 6 | ai_SelectPrivTarget | automatic |  | Rejected (returns 0) | The actor lacks the privilege or no victim fits. | returns `0` |  | `ai_StartErpressen.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartErpressen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `k` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `target_ok` | input | bool | 1 |  | ai_SelectPrivTarget with request {type 0x10, id 4} returns nonzero. |
| `ret` | output | int | 0 |  | Return value of ai_StartErpressen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartErpressen` | C source | RELOC | GOLDTL `0x0049d0d0` | [`ai_StartErpressen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartErpressen.c) |

## Notes

- ai_StartErpressen has addresses in GOLD, GOLDTL and GOLDDETL; the C file annotates GOLDTL and GOLDDETL.
