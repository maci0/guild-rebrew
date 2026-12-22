# Privilege action selection

Generated from [`data/ai/ai-select-privilege-action.json`](../../data/ai/ai-select-privilege-action.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Chooses one of 19 privilege actions for the computer player and routes it to a predicate that validates the action and fills the request. Same structure as ai_SelectPrivTarget with a larger id table.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-select-privilege-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 8 | 34 |  |

Reviewed: a second reader compared every transition with the code.

![Privilege action selection](../../svg/ai/ai-select-privilege-action.svg)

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
    s7 --> s1: [id == 0x12]
    s7 --> s1: [id == 0x13 || id == 0x14]
    s7 --> s1: [id == 0x1c]
    s7 --> s1: [id == 0x1d]
    s7 --> s1: [id == 0x21]
    s7 --> s1: [id == 0x24]
    s7 --> s1: [id == 0x25]
    s7 --> s1: [id == 0x27]
    s7 --> s1: [id == 0x28]
    s7 --> s1: [id == 0x29]
    s7 --> s1: [id == 0x2a]
    s7 --> s1: [id == 0x2b]
    s7 --> s1: [id == 0x2c]
    s7 --> s1: [id == 0x2d]
    s7 --> s1: [id == 0x31]
    s7 --> s1: [id == 0x32]
    s7 --> s1: [id == 0x35]
    s7 --> s1: [id == 0x37]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Returned |  | normal | The routine has returned to its caller. |  |
| Request type |  | choice | The caller either leaves the choice of privilege action open or names one in advance. |  |
| Build candidate lists |  | choice | Walks the id table 0x67fa58..0x67faa4 (19 ids) once in mode 1 and, with a second entity record, once in mode 2. |  |
| Draw from mode 1 list |  | choice | One privilege action is drawn at random from those the actor may use on its own (mode 1). |  |
| Draw from mode 2 list |  | choice | One privilege action is drawn at random from those of the person the actor is blackmailing (action 0x45, HE_ERPRESSUNG; mode 2). |  |
| Check preset id |  | choice | The privilege action named by the caller is checked: first as the actor's own, then as one of the person it is blackmailing. |  |
| switch (id) |  | choice | The chosen id is routed to the routine that validates this privilege action and picks its target. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Request type | First the routine looks for an active blackmail (action 0x45, HE_ERPRESSUNG) run by the entity and resolves its victim. | `ret = 0`<br>`sel = 0`<br>`mode = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_LookupEntityRecordById` | `ai_SelectPrivilegeAction.c:67` |
| 1 | Returned | call |  | Request type | First the routine looks for an active blackmail (action 0x45, HE_ERPRESSUNG) run by the entity and resolves its victim. | `ret = 0`<br>`sel = 0`<br>`mode = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_LookupEntityRecordById` | `ai_SelectPrivilegeAction.c:67` |
| 2 | Request type | automatic | `req_type == 0` | Build candidate lists | Nothing is preset, so the routine builds the lists of usable ids. |  |  | `ai_SelectPrivilegeAction.c:77` |
| 3 | Request type | automatic | `req_type == 0x10` | Check preset id | The caller named an id, so only that one is checked. |  |  | `ai_SelectPrivilegeAction.c:127` |
| 4 | Request type | automatic |  | Returned | The request record has an unknown type. The routine gives up. | returns `0` |  | `ai_SelectPrivilegeAction.c:142` |
| 5 | Build candidate lists | automatic | `n1 == 0 && (!has_witness \|\| n2 == 0)` | Returned | The actor may not use any id from the table right now. | returns `0` | `gm_CheckPrivilege` | `ai_SelectPrivilegeAction.c:103` |
| 6 | Build candidate lists | automatic | `n1 != 0 && (!has_witness \|\| n2 == 0 \|\| rnd2 == 0)` | Draw from mode 1 list | An id usable by the actor alone exists. With both lists filled a coin flip chose this one. | `mode = 1` | `gm_RandomMod` | `ai_SelectPrivilegeAction.c:96` |
| 7 | Build candidate lists | automatic |  | Draw from mode 2 list | Only ids of the blackmailed person are usable, or the coin flip chose them. | `mode = 2` |  | `ai_SelectPrivilegeAction.c:105` |
| 8 | Draw from mode 1 list | automatic | `!recheck_ok` | Returned | The drawn id no longer passes the privilege check, so nothing is chosen. | returns `0` | `gm_RandomMod` `gm_CheckPrivilege` | `ai_SelectPrivilegeAction.c:112` |
| 9 | Draw from mode 1 list | automatic |  | switch (id) | The character will use a power of its own office, if the routine for that power finds a use for it. request = {0x10, id, 3}. | `sel = 3` |  | `ai_SelectPrivilegeAction.c:123` |
| 10 | Draw from mode 2 list | automatic | `!recheck_ok` | Returned | The drawn id no longer passes the privilege check, so nothing is chosen. | returns `0` | `gm_RandomMod` `gm_CheckPrivilege` | `ai_SelectPrivilegeAction.c:120` |
| 11 | Draw from mode 2 list | automatic |  | switch (id) | The character will use an office power of the person it is blackmailing, if the routine for that power finds a use for it. request = {0x10, id, 4}. | `sel = 4` |  | `ai_SelectPrivilegeAction.c:123` |
| 12 | Check preset id | automatic | `preset_mode1_ok` | switch (id) | The named id is usable by the actor alone. | `mode = 1`<br>`sel = 3` | `gm_CheckPrivilege` | `ai_SelectPrivilegeAction.c:131` |
| 13 | Check preset id | automatic | `preset_mode2_ok` | switch (id) | The named id is usable only through the blackmailed person. | `mode = 2`<br>`sel = 4` | `gm_CheckPrivilege` | `ai_SelectPrivilegeAction.c:138` |
| 14 | Check preset id | automatic |  | Returned | The named id is not usable in either mode. | returns `0` |  | `ai_SelectPrivilegeAction.c:136` |
| 15 | switch (id) | automatic | `id == 0x12` | Returned | Privilege action 0x12 (Absetzen, removing an office holder; handler gm_HandleAbsetzenPrivilege; also the Amtsbewerbung fallback): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction012Predicate` | `ai_SelectPrivilegeAction.c:147` |
| 16 | switch (id) | automatic | `id == 0x13 \|\| id == 0x14` | Returned | Privilege action 0x13 or 0x14 (proposing a law; handlers gm_HandlePrimaryLawPrivilege and gm_HandleSecondaryLawPrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckLawActionPredicate` | `ai_SelectPrivilegeAction.c:151` |
| 17 | switch (id) | automatic | `id == 0x1c` | Returned | Privilege action 0x1c (Becircen, charming somebody; handler gm_HandleBecircenPrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction01cPredicate` | `ai_SelectPrivilegeAction.c:154` |
| 18 | switch (id) | automatic | `id == 0x1d` | Returned | Privilege action 0x1d (Gegenspionage, counter espionage; handler gm_HandleGegenspionagePrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction01dPredicate` | `ai_SelectPrivilegeAction.c:157` |
| 19 | switch (id) | automatic | `id == 0x21` | Returned | Privilege action 0x21 (Unterschlagung, embezzlement; handler gm_HandleUnterschlagungPrivilege; always allowed in GOLD and GOLDTL): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_PrivilegeAction33AlwaysAllowed` | `ai_SelectPrivilegeAction.c:163` |
| 20 | switch (id) | automatic | `id == 0x24` | Returned | Privilege action 0x24 (Gegenspionage of the senior offices; handler gm_HandleSeniorGegenspionagePrivilege; the predicate name ai_CheckUseTrankPredicate speaks of a potion): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckUseTrankPredicate` | `ai_SelectPrivilegeAction.c:167` |
| 21 | switch (id) | automatic | `id == 0x25` | Returned | Privilege action 0x25: its predicate decides whether the actor may do it now and fills the request. The game meaning of ids without a name here is not established. | `ret = handler_ret` | `ai_CheckAction025Predicate` | `ai_SelectPrivilegeAction.c:170` |
| 22 | switch (id) | automatic | `id == 0x27` | Returned | Privilege action 0x27 (taking action points from a person; handler gm_HandleDrainTargetApPrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction027Predicate` | `ai_SelectPrivilegeAction.c:173` |
| 23 | switch (id) | automatic | `id == 0x28` | Returned | Privilege action 0x28: its predicate decides whether the actor may do it now and fills the request. The game meaning of ids without a name here is not established. | `ret = handler_ret` | `ai_CheckAction028Predicate` | `ai_SelectPrivilegeAction.c:176` |
| 24 | switch (id) | automatic | `id == 0x29` | Returned | Privilege action 0x29 (Bekehren, converting people; handler gm_DispatchBekehrenAction): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction029Predicate` | `ai_SelectPrivilegeAction.c:179` |
| 25 | switch (id) | automatic | `id == 0x2a` | Returned | Privilege action 0x2a (Frieden stiften, making peace; handler gm_HandleFriedenStiftenPrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction02aPredicate` | `ai_SelectPrivilegeAction.c:182` |
| 26 | switch (id) | automatic | `id == 0x2b` | Returned | Privilege action 0x2b (Abbitte, apology; handler gm_HandleAbbittePrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction02bPredicate` | `ai_SelectPrivilegeAction.c:185` |
| 27 | switch (id) | automatic | `id == 0x2c` | Returned | Privilege action 0x2c (viewing evidence for a trial; handler gm_DispatchCourtTrialAction): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction02cPredicate` | `ai_SelectPrivilegeAction.c:188` |
| 28 | switch (id) | automatic | `id == 0x2d` | Returned | Privilege action 0x2d (Wunder, miracle; handler gm_HandleWunderPrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction02dPredicate` | `ai_SelectPrivilegeAction.c:191` |
| 29 | switch (id) | automatic | `id == 0x31` | Returned | Privilege action 0x31 (office support; handler gm_HandleOfficeSupportPrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction031Predicate` | `ai_SelectPrivilegeAction.c:194` |
| 30 | switch (id) | automatic | `id == 0x32` | Returned | Privilege action 0x32 (Verhoer, interrogation; handler gm_DispatchVerhoerAction; the predicate name ai_CheckDunkleEckePredicate speaks of the dark corner): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckDunkleEckePredicate` | `ai_SelectPrivilegeAction.c:197` |
| 31 | switch (id) | automatic | `id == 0x35` | Returned | Privilege action 0x35 (Verhoer, interrogation dialog; handler gm_HandleVerhoerPrivilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_CheckAction035Predicate` | `ai_SelectPrivilegeAction.c:200` |
| 32 | switch (id) | automatic | `id == 0x37` | Returned | Privilege action 0x37 (Verhoer, second variant; handler gm_HandleVerhoerMode2Privilege): its predicate decides whether the actor may do it now and fills the request. | `ret = handler_ret` | `ai_SelectAction037Target` | `ai_SelectPrivilegeAction.c:203` |
| 33 | switch (id) | automatic |  | Returned | No case for this id: returns 0. | `ret = 0` |  | `ai_SelectPrivilegeAction.c:206` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_SelectPrivilegeAction() | The routine is called by its caller in the AI turn. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `req_type` | input | int | 0 | 0 = choose, 16 = preset | First byte of the request record: 0 = choose a privilege, 0x10 = privilege id already set. |
| `has_witness` | input | bool | 0 |  | The entity is blackmailing someone: flag 0x100 at +0x1c8 is set and an active action 0x45 (HE_ERPRESSUNG) names it as the blackmailer. The record of the victim (rec.ptr) is available. |
| `n1` | input | int | 1 | 0..19 | Number of ids in the table whose gm_CheckPrivilege result has bit 2 in mode 1. |
| `n2` | input | int | 0 | 0..19 | Same count in mode 2 (only evaluated with the second entity record). |
| `rnd2` | input | int | 0 | 0..1 | gm_RandomMod(2), read when both lists are non-empty. |
| `recheck_ok` | input | bool | 1 |  | The repeated gm_CheckPrivilege on the drawn id still has bit 2. |
| `preset_mode1_ok` | input | bool | 1 |  | Preset id passes gm_CheckPrivilege in mode 1. |
| `preset_mode2_ok` | input | bool | 0 |  | Preset id passes gm_CheckPrivilege in mode 2. |
| `id` | input | int | 18 |  | Privilege id drawn from the list or preset in the request. |
| `handler_ret` | input | int | 1 |  | Return value of the per-privilege handler. |
| `mode` | internal | int | 0 |  | rec.type: 1 or 2. |
| `sel` | output | int | 0 | 3 = mode 1, 4 = mode 2 | Value written to request+8. |
| `ret` | output | int | 0 |  | Return value of ai_SelectPrivilegeAction. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_SelectPrivilegeAction` | C source | RELOC | GOLDTL `0x004a9b20` | [`ai_SelectPrivilegeAction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SelectPrivilegeAction.c) |

## Notes

- The id table has 19 entries (GOLDTL 0x67fa58..0x67faa4, GOLD 0x600df0..0x600e3c, GOLDDETL 0x62a0a8..0x62a0f4).
- GOLDDETL calls CheckGameDisc for id 0x21 where GOLD and GOLDTL call ai_PrivilegeAction33AlwaysAllowed (ai_SelectPrivilegeAction.c:160).
