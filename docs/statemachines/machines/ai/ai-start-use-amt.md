# AI method 0x27 UseAmt (pick)

Generated from [`data/ai/ai-start-use-amt.json`](../../data/ai/ai-start-use-amt.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x27: use the powers of an office (Amt). It lets ai_SelectPrivilegeAction choose one of the office privilege actions the actor may use and its target.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-use-amt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x27 UseAmt (pick)](../../svg/ai/ai-start-use-amt.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Choose a privilege action" as s3
    state "Selected (returns 0x27)" as s4
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s4 --> s2: start
    s2 --> s1: [a != 0 || c != 0]
    s2 --> s3
    s3 --> s1: [!action_ok]
    s3 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Only the top-level decision loop may start this method. A nested request from another method is refused. |  |
| Choose a privilege action |  | choice | The privilege selector draws an office action the actor may use right now and validates it. | [Privilege action selection](ai-select-privilege-action.md) |
| Selected (returns 0x27) | `0x27` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseAmt.c:19` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseAmt.c:19` |
| 2 | Selected (returns 0x27) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseAmt.c:19` |
| 3 | Top-level call? | automatic | `a != 0 \|\| c != 0` | Rejected (returns 0) | The callback was reached as a nested request (nonzero parent method or request code), so the method is refused. | returns `0` |  | `ai_StartUseAmt.c:24-29` |
| 4 | Top-level call? | automatic |  | Choose a privilege action | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartUseAmt.c:30` |
| 5 | Choose a privilege action | automatic | `!action_ok` | Rejected (returns 0) | The actor holds no office action it can use now. | returns `0` | `ai_SelectPrivilegeAction` | `ai_StartUseAmt.c:34` |
| 6 | Choose a privilege action | automatic |  | Selected (returns 0x27) | An office action and its target are stored for the run callback. | `ret = 0x27`<br>returns `0x27` | `ai_SelectPrivilegeAction` | `ai_StartUseAmt.c:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseAmt() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `a` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `c` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `action_ok` | input | bool | 1 |  | ai_SelectPrivilegeAction returns nonzero. |
| `ret` | output | int | 0 |  | Return value of ai_StartUseAmt. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseAmt` | C source | RELOC | GOLDTL `0x0049c760` | [`ai_StartUseAmt.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseAmt.c) |
