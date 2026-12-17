# Hauch des Verfalls: create decision (kind 0x89)

Generated from [`data/actions/he-start-hauch-des-verfalls.json`](../../data/actions/he-start-hauch-des-verfalls.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Hauch des Verfalls (breath of decay) action](action-hauch-des-verfalls.md)

Create handler of the Hauch des Verfalls (breath of decay) action. A duplicate cast by the same house on the same target is cancelled and freed; a missing f_b4 entity frees the record; otherwise the house pays action points and the crime is recorded. Create step of the parent machine action-hauch-des-verfalls.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-hauch-des-verfalls)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 5 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Hauch des Verfalls: create decision (kind 0x89)](../../svg/actions/he-start-hauch-des-verfalls.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Untouched (hold flag)" as s1
    state "Cancel sent and freed" as s2
    state "Freed∶ f_b4 entity missing" as s3
    state "0 Armed" as s4
    [*] --> s0
    s0 --> s1: create [hold]
    s0 --> s2: create [duplicate]
    s0 --> s3: create [!f_b4_entity_found]
    s0 --> s4: create
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 Untouched (hold flag) | `0` | final | The record is on hold (a copy that must not decide for itself), so the handler leaves it alone and nothing happens in the game. |  |
| Cancel sent and freed | `-1` | final | The house already has this spell on the same target, so the second cast is thrown away on the spot and the house is told. cm_SendSetHE(-1) is sent and he_FreeAction runs in the same call. Text 0x40a2 goes to the acting house when the f_b0 entity exists. |  |
| Freed: f_b4 entity missing |  | final | The entity referenced by f_b4 is gone, so the cast is discarded silently. What f_b4 identifies is unknown. |  |
| 0 Armed | `0` | final | The Hauch des Verfalls (breath of decay) is active on the target: the caster has paid action points and the cast is logged as a crime. action_state = 0 written directly, f_bc = 0, due time now + 1 minute, the acting house loses f_b8 action points, crime type 0x1b is recorded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `hold` | 0 Untouched (hold flag) | The record is flagged as on hold, so this side skips the whole setup. |  |  | `he_StartHauchDesVerfalls.c:26` |
| 1 | Record filled, action_state 0 | create | `duplicate` | Cancel sent and freed | A second cast by the same house on the same target is not allowed; it is cancelled and freed immediately. | `requested_state = -1`<br>`freed = 1` | `gm_LookupEntityRecordById` `he_StartHandlungSearch` `he_fn_Handlung` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` `he_FreeAction` | `he_StartHauchDesVerfalls.c:31` |
| 2 | Record filled, action_state 0 | create | `!f_b4_entity_found` | Freed: f_b4 entity missing | A required participant of the spell no longer exists. | `freed = 1` | `gm_LookupEntityRecordById` `he_StartHandlungSearch` `he_fn_Handlung` `he_FreeAction` | `he_StartHauchDesVerfalls.c:49` |
| 3 | Record filled, action_state 0 | create |  | 0 Armed | The spell takes effect: cost in action points paid, crime type 0x1b recorded, first step due in a minute. | `requested_state = 0` | `gm_LookupEntityRecordById` `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` `gm_ModifyHealth` `gm_TryRecordCrime` | `he_StartHauchDesVerfalls.c:53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:118). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78 of the action record. The handler returns at once when it is set. |
| `duplicate` | input | bool | 0 |  | Another kind 0x89 record of the same house with the same f_b0 exists. |
| `f_b4_entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(f_b4) returned a record. |
| `freed` | output | bool | 0 |  | 1 when the handler called he_FreeAction on the record. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartHauchDesVerfalls` | C source | RELOC | GOLDTL `0x00578860` | [`he_StartHauchDesVerfalls.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartHauchDesVerfalls.c) |

## Notes

- Create handler registered for action kind 0x89; the per-step handler is he_RunHauchDesVerfalls, which owns the states after this decision.
- Registered in he_RegisterFriedhofHandlers.c:31.
