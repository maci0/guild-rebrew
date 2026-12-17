# AI office action dispatch (ai_ExecuteAmtAction)

Generated from [`data/ai/ai-amt-action-dispatch.json`](../../data/ai/ai-amt-action-dispatch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Turns an office action order (kind 0x10, action numbers 0x12 to 0x37) into a gm_CheckPrivilege call. The switch decides which fields of the two orders are copied into the query: no argument, one target, two targets, a target and a value, or two values. Used by ai_RunUseAmt (method 0x27).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-amt-action-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI office action dispatch (ai_ExecuteAmtAction)](../../svg/ai/ai-amt-action-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No office action requested" as s0
    state "Office action carried out" as s1
    state "Refused" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: execute [o1_kind != 0x10]
    any_state --> s2: execute [challenger && variant == 4 && !challenge_found]
    any_state --> s1: execute [(k == 0x13 || k == 0x14) && !blocked]
    any_state --> s2: execute [k == 0x13 || k == 0x14]
    any_state --> s1: execute [(k == 0x1c) && !blocked]
    any_state --> s2: execute [k == 0x1c]
    any_state --> s1: execute [(k == 0x27 || k == 0x12 || k == 0x2c || k == 0x…]
    any_state --> s2: execute [k == 0x27 || k == 0x12 || k == 0x2c || k == 0x3…]
    any_state --> s1: execute [(k == 0x25 || k == 0x28 || k == 0x2a) && !block…]
    any_state --> s2: execute [k == 0x25 || k == 0x28 || k == 0x2a]
    any_state --> s1: execute [(k == 0x2b) && !blocked]
    any_state --> s2: execute [k == 0x2b]
    any_state --> s1: execute [(k == 0x1d || k == 0x21 || k == 0x24 || k == 0x…]
    any_state --> s2: execute [k == 0x1d || k == 0x21 || k == 0x24 || k == 0x2…]
    any_state --> s2: execute
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No office action requested |  | initial | The order has not been looked at yet. |  |
| Office action carried out |  | normal | The game executed the office power. |  |
| Refused |  | normal | Wrong order, unknown action, missing blackmail action or blocked by the game. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | execute | `o1_kind != 0x10` | Refused | The character has not planned to use an office power: the first order is not of kind 0x10. Nothing happens and the routine returns 0. | `ret = 0`<br>`shape = 0`<br>returns `0` |  | `ai_ExecuteAmtAction.c:29` |
| 1 | any state | execute | `challenger && variant == 4 && !challenge_found` | Refused | A blackmailer (f_1c8 bit 0x100) wants to use the office of its victim (variant 4), but the blackmail action (0x45, HE_ERPRESSUNG) that names the victim was not found. | `ret = 0`<br>`shape = 0`<br>returns `0` | `he_StartHandlungSearch` `he_fn_Handlung` | `ai_ExecuteAmtAction.c:40` |
| 2 | any state | execute | `(k == 0x13 \|\| k == 0x14) && !blocked` | Office action carried out | Office actions 0x13 and 0x14 take two values from the second order. The game accepts the action. | `ret = 1`<br>`shape = 1`<br>returns `1` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:50` |
| 3 | any state | execute | `k == 0x13 \|\| k == 0x14` | Refused | Office actions 0x13 and 0x14 take two values from the second order. The game blocks it (result bits 0x60). | `ret = 0`<br>`shape = 1`<br>returns `0` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:86` |
| 4 | any state | execute | `(k == 0x1c) && !blocked` | Office action carried out | Office action 0x1c takes a target and a value. The game accepts the action. | `ret = 1`<br>`shape = 2`<br>returns `1` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:54` |
| 5 | any state | execute | `k == 0x1c` | Refused | Office action 0x1c takes a target and a value. The game blocks it (result bits 0x60). | `ret = 0`<br>`shape = 2`<br>returns `0` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:86` |
| 6 | any state | execute | `(k == 0x27 \|\| k == 0x12 \|\| k == 0x2c \|\| k == 0x31 \|\| k == 0x32 \|\| k == 0x35 \|\| k == 0x37) && !blocked` | Office action carried out | These office actions take one target from the second order. The game accepts the action. | `ret = 1`<br>`shape = 3`<br>returns `1` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:58` |
| 7 | any state | execute | `k == 0x27 \|\| k == 0x12 \|\| k == 0x2c \|\| k == 0x31 \|\| k == 0x32 \|\| k == 0x35 \|\| k == 0x37` | Refused | These office actions take one target from the second order. The game blocks it (result bits 0x60). | `ret = 0`<br>`shape = 3`<br>returns `0` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:86` |
| 8 | any state | execute | `(k == 0x25 \|\| k == 0x28 \|\| k == 0x2a) && !blocked` | Office action carried out | These office actions take two targets. The game accepts the action. | `ret = 1`<br>`shape = 4`<br>returns `1` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:63` |
| 9 | any state | execute | `k == 0x25 \|\| k == 0x28 \|\| k == 0x2a` | Refused | These office actions take two targets. The game blocks it (result bits 0x60). | `ret = 0`<br>`shape = 4`<br>returns `0` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:86` |
| 10 | any state | execute | `(k == 0x2b) && !blocked` | Office action carried out | Office action 0x2b takes its value from the first order itself. The game accepts the action. | `ret = 1`<br>`shape = 5`<br>returns `1` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:67` |
| 11 | any state | execute | `k == 0x2b` | Refused | Office action 0x2b takes its value from the first order itself. The game blocks it (result bits 0x60). | `ret = 0`<br>`shape = 5`<br>returns `0` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:86` |
| 12 | any state | execute | `(k == 0x1d \|\| k == 0x21 \|\| k == 0x24 \|\| k == 0x29 \|\| k == 0x2d) && !blocked` | Office action carried out | These office actions need no argument. The game accepts the action. | `ret = 1`<br>`shape = 6`<br>returns `1` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:82` |
| 13 | any state | execute | `k == 0x1d \|\| k == 0x21 \|\| k == 0x24 \|\| k == 0x29 \|\| k == 0x2d` | Refused | These office actions need no argument. The game blocks it (result bits 0x60). | `ret = 0`<br>`shape = 6`<br>returns `0` | `gm_CheckPrivilege` | `ai_ExecuteAmtAction.c:86` |
| 14 | any state | execute |  | Refused | The action number is not one the AI knows how to fill in. | `ret = 0`<br>`shape = 0`<br>returns `0` |  | `ai_ExecuteAmtAction.c:84` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `execute` | ai_ExecuteAmtAction(entity, cmd, params) | ai_RunUseAmt forwards its two orders. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 16 | 0..32 | Kind byte of the first order. |
| `k` | input | int | 19 | 18 = 0x12 gm_HandleAbsetzenPrivilege, text 0x1d98 "Demand a removal", 19 = 0x13 gm_HandlePrimaryLawPrivilege, text 0x1d9d "%s" (first law name), 20 = 0x14 gm_HandleSecondaryLawPrivilege, text 0x1d9e "%s" (second law name), 28 = 0x1c gm_HandleBecircenPrivilege, text 0x1dad "Bewitch", 29 = 0x1d gm_HandleGegenspionagePrivilege, text 0x1db6 "Counter-espionage", 33 = 0x21 gm_HandleUnterschlagungPrivilege, text 0x1dc1 "Embezzle money", 36 = 0x24 gm_HandleSeniorGegenspionagePrivilege, text 0x1dc8 "Change seats", 37 = 0x25 handler at 0x004f9300 (named lb_ExPlayerRecordBroadcast), text 0x1dce "Generate hatred between 2 people", 39 = 0x27 gm_HandleDrainTargetApPrivilege, text 0x1dd6 "Interrogate someone", 40 = 0x28 gm_ObjExpelWorker, text 0x1ddb "Expel a worker", 41 = 0x29 gm_DispatchBekehrenAction, text 0x1de0 "Convert the people", 42 = 0x2a gm_HandleFriedenStiftenPrivilege, text 0x1de3 "Make peace between 2 people", 43 = 0x2b gm_HandleAbbittePrivilege, text 0x1de9 "Beg forgiveness", 44 = 0x2c gm_DispatchCourtTrialAction, text 0x1dec "Summon the inquisition", 45 = 0x2d gm_HandleWunderPrivilege, text 0x1df5 "Perform miracles", 49 = 0x31 gm_HandleOfficeSupportPrivilege, text 0x1e07 "Curry favour", 50 = 0x32 gm_DispatchVerhoerAction, text 0x1e0d "Supreme office management", 53 = 0x35 gm_HandleVerhoerPrivilege, text 0x1e15 "Instruct town council", 55 = 0x37 gm_HandleVerhoerMode2Privilege, text 0x1e1c "Instruct the church authority" | Office action number, field +4 of the first order. |
| `variant` | input | int | 3 | 1 = 1 query own privilege, 2 = 2 query through blackmailed person, 3 = 3 execute own privilege, 4 = 4 execute through blackmailed person | Field +8 of the first order, the request mode of gm_CheckPrivilege. |
| `challenger` | input | bool | 0 |  | f_1c8 bit 0x100 of the character: it is blackmailing an office holder. |
| `challenge_found` | input | bool | 0 |  | A blackmail action (kind 0x45, HE_ERPRESSUNG) run by the character exists. |
| `blocked` | input | bool | 0 |  | gm_CheckPrivilege result & 0x60 is nonzero. |
| `shape` | output | int | 0 | 0 = none, 1 = two ids, 2 = target and value, 3 = one target, 4 = target pair, 5 = own value, 6 = no argument | Which argument layout was used. |
| `ret` | output | bool | 0 |  | 1 when the office action went through. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_ExecuteAmtAction` | C source | RELOC | GOLDTL `0x004aa0c0` | [`ai_ExecuteAmtAction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_ExecuteAmtAction.c) |

## Notes

- The action number indexes gm_PrivilegeHandlers (GOLDTL 0x00690478, 58 dwords). The values of k list the handler for each number the switch accepts and the text id the handler pushes for the query name (io_FormatTextBuffer "%s"); d2_ShowPrivilegien shows that name in the Privilegien panel. Text ids were read from each handler's native code (GOLDTL 0x004f8020..0x004fa3b0) and the English strings from Text_P_Privilegien.res in textbin_english.bin (keys _PA_*_LISTE). Several handler names do not match the text: 0x24 is Change seats, 0x27 Interrogate someone, 0x32 Supreme office management, 0x35 and 0x37 instruct the town council and church authority.
- Source header lists only GOLDDETL (0x00498400); GOLD 0x004a9fa0 and GOLDTL 0x004aa0c0 from functions.tsv. All three are RELOC.
