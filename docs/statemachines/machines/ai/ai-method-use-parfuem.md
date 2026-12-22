# AI method 0x23 Use Parfuem

Generated from [`data/ai/ai-method-use-parfuem.json`](../../data/ai/ai-method-use-parfuem.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x23: use a perfume (Parfuem). The pick callback only accepts a nested request of type 1 with request code 3. The run callback uses the item and stores four scaled effect values in g_10099d0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-use-parfuem)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 8 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x23 Use Parfuem](../../svg/ai/ai-method-use-parfuem.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Request is type 1 with code 3?" as s2
    state "Selected (returns 0x23)" as s3
    state "Item and definition present?" as s4
    state "gm_UseSpecialObject" as s5
    state "Executed" as s6
    state "Run failed (returns 0)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s3 --> s2: start
    s6 --> s2: start
    s7 --> s2: start
    s3 --> s4: run
    s2 --> s3: [req_type == 1 && req_code == 3]
    s2 --> s1
    s4 --> s7: [!item_found]
    s4 --> s7: [!def_found]
    s4 --> s5
    s5 --> s7: [!use_ok]
    s5 --> s6: [effect_direction == 1]
    s5 --> s6: [effect_direction == -1]
    s5 --> s6
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Request is type 1 with code 3? |  | choice | The perfume method never starts on its own. It only answers another method that asks for an owned object to be used (record type 1, request code 3). |  |
| Selected (returns 0x23) | `0x23` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| Item and definition present? |  | choice | The run step looks for the chosen object in the actor's inventory and for its special object definition. |  |
| gm_UseSpecialObject |  | choice | The character uses the requested object. callback_arg0 and callback_arg1 come from ctx[1] and ctx[2]. gm_UseSpecialObject returns 1 on success and sets the result-text flag. |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Request is type 1 with code 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseParfuem.c:5` |
| 1 | Rejected (returns 0) | start |  | Request is type 1 with code 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseParfuem.c:5` |
| 2 | Selected (returns 0x23) | start |  | Request is type 1 with code 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseParfuem.c:5` |
| 3 | Executed | start |  | Request is type 1 with code 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseParfuem.c:5` |
| 4 | Run failed (returns 0) | start |  | Request is type 1 with code 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartUseParfuem.c:5` |
| 5 | Selected (returns 0x23) | run |  | Item and definition present? | The decision loop executes the stored method for the entity. |  |  | `ai_RunUseParfuem.c:21` |
| 6 | Request is type 1 with code 3? | automatic | `req_type == 1 && req_code == 3` | Selected (returns 0x23) | Another method asked for exactly this kind of use, so the perfume method offers itself. | `ret = 35`<br>returns `35` |  | `ai_StartUseParfuem.c:8` |
| 7 | Request is type 1 with code 3? | automatic |  | Rejected (returns 0) | Any other call, including the top-level decision loop, is refused. | returns `0` |  | `ai_StartUseParfuem.c:10` |
| 8 | Item and definition present? | automatic | `!item_found` | Run failed (returns 0) | The object is no longer in the actor's inventory, so nothing is used. | returns `0` | `gm_QueryEntities` | `ai_RunUseParfuem.c:28` |
| 9 | Item and definition present? | automatic | `!def_found` | Run failed (returns 0) | The object has no special object definition, so nothing is used. | returns `0` | `gm_QueryEntities` `gm_LookupSpecialObject` | `ai_RunUseParfuem.c:32` |
| 10 | Item and definition present? | automatic |  | gm_UseSpecialObject | Object and definition are present, so the actor uses the object. |  | `gm_QueryEntities` `gm_LookupSpecialObject` | `ai_RunUseParfuem.c:33` |
| 11 | gm_UseSpecialObject | automatic | `!use_ok` | Run failed (returns 0) | The object could not be used, so the action fails. | returns `0` | `gm_UseSpecialObject` | `ai_RunUseParfuem.c:36` |
| 12 | gm_UseSpecialObject | automatic | `effect_direction == 1` | Executed | The use succeeded with the result-text flag set, which holds for every object the code 3 requests name (0x170, 0x171, 0x16f, 0x15c), so the four effect values are recorded for the desire update. | `run_ret = 0x23`<br>`effect_scale_x2 = 2`<br>returns `0x23` | `gm_UseSpecialObject` | `ai_RunUseParfuem.c:37` |
| 13 | gm_UseSpecialObject | automatic | `effect_direction == -1` | Executed | Branch for a flag value of -1. No known writer sets -1, so the recovered handlers do not reach it; it would record negated half values. | `run_ret = 0x23`<br>`effect_scale_x2 = -1`<br>returns `0x23` | `gm_UseSpecialObject` | `ai_RunUseParfuem.c:44` |
| 14 | gm_UseSpecialObject | automatic |  | Executed | The use succeeded with the result-text flag clear, which only object 0x175 can produce; the globals stay unchanged. The action still counts as executed. | `run_ret = 0x23`<br>`effect_scale_x2 = 0`<br>returns `0x23` | `gm_UseSpecialObject` | `ai_RunUseParfuem.c:50` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseParfuem() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunUseParfuem() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `item_found` | input | bool | 1 |  | gm_QueryEntities finds the item named in args[1] in the entity inventory (entity+0x178). |
| `def_found` | input | bool | 1 |  | gm_LookupSpecialObject returns a definition. |
| `use_ok` | input | bool | 1 |  | gm_UseSpecialObject returns 1. |
| `effect_direction` | input | int | 1 | -1..1 | Request field +0xc after gm_UseSpecialObject. ai_RunUseParfuem leaves it uninitialised, but gm_UseSpecialObject writes it before every path that returns 1. It is a show-result-text flag: 1, or 0 only for object 0x175 on a failed 0.66 roll. No known effect handler writes -1. |
| `effect_scale_x2` | output | int | 0 |  | Twice the factor applied to am_MethodEffectValues[ctx[4]*37 + 0,2,4,6] * def[3]: 2 for +1.0, -1 for -0.5, 0 when the globals stay unchanged. |
| `req_type` | input | int | 1 |  | First byte of the fourth argument (request record type). |
| `req_code` | input | int | 3 |  | Third argument (request code from ai_SelectBestMethod). |
| `ret` | output | int | 0 |  | Return value of ai_StartUseParfuem. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunUseParfuem. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseParfuem` | C source | EXACT | GOLDTL `0x0049bba0` | [`ai_StartUseParfuem.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseParfuem.c) |
| `ai_RunUseParfuem` | C source | RELOC | GOLDTL `0x0049bbc0` | [`ai_RunUseParfuem.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUseParfuem.c) |

## Notes

- ai_StartUseParfuem never runs at top level with success: ai_SelectEntityMethod passes request code 0.
- The pick callback accepts any type 1 request with code 3, not only perfume. The requests of this kind come from ai_StartUseDynastyObject and ai_StartUseObjectAnsehen (object 0x170) and ai_StartUseObjectSicherheit (slots 1 to 3: 0x171, 0x16f, 0x15c).
