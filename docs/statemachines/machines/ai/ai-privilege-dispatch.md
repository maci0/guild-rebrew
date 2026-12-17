# AI privilege dispatch (ai_DispatchPrivilege)

Generated from [`data/ai/ai-privilege-dispatch.json`](../../data/ai/ai-privilege-dispatch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Turns a privilege order (kind 0x10) into a gm_CheckPrivilege call. The privilege number in the order selects a debug label through a jump table; only five privileges are accepted. The routine succeeds when the result has neither bit 0x20 nor bit 0x40. Used by the run routines for Beleidigen and Erpressen and by other privilege methods in part 2.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-privilege-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![AI privilege dispatch (ai_DispatchPrivilege)](../../svg/ai/ai-privilege-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No privilege requested" as s0
    state "Refused" as s1
    state "Privilege exercised" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: dispatch [o1_kind != 0x10]
    any_state --> s1: dispatch [challenger && variant == 4 && !challenge_found]
    any_state --> s1: dispatch [!(priv == 0 || priv == 3 || priv == 4 || priv =…]
    any_state --> s2: dispatch [priv == 0 && !blocked]
    any_state --> s1: dispatch [priv == 0]
    any_state --> s2: dispatch [priv == 3 && !blocked]
    any_state --> s1: dispatch [priv == 3]
    any_state --> s2: dispatch [priv == 4 && !blocked]
    any_state --> s1: dispatch [priv == 4]
    any_state --> s2: dispatch [priv == 7 && !blocked]
    any_state --> s1: dispatch [priv == 7]
    any_state --> s2: dispatch [priv == 8 && !blocked]
    any_state --> s1: dispatch [priv == 8]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No privilege requested |  | initial | The order record has not been looked at yet. |  |
| Refused |  | normal | The order is not a privilege order, names a privilege this routine does not handle, the required blackmail action is missing, or gm_CheckPrivilege reported a blocking result (bits 0x60). |  |
| Privilege exercised |  | normal | The character has used its privilege against the target, for example insulted or blackmailed it. gm_CheckPrivilege carried it out and reported no blocking bits. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | dispatch | `o1_kind != 0x10` | Refused | The first order is not of kind 0x10, so there is nothing to exercise. | `ret = 0`<br>`label = -1`<br>returns `0` |  | `0x004aa55f` |
| 1 | any state | dispatch | `challenger && variant == 4 && !challenge_found` | Refused | The character is a blackmailer (f_1c8 bit 0x100) and wants to use a privilege of its victim (variant 4), but the blackmail action (kind 0x45, HE_ERPRESSUNG) that names the victim was not found. | `ret = 0`<br>`label = -1`<br>returns `0` | `he_StartHandlungSearch` `he_fn_Handlung` | `0x004aa5a2` |
| 2 | any state | dispatch | `!(priv == 0 \|\| priv == 3 \|\| priv == 4 \|\| priv == 7 \|\| priv == 8)` | Refused | Privileges 1, 2, 5, 6 and everything above 8 are not available to this routine. | `ret = 0`<br>`label = -1`<br>returns `0` |  | `0x004aa5e8` |
| 3 | any state | dispatch | `priv == 0 && !blocked` | Privilege exercised | The character exercises the privilege of courting (Werbung) (debug label prva_WERBUNG) and the game accepts it. | `ret = 1`<br>`label = 0`<br>returns `1` | `gm_CheckPrivilege` | `0x004aa5f1` |
| 4 | any state | dispatch | `priv == 0` | Refused | The privilege of courting (Werbung) was attempted but gm_CheckPrivilege set one of the blocking bits 0x20 or 0x40. | `ret = 0`<br>`label = 0`<br>returns `0` | `gm_CheckPrivilege` | `0x004aa660` |
| 5 | any state | dispatch | `priv == 3 && !blocked` | Privilege exercised | The character exercises the privilege of bringing charges (Anklage erheben) (debug label prva_ANKLAGE_ERHEBEN) and the game accepts it. | `ret = 1`<br>`label = 3`<br>returns `1` | `gm_CheckPrivilege` | `0x004aa5f8` |
| 6 | any state | dispatch | `priv == 3` | Refused | The privilege of bringing charges (Anklage erheben) was attempted but gm_CheckPrivilege set one of the blocking bits 0x20 or 0x40. | `ret = 0`<br>`label = 3`<br>returns `0` | `gm_CheckPrivilege` | `0x004aa660` |
| 7 | any state | dispatch | `priv == 4 && !blocked` | Privilege exercised | The character exercises the privilege of blackmail (Erpressung) (debug label prva_ERPRESSUNG) and the game accepts it. | `ret = 1`<br>`label = 4`<br>returns `1` | `gm_CheckPrivilege` | `0x004aa5ff` |
| 8 | any state | dispatch | `priv == 4` | Refused | The privilege of blackmail (Erpressung) was attempted but gm_CheckPrivilege set one of the blocking bits 0x20 or 0x40. | `ret = 0`<br>`label = 4`<br>returns `0` | `gm_CheckPrivilege` | `0x004aa660` |
| 9 | any state | dispatch | `priv == 7 && !blocked` | Privilege exercised | The character exercises the privilege of instilling fear (Furcht einfloessen) (debug label prva_FURCHT_EINFLOESSEN) and the game accepts it. | `ret = 1`<br>`label = 7`<br>returns `1` | `gm_CheckPrivilege` | `0x004aa606` |
| 10 | any state | dispatch | `priv == 7` | Refused | The privilege of instilling fear (Furcht einfloessen) was attempted but gm_CheckPrivilege set one of the blocking bits 0x20 or 0x40. | `ret = 0`<br>`label = 7`<br>returns `0` | `gm_CheckPrivilege` | `0x004aa660` |
| 11 | any state | dispatch | `priv == 8 && !blocked` | Privilege exercised | The character exercises the privilege of insult (Beleidigung) (debug label prva_BELEIDIGUNG) and the game accepts it. | `ret = 1`<br>`label = 8`<br>returns `1` | `gm_CheckPrivilege` | `0x004aa60d` |
| 12 | any state | dispatch | `priv == 8` | Refused | The privilege of insult (Beleidigung) was attempted but gm_CheckPrivilege set one of the blocking bits 0x20 or 0x40. | `ret = 0`<br>`label = 8`<br>returns `0` | `gm_CheckPrivilege` | `0x004aa660` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispatch` | ai_DispatchPrivilege(actor, order, context) | A run routine forwards its two orders. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 16 | 0..32 | Kind byte of the first order. |
| `priv` | input | int | 8 | 0 = 0 Werbung, 3 = 3 Anklage erheben, 4 = 4 Erpressung, 7 = 7 Furcht einfloessen, 8 = 8 Beleidigung | Privilege number, field +4 of the order. |
| `variant` | input | int | 0 | 1 = 1 query own privilege, 2 = 2 query through blackmailed person, 3 = 3 execute own privilege, 4 = 4 execute through blackmailed person | Field +8 of the order, the request mode of gm_CheckPrivilege. Value 4 makes the routine look up the person the actor is blackmailing. |
| `challenger` | input | bool | 0 |  | f_1c8 bit 0x100 of the actor: it is blackmailing someone. |
| `challenge_found` | input | bool | 0 |  | A blackmail action (kind 0x45, HE_ERPRESSUNG) exists whose field +0xac is the actor's id. |
| `blocked` | input | bool | 0 |  | gm_CheckPrivilege result & 0x60 is nonzero. |
| `label` | output | int | -1 |  | Privilege whose label was formatted, -1 if none. |
| `ret` | output | bool | 0 |  | 1 when the privilege went through. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_DispatchPrivilege` | native disassembly | NEAR_MATCHING | GOLDTL `0x004aa550` | [`ai_DispatchPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/ai_DispatchPrivilege.c) |

## Notes

- Status NEAR_MATCHING in GOLDTL (0x004aa550) and GOLDDETL (0x00498890); no GOLD row. The model was read from the GOLDTL disassembly: kind test, blackmail flag test, action search, jump table at 0x004aa674 (9 entries) and the final 'and al, 0x60'.
- Action kind 0x45 is HE_ERPRESSUNG (blackmail), see actions/action-duell-challenge: bit 0x100 marks the blackmailer, 0x200 the victim. The entity found through field +0xb0 of that action, the victim, is stored at +0x21c of the query.
- The target id comes from field +4 of the second order and is stored at +0x214 of the query.
