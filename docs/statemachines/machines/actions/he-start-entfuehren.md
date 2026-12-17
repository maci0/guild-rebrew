# Entfuehren: create decision (kind 0x3c)

Generated from [`data/actions/he-start-entfuehren.json`](../../data/actions/he-start-entfuehren.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Entfuehren (kidnapping) action, kind 0x3c](action-entfuehren.md)

Create handler of the Entfuehren (kidnapping) action. The record is marked cancelled when the victim or the holding building is already used by another kidnapping, when the building field +0x65 is occupied, or when the victim's byte +0x1b1 is set. Kind 0x3c is HE_ENTFUEHREN (kidnap) in he_ActionNames. Create step of the parent machine action-entfuehren.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-entfuehren)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 3 | `((HE_ACTION_RECORD*) rec)->action_state` |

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
| 0 | Record filled, action_state 0 | create | `duplicate \|\| building_occupied` | -1 Written directly | The victim or the hideout is already part of another kidnapping, or the hideout already holds someone. | `requested_state = -1` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_StartFilteredEntitySearch` `gm_AddTime` | `he_StartEntfuehren.c:31` |
| 1 | Record filled, action_state 0 | create | `victim_flag_1b1` | -1 Written directly | The victim carries a flag (entity byte +0x1b1, meaning unknown) that rules out kidnapping. | `requested_state = -1` | `gm_LookupEntityRecordById` `gm_AddTime` | `he_StartEntfuehren.c:35` |
| 2 | Record filled, action_state 0 | create |  | 0 Armed | Victim and hideout are free, so the kidnapping may proceed. | `requested_state = 0` | `gm_AddTime` | `he_StartEntfuehren.c:38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:118). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duplicate` | input | bool | 0 |  | Another kind 0x3c record with the same f_b4 (building) or the same f_ac (victim) exists. |
| `building_occupied` | input | bool | 0 |  | The f_b4 building exists and its field +0x65 is not -1. |
| `victim_flag_1b1` | input | bool | 0 |  | The f_ac entity exists and its byte +0x1b1 is nonzero. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartEntfuehren` | C source | RELOC | GOLDTL `0x00568df0` | [`he_StartEntfuehren.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartEntfuehren.c) |

## Notes

- Create handler registered for action kind 0x3c; the per-step handler is he_RunEntfuehren, which owns the states after this decision.
- The due time is now + 1 second on every path (lines 38 and 39). The meaning of entity byte +0x1b1 and building field +0x65 is not established in this file.
