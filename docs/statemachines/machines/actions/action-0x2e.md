# Drohen (threaten), kind 0x2e (HE_DROHEN)

Generated from [`data/actions/action-0x2e.json`](../../data/actions/action-0x2e.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

One character (+0xb0) threatens another (+0xac). Kind 0x2e, HE_DROHEN (to threaten) in he_ActionNames. The create handler lowers the victim's favor toward the threatener by 20, tells a player victim (text 0x175a), records crime 0x13 by the threatener against the victim and sets the due time 48 hours ahead. The dispatch handler then posts message 0x175d to the threatener and cancels the record, which is freed on the following dispatch.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x2e)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 11 | `((HE_ACTION_RECORD*) u)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Drohen (threaten), kind 0x2e (HE_DROHEN)](../../svg/actions/action-0x2e.svg)

```mermaid
stateDiagram-v2
    state "Not created" as s0
    state "0 Waiting for notice time" as s1
    state "-1 Cancelled" as s2
    state "-2 Owner invalid" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [!flag2]
    s0 --> s1: create [a_found && b_found]
    s0 --> s2: create [!(a_found && b_found)]
    any_state --> s3: cancel
    s2 --> s4: tick
    s3 --> s4: tick
    s1 --> s1: tick [replica]
    s1 --> s1: tick [!cmd_done]
    s1 --> s2: tick [!(a_found && b_found)]
    s1 --> s2: tick [flag2]
    s1 --> s2: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not created |  | initial | Slot not yet filled by he_CreateEventFromRequest. |  |
| 0 Waiting for notice time | `0` | normal | The threat has been made and its after-effect runs for 48 hours after creation (gm_AddTime(+0x52, 0x30, 0, 0)). |  |
| -1 Cancelled | `-1` | normal | The notice has been given, or one of the two characters was missing. Set through cm_SendSetHE(-1). The next dispatch frees the record. |  |
| -2 Owner invalid | `-2` | normal | Written by he_CancelInvalidBuildingAction (kind 0x2e is in its list for a dead owner). |  |
| Freed |  | final | The threat is closed. The lowered relation and the crime record stay; only the action is removed. he_FreeAction cleared the slot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not created | create | `!flag2` | 0 Waiting for notice time | This peer did not create the threat (kind 0x2e is HE_DROHEN, to threaten, in he_ActionNames), so it applies no penalty and records no crime. Without flags & 2 the create handler only sets pending_command_id = -1. The record stays in state 0 with the due time from the request. |  |  | `he_StartAction0x2e:12` |
| 1 | Not created | create | `a_found && b_found` | 0 Waiting for notice time | The threat takes effect at creation: the victim (+0xac) likes the threatener (+0xb0) 20 points less, crime 0x13 is put on record and the follow-up notice is scheduled 48 hours ahead. Posts message 0x175a to the victim when its entity_state is 6 or 7. | `relation_delta = -20`<br>`crime_recorded = 1` | `gm_AddTime` `cm_SendSetHE` `cm_RequestCopyEntityData` `he_PostEntityMessage` `gm_TryRecordCrime` | `he_StartAction0x2e:19` |
| 2 | Not created | create | `!(a_found && b_found)` | -1 Cancelled | One of the two characters no longer exists, so the action is called off at once (due_time = now, cm_SendSetHE(-1)). The code does not return here and continues into the normal path with a null entity pointer; see notes. |  | `cm_SendSetHE` | `he_StartAction0x2e:15` |
| 3 | any state | cancel |  | -2 Owner invalid | The owner of the threat is gone or dead, so the threatener gets no notice. |  |  | `he_CancelInvalidBuildingAction:41` |
| 4 | -1 Cancelled | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_HandleAction0x2e:35` |
| 5 | -2 Owner invalid | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_HandleAction0x2e:35` |
| 6 | 0 Waiting for notice time | tick | `replica` | 0 Waiting for notice time | This peer only holds a copy of the threat. It posts no notice and waits for the driving peer to end it. |  |  | `he_HandleAction0x2e:8` |
| 7 | 0 Waiting for notice time | tick | `!cmd_done` | 0 Waiting for notice time | Waits for the pending command. |  |  | `he_HandleAction0x2e:11` |
| 8 | 0 Waiting for notice time | tick | `!(a_found && b_found)` | -1 Cancelled | One of the two characters has vanished since creation, so the action is called off without the notice. |  | `cm_SendSetHE` | `he_HandleAction0x2e:18` |
| 9 | 0 Waiting for notice time | tick | `flag2` | -1 Cancelled | The waiting time is over. The threatener gets the notice, text 0x175d (icon 0x5fa), and the action ends; due_time = now + 1 minute, cm_SendSetHE(-1). | `notice_posted = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` `cm_SendSetHE` | `he_HandleAction0x2e:26` |
| 10 | 0 Waiting for notice time | tick |  | -1 Cancelled | The waiting time is over and the action ends. This peer does not post the notice because flags & 2 is clear. |  | `gm_AddTime` `cm_SendSetHE` | `he_HandleAction0x2e:30` |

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
| `a_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the threatened character. |
| `b_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb0) found the character who threatens. |
| `relation_delta` | output | int | 0 |  | Change of the victim's favor toward the threatener, requested through cm_RequestCopyEntityData. |
| `crime_recorded` | output | bool | 0 |  | gm_TryRecordCrime(0x13, ...) was called: the threat is on record as a crime. |
| `notice_posted` | output | bool | 0 |  | Message 0x175d was posted to the character who threatens. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAction0x2e` | C source | RELOC | GOLDTL `0x0054b150` | [`he_StartAction0x2e.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x2e.c) |
| `he_HandleAction0x2e` | C source | RELOC | GOLDTL `0x0054b2b0` | [`he_HandleAction0x2e.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleAction0x2e.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- The name comes from he_ActionNames (he_ActionNames:1), index 46. he_CancelInvalidBuildingAction lists 0x2e among the kinds cancelled when the owner's health is 0 or less.
- he_StartAction0x2e:15-18 sends cm_SendSetHE(-1) when an entity is missing but has no return, so it also sends cm_SendSetHE(0) and reads the missing entity. The machine models the -1 as the result; the real outcome with a null entity is not defined by the source.
- cm_SendSetHE changes action_state on every peer through cm_ExSetHE after the command round trip. The machine applies it at once.
- Create handler registered for action kind 0x2e; the per-step handler is he_HandleAction0x2e, which owns the states after this decision.
- he_StartAction0x2e:15-22: after cm_SendSetHE(-1) for a missing entity there is no return, so cm_SendSetHE(0) is sent as well and the entity pointers are read while one is null. The function status is RELOC in all three clients, so this is the shipped behavior.
