# Entfuehren: create decision (kind 0x3c)

Generated from [`data/actions/he-start-entfuehren.json`](../../data/actions/he-start-entfuehren.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Entfuehren (kidnapping) action, kind 0x3c](action-entfuehren.md)

Create handler of the Entfuehren (kidnapping) action. The record is marked cancelled when the victim or the holding building is already used by another kidnapping, when the hideout already holds a captive (building field +0x65 not -1), or when the victim is already held or jailed (hours-blocked byte +0x1b1 nonzero). Kind 0x3c is HE_ENTFUEHREN (kidnap) in he_ActionNames. Create step of the parent machine action-entfuehren.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-entfuehren)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 3 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Entfuehren: create decision (kind 0x3c)](../../svg/actions/he-start-entfuehren.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "-1 Written directly" as s1
    state "0 Armed" as s2
    [*] --> s0
    s0 --> s1: create [duplicate || building_occupied]
    s0 --> s1: create [victim_flag_1b1]
    s0 --> s2: create
    s1 --> [*]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| -1 Written directly | `-1` | final | The Entfuehren (kidnapping) cannot go ahead and is marked to cancel itself on its first step. he_RunEntfuehren sees -1 on its first call. |  |
| 0 Armed | `0` | final | The kidnapping is accepted and its per-step handler starts almost immediately. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `duplicate \|\| building_occupied` | -1 Written directly | The victim or the hideout is already part of another kidnapping, or the hideout already holds someone. | `requested_state = -1` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `gm_AddTime` | `he_StartEntfuehren.c:32` |
| 1 | Record filled, action_state 0 | create | `victim_flag_1b1` | -1 Written directly | The victim is already blocked (held captive or jailed; entity byte +0x1b1 counts the blocked hours) and cannot be kidnapped. | `requested_state = -1` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `gm_AddTime` | `he_StartEntfuehren.c:36` |
| 2 | Record filled, action_state 0 | create |  | 0 Armed | Victim and hideout are free, so the kidnapping may proceed. | `requested_state = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `gm_AddTime` | `he_StartEntfuehren.c:39` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duplicate` | input | bool | 0 |  | Another kind 0x3c record with the same f_b4 (building) or the same f_ac (victim) exists. |
| `building_occupied` | input | bool | 0 |  | The f_b4 building exists and its captive slot +0x65 holds an entity id (not -1): it already holds a hostage. |
| `victim_flag_1b1` | input | bool | 0 |  | The f_ac entity exists and its hours-blocked counter (byte +0x1b1) is nonzero: the victim is already held captive or serving a sentence. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartEntfuehren` | C source | RELOC | GOLDTL `0x00568df0` | [`he_StartEntfuehren.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartEntfuehren.c) |

## Notes

- Create handler registered for action kind 0x3c; the per-step handler is he_RunEntfuehren, which owns the states after this decision.
- The due time is now + 1 second on every path (lines 38 and 39). Building field +0x65 is the hideout's captive slot: gm_CreateBuildingEntity.c:287 sets it to -1 for building kinds 0xb-0xd, he_RunEntfuehren.c:257 writes the victim's entity id there when the kidnapping succeeds, and gm_HandleLoesegeld.c:101 and :192 clear it on release. Entity byte +0x1b1 is the hours-blocked counter: cm_ExBlockCharacter.c:36 adds the requested delta (kidnapping 5 at he_RunEntfuehren.c:259, court sentences 1, 2, 3 or 0xff at cut_ExecuteProzessPunishment.c:102-120), gm_ApplyHourlyEntityUpdates.c:48 counts it down each hour, and releases send minus its value. A nonzero byte means the victim is already held or jailed.
