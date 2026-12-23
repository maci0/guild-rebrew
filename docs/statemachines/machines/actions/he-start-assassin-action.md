# Assassin: create decision (kind 0x99)

Generated from [`data/actions/he-start-assassin-action.json`](../../data/actions/he-start-assassin-action.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Assassin action (kind 0x99)](action-assassin.md)

Create handler of the assassin action. A house may run one assassin at a time; otherwise the action requests an ASSASSIN character and is armed. Create step of the parent machine action-assassin.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-assassin-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 3 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Assassin: create decision (kind 0x99)](../../svg/actions/he-start-assassin-action.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Untouched (hold flag)" as s1
    state "Cancel sent and freed" as s2
    state "0 Requested∶ assassin ordered" as s3
    [*] --> s0
    s0 --> s1: create [hold]
    s0 --> s2: create [house_has_assassin]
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
| Cancel sent and freed | `-1` | final | The house already has an assassin under way, so the new order is discarded and the player is told. Text 0x3ff7 goes to the acting house; cm_SendSetHE(-1) and he_FreeAction run in the same call. |  |
| 0 Requested: assassin ordered | `0` | final | The assassin has been ordered: a new ASSASSIN character is being spawned and the per-step handler takes over a minute later. Stamps +0x44 and +0x52 = now, due + 1 minute, f_cc = command id of cm_SendAllocCharacter(0xd, f_b0, -1, 0x2d, 0, 0, "ASSASSIN"). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `hold` | 0 Untouched (hold flag) | The record is flagged as on hold, so this side skips the whole setup. |  |  | `he_StartAssassinAction.c:23` |
| 1 | Record filled, action_state 0 | create | `house_has_assassin` | Cancel sent and freed | Each house may have only one assassin contract at a time; the extra one is refused with a message. | `requested_state = -1`<br>`freed = 1` | `he_StartHandlungSearch` `he_fn_Handlung` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` `he_FreeAction` | `he_StartAssassinAction.c:27` |
| 2 | Record filled, action_state 0 | create |  | 0 Requested: assassin ordered | The contract is accepted and the game asks for the assassin character to be created. | `requested_state = 0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` `cm_SendAllocCharacter` `cm_SendSetHE` | `he_StartAssassinAction.c:42` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78 of the action record. The handler returns at once when it is set. |
| `house_has_assassin` | input | bool | 0 |  | Another kind 0x99 record of the same house exists. |
| `freed` | output | bool | 0 |  | 1 when the handler called he_FreeAction on the record. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAssassinAction` | C source | RELOC | GOLDTL `0x00576b40` | [`he_StartAssassinAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAssassinAction.c) |

## Notes

- Create handler registered for action kind 0x99; the per-step handler is he_RunAssassinAction, which owns the states after this decision.
