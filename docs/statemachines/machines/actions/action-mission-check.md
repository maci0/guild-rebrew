# Mission check action (0x4c)

Generated from [`data/actions/action-mission-check.json`](../../data/actions/action-mission-check.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x4c. Polls the mission job of the action's house in gm_MissionJobs. When the mission condition holds it marks the job, then asks for system message 8 (the mission result) once no other mission message is active, and follows the command status of that request. Kind 0x4c is HE_MISSION_SUPERVISOR (mission supervisor) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-mission-check)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 16 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Mission check action (0x4c)](../../svg/actions/action-mission-check.svg)

```mermaid
stateDiagram-v2
    state "0 Watch condition" as s0
    state "1 Condition met, wait for message slot" as s1
    state "2 System message requested" as s2
    state "-1 / -2 Cancelled" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s4: tick [!mission_selected]
    s0 --> s0: tick [!job_found]
    s1 --> s1: tick [!job_found]
    s2 --> s2: tick [!job_found]
    s3 --> s3: tick [!job_found]
    s0 --> s1: tick [job_flag == 0 && before_22 && condition_met]
    s0 --> s0: tick
    s1 --> s2: tick [job_flag == 1 && before_22 && !other_mission_ac…]
    s1 --> s1: tick
    s2 --> s2: tick [cmd_status == 0]
    s2 --> s0: tick [cmd_status == 1]
    s2 --> s1: tick
    s3 --> s4: tick
    s0 --> s3: cancel
    s1 --> s3: cancel
    s2 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Watch condition | `0` | initial | The game watches whether the house has met its mission condition. he_StartMissionCheck sets this state, +0xac = -1 and the first check 10 minutes after the start time. |  |
| 1 Condition met, wait for message slot | `1` | normal | The house has met its mission condition. The result message waits until it is before 22:00 and no other mission message is being shown. |  |
| 2 System message requested | `2` | normal | The mission result message has been requested and the action waits to learn whether it was delivered. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The mission is no longer being watched. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `!mission_selected` | Freed | No mission selected: the action is freed in any state. |  | `he_FreeAction` | `he_RunMissionCheck.c:41` |
| 1 | 0 Watch condition | tick | `!job_found` | 0 Watch condition | The house has no mission job right now. The check is tried again in 30 minutes. | `delay_minutes = 30` | `gm_AddTime` | `he_RunMissionCheck.c:52` |
| 2 | 1 Condition met, wait for message slot | tick | `!job_found` | 1 Condition met, wait for message slot | The house has no mission job right now. The check is tried again in 30 minutes. | `delay_minutes = 30` | `gm_AddTime` | `he_RunMissionCheck.c:52` |
| 3 | 2 System message requested | tick | `!job_found` | 2 System message requested | The house has no mission job right now. The check is tried again in 30 minutes. | `delay_minutes = 30` | `gm_AddTime` | `he_RunMissionCheck.c:52` |
| 4 | -1 / -2 Cancelled | tick | `!job_found` | -1 / -2 Cancelled | The job lookup runs before the state switch, so a cancelled action without a job is not freed. | `delay_minutes = 30` | `gm_AddTime` | `he_RunMissionCheck.c:52` |
| 5 | 0 Watch condition | tick | `job_flag == 0 && before_22 && condition_met` | 1 Condition met, wait for message slot | The house has just fulfilled its mission condition. The job is marked so the result can be announced. | `job_flag = 1`<br>`delay_minutes = 1` | `gm_CheckMissionCondition` `gm_AddTime` | `he_RunMissionCheck.c:61` |
| 6 | 0 Watch condition | tick |  | 0 Watch condition | The mission condition is not fulfilled yet (or it is too late in the day). The action looks again in 10 minutes. | `delay_minutes = 10` | `gm_AddTime` | `he_RunMissionCheck.c:64` |
| 7 | 1 Condition met, wait for message slot | tick | `job_flag == 1 && before_22 && !other_mission_active` | 2 System message requested | The house has met its mission condition and the result is now announced. cm_RequestSysMessage(8, {job entity}) is sent and its command id stored in +0xac. | `delay_minutes = 1` | `gm_AddTime` `cm_RequestSysMessage` | `he_RunMissionCheck.c:72` |
| 8 | 1 Condition met, wait for message slot | tick |  | 1 Condition met, wait for message slot | The mission result cannot be announced yet, because it is 22:00 or later or another mission message is active. The next try is 1 hour and 1 minute later (1 minute is added first, then 1 hour). | `delay_minutes = 61` | `gm_AddTime` | `he_RunMissionCheck.c:76` |
| 9 | 2 System message requested | tick | `cmd_status == 0` | 2 System message requested | The result message has not been handled yet. The action asks again in a minute. | `delay_minutes = 1` | `cm_GetCommandStatus` `gm_AddTime` | `he_RunMissionCheck.c:81` |
| 10 | 2 System message requested | tick | `cmd_status == 1` | 0 Watch condition | Status 1: back to watching, next check 24 hours later. | `delay_minutes = 1441` | `cm_GetCommandStatus` `gm_AddTime` | `he_RunMissionCheck.c:85` |
| 11 | 2 System message requested | tick |  | 1 Condition met, wait for message slot | Any other status: retry the message in 30 minutes. | `delay_minutes = 31` | `cm_GetCommandStatus` `gm_AddTime` | `he_RunMissionCheck.c:89` |
| 12 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeAction` | `he_RunMissionCheck.c:92` |
| 13 | 0 Watch condition | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMissionCheck.c:92` |
| 14 | 1 Condition met, wait for message slot | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMissionCheck.c:92` |
| 15 | 2 System message requested | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMissionCheck.c:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunMissionCheck(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mission_selected` | input | bool | 1 |  | gm_SelectedMissionIndex (as char) is greater than -1. |
| `job_found` | input | bool | 1 |  | One of the 128 gm_MissionJobs entries is used and belongs to the house's entity. |
| `before_22` | input | bool | 1 |  | Hour word of gm_GameTime is below 0x16. |
| `condition_met` | input | bool | 0 |  | gm_CheckMissionCondition(job) is nonzero. |
| `job_flag` | internal | int | 0 | 0..1 | Byte +0x20 of the job record: 1 after the condition was met. |
| `other_mission_active` | input | bool | 0 |  | gm_ActiveMissionEntityId is not -1. |
| `cmd_status` | input | int | 0 | 0 = pending, 1 = 1, 2 = other | cm_GetCommandStatus of the system message request stored in +0xac. |
| `delay_minutes` | output | int | 0 |  | Minutes added to the due time at +0x52 by the last tick (hours counted as 60). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMissionCheck` | C source | RELOC | GOLDTL `0x005754e0` | [`he_RunMissionCheck.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMissionCheck.c) |
| `he_StartMissionCheck` | C source | RELOC | GOLDTL `0x00575470` | [`he_StartMissionCheck.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartMissionCheck.c) |

## Notes

- job_flag is never reset in this function. Byte +0x20 of the job record returns to 0 when gm_AllocMissionJob.c:28/35 creates a job, when gm_ResetMissionEntry (RELOC, GOLDTL 0x004b3c00) runs from gm_TransferDynastyEstate for cm_ExChangePlayerIdentity (the player continues as another character), and when the whole job is zeroed by d2_FinishHistoryMissionDialog.c:66 (single player mission end, through d2_HandleMissionTurnEnd) or by gm_ClearMissionJobs and gm_ClearMissionTable. ls_LoadMissionJobs restores it from a save game.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x0056d0e0 and GOLDDETL 0x0055b440 have the same size (524 bytes).
