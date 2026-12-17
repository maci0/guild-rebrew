# AI method 0x1f UseObject (Unversehrtheit)

Generated from [`data/ai/ai-method-use-object-unversehrtheit.json`](../../data/ai/ai-method-use-object-unversehrtheit.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x1f: use a health object (Unversehrtheit, physical integrity). The pick callback chooses object 0x17e or 0x175, then either delegates to a buy sub-method or selects the owned object. The run callback uses the object and records the effect value.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-use-object-unversehrtheit)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 12 | 26 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x1f UseObject (Unversehrtheit)](../../svg/ai/ai-method-use-object-unversehrtheit.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "busy == 0?" as s2
    state "Pick object id" as s3
    state "Inventory slot check" as s4
    state "Delegate∶ buy the object" as s5
    state "Delegate∶ use the owned object" as s6
    state "Selected (returns sub-method id)" as s7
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
    s3 --> s4: [x2c != 0]
    s3 --> s4: [rnd3 == 0]
    s3 --> s1
    s4 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s4 --> s5: [cnt_total ＜ 6 && cnt_free == 0]
    s4 --> s6: [cnt_free != 0]
    s4 --> s1
    s5 --> s7: [sub_ret != 0]
    s5 --> s1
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
| busy == 0? |  | choice | Entry test: only request code 0 is served. A nonzero parent method id is accepted and replaces 0x1f as the method passed to sub-methods. |  |
| Pick object id |  | choice | The actor decides which health object to go for. An actor with a nonzero value at +0x2c wants object 0x17e; others try object 0x175 one time in three. |  |
| Inventory slot check |  | choice | The inventory is checked for the chosen object: how many of the six slots are used, whether the object is blocked and whether a usable copy is owned. |  |
| Delegate: buy the object |  | choice | Request a={type 2, object id, count 1, f 0.05}, b={type 7, entity id, 1} with request code 2. |  |
| Delegate: use the owned object |  | choice | Request b={type 1, object entity id, 1}, a={type 0, -1, -1, d 0x1f} with request code 4. |  |
| Selected (returns sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| Item and definition present? |  | choice | The run step looks for the chosen object in the actor's inventory and for its special object definition. |  |
| gm_UseSpecialObject |  | choice | The actor uses the object through the shared special object routine, which returns 1 on success and sets the request result-text flag (for object 0x175 only on a roll of at least 0.66). |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectUnversehrtheit.c:36` |
| 1 | Rejected (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectUnversehrtheit.c:36` |
| 2 | Selected (returns sub-method id) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectUnversehrtheit.c:36` |
| 3 | Executed | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectUnversehrtheit.c:36` |
| 4 | Run failed (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseObjectUnversehrtheit.c:36` |
| 5 | Selected (returns sub-method id) | run |  | Item and definition present? | The decision loop executes the stored method for the entity. |  |  | `ai_RunUseObjectUnversehrtheit.c:20` |
| 6 | busy == 0? | automatic | `busy != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartUseObjectUnversehrtheit.c:47` |
| 7 | busy == 0? | automatic |  | Pick object id | The call comes from the top-level decision loop, so the actor goes on to choose an object. |  |  | `ai_StartUseObjectUnversehrtheit.c:47` |
| 8 | Pick object id | automatic | `x2c != 0` | Inventory slot check | The actor's field +0x2c is set (its meaning is not established), which makes object 0x17e the one to use. | `object_id = 0x17e` |  | `ai_StartUseObjectUnversehrtheit.c:50` |
| 9 | Pick object id | automatic | `rnd3 == 0` | Inventory slot check | A one in three roll lets an actor without that field go for object 0x175. | `object_id = 0x175` | `gm_RandomMod` | `ai_StartUseObjectUnversehrtheit.c:53` |
| 10 | Pick object id | automatic |  | Rejected (returns 0) | The roll failed, so the actor does not think about health objects this turn. | returns `0` |  | `ai_StartUseObjectUnversehrtheit.c:56` |
| 11 | Inventory slot check | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == 1` | Rejected (returns 0) | Inventory full without the object, or the object is blocked. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectUnversehrtheit.c:59` |
| 12 | Inventory slot check | automatic | `cnt_total < 6 && cnt_free == 0` | Delegate: buy the object | The actor does not own the object but has a free slot, so it plans to buy one. |  | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectUnversehrtheit.c:60` |
| 13 | Inventory slot check | automatic | `cnt_free != 0` | Delegate: use the owned object | The actor owns a usable copy, so it plans to use it. |  | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectUnversehrtheit.c:75` |
| 14 | Inventory slot check | automatic |  | Rejected (returns 0) | No free slot and nothing usable: the method is dropped. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectUnversehrtheit.c:92` |
| 15 | Delegate: buy the object | automatic | `sub_ret != 0` | Selected (returns sub-method id) | out1 = a, out2 = b. The returned sub-method runs instead of 0x1f. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseObjectUnversehrtheit.c:68` |
| 16 | Delegate: buy the object | automatic |  | Rejected (returns 0) | No method can obtain the missing object right now, so the plan is dropped for this turn. | returns `0` | `ai_SelectBestMethod` | `ai_StartUseObjectUnversehrtheit.c:73` |
| 17 | Delegate: use the owned object | automatic | `sub_ret != 0` | Selected (returns sub-method id) | The character will use the health object it owns, through the method that answered the request. The order records are out1 = b and out2 = a. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseObjectUnversehrtheit.c:83` |
| 18 | Delegate: use the owned object | automatic |  | Rejected (returns 0) | No method takes the use request, so the plan is dropped for this turn. | returns `0` | `ai_SelectBestMethod` | `ai_StartUseObjectUnversehrtheit.c:88` |
| 19 | Item and definition present? | automatic | `!item_found` | Run failed (returns 0) | The object is no longer in the actor's inventory, so nothing is used. | returns `0` | `gm_QueryEntities` | `ai_RunUseObjectUnversehrtheit.c:28` |
| 20 | Item and definition present? | automatic | `!def_found` | Run failed (returns 0) | The object has no special object definition, so nothing is used. | returns `0` | `gm_QueryEntities` `gm_LookupSpecialObject` | `ai_RunUseObjectUnversehrtheit.c:31` |
| 21 | Item and definition present? | automatic |  | gm_UseSpecialObject | Object and definition are present, so the actor uses the object. |  | `gm_QueryEntities` `gm_LookupSpecialObject` | `ai_RunUseObjectUnversehrtheit.c:31` |
| 22 | gm_UseSpecialObject | automatic | `!use_ok` | Run failed (returns 0) | The object could not be used, so the action fails. | returns `0` | `gm_UseSpecialObject` | `ai_RunUseObjectUnversehrtheit.c:37` |
| 23 | gm_UseSpecialObject | automatic | `effect_direction == 1` | Executed | The use succeeded with the result-text flag set (object 0x17e always, object 0x175 on a roll of at least 0.66), so the full effect value is recorded for the desire update. | `run_ret = 0x1f`<br>`effect_sign = 1`<br>returns `0x1f` | `gm_UseSpecialObject` | `ai_RunUseObjectUnversehrtheit.c:38` |
| 24 | gm_UseSpecialObject | automatic | `effect_direction == -1` | Executed | Branch for a flag value of -1. No known writer sets -1, so the recovered handlers do not reach it; it would record the negated effect value. | `run_ret = 0x1f`<br>`effect_sign = -1`<br>returns `0x1f` | `gm_UseSpecialObject` | `ai_RunUseObjectUnversehrtheit.c:42` |
| 25 | gm_UseSpecialObject | automatic |  | Executed | Object 0x175 was used but its roll stayed below 0.66, so the flag is 0 and g_1009780 is left unchanged. The action still counts as executed. | `run_ret = 0x1f`<br>`effect_sign = 0`<br>returns `0x1f` | `gm_UseSpecialObject` | `ai_RunUseObjectUnversehrtheit.c:45` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseObjectUnversehrtheit() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunUseObjectUnversehrtheit() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 |  | Parent method id passed by the caller. 0 at top level and then replaced by 0x1f. |
| `busy` | input | int | 0 |  | Third argument: request code of a parent method. Nonzero rejects. |
| `x2c` | input | int | 0 |  | entity+0x2c. Nonzero selects object 0x17e. |
| `rnd3` | input | int | 0 | 0..2 | gm_RandomMod(3), only read when entity+0x2c is 0. |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total from gm_CheckEntityObjectSlots. |
| `cnt_blocked` | input | int | 0 |  | Counts.blocked from gm_CheckEntityObjectSlots. |
| `cnt_free` | input | int | 0 |  | Counts.free from gm_CheckEntityObjectSlots: the object is owned and usable. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod (method id of the chosen sub-method, 0 for none). |
| `item_found` | input | bool | 1 |  | gm_QueryEntities finds the item named in args[1] in the entity inventory. |
| `def_found` | input | bool | 1 |  | gm_LookupSpecialObject returns a definition. |
| `use_ok` | input | bool | 1 |  | gm_UseSpecialObject returns 1. |
| `effect_direction` | input | int | 1 | -1..1 | Request field +0xc (preset to 0) after gm_UseSpecialObject. It is a show-result-text flag: gm_UseSpecialObject sets it to 1, but for object 0x175 to 0 when its gm_RandomFloat01 roll is below 0.66. No known effect handler writes -1. |
| `object_id` | internal | int | 0 | 373 = 0x175, 382 = 0x17e | Chosen special object id. |
| `effect_sign` | output | int | 0 |  | Sign of the value stored in g_1009780 (g_1009760 * objDef[3]). 0 means the global is left unchanged. -1 has no known writer of the flag that selects it. |
| `ret` | output | int | 0 |  | Return value of ai_StartUseObjectUnversehrtheit. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunUseObjectUnversehrtheit. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseObjectUnversehrtheit` | C source | RELOC | GOLDTL `0x0049ab50` | [`ai_StartUseObjectUnversehrtheit.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseObjectUnversehrtheit.c) |
| `ai_RunUseObjectUnversehrtheit` | C source | RELOC | GOLDTL `0x0049ace0` | [`ai_RunUseObjectUnversehrtheit.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUseObjectUnversehrtheit.c) |

## Notes

- The run callback only executes when the stored method id is 0x1f, which this pick callback never returns itself: it returns the id of the sub-method chosen by ai_SelectBestMethod. Method 0x1f reaches saved_method only when a nested pick callback returns 0x1f for the request built at ai_StartUseObjectUnversehrtheit.c:83.
