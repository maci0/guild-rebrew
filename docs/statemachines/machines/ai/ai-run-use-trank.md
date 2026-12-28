# AI method 0x24 Use Trank (run)

Generated from [`data/ai/ai-run-use-trank.json`](../../data/ai/ai-run-use-trank.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Run callback of computer player method 0x24. It finds the item in the inventory, uses it through gm_UseSpecialObject and stores four scaled effect values in g_1009a64.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-use-trank)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x24 Use Trank (run)](../../svg/ai/ai-run-use-trank.svg)

```mermaid
stateDiagram-v2
    state "Method 0x24 stored" as s0
    state "Item and definition present?" as s1
    state "gm_UseSpecialObject" as s2
    state "Executed" as s3
    state "Run failed (returns 0)" as s4
    [*] --> s0
    s0 --> s1: run
    s1 --> s4: [!item_found]
    s1 --> s4: [!def_found]
    s1 --> s2
    s2 --> s4: [!use_ok]
    s2 --> s3: [effect_direction == 1]
    s2 --> s3: [effect_direction == -1]
    s2 --> s3
    s3 --> s1: run
    s4 --> s1: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Method 0x24 stored |  | initial | The pick callback of method 0x24 is am_PssblUseTrank, outside this slice part. |  |
| Item and definition present? |  | choice | The run step looks for the chosen object in the actor's inventory and for its special object definition. |  |
| gm_UseSpecialObject |  | choice | The character uses a potion (Trank) from its inventory. callback_arg0 and callback_arg1 come from ctx[1] and ctx[2]. |  |
| Executed |  | normal | The run callback reported success, so am_ExecMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Method 0x24 stored | run |  | Item and definition present? | The decision loop executes the stored method for the entity. | `run_ret = 0` |  | `am_ExecUseTrank:1` |
| 1 | Item and definition present? | automatic | `!item_found` | Run failed (returns 0) | The object is no longer in the actor's inventory, so nothing is used. | returns `0` | `gm_ff_Objekt` | `am_ExecUseTrank:8` |
| 2 | Item and definition present? | automatic | `!def_found` | Run failed (returns 0) | The object has no special object definition, so nothing is used. | returns `0` | `gm_LookupSpecialObject` | `am_ExecUseTrank:12` |
| 3 | Item and definition present? | automatic |  | gm_UseSpecialObject | Object and definition are present, so the actor uses the object. |  |  | `am_ExecUseTrank:13` |
| 4 | gm_UseSpecialObject | automatic | `!use_ok` | Run failed (returns 0) | The object could not be used, so the action fails. | returns `0` | `gm_UseSpecialObject` | `am_ExecUseTrank:16` |
| 5 | gm_UseSpecialObject | automatic | `effect_direction == 1` | Executed | The use succeeded with field +0xc at 1 (every object except 0x175 on a failed roll), and the full effect value times the object strength is recorded for the desire update. | `run_ret = 0x24`<br>`effect_scale_x2 = 2`<br>returns `0x24` |  | `am_ExecUseTrank:17` |
| 6 | gm_UseSpecialObject | automatic | `effect_direction == -1` | Executed | Field +0xc reads -1 and minus half the effect value is recorded. No known writer produces -1, so this branch is not reached through recovered code. | `run_ret = 0x24`<br>`effect_scale_x2 = -1`<br>returns `0x24` |  | `am_ExecUseTrank:28` |
| 7 | gm_UseSpecialObject | automatic |  | Executed | Object 0x175 was used but its 0.66 roll failed (field +0xc is 0). The effect globals stay unchanged and the action still counts as executed. | `run_ret = 0x24`<br>`effect_scale_x2 = 0`<br>returns `0x24` |  | `am_ExecUseTrank:38` |
| 8 | Executed | run |  | Item and definition present? | The decision loop executes the stored method for the entity. | `run_ret = 0` |  | `am_ExecUseTrank:1` |
| 9 | Run failed (returns 0) | run |  | Item and definition present? | The decision loop executes the stored method for the entity. | `run_ret = 0` |  | `am_ExecUseTrank:1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | am_ExecUseTrank() | am_ExecMethod calls the run callback of method 0x24. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `item_found` | input | bool | 1 |  | gm_ff_Objekt finds the item named in args[1] in the entity inventory (entity+0x178). |
| `def_found` | input | bool | 1 |  | gm_LookupSpecialObject returns a definition. |
| `use_ok` | input | bool | 1 |  | gm_UseSpecialObject returns 1. |
| `effect_direction` | input | int | 1 | -1..1 | Request field +0xc after gm_UseSpecialObject. The function does not initialise it, but gm_UseSpecialObject writes it before any return of 1 (gm_UseSpecialObject:28): 1, or for object 0x175 0 when its 0.66 roll fails. It doubles as the result-text-shown flag. No recovered effect handler writes -1. |
| `effect_scale_x2` | output | int | 0 |  | Twice the factor applied to am_MethodEffectValues[ctx[4]*37 + 0,2,4,6] * def[3]: 2 for +1.0, -1 for -0.5, 0 when the globals stay unchanged. |
| `run_ret` | output | int | 0 |  | Return value of am_ExecUseTrank. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `am_ExecUseTrank` | C source | EXACT | GOLDTL `0x0049be10` | [`ai_methoden.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_methoden.c) |

## Notes

- am_ExecUseTrank: GOLD 0x0049c3d0, GOLDDE 0x0049c3e0, GOLDTL 0x0049be10 and GOLDDETL 0x0048a850. Its body equals am_ExecUseParfuem apart from the return value and the output global.
