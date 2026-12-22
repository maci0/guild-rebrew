# Heimsuchung: create decision (kind 0x88)

Generated from [`data/actions/he-start-action0x88.json`](../../data/actions/he-start-action0x88.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Heimsuchung (haunting) action](action-heimsuchung.md)

Create handler of the Heimsuchung (haunting) action. A house may haunt a given target only once at a time; otherwise the acting house pays f_b8 action points and the action is armed. Create step of the parent machine action-heimsuchung.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-action0x88)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Heimsuchung: create decision (kind 0x88)](../../svg/actions/he-start-action0x88.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Untouched (hold flag)" as s1
    state "-1 Cancel requested" as s2
    state "0 Requested" as s3
    [*] --> s0
    s0 --> s1: create [hold]
    s0 --> s2: create [duplicate]
    s0 --> s2: create [f_b4_missing]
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
| -1 Cancel requested | `-1` | final | The Heimsuchung (haunting) does not start; the action cancels itself. |  |
| 0 Requested | `0` | final | The haunting is running against the target and the acting house has paid its cost in action points. Due time now + 1 minute; the acting house loses f_b8 action points. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `hold` | 0 Untouched (hold flag) | The record is flagged as on hold, so this side skips the whole setup. |  |  | `he_StartAction0x88.c:23` |
| 1 | Record filled, action_state 0 | create | `duplicate` | -1 Cancel requested | The house is already haunting this target, so the second cast is refused and the house is told (text 0x4096). Text 0x4096 goes to the acting house. | `requested_state = -1` | `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendSetHE` `io_FormatTextBuffer` `he_PostEntityMessage` | `he_StartAction0x88.c:27` |
| 2 | Record filled, action_state 0 | create | `f_b4_missing` | -1 Cancel requested | The request carries no f_b4 reference (what it identifies is unknown), so the cast is cancelled. | `requested_state = -1` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` `cm_SendSetHE` | `he_StartAction0x88.c:44` |
| 3 | Record filled, action_state 0 | create |  | 0 Requested | The haunting begins: the caster pays f_b8 action points and the first step is due in a minute. | `requested_state = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` `cm_SendSetHE` `gm_ModifyHealth` | `he_StartAction0x88.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78 of the action record. The handler returns at once when it is set. |
| `duplicate` | input | bool | 0 |  | Another kind 0x88 record of the same house with the same f_b0 exists. |
| `f_b4_missing` | input | bool | 0 |  | Whether the request lacks its +0xb4 reference (value -1). What that reference identifies is unknown; without it the haunting is refused. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAction0x88` | C source | RELOC | GOLDTL `0x00578380` | [`he_StartAction0x88.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x88.c) |

## Notes

- Create handler registered for action kind 0x88; the per-step handler is he_RunHeimsuchung, which owns the states after this decision.
