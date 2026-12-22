# AI method 0x1e UseObject (Bildung) (pick)

Generated from [`data/ai/ai-start-education-object.json`](../../data/ai/ai-start-education-object.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x1e: use an education object (Bildung). Four object ids (0x168, 0x16c, 0x297, 0x2b7) are checked against the inventory; an owned one is selected for use, otherwise a missing one is requested through a buy sub-method.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-education-object)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x1e UseObject (Bildung) (pick)](../../svg/ai/ai-start-education-object.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "busy == 0?" as s2
    state "Inventory usable?" as s3
    state "Owns an education object?" as s4
    state "Delegate∶ buy a missing object" as s5
    state "Selected (returns 0x1e or sub-method id)" as s6
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s6 --> s2: start
    s2 --> s1: [busy != 0]
    s2 --> s3
    s3 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s3 --> s4
    s4 --> s6: [cnt_free != 0]
    s4 --> s5: [cnt_total ＜ 6]
    s4 --> s1
    s5 --> s6: [sub_ret != 0]
    s5 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| busy == 0? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Inventory usable? |  | choice | The inventory has six slots. The method is pointless when it is full without one of these objects, or when every one of them is blocked. |  |
| Owns an education object? |  | choice | An owned education object is used. Otherwise the actor tries to buy one when a slot is free. |  |
| Delegate: buy a missing object |  | choice | m1 = {type 2, id of a random slot with availability 0, 1, f 0.05}, m2 = {type 7, entity id, 1}, request code 2. |  |
| Selected (returns 0x1e or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartEducationObject.c:106` |
| 1 | Rejected (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartEducationObject.c:106` |
| 2 | Selected (returns 0x1e or sub-method id) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartEducationObject.c:106` |
| 3 | busy == 0? | automatic | `busy != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartEducationObject.c:117` |
| 4 | busy == 0? | automatic |  | Inventory usable? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartEducationObject.c:117` |
| 5 | Inventory usable? | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == 4` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartEducationObject.c:124` |
| 6 | Inventory usable? | automatic |  | Owns an education object? | This test is passed and the evaluation moves on to the next question. |  | `gm_CheckEntityObjectSlots` | `ai_StartEducationObject.c:125` |
| 7 | Owns an education object? | automatic | `cnt_free != 0` | Selected (returns 0x1e or sub-method id) | The character will use an object it owns for its education (Bildung). out1 = {type 1, object entity id of a random owned slot, 1}, out2 = {type 0, -1, -1, d 0x1e}. | `ret = 0x1e`<br>returns `0x1e` | `gm_RandomMod` | `ai_StartEducationObject.c:127` |
| 8 | Owns an education object? | automatic | `cnt_total < 6` | Delegate: buy a missing object | The actor owns none and has a free slot, so it plans to buy one. |  | `gm_RandomMod` | `ai_StartEducationObject.c:144` |
| 9 | Owns an education object? | automatic |  | Rejected (returns 0) | No free slot for a purchase. | returns `0` |  | `ai_StartEducationObject.c:164` |
| 10 | Delegate: buy a missing object | automatic | `sub_ret != 0` | Selected (returns 0x1e or sub-method id) | Another method can provide the prerequisite. That method and its request records are returned in place of this one. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartEducationObject.c:155` |
| 11 | Delegate: buy a missing object | automatic |  | Rejected (returns 0) | No method can obtain the missing object right now, so the plan is dropped for this turn. | returns `0` | `ai_SelectBestMethod` | `ai_StartEducationObject.c:160` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartEducationObject() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 |  | First argument (parent method id). 0 is replaced by 0x1e. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total from gm_CheckEntityObjectSlots. |
| `cnt_blocked` | input | int | 0 | 0..4 | Counts.blocked over the 4 slots. |
| `cnt_free` | input | int | 1 |  | Counts.free: owned usable objects. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod(kind, entity, 2, ...). |
| `ret` | output | int | 0 |  | Return value of ai_StartEducationObject. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartEducationObject` | C source | RELOC | GOLDTL `0x0049a880` | [`ai_StartEducationObject.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartEducationObject.c) |

## Notes

- ai_StartEducationObject.c also holds ai_RunUseObjectAps (GOLDTL 0x0049a7b0), modelled in ai-method-use-object-aps.
- GOLD has one function at 0x0049ae40 (505 bytes) for this file; GOLDTL and GOLDDETL have both.
