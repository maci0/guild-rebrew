# Action 0x90: create decision

Generated from [`data/actions/he-start-action0x90.json`](../../data/actions/he-start-action0x90.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Action 0x90 fog of horror pulses](action-0x90-building-aura.md)

Create handler of action kind 0x90, the cemetery's "fog of horror". Only one such action may exist per target building; otherwise the action spawns a kind 0x91 action, the acting house pays action points and the action is armed. Create step of the parent machine action-0x90-building-aura.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-action0x90)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 3 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x90: create decision](../../svg/actions/he-start-action0x90.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Untouched (hold flag)" as s1
    state "-1 Cancel requested" as s2
    state "0 Requested" as s3
    [*] --> s0
    s0 --> s1: create [hold]
    s0 --> s2: create [other_exists]
    s0 --> s3: create
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 Untouched (hold flag) | `0` | final | The record is on hold, so the handler only resets action_state and leaves the rest alone. action_state was still rewritten to 0 at he_StartAction0x90:6. |  |
| -1 Cancel requested | `-1` | final | The building already has an action of this kind running, so the new one cancels itself. |  |
| 0 Requested | `0` | final | The action is running on the target building: its companion kind 0x91 action has been requested and the acting house has paid the cost in action points, which grows with the two level fields. Due time now + 5 minutes. f_b8 = 0, f_b4 and f_b0 are clamped to at most 2, the acting house loses (f_b4 + 2) * (f_b0 + 2) action points. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `hold` | 0 Untouched (hold flag) | The record is flagged as on hold, so this side skips the whole setup. |  |  | `he_StartAction0x90:7` |
| 1 | Record filled, action_state 0 | create | `other_exists` | -1 Cancel requested | Only one action of this kind may run per building; the newcomer is cancelled. | `requested_state = -1` | `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendSetHE` | `he_StartAction0x90:11` |
| 2 | Record filled, action_state 0 | create |  | 0 Requested | The cast goes ahead: the companion action that he_UpdateNecromancerFog runs is spawned and the caster pays action points. The exact spell name is not confirmed. The request sent with cm_SendCopyEntityData has kind 0x91 (the action run by he_UpdateNecromancerFog), code 0xa, this action's serial and f_b0. | `requested_state = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendCopyEntityData` `gm_ModifyHealth` `gm_AddTime` `cm_SendSetHE` | `he_StartAction0x90:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest:69). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78 of the action record. The handler returns at once when it is set. |
| `other_exists` | input | bool | 0 |  | Another kind 0x90 record with the same target (+0x10) exists. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAction0x90` | C source | RELOC | GOLDTL `0x0057a700` | [`he_StartAction0x90.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x90.c) |

## Notes

- Create handler registered for action kind 0x90; the per-step handler is he_RunAction0x90, which owns the states after this decision.
- Kind 0x90 is the cemetery's fog of horror (ordered in ui-d2-friedhof-fog-dialog with target +0x58, radius +0x5c and intensity +0x60); kind 0x91 is registered with he_StartNecromancerFog and he_UpdateNecromancerFog.
