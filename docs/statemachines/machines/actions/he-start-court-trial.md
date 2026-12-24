# Court trial: create decision (kind 0x2c)

Generated from [`data/actions/he-start-court-trial.json`](../../data/actions/he-start-court-trial.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Action 0x2c (HE_PROZESS) court trial filing](action-0x2c-prozess.md)

Create handler of the court trial (Prozess) action. It gives the trial a date one day ahead, rejects a second accusation by the same accuser at the same court and queues the trial behind trials already scheduled there. Kind 0x2c is HE_PROZESS (trial) in he_ActionNames. Create step of the parent machine action-0x2c-prozess.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-court-trial)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Court trial: create decision (kind 0x2c)](../../svg/actions/he-start-court-trial.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Seeded, no decision" as s1
    state "-1 Cancel requested" as s2
    state "0 Requested∶ trial scheduled" as s3
    [*] --> s0
    s0 --> s1: create [!host]
    s0 --> s2: create [same_accuser_trial]
    s0 --> s3: create [later_trial_exists]
    s0 --> s3: create
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 Seeded, no decision | `0` | final | This copy of the record is not the one that decides (flags & 2 clear), so it only gets its default timing and waits for the deciding side. flags & 2 clear: trial stamp +0xc5 = now + 24 hours, word +0xc9 = 0xa, dword +0xcb = 0, due time now. |  |
| -1 Cancel requested | `-1` | final | The accuser already has a trial pending at this court, so the new accusation is refused and the accuser is told so. Text 0x1bbe goes to the accuser. |  |
| 0 Requested: trial scheduled | `0` | final | The Prozess (trial) is on the court calendar and the crime record is marked as being tried. f_d4 = cm_RequestUpdateStraftatState(f_ac, f_b0, serial, 1). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `!host` | 0 Seeded, no decision | This side does not own the decision for the action, so it only keeps the seeded defaults. |  | `gm_LookupEntityRecordById` `gm_AddTime` | `he_StartCourtTrial.c:35` |
| 1 | Record filled, action_state 0 | create | `same_accuser_trial` | -1 Cancel requested | The same accuser already has a case at this court; the game refuses a second one and informs the accuser. | `requested_state = -1` | `gm_LookupEntityRecordById` `gm_AddTime` `he_StartHandlungSearch` `he_fn_Handlung` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_StartCourtTrial.c:45` |
| 2 | Record filled, action_state 0 | create | `later_trial_exists` | 0 Requested: trial scheduled | Other trials are already booked at this court, so this one is scheduled one day after the latest of them. Each later trial found pushes the stamp to that trial's stamp plus another 24 hours. | `queued_behind = 1`<br>`requested_state = 0` | `gm_LookupEntityRecordById` `gm_AddTime` `he_StartHandlungSearch` `he_fn_Handlung` `cm_RequestUpdateStraftatState` `cm_SendSetHE` | `he_StartCourtTrial.c:55` |
| 3 | Record filled, action_state 0 | create |  | 0 Requested: trial scheduled | The court is free: the trial keeps its default date of tomorrow at hour 10. | `requested_state = 0` | `gm_LookupEntityRecordById` `gm_AddTime` `he_StartHandlungSearch` `he_fn_Handlung` `cm_RequestUpdateStraftatState` `cm_SendSetHE` | `he_StartCourtTrial.c:60` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `host` | input | bool | 1 |  | flags & 2 at +0x78 of the action record: this peer created the action. Set only on the peer that issued the create request. Requesters put bit 2 in the request (for example amt_SendAction0x45.c:51); cm_ExCreateEvent.c:40-43 replaces it by bit 4 (replica) on a networked client that runs the create command without a status cell, and cm_ExecCommand passes a status cell only for commands this client queued itself (cm_IsQueuedCommandComplete.c:142-147). Without a network socket (cm_ExCreateEvent.c:31) the bit stays as requested. Only records with this bit run the decision part of the handler. |
| `same_accuser_trial` | input | bool | 0 |  | Another kind 0x2c record with the same court byte (+0xc4) and the same f_ac exists. |
| `later_trial_exists` | input | bool | 0 |  | Another kind 0x2c record at the same court has a trial stamp (+0xc5) that is not earlier than this one. |
| `queued_behind` | output | bool | 0 |  | 1 when the trial stamp was moved to an existing trial's stamp plus 24 hours. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartCourtTrial` | C source | RELOC | GOLDTL `0x0054aa70` | [`he_StartCourtTrial.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartCourtTrial.c) |

## Notes

- Create handler registered for action kind 0x2c; the per-step handler is he_RunAction0x2c, which owns the states after this decision.
- The scan visits records in slot order and returns on the first same-accuser hit, so a stamp push from an earlier record can precede the rejection. The model checks the rejection first.
