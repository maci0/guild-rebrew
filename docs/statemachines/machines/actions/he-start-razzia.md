# Razzia: create decision (kind 0x44)

Generated from [`data/actions/he-start-razzia.json`](../../data/actions/he-start-razzia.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Razzia (raid on a building) action](action-razzia.md)

Create handler of the Razzia (raid) action. A record with flags & 2 requests state 0 one second ahead; a missing target building also sends a cancel first. Kind 0x44 is HE_RAZZIA (raid by the guards) in he_ActionNames. Create step of the parent machine action-razzia.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-razzia)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Razzia: create decision (kind 0x44)](../../svg/actions/he-start-razzia.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Seeded, no decision" as s1
    state "-1 sent, no return" as s2
    state "0 Requested" as s3
    [*] --> s0
    s0 --> s1: create [!host]
    s0 --> s2: create [!building_found]
    s0 --> s3: create
    s2 --> s3
    s1 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 Seeded, no decision | `0` | final | This copy of the record does not decide (flags & 2 clear), so the handler does nothing at all. flags & 2 clear: nothing is written. |  |
| -1 sent, no return |  | choice | The building to be raided is gone and a cancel was sent, but the code keeps going instead of stopping. |  |
| 0 Requested | `0` | final | The Razzia (raid) is requested to start almost immediately. pending_command_id holds the id of the state 0 command. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `!host` | 0 Seeded, no decision | This side does not own the decision for the action, so it only keeps the seeded defaults. |  |  | `he_StartRazzia.c:30` |
| 1 | Record filled, action_state 0 | create | `!building_found` | -1 sent, no return | The target building no longer exists, so the handler asks for the raid to be cancelled. | `cancel_sent = 1` | `gm_StartFilteredEntitySearch` `gm_AddTime` `cm_SendSetHE` | `he_StartRazzia.c:31` |
| 2 | Record filled, action_state 0 | create |  | 0 Requested | The target building exists and the raid is started. | `requested_state = 0` | `gm_StartFilteredEntitySearch` `gm_AddTime` `cm_SendSetHE` | `he_StartRazzia.c:36` |
| 3 | -1 sent, no return | automatic |  | 0 Requested | Because of the missing return a start request follows the cancel request. | `requested_state = 0` | `gm_AddTime` `cm_SendSetHE` | `he_StartRazzia.c:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `host` | input | bool | 1 |  | flags & 2 at +0x78 of the action record: this peer created the action. Set only on the peer that issued the create request. Requesters put bit 2 in the request (for example amt_SendAction0x45.c:51); cm_ExCreateEvent.c:39-42 replaces it by bit 4 (replica) on a networked client that runs the create command without a status cell, and cm_ExecCommand passes a status cell only for commands this client queued itself (cm_IsQueuedCommandComplete.c:142-147). Without a network socket (cm_ExCreateEvent.c:30) the bit stays as requested. Only records with this bit run the decision part of the handler. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, f_ac) returned a building. |
| `cancel_sent` | output | bool | 0 |  | 1 when cm_SendSetHE(-1) was sent before the state 0 request. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartRazzia` | C source | RELOC | GOLDTL `0x0054e2d0` | [`he_StartRazzia.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartRazzia.c) |

## Notes

- Create handler registered for action kind 0x44; the per-step handler is he_RunRazzia, which owns the states after this decision.
- Lines 30 to 37: the missing-building branch has no return, so both cm_SendSetHE(-1) and cm_SendSetHE(0) are sent, in that order. Which one he_RunRazzia sees last depends on command processing outside this file.
