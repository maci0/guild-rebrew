# Privilege target selection

Generated from [`data/ai/ai-select-priv-target.json`](../../data/ai/ai-select-priv-target.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md) / [AI method 0x2d Use Privs](ai-method-use-privs.md)

Chooses one of three office privileges for the computer player and routes it to the handler that picks the target. Called by the pick callback of method 0x2d.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-select-priv-target)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 8 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![Privilege target selection](../../svg/ai/ai-select-priv-target.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Returned" as s1
    state "Request type" as s2
    state "Build candidate lists" as s3
    state "Draw from mode 1 list" as s4
    state "Draw from mode 2 list" as s5
    state "Check preset id" as s6
    state "switch (id)" as s7
    [*] --> s0
    s0 --> s2: call
    s1 --> s2: call
    s2 --> s3: [req_type == 0]
    s2 --> s6: [req_type == 0x10]
    s2 --> s1
    s3 --> s1: [n1 == 0 && (!has_witness || n2 == 0)]
    s3 --> s4: [n1 != 0 && (!has_witness || n2 == 0 || rnd2 == …]
    s3 --> s5
    s4 --> s1: [!recheck_ok]
    s4 --> s7
    s5 --> s1: [!recheck_ok]
    s5 --> s7
    s6 --> s7: [preset_mode1_ok]
    s6 --> s7: [preset_mode2_ok]
    s6 --> s1
    s7 --> s1: [id == 0x0]
    s7 --> s1: [id == 0x3]
    s7 --> s1: [id == 0x4]
    s7 --> s1: [id == 0x7]
    s7 --> s1: [id == 0x8]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Returned |  | normal | The routine has returned to its caller. |  |
| Request type |  | choice | The caller either leaves the choice of privilege open or names one in advance. |  |
| Build candidate lists |  | choice | Walks the id table 0x67faa4..0x67fab0 (3 ids) once in mode 1 and, with a second entity record, once in mode 2. |  |
| Draw from mode 1 list |  | choice | One privilege is drawn at random from those the actor may use on its own (mode 1). |  |
| Draw from mode 2 list |  | choice | One privilege is drawn at random from those of the person the actor is blackmailing (action 0x45, HE_ERPRESSUNG; mode 2). |  |
| Check preset id |  | choice | The privilege named by the caller is checked: first as the actor's own, then as one of the person it is blackmailing. |  |
| switch (id) |  | choice | The chosen id is routed to the routine that validates this privilege and picks its target. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Request type | First the routine looks for an active blackmail (action 0x45, HE_ERPRESSUNG) run by the entity and resolves its victim. | `ret = 0`<br>`sel = 0`<br>`mode = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_LookupEntityRecordById` | `ai_SelectPrivTarget.c:53` |
| 1 | Returned | call |  | Request type | First the routine looks for an active blackmail (action 0x45, HE_ERPRESSUNG) run by the entity and resolves its victim. | `ret = 0`<br>`sel = 0`<br>`mode = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_LookupEntityRecordById` | `ai_SelectPrivTarget.c:53` |
| 2 | Request type | automatic | `req_type == 0` | Build candidate lists | Nothing is preset, so the routine builds the lists of usable ids. |  |  | `ai_SelectPrivTarget.c:63` |
| 3 | Request type | automatic | `req_type == 0x10` | Check preset id | The caller named an id, so only that one is checked. |  |  | `ai_SelectPrivTarget.c:114` |
| 4 | Request type | automatic |  | Returned | The request record has an unknown type. The routine gives up. | returns `0` |  | `ai_SelectPrivTarget.c:129` |
| 5 | Build candidate lists | automatic | `n1 == 0 && (!has_witness \|\| n2 == 0)` | Returned | The actor may not use any id from the table right now. | returns `0` | `gm_CheckPrivilege` | `ai_SelectPrivTarget.c:89` |
| 6 | Build candidate lists | automatic | `n1 != 0 && (!has_witness \|\| n2 == 0 \|\| rnd2 == 0)` | Draw from mode 1 list | An id usable by the actor alone exists. With both lists filled a coin flip chose this one. | `mode = 1` | `gm_RandomMod` | `ai_SelectPrivTarget.c:82` |
| 7 | Build candidate lists | automatic |  | Draw from mode 2 list | Only ids of the blackmailed person are usable, or the coin flip chose them. | `mode = 2` |  | `ai_SelectPrivTarget.c:91` |
| 8 | Draw from mode 1 list | automatic | `!recheck_ok` | Returned | The drawn id no longer passes the privilege check, so nothing is chosen. | returns `0` | `gm_RandomMod` `gm_CheckPrivilege` | `ai_SelectPrivTarget.c:98` |
| 9 | Draw from mode 1 list | automatic |  | switch (id) | The character will use a privilege it holds itself, and only a target is still missing. request = {0x10, id, 3}. | `sel = 3` |  | `ai_SelectPrivTarget.c:110` |
| 10 | Draw from mode 2 list | automatic | `!recheck_ok` | Returned | The drawn id no longer passes the privilege check, so nothing is chosen. | returns `0` | `gm_RandomMod` `gm_CheckPrivilege` | `ai_SelectPrivTarget.c:106` |
| 11 | Draw from mode 2 list | automatic |  | switch (id) | The character will use a privilege of the person it is blackmailing, and only a target is still missing. request = {0x10, id, 4}. | `sel = 4` |  | `ai_SelectPrivTarget.c:110` |
| 12 | Check preset id | automatic | `preset_mode1_ok` | switch (id) | The named id is usable by the actor alone. | `mode = 1`<br>`sel = 3` | `gm_CheckPrivilege` | `ai_SelectPrivTarget.c:118` |
| 13 | Check preset id | automatic | `preset_mode2_ok` | switch (id) | The named id is usable only through the blackmailed person. | `mode = 2`<br>`sel = 4` | `gm_CheckPrivilege` | `ai_SelectPrivTarget.c:125` |
| 14 | Check preset id | automatic |  | Returned | The named id is not usable in either mode. | returns `0` |  | `ai_SelectPrivTarget.c:123` |
| 15 | switch (id) | automatic | `id == 0x0` | Returned | Privilege id 0, Beleidigung (insult): its handler picks the target and fills the request. | `ret = handler_ret` | `ai_PreparePrivBeleidigung` | `ai_SelectPrivTarget.c:133` |
| 16 | switch (id) | automatic | `id == 0x3` | Returned | Privilege id 3, privilege 3 (name not established): its handler picks the target and fills the request. | `ret = handler_ret` | `ai_PreparePriv0x03` | `ai_SelectPrivTarget.c:136` |
| 17 | switch (id) | automatic | `id == 0x4` | Returned | Privilege id 4, Erpressung (blackmail): its handler picks the target and fills the request. | `ret = handler_ret` | `ai_PreparePrivErpressung` | `ai_SelectPrivTarget.c:139` |
| 18 | switch (id) | automatic | `id == 0x7` | Returned | Privilege id 7, Furcht einfloessen (intimidate): its handler picks the target and fills the request. | `ret = handler_ret` | `ai_PreparePrivFurchtEinfloessen` | `ai_SelectPrivTarget.c:142` |
| 19 | switch (id) | automatic | `id == 0x8` | Returned | Privilege id 8, Werbung (court or advertise, exact meaning not established): its handler picks the target and fills the request. | `ret = handler_ret` | `ai_PreparePrivWerbung` | `ai_SelectPrivTarget.c:145` |
| 20 | switch (id) | automatic |  | Returned | No case for this id: returns 0. | `ret = 0` |  | `ai_SelectPrivTarget.c:148` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_SelectPrivTarget() | The routine is called by its caller in the AI turn. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `req_type` | input | int | 0 | 0 = choose, 16 = preset | First byte of the request record: 0 = choose a privilege, 0x10 = privilege id already set. |
| `has_witness` | input | bool | 0 |  | The entity is blackmailing someone: flag 0x100 at +0x1c8 is set and an active action 0x45 (HE_ERPRESSUNG) names it as the blackmailer. The record of the victim (rec.ptr) is available. |
| `n1` | input | int | 1 | 0..3 | Number of ids in the table whose gm_CheckPrivilege result has bit 2 in mode 1. |
| `n2` | input | int | 0 | 0..3 | Same count in mode 2 (only evaluated with the second entity record). |
| `rnd2` | input | int | 0 | 0..1 | gm_RandomMod(2), read when both lists are non-empty. |
| `recheck_ok` | input | bool | 1 |  | The repeated gm_CheckPrivilege on the drawn id still has bit 2. |
| `preset_mode1_ok` | input | bool | 1 |  | Preset id passes gm_CheckPrivilege in mode 1. |
| `preset_mode2_ok` | input | bool | 0 |  | Preset id passes gm_CheckPrivilege in mode 2. |
| `id` | input | int | 0 |  | Privilege id drawn from the list (0, 3 or 7) or preset in the request. |
| `handler_ret` | input | int | 1 |  | Return value of the per-privilege handler. |
| `mode` | internal | int | 0 |  | rec.type: 1 or 2. |
| `sel` | output | int | 0 | 3 = mode 1, 4 = mode 2 | Value written to request+8. |
| `ret` | output | int | 0 |  | Return value of ai_SelectPrivTarget. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_SelectPrivTarget` | C source | RELOC | GOLDTL `0x004aa240` | [`ai_SelectPrivTarget.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SelectPrivTarget.c) |

## Notes

- The id table holds 0, 3 and 7 in all three builds (GOLDTL 0x0067faa4, GOLD 0x00600e3c, GOLDDETL 0x0062a0f4, read from the executables; the next dword starts a string). The list path therefore draws only ids 0 (ai_PreparePrivBeleidigung), 3 (ai_PreparePriv0x03) and 7 (ai_PreparePrivFurchtEinfloessen). Cases 4 (ai_PreparePrivErpressung) and 8 (ai_PreparePrivWerbung) are reached only through a preset id in a request of type 0x10.
- In the list path r is preset to 0 (line 108), so an id without a case returns 0. In the preset path r is uninitialised in C when no case matches; the machine shows 0.
