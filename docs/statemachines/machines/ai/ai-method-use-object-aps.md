# AI method 0x1d UseObject (APS)

Generated from [`data/ai/ai-method-use-object-aps.json`](../../data/ai/ai-method-use-object-aps.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x1d: use an object that gives action points (APS). The pick callback checks objects 0x173 and 0x15b, buys a missing one through a sub-method, or selects an owned one. The run callback uses the object and stores g_1009638 * def.f_c in g_1009658 when the result-text flag is 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-use-object-aps)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 12 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x1d UseObject (APS)](../../svg/ai/ai-method-use-object-aps.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "busy == 0?" as s2
    state "Inventory usable?" as s3
    state "Owns an APS object?" as s4
    state "Delegate∶ buy a missing object" as s5
    state "Which owned object?" as s6
    state "Selected (returns 0x1d or sub-method id)" as s7
    state "Item and definition present?" as s8
    state "gm_UseSpecialObject" as s9
    state "Executed" as s10
    state "Run failed (returns 0)" as s11
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s10 --> s2: start
    s11 --> s2: start
    s7 --> s8: run
    s2 --> s1: [busy != 0]
    s2 --> s3
    s3 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s3 --> s4
    s4 --> s5: [cnt_total ＜ 6 && cnt_free == 0]
    s4 --> s6: [cnt_free != 0]
    s4 --> s1
    s5 --> s7: [sub_ret != 0]
    s5 --> s1
    s6 --> s7: [slot_idx != 0]
    s6 --> s7: [sub_ret != 0]
    s6 --> s1
    s8 --> s11: [!item_found]
    s8 --> s11: [!def_found]
    s8 --> s9
    s9 --> s11: [!use_ok]
    s9 --> s10: [effect_direction == 1]
    s9 --> s10: [effect_direction == -1]
    s9 --> s10
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| busy == 0? |  | choice | Entry test: only a request with request code 0 is served. A nonzero parent method id is accepted and replaces 0x1d as the method passed to sub-methods. |  |
| Inventory usable? |  | choice | The inventory has six slots. The method is pointless when it is full without one of these objects, or when every one of them is blocked. |  |
| Owns an APS object? |  | choice | An owned action point object is used. Otherwise the actor tries to buy one when a slot is free. |  |
| Delegate: buy a missing object |  | choice | a = {type 2, object id, 1, f 0.05}, b = {type 7, entity id, 1}, request code 2. |  |
| Which owned object? |  | choice | b = {type 1, object entity id, 1}, a = {type 0, -1, -1, d 0x1d}. |  |
| Selected (returns 0x1d or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| Item and definition present? |  | choice | The run step looks for the chosen object in the actor's inventory and for its special object definition. |  |
| gm_UseSpecialObject |  | choice | The actor uses the object through the shared special object routine, which returns 1 on success and sets the request result-text flag. |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectAps.c:37` |
| 1 | Rejected (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectAps.c:37` |
| 2 | Selected (returns 0x1d or sub-method id) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectAps.c:37` |
| 3 | Executed | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectAps.c:37` |
| 4 | Run failed (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectAps.c:37` |
| 5 | Selected (returns 0x1d or sub-method id) | run |  | Item and definition present? | The decision loop executes the stored method for the entity. |  |  | `ai_StartEducationObject.c:58` |
| 6 | busy == 0? | automatic | `busy != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartUseObjectAps.c:50` |
| 7 | busy == 0? | automatic |  | Inventory usable? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartUseObjectAps.c:50` |
| 8 | Inventory usable? | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == 2` | Rejected (returns 0) | The inventory is full without one of the two objects, or both are blocked, so the method is refused. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectAps.c:55` |
| 9 | Inventory usable? | automatic |  | Owns an APS object? | This test is passed and the evaluation moves on to the next question. |  | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectAps.c:56` |
| 10 | Owns an APS object? | automatic | `cnt_total < 6 && cnt_free == 0` | Delegate: buy a missing object | The actor owns none and has a free slot, so it plans to buy one. |  | `gm_RandomMod` | `ai_StartUseObjectAps.c:57` |
| 11 | Owns an APS object? | automatic | `cnt_free != 0` | Which owned object? | The actor owns a usable object and picks one at random. |  | `gm_RandomMod` | `ai_StartUseObjectAps.c:76` |
| 12 | Owns an APS object? | automatic |  | Rejected (returns 0) | Neither a usable object nor a free slot. | returns `0` |  | `ai_StartUseObjectAps.c:101` |
| 13 | Delegate: buy a missing object | automatic | `sub_ret != 0` | Selected (returns 0x1d or sub-method id) | Another method can provide the prerequisite. That method and its request records are returned in place of this one. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseObjectAps.c:68` |
| 14 | Delegate: buy a missing object | automatic |  | Rejected (returns 0) | No method can obtain the missing object right now, so the plan is dropped for this turn. | returns `0` | `ai_SelectBestMethod` | `ai_StartUseObjectAps.c:73` |
| 15 | Which owned object? | automatic | `slot_idx != 0` | Selected (returns 0x1d or sub-method id) | Object 0x15b is used directly. | `ret = 0x1d`<br>returns `0x1d` |  | `ai_StartUseObjectAps.c:97` |
| 16 | Which owned object? | automatic | `sub_ret != 0` | Selected (returns 0x1d or sub-method id) | Object 0x173 goes through a sub-method with request code 4. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseObjectAps.c:88` |
| 17 | Which owned object? | automatic |  | Rejected (returns 0) | No method takes the use request for object 0x173. | returns `0` | `ai_SelectBestMethod` | `ai_StartUseObjectAps.c:93` |
| 18 | Item and definition present? | automatic | `!item_found` | Run failed (returns 0) | The object is no longer in the actor's inventory, so nothing is used. | returns `0` | `gm_QueryEntities` | `ai_StartEducationObject.c:76` |
| 19 | Item and definition present? | automatic | `!def_found` | Run failed (returns 0) | The object has no special object definition, so nothing is used. | returns `0` | `gm_QueryEntities` `gm_LookupSpecialObject` | `ai_StartEducationObject.c:79` |
| 20 | Item and definition present? | automatic |  | gm_UseSpecialObject | Object and definition are present, so the actor uses the object. |  | `gm_QueryEntities` `gm_LookupSpecialObject` | `ai_StartEducationObject.c:80` |
| 21 | gm_UseSpecialObject | automatic | `!use_ok` | Run failed (returns 0) | The object could not be used, so the action fails. | returns `0` | `gm_UseSpecialObject` | `ai_StartEducationObject.c:85` |
| 22 | gm_UseSpecialObject | automatic | `effect_direction == 1` | Executed | The use succeeded with the result-text flag set (always for 0x173 and 0x15b), so g_1009658 gets g_1009638 times the object value for the desire update. | `run_ret = 0x1d`<br>`effect_scale_x2 = 2`<br>returns `0x1d` | `gm_UseSpecialObject` | `ai_StartEducationObject.c:86` |
| 23 | gm_UseSpecialObject | automatic | `effect_direction == -1` | Executed | Branch for a flag value of -1. No known writer sets -1, so this path is not reached by the recovered handlers; it would store a negative half value. | `run_ret = 0x1d`<br>`effect_scale_x2 = -1`<br>returns `0x1d` | `gm_UseSpecialObject` | `ai_StartEducationObject.c:90` |
| 24 | gm_UseSpecialObject | automatic |  | Executed | The use succeeded with the result-text flag clear, so g_1009658 is left unchanged. The action still counts as executed. | `run_ret = 0x1d`<br>`effect_scale_x2 = 0`<br>returns `0x1d` | `gm_UseSpecialObject` | `ai_StartEducationObject.c:94` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseObjectAps() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunUseObjectAps() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 |  | First argument (parent method id). 0 is replaced by 0x1d. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total from gm_CheckEntityObjectSlots. |
| `cnt_blocked` | input | int | 0 | 0..2 | Counts.blocked over the 2 slots. |
| `cnt_free` | input | int | 1 |  | Counts.free: owned usable objects. |
| `slot_idx` | input | int | 1 | 0..1 | Index of the owned slot reached from the random start: 0 = object 0x173, 1 = object 0x15b. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod. |
| `item_found` | input | bool | 1 |  | Run: gm_QueryEntities finds the item named in arg[1]. |
| `def_found` | input | bool | 1 |  | Run: gm_LookupSpecialObject returns a definition. |
| `use_ok` | input | bool | 1 |  | Run: gm_UseSpecialObject returns 1. |
| `effect_direction` | input | int | 1 | -1..1 | Run: request field +0xc (preset to 0) after gm_UseSpecialObject. gm_UseSpecialObject sets it to 1, or to 0 only for object 0x175 on a failed 0.66 roll; it is a show-result-text flag, not a success or backfire direction. No known effect handler writes -1, so for the APS objects 0x173 and 0x15b it is 1 whenever the use returns 1. |
| `effect_scale_x2` | output | int | 0 |  | Twice the factor applied to g_1009638 * def.f_c stored in g_1009658: 2 for +1.0, -1 for -0.5, 0 when unchanged. |
| `ret` | output | int | 0 |  | Return value of ai_StartUseObjectAps. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunUseObjectAps. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseObjectAps` | C source | RELOC | GOLDTL `0x0049a590` | [`ai_StartUseObjectAps.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseObjectAps.c) |
| `ai_RunUseObjectAps` | C source | RELOC | GOLDTL `0x0049a7b0` | [`ai_StartEducationObject.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartEducationObject.c) |

## Notes

- ai_StartUseObjectAps: GOLD 0x0049ab50, GOLDDE 0x0049ab60, GOLDTL 0x0049a590 and GOLDDETL 0x00488fd0. ai_RunUseObjectAps: GOLD 0x0049ad70, GOLDDE 0x0049ad80, GOLDTL 0x0049a7b0 and GOLDDETL 0x004891f0. ai_RunUseObjectAps lives in ai_StartEducationObject.c.
- The negative scale is read from 0x6628cc in GOLDTL and is flt_0_5 in GOLDDETL (ai_StartEducationObject.c:60..66).
