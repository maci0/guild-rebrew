# Courtship: create decision (kind 0x41)

Generated from [`data/actions/he-start-courtship.json`](../../data/actions/he-start-courtship.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Werbung (courtship) action 0x41](action-courtship.md)

Create handler of the courtship (Werbung) action. It checks the pair, clears existing spouse links, rejects a suitor who is already being courted and seeds the step counters. Kind 0x41 is HE_WERBUNG (courtship) in he_ActionNames. Create step of the parent machine action-courtship.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-courtship)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Courtship: create decision (kind 0x41)](../../svg/actions/he-start-courtship.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Seeded, no decision" as s1
    state "-1 Cancel requested" as s2
    state "0 Requested∶ courtship running" as s3
    [*] --> s0
    s0 --> s1: create [!host]
    s0 --> s2: create [!valid_pair]
    s0 --> s2: create [suitor_is_courted]
    s0 --> s3: create
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 Seeded, no decision | `0` | final | This copy of the record is not the one that decides (flags & 2 clear), so the handler sets no timing and the record waits for the deciding side. flags & 2 clear: action_state 0 only. |  |
| -1 Cancel requested | `-1` | final | The Werbung (courtship) cannot start; the action cancels itself two minutes later. Due time now + 2 minutes. |  |
| 0 Requested: courtship running | `0` | final | The courtship is running: the number of courting steps and the random event scores are fixed, and the first step is due in one day. Due time now + 24 hours, f_56 = 8, f_58 = 0, byte +0xb8 = 0, byte +0xb9 = gm_CalcWerbungSteps(f_ac, f_b0), bytes +0xba and +0xbb = 0, pending_command_id = -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `!host` | 0 Seeded, no decision | This side does not own the decision for the action, so it only keeps the seeded defaults. |  |  | `he_StartCourtship.c:27` |
| 1 | Record filled, action_state 0 | create | `!valid_pair` | -1 Cancel requested | A partner is missing or both have the same gender, so no courtship is possible. | `requested_state = -1` | `gm_LookupEntityRecordById` `gm_AddTime` `cm_SendSetHE` | `he_StartCourtship.c:32` |
| 2 | Record filled, action_state 0 | create | `suitor_is_courted` | -1 Cancel requested | The suitor is already being courted by someone else, so the new courtship is refused. The spouse fields were already cleared at lines 36 to 49. | `requested_state = -1` | `gm_LookupEntityRecordById` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` `cm_SendSetHE` | `he_StartCourtship.c:54` |
| 3 | Record filled, action_state 0 | create |  | 0 Requested: courtship running | The pair is valid: old spouse links are cleared and the courtship begins. | `requested_state = 0` | `gm_LookupEntityRecordById` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` `gm_CalcWerbungSteps` `he_RollTripletEventScores` `cm_SendSetHE` | `he_StartCourtship.c:61` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `host` | input | bool | 1 |  | flags & 2 at +0x78 of the action record: this peer created the action. Set only on the peer that issued the create request. Requesters put bit 2 in the request (for example amt_SendAction0x45.c:51); cm_ExCreateEvent.c:38-41 replaces it by bit 4 (replica) on a networked client that runs the create command without a status cell, and cm_ExecCommand passes a status cell only for commands this client queued itself (cm_IsQueuedCommandComplete.c:142-147). Without a network socket (cm_ExCreateEvent.c:29) the bit stays as requested. Only records with this bit run the decision part of the handler. |
| `valid_pair` | input | bool | 1 |  | Both records found and their gender bytes differ. |
| `suitor_is_courted` | input | bool | 0 |  | A kind 0x41 record whose f_b0 equals the suitor's entity id exists. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartCourtship` | C source | RELOC | GOLDTL `0x0054c800` | [`he_StartCourtship.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartCourtship.c) |

## Notes

- Create handler registered for action kind 0x41; the per-step handler is he_RunCourtship, which owns the states after this decision.
- Lines 36 to 49 write -1 to field 0x5c (spouse_entity_id) of each party that has a spouse before the duplicate scan, so the links are cleared even when the action is then rejected.
- The duplicate scan includes the new record itself; it matches only when its f_b0 equals the suitor's own id.
