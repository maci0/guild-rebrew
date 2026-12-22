# Death pact: create decision (kind 0x8a)

Generated from [`data/actions/he-start-death-pact.json`](../../data/actions/he-start-death-pact.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Pakt mit dem Tod (death pact) collector walk, action 0x8a](action-death-pact.md)

Create handler of the death pact action. It collects up to five buildings of the acting house into the record and frees the record when none is found. Create step of the parent machine action-death-pact.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-death-pact)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 3 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Death pact: create decision (kind 0x8a)](../../svg/actions/he-start-death-pact.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Untouched (hold flag)" as s1
    state "Freed∶ no building" as s2
    state "0 Requested∶ pact running" as s3
    [*] --> s0
    s0 --> s1: create [hold]
    s0 --> s2: create [n_buildings == 0]
    s0 --> s3: create
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 Untouched (hold flag) | `0` | final | The record is on hold (a copy that must not decide for itself), so the handler leaves it alone and nothing happens in the game. |  |
| Freed: no building |  | final | The house owns no building the pact could use, so the action is discarded at once without any message. |  |
| 0 Requested: pact running | `0` | final | The death pact is active on up to five buildings of the house; the per-step handler starts a minute later. The list at +0xb4 is zero-terminated when shorter than 5, f_b0 = 0, due time now + 1 minute, pending_command_id = command id. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `hold` | 0 Untouched (hold flag) | The record is flagged as on hold, so this side skips the whole setup. |  |  | `0x00578e1a` |
| 1 | Record filled, action_state 0 | create | `n_buildings == 0` | Freed: no building | No matching building of the acting house was found, so there is nothing for the pact to work on. | `freed = 1` | `ai_CollectMatchingBuildings` `he_FreeAction` | `0x00578e55` |
| 2 | Record filled, action_state 0 | create |  | 0 Requested: pact running | The buildings the pact applies to are written into the record and the action is started. | `requested_state = 0` | `ai_CollectMatchingBuildings` `gm_AddTime` `cm_SendSetHE` | `0x00578e62` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78 of the action record. The handler returns at once when it is set. |
| `n_buildings` | input | int | 1 | 0..5 | Return value of ai_CollectMatchingBuildings(house record, 5, 4, 0, 0, 0, 5, rec + 0xb4). |
| `freed` | output | bool | 0 |  | 1 when the handler called he_FreeAction on the record. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartDeathPact` | native disassembly | NEAR_MATCHING | GOLDTL `0x00578e10` | [`he_StartDeathPact.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartDeathPact.c) |

## Notes

- Create handler registered for action kind 0x8a; the per-step handler is he_RunDeathPact, which owns the states after this decision.
- The C body is SIZE_MISMATCH in GOLDTL and GOLDDETL, so the transitions were read from GOLDTL 0x00578e10 (181 bytes, fully read). The C body shows the same control flow.
