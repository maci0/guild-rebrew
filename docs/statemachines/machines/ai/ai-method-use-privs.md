# AI method 0x2d Use Privs

Generated from [`data/ai/ai-method-use-privs.json`](../../data/ai/ai-method-use-privs.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x2d: use an office privilege (Privileg). The pick callback asks ai_SelectPrivTarget for a privilege and target. The run callback forwards to ai_DispatchPrivilege.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-use-privs)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 8 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x2d Use Privs](../../svg/ai/ai-method-use-privs.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Select privilege and target" as s3
    state "Selected (returns 0x2d)" as s4
    state "ai_DispatchPrivilege" as s5
    state "Executed" as s6
    state "Run failed (returns 0)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s4 --> s2: start
    s6 --> s2: start
    s7 --> s2: start
    s4 --> s5: run
    s2 --> s1: [action_kind != 0 || busy != 0]
    s2 --> s3
    s3 --> s1: [!target_ok]
    s3 --> s4
    s5 --> s6: [dispatch_ok]
    s5 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Select privilege and target |  | choice | Request starts as {type 0, privilege 0, check kind 0}. | [Privilege target selection](ai-select-priv-target.md) |
| Selected (returns 0x2d) | `0x2d` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| ai_DispatchPrivilege |  | choice | The stored privilege request is handed to the privilege dispatcher, which performs the privilege against the chosen target. |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUsePrivs.c:25` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUsePrivs.c:25` |
| 2 | Selected (returns 0x2d) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUsePrivs.c:25` |
| 3 | Executed | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUsePrivs.c:25` |
| 4 | Run failed (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUsePrivs.c:25` |
| 5 | Selected (returns 0x2d) | run |  | ai_DispatchPrivilege | The decision loop executes the stored method for the entity. |  |  | `ai_RunUsePrivs.c:5` |
| 6 | Top-level call? | automatic | `action_kind != 0 \|\| busy != 0` | Rejected (returns 0) | Only the top-level decision loop may start this method. A nested request from another method is refused. | returns `0` |  | `ai_StartUsePrivs.c:30` |
| 7 | Top-level call? | automatic |  | Select privilege and target | The call is top-level, so the actor looks for a privilege it holds and a target for it. |  |  | `ai_StartUsePrivs.c:36` |
| 8 | Select privilege and target | automatic | `!target_ok` | Rejected (returns 0) | The actor holds no usable privilege or no target fits, so the method is dropped. | returns `0` | `ai_SelectPrivTarget` | `ai_StartUsePrivs.c:40` |
| 9 | Select privilege and target | automatic |  | Selected (returns 0x2d) | Both 0x18 byte records are copied to the outputs. | `ret = 0x2d`<br>returns `0x2d` | `ai_SelectPrivTarget` | `ai_StartUsePrivs.c:44` |
| 10 | ai_DispatchPrivilege | automatic | `dispatch_ok` | Executed | The privilege was carried out. The method counts as executed. | `run_ret = 0x2d`<br>returns `0x2d` | `ai_DispatchPrivilege` | `ai_RunUsePrivs.c:7` |
| 11 | ai_DispatchPrivilege | automatic |  | Run failed (returns 0) | The dispatcher refused the stored request, so nothing happens. | returns `0` | `ai_DispatchPrivilege` | `ai_RunUsePrivs.c:7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUsePrivs() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunUsePrivs() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action_kind` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `target_ok` | input | bool | 1 |  | ai_SelectPrivTarget returns nonzero. |
| `dispatch_ok` | input | bool | 1 |  | ai_DispatchPrivilege returns nonzero. |
| `ret` | output | int | 0 |  | Return value of ai_StartUsePrivs. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunUsePrivs. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUsePrivs` | C source | RELOC | GOLDTL `0x0049d180` | [`ai_StartUsePrivs.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUsePrivs.c) |
| `ai_RunUsePrivs` | C source | RELOC | GOLDTL `0x0049d200` | [`ai_RunUsePrivs.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUsePrivs.c) |
| `ai_SelectPrivTarget` | C source | RELOC | GOLDTL `0x004aa240` | [`ai_SelectPrivTarget.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SelectPrivTarget.c) |

## Sub-machines

- [Privilege target selection](ai-select-priv-target.md): Chooses one of three office privileges for the computer player and routes it to the handler that picks the target. Called by the pick callback of method 0x2d.

## Notes

- ai_RunUsePrivs has a native body in GOLD, GOLDTL and GOLDDETL; the C file carries only the GOLDDETL address annotation.
