# Furcht einfloessen (instill fear), kind 0x4b (HE_FURCHT_EINFLOESSEN)

Generated from [`data/actions/action-0x4b.json`](../../data/actions/action-0x4b.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

One character (+0xac) instills fear in another (+0xb0). Kind 0x4b, HE_FURCHT_EINFLOESSEN (to instill fear) in he_ActionNames. The create handler sets the due time 24 hours ahead and posts message 0x1d64 with that time to the affected character. When the time comes the dispatch handler cancels the record with a delay of 2 minutes and the next dispatch frees it. The record marks the 24 hours; what the fear changes is not in these handlers.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x4b)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 12 | `((HE_ACTION_RECORD*) u)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Furcht einfloessen (instill fear), kind 0x4b (HE_FURCHT_EINFLOESSEN)](../../svg/actions/action-0x4b.svg)

```mermaid
stateDiagram-v2
    state "Not created" as s0
    state "0 Waiting" as s1
    state "-1 Cancelled" as s2
    state "-2 Owner invalid" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [replica]
    s0 --> s2: create [flag2 && !(a_found && b_found)]
    s0 --> s1: create [flag2]
    s0 --> s1: create
    any_state --> s3: cancel
    s1 --> s1: tick [!cmd_done]
    s1 --> s2: tick [flag2]
    s1 --> s1: tick
    s2 --> s2: tick [!cmd_done]
    s2 --> s4: tick
    s3 --> s3: tick [!cmd_done]
    s3 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not created |  | initial | The action does not exist yet. A request for this kind has not been turned into a record. |  |
| 0 Waiting | `0` | normal | The fear lasts for one day. Nothing happens in this handler until due_time = creation time + 24 hours. |  |
| -1 Cancelled | `-1` | normal | The action has ended or was called off. It only waits for the next dispatch to be removed. |  |
| -2 Owner invalid | `-2` | normal | Kind 0x4b is in the dead-owner list of he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The action is over. Its record slot is cleared and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not created | create | `replica` | 0 Waiting | This peer only mirrors the action. It announces nothing and waits for the driving peer. |  |  | `he_StartAction0x4b:8` |
| 1 | Not created | create | `flag2 && !(a_found && b_found)` | -1 Cancelled | One of the two characters does not exist, so the action is called off before anything is announced. |  | `gm_AddTime` `gm_LookupEntityRecordById` `cm_SendSetHE` | `he_StartAction0x4b:16` |
| 2 | Not created | create | `flag2` | 0 Waiting | The affected character, if it belongs to a player (entity_state 6 or 7), is told who acts against it and until when: due_time = now + 24 hours, message 0x1d64 (icon 0x5fb), cm_SendSetHE(0). | `announced = b_player` | `gm_AddTime` `gm_LookupEntityRecordById` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_StartAction0x4b:21` |
| 3 | Not created | create |  | 0 Waiting | The action is scheduled 24 hours ahead without an announcement from this peer. |  | `gm_AddTime` `cm_SendSetHE` | `he_StartAction0x4b:26` |
| 4 | any state | cancel |  | -2 Owner invalid | The owning character no longer exists or has died, so the framework calls the action off before the handler runs. |  |  | `he_CancelInvalidBuildingAction:41` |
| 5 | 0 Waiting | tick | `!cmd_done` | 0 Waiting | Waits for the pending command. |  |  | `he_HandleAction0x4b:3` |
| 6 | 0 Waiting | tick | `flag2` | -1 Cancelled | The 24 hours are over. The action ends and is removed 2 minutes later (cm_SendSetHE(-1)). What else happens at that time is not in this handler. |  | `gm_AddTime` `cm_SendSetHE` | `he_HandleAction0x4b:10` |
| 7 | 0 Waiting | tick |  | 0 Waiting | Without flags & 2 the handler does nothing and the record stays due. |  |  | `he_HandleAction0x4b:10` |
| 8 | -1 Cancelled | tick | `!cmd_done` | -1 Cancelled | The command gate is checked before the state switch. |  |  | `he_HandleAction0x4b:3` |
| 9 | -1 Cancelled | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_HandleAction0x4b:18` |
| 10 | -2 Owner invalid | tick | `!cmd_done` | -2 Owner invalid | A command sent earlier has not been confirmed yet, so the handler waits and changes nothing. |  |  | `he_HandleAction0x4b:3` |
| 11 | -2 Owner invalid | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_HandleAction0x4b:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest() | The create handler runs once with action_state = 0. |
| `tick` | dispatch from he_RunDueActions() | One call of the dispatch handler after due_time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework finds the owner entity gone or dead and writes action_state = -2 with due_time = now. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): this peer holds a copy of the record and does not drive it. |
| `flag2` | input | bool | 1 |  | flags & 2 (+0x78): this peer created the action. Set only on the peer that issued the create request. Requesters put bit 2 in the request (for example amt_SendAction0x45:13); cm_ExCreateEvent:19-22 replaces it by bit 4 (replica) on a networked client that runs the create command without a status cell, and cm_ExecCommand passes a status cell only for commands this client queued itself (cm_ExecCommand:77-82). Without a network socket (cm_ExCreateEvent:10) the bit stays as requested. The handlers post messages and send state changes only when it is set. |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or cm_GetCommandStatus(pending_command_id) != 0. |
| `a_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the character who instills the fear. |
| `b_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb0) found the affected character. |
| `b_player` | input | bool | 1 |  | The affected character's entity_state is 6 or 7, the condition for posting message 0x1d64. |
| `announced` | output | bool | 0 |  | Message 0x1d64 was posted to the +0xb0 entity (only when its entity_state is 6 or 7). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAction0x4b` | C source | RELOC | GOLDTL `0x005502d0` | [`he_StartAction0x4b.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x4b.c) |
| `he_HandleAction0x4b` | C source | RELOC | GOLDTL `0x005503f0` | [`he_HandleAction0x4b.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleAction0x4b.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- The name comes from he_ActionNames (he_ActionNames:1), index 75. The message uses the string str_NACHRICHTEN_HS_20.
- The dispatch handler tests flags & 2, not flags & 4. A record without flags & 2 stays in state 0 until cm_ExSetHE delivers -1 from the driving peer or the framework writes -2.
- cm_SendSetHE takes effect through cm_ExSetHE after the command round trip; the machine applies it at once.
- Create handler registered for action kind 0x4b; the per-step handler is he_HandleAction0x4b, which owns the states after this decision.
