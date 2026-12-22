# AI dummy methods 2, 3 and 8 (pick)

Generated from [`data/ai/ai-start-dummy-methods.json`](../../data/ai/ai-start-dummy-methods.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callbacks of the placeholder methods DummyBeruf (2), DummyVergnuegen (3) and DummyFortpflanzung (8). Each returns its own method id for a top-level call with request code 0 and 0 otherwise.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-dummy-methods)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![AI dummy methods 2, 3 and 8 (pick)](../../svg/ai/ai-start-dummy-methods.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Selected (returns own id)" as s3
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s3 --> s2: start
    s2 --> s1: [action != 0 || busy != 0]
    s2 --> s3: [method == 2]
    s2 --> s3: [method == 3]
    s2 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Selected (returns own id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDummyBeruf.c:5` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDummyBeruf.c:5` |
| 2 | Selected (returns own id) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDummyBeruf.c:5` |
| 3 | Top-level call? | automatic | `action != 0 \|\| busy != 0` | Rejected (returns 0) | A nested call (nonzero parent method id or request code) is refused, so the placeholder is only offered to the top-level loop. Same test at ai_StartDummyVergnuegen.c:7 and ai_StartDummyFortpflanzung.c:7. | returns `0` |  | `ai_StartDummyBeruf.c:8` |
| 4 | Top-level call? | automatic | `method == 2` | Selected (returns own id) | DummyBeruf offers itself. Its drive keeps the actor busy with its profession. | `ret = 2`<br>returns `2` |  | `ai_StartDummyBeruf.c:10` |
| 5 | Top-level call? | automatic | `method == 3` | Selected (returns own id) | DummyVergnuegen offers itself. Its drive is amusement. | `ret = 3`<br>returns `3` |  | `ai_StartDummyVergnuegen.c:10` |
| 6 | Top-level call? | automatic |  | Selected (returns own id) | DummyFortpflanzung offers itself. Its drive is having children. | `ret = 8`<br>returns `8` |  | `ai_StartDummyFortpflanzung.c:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartDummy<name>() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `method` | input | int | 2 | 2 = DummyBeruf, 3 = DummyVergnuegen, 8 = DummyFortpflanzung | Which callback is called. |
| `action` | input | int | 0 |  | First argument (parent method id). |
| `busy` | input | int | 0 |  | Third argument (request code). |
| `ret` | output | int | 0 |  | Return value of ai_StartDummy<name>. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartDummyBeruf` | C source | EXACT | GOLDTL `0x00495a20` | [`ai_StartDummyBeruf.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartDummyBeruf.c) |
| `ai_StartDummyVergnuegen` | C source | EXACT | GOLDTL `0x00495a50` | [`ai_StartDummyVergnuegen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartDummyVergnuegen.c) |
| `ai_StartDummyFortpflanzung` | C source | EXACT | GOLDTL `0x004959c0` | [`ai_StartDummyFortpflanzung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartDummyFortpflanzung.c) |
