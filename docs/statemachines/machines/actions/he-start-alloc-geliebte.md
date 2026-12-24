# Geliebte: create decision (kind 0x6f)

Generated from [`data/actions/he-start-alloc-geliebte.json`](../../data/actions/he-start-alloc-geliebte.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Geliebte (lover) relationship, kind 0x6f (HE_GELIEBTE)](action-0x6f-geliebte.md)

Create handler of the Geliebte (lover) action. It rejects a missing or already taken target, otherwise marks the target and requests state 2. Kind 0x6f is HE_GELIEBTE (lover) in he_ActionNames. Create step of the parent machine action-0x6f-geliebte.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-alloc-geliebte)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Geliebte: create decision (kind 0x6f)](../../svg/actions/he-start-alloc-geliebte.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Untouched (hold flag)" as s1
    state "-1 Cancel requested" as s2
    state "2 Requested" as s3
    [*] --> s0
    s0 --> s1: create [hold]
    s0 --> s2: create [!target_found]
    s0 --> s2: create [target_taken]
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
| -1 Cancel requested | `-1` | final | The chosen character cannot become a Geliebte (lover); the action cancels itself a minute later. Due time now + 1 minute. |  |
| 2 Requested | `2` | final | The target is now marked as someone's lover and likes the owner more; the action continues in state 2 of its per-step handler. Target gets bit 0x800000, relation value 0x32 is applied from owner to target, f_b4 = 0, f_b8 = 2, f_bc = -1, due time now + 1 minute. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `hold` | 0 Untouched (hold flag) | The record is flagged as on hold, so this side skips the whole setup. |  | `gm_LookupEntityRecordById` | `he_StartAllocGeliebte:9` |
| 1 | Record filled, action_state 0 | create | `!target_found` | -1 Cancel requested | The chosen character no longer exists. | `requested_state = -1` | `gm_LookupEntityRecordById` `gm_AddTime` `cm_SendSetHE` | `he_StartAllocGeliebte:16` |
| 2 | Record filled, action_state 0 | create | `target_taken` | -1 Cancel requested | The chosen character is already somebody's lover. | `requested_state = -1` | `gm_LookupEntityRecordById` `gm_AddTime` `cm_SendSetHE` | `he_StartAllocGeliebte:20` |
| 3 | Record filled, action_state 0 | create |  | 2 Requested | The affair starts: the target is flagged as a lover and their opinion of the owner rises by 0x32. | `requested_state = 2` | `gm_LookupEntityRecordById` `gm_AddTime` `cm_SendLogAction` `cm_RequestChangeBits` `cm_RequestCopyEntityData` `cm_SendTraceEnd` `cm_SendSetHE` | `he_StartAllocGeliebte:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest:69). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78 of the action record. The handler returns at once when it is set. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(f_b0) returned a record. |
| `target_taken` | input | bool | 0 |  | Target field +0x1c8 has bit 0x800000. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAllocGeliebte` | C source | RELOC | GOLDTL `0x00556a20` | [`he_StartAllocGeliebte.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAllocGeliebte.c) |

## Notes

- Create handler registered for action kind 0x6f; the per-step handler is he_RunAction0x6f, which owns the states after this decision.
- The owner record (f_ac) is used at he_StartAllocGeliebte:26 without a null check.
- Addresses: GOLD 0x0054e9c0, GOLDDE 0x0054e770, GOLDTL 0x00556a20 and GOLDDETL 0x0053cdd0.
