# Action 0x9a: create decision

Generated from [`data/actions/he-start-action0x9a.json`](../../data/actions/he-start-action0x9a.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Create handler of action kind 0x9a. When he_HasNoActiveAction0x9a allows it the record is first requested into state 0 one day ahead; a cancel request is sent in every case.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-action0x9a)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 3 | `((HE_ACTION_RECORD*) rec)->action_state` |

Not yet reviewed by a second reader.

![Action 0x9a: create decision](../../svg/actions/he-start-action0x9a.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 requested, due in 24 hours" as s1
    state "-1 Cancel requested" as s2
    [*] --> s0
    s0 --> s1: create [no_active_0x9a]
    s0 --> s2: create
    s1 --> s2
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 requested, due in 24 hours | `0` | choice | No action of this kind is active for the pair yet, so this one is scheduled to live for a day. |  |
| -1 Cancel requested | `-1` | final | The handler always ends by asking for the action to be cancelled; the action has no behavior of its own beyond existing. pending_command_id and the return value are the id of the cancel command. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `no_active_0x9a` | 0 requested, due in 24 hours | Nothing of this kind is active for this actor and target, so the record is first kept alive for one day. | `state0_sent = 1`<br>`requested_state = 0` | `he_HasNoActiveAction0x9a` `gm_AddTime` `cm_SendSetHE` | `he_StartAction0x9a.c:16` |
| 1 | Record filled, action_state 0 | create |  | -1 Cancel requested | An action of this kind is already active, so the new record is cancelled straight away. | `requested_state = -1` | `cm_SendSetHE` | `he_StartAction0x9a.c:23` |
| 2 | 0 requested, due in 24 hours | automatic |  | -1 Cancel requested | The cancel request is also sent after the one day request; the record seems to serve only as a cooldown marker. | `requested_state = -1` | `cm_SendSetHE` | `he_StartAction0x9a.c:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:118). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `no_active_0x9a` | input | bool | 1 |  | he_HasNoActiveAction0x9a(f_ac, record of f_b0) != 0. |
| `state0_sent` | output | bool | 0 |  | 1 when cm_SendSetHE(0) was sent with due time now + 24 hours. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAction0x9a` | C source | RELOC | GOLDTL `0x005776a0` | [`he_StartAction0x9a.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x9a.c) |

## Notes

- Create handler registered for action kind 0x9a; the per-step handler is he_FreeActionEvent154Thunk, which owns the states after this decision.
- The cancel at line 23 is unconditional. With the per-step handler being a free thunk the action seems to exist only as a one day marker that he_HasNoActiveAction0x9a can find; how the two queued requests are ordered against the due time is decided outside this file.
- Not present in the GOLD function table.
