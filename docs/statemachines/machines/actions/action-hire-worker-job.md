# Hire worker (kind 6) action

Generated from [`data/actions/action-hire-worker-job.json`](../../data/actions/action-hire-worker-job.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 6, which hires workers into the building at +0x10. Twelve counters at +0xb0 hold how many hires are still wanted. The action loops through wait and request (1), wait for the new character and send it into the building (2), pay the wage and report (3), then back to 1 until all counters are zero. Kind 0x06 is HE_ARBEITER_EINSTELLEN (hire workers) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-hire-worker-job)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 20 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Hire worker (kind 6) action](../../svg/actions/action-hire-worker-job.svg)

```mermaid
stateDiagram-v2
    state "0 Start" as s0
    state "1 Wait and request" as s1
    state "2 Wait for worker" as s2
    state "3 Pay and report" as s3
    state "-1 / -2 Cancelled" as s4
    state "Freed" as s5
    [*] --> s0
    s0 --> s1: tick
    s1 --> s1: tick [!due]
    s1 --> s5: tick [due && !building_found]
    s1 --> s5: tick [due && building_found && !can_pay]
    s1 --> s5: tick [due && building_found && can_pay && to_hire ≤ 0]
    s1 --> s2: tick [due && building_found && can_pay && to_hire ＞ 0]
    s2 --> s2: tick [!cmd_done]
    s2 --> s5: tick [cmd_done && !worker_created]
    s2 --> s5: tick [cmd_done && worker_created && !building_found]
    s2 --> s3: tick [cmd_done && worker_created && building_found]
    s3 --> s5: tick [!building_found]
    s3 --> s1: tick [building_found && worker_found && to_hire ＞ 1]
    s3 --> s5: tick [building_found && worker_found && to_hire ≤ 1]
    s3 --> s1: tick [building_found && !worker_found && to_hire ＞ 0]
    s3 --> s5: tick [building_found && !worker_found && to_hire ≤ 0]
    s4 --> s5: tick
    s0 --> s4: cancel
    s1 --> s4: cancel
    s2 --> s4: cancel
    s3 --> s4: cancel
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Start | `0` | initial | A building has ordered workers and the first hire is 15 minutes away. he_StartHireWorkerJob set the due time +0x52 to the start time +0x44 plus 15 minutes. |  |
| 1 Wait and request | `1` | normal | Waits for the hiring delay, then checks that the building owner can pay the wage and requests one worker. |  |
| 2 Wait for worker | `2` | normal | Waits until the requested worker exists, then sends it into the building. |  |
| 3 Pay and report | `3` | normal | The worker has been sent to the building; the house pays the wage and gets the hire message. |  |
| -1 / -2 Cancelled | `-1` | normal | The order for workers was called off. The value -1 or -2 is set from outside this function; the next call frees the record. |  |
| Freed |  | final | The worker order is filled, failed or was cancelled. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Start | tick |  | 1 Wait and request | The first call only moves the action into its waiting state. |  |  | `he_RunHireWorkerJob.c:55` |
| 1 | 1 Wait and request | tick | `!due` | 1 Wait and request | The hiring delay has not passed yet. |  |  | `he_RunHireWorkerJob.c:58` |
| 2 | 1 Wait and request | tick | `due && !building_found` | Freed | The building no longer exists, so the hire is dropped. |  | `gm_StartFilteredEntitySearch` `he_FreeAction` | `he_RunHireWorkerJob.c:63` |
| 3 | 1 Wait and request | tick | `due && building_found && !can_pay` | Freed | Quickjump message 0x5f2 with text 0x1a40 to the building slot entity. | `error = 1` | `gm_GetHireWage` `gm_AccumulateTyped2` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunHireWorkerJob.c:81` |
| 4 | 1 Wait and request | tick | `due && building_found && can_pay && to_hire <= 0` | Freed | No hire is wanted any more, so the action ends. |  | `he_FreeAction` | `he_RunHireWorkerJob.c:92` |
| 5 | 1 Wait and request | tick | `due && building_found && can_pay && to_hire > 0` | 2 Wait for worker | The building asks for one new worker. cm_RequestAssignWorker(building, 0, byte +0xac, 0) is sent and its command id stored in +0xe4. The next call is one second later: gm_AddTime(t, 0, 0, 1). |  | `cm_RequestAssignWorker` `gm_AddTime` | `he_RunHireWorkerJob.c:97` |
| 6 | 2 Wait for worker | tick | `!cmd_done` | 2 Wait for worker | The new worker has not been created yet; keep waiting. |  | `cm_GetCommandStatus` | `he_RunHireWorkerJob.c:102` |
| 7 | 2 Wait for worker | tick | `cmd_done && !worker_created` | Freed | Message 0x5f2 with the string at s_6a625c to the house. | `error = 2` | `cm_GetCommandResult` `he_PostEntityMessage` `he_FreeAction` | `he_RunHireWorkerJob.c:117` |
| 8 | 2 Wait for worker | tick | `cmd_done && worker_created && !building_found` | Freed | The worker was created but the building is gone, so the action ends without paying. |  | `he_FreeAction` | `he_RunHireWorkerJob.c:123` |
| 9 | 2 Wait for worker | tick | `cmd_done && worker_created && building_found` | 3 Pay and report | The new worker exists and goes into the building. The character id is stored at +0xe8. If the target object +0xe0 is -1 it becomes the building's primary slot. The next call is one second later: (0, 0, 1). |  | `gm_FindBuildingPrimarySlot` `cm_RequestChrMoveToUniverse` `gm_AddTime` | `he_RunHireWorkerJob.c:137` |
| 10 | 3 Pay and report | tick | `!building_found` | Freed | The building no longer exists, so the action ends without paying. |  | `he_FreeAction` | `he_RunHireWorkerJob.c:145` |
| 11 | 3 Pay and report | tick | `building_found && worker_found && to_hire > 1` | 1 Wait and request | The house pays the new worker and the building wants more. The first nonzero counter goes down by one. A player house gets text 0x1bab (message 0x60c when the building owner has bit 0 of +0x1b4 set, see character-script-flag, else 0x5f2). The wage goes from the house to the worker and is added to +0x4c of the house table entry. The next hire follows after gm_RandomMod(10) + 0x1e minutes. | `to_hire--`<br>`hired++` | `gm_GetHireWage` `gm_FindBuildingOwner` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestTransferCurrencyNoKill` `gm_GetEntityTableEntry` `gm_RandomMod` `gm_AddTime` | `he_RunHireWorkerJob.c:216` |
| 12 | 3 Pay and report | tick | `building_found && worker_found && to_hire <= 1` | Freed | Last hire: the same payment, report and +0x4c bookkeeping as above, then free. | `hired += to_hire > 0`<br>`to_hire = max(to_hire - 1, 0)` | `gm_GetHireWage` `gm_FindBuildingOwner` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestTransferCurrencyNoKill` `gm_GetEntityTableEntry` `he_FreeAction` | `he_RunHireWorkerJob.c:210` |
| 13 | 3 Pay and report | tick | `building_found && !worker_found && to_hire > 0` | 1 Wait and request | Worker record not found: nothing is paid and no counter changes; retry from state 1. |  | `gm_RandomMod` `gm_AddTime` | `he_RunHireWorkerJob.c:216` |
| 14 | 3 Pay and report | tick | `building_found && !worker_found && to_hire <= 0` | Freed | The worker record is missing and no hire is wanted any more, so the action ends. |  | `he_FreeAction` | `he_RunHireWorkerJob.c:210` |
| 15 | -1 / -2 Cancelled | tick |  | Freed | The hire was cancelled from outside; the record is freed. |  | `he_FreeAction` | `he_RunHireWorkerJob.c:224` |
| 16 | 0 Start | cancel |  | -1 / -2 Cancelled | The hire is called off before it starts. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunHireWorkerJob.c:218` |
| 17 | 1 Wait and request | cancel |  | -1 / -2 Cancelled | The hire is called off while the building waits to request the next worker. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunHireWorkerJob.c:218` |
| 18 | 2 Wait for worker | cancel |  | -1 / -2 Cancelled | The hire is called off while the requested worker is being created. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunHireWorkerJob.c:218` |
| 19 | 3 Pay and report | cancel |  | -1 / -2 Cancelled | The hire is called off after the worker was sent to the building but before the wage was paid. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunHireWorkerJob.c:218` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunHireWorkerJob(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `due` | input | bool | 0 |  | gm_CompareGameTime(+0x52, gm_GameTime) < 0. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0x10) finds the building. |
| `can_pay` | input | bool | 1 |  | gm_GetHireWage(slot, building type, -1, 1) <= gm_AccumulateTyped2(slot). |
| `cmd_done` | input | bool | 0 |  | +0xe4 is not -1 and cm_GetCommandStatus(+0xe4) != 0. |
| `worker_created` | input | bool | 1 |  | cm_GetCommandResult(+0xe4) returned a record. |
| `worker_found` | input | bool | 1 |  | State 3: gm_LookupEntityRecordById(+0xe8) finds the new worker. |
| `to_hire` | internal | int | 2 | 0.. | Sum of the twelve counters at +0xb0. Set by the creator of the action; 2 is a simulator default. |
| `hired` | output | int | 0 |  | Workers paid and reported. |
| `error` | output | int | 0 | 0 = none, 1 = cannot pay (text 0x1a40), 2 = no character created (message 0x5f2) | Why the action ended early. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHireWorkerJob` | C source | RELOC | GOLDTL `0x0055c740` | [`he_RunHireWorkerJob.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHireWorkerJob.c) |
| `he_StartHireWorkerJob` | C source | RELOC | GOLDTL `0x0055c700` | [`he_StartHireWorkerJob.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartHireWorkerJob.c) |
| `he_RunHireWorkerJob` | C source | RELOC | GOLD `0x00554570` | [`GOLD.he_RunHireWorkerJob.c`](../../../../src/Develop/DieGildeAddOn/game/GOLD.he_RunHireWorkerJob.c) |

## Notes

- GOLD.he_RunHireWorkerJob.c (GOLD 0x00554570, RELOC) has the same body; the only difference from he_RunHireWorkerJob.c is the address annotation.
- State 2 returns without waiting when +0xe4 is -1 (he_RunHireWorkerJob.c:101); nothing in this function writes -1 there.
- The twelve counters are folded into one to_hire total; which counter is decremented does not change the control flow.
- GOLDDETL 0x00542990 is the same function, status RELOC.
