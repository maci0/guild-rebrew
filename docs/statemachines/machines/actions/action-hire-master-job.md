# Hire master (kind 7) action

Generated from [`data/actions/action-hire-master-job.json`](../../data/actions/action-hire-master-job.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 7, which hires staff for the job index at +0xac into the building at +0x10. State 1 waits for the due time, checks that the building slot can pay the wage and requests a worker. State 2 waits for the request, assigns the job, pays the wage, moves the new character into the building and either loops back to state 1 for the next hire or frees the record. Kind 0x07 is HE_MEISTER_EINSTELLEN (hire a master) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-hire-master-job)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 15 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Hire master (kind 7) action](../../svg/actions/action-hire-master-job.svg)

```mermaid
stateDiagram-v2
    state "0 Start" as s0
    state "1 Wait and request" as s1
    state "2 Wait for worker" as s2
    state "-1 / -2 Cancelled" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s1: tick
    s1 --> s1: tick [!due]
    s1 --> s4: tick [due && !building_found]
    s1 --> s4: tick [due && building_found && !can_pay]
    s1 --> s4: tick [due && building_found && can_pay && to_hire ≤ 0]
    s1 --> s2: tick [due && building_found && can_pay && to_hire ＞ 0]
    s2 --> s2: tick [!cmd_done]
    s2 --> s4: tick [cmd_done && !worker_created]
    s2 --> s4: tick [cmd_done && worker_created && !building_found]
    s2 --> s1: tick [cmd_done && worker_created && building_found &&…]
    s2 --> s4: tick [cmd_done && worker_created && building_found &&…]
    s3 --> s4: tick
    s0 --> s3: cancel
    s1 --> s3: cancel
    s2 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Start | `0` | initial | A building has ordered new staff and the first hire is 15 minutes away. he_InitAction0x07Kugel set the due time +0x52 to the start time +0x44 plus 15 minutes. |  |
| 1 Wait and request | `1` | normal | Waits for the hiring delay, then checks that the building owner can pay the wage and requests the new employee. |  |
| 2 Wait for worker | `2` | normal | Waits until the requested character exists, then gives it the job and pays the wage. |  |
| -1 / -2 Cancelled | `-1` | normal | The order for new staff was called off. The value -1 or -2 is set from outside this function; the next call frees the record. |  |
| Freed |  | final | The staff order is filled, failed or was cancelled. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Start | tick |  | 1 Wait and request | The first call only moves the action into its waiting state. |  |  | `he_RunHireMasterJob.c:118` |
| 1 | 1 Wait and request | tick | `!due` | 1 Wait and request | The hiring delay has not passed yet. |  |  | `he_RunHireMasterJob.c:66` |
| 2 | 1 Wait and request | tick | `due && !building_found` | Freed | The building no longer exists, so the hire is dropped. |  | `gm_StartFilteredEntitySearch` `he_FreeAction` | `he_RunHireMasterJob.c:71` |
| 3 | 1 Wait and request | tick | `due && building_found && !can_pay` | Freed | Quickjump message 0x5f2 with text 0x1a41 to the building slot entity. | `error = 1` | `gm_GetHireWage` `gm_AccumulateTyped2` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunHireMasterJob.c:91` |
| 4 | 1 Wait and request | tick | `due && building_found && can_pay && to_hire <= 0` | Freed | The building has all the staff it ordered (+0xb0 is 0 or less), so the hire action ends. |  | `he_FreeAction` | `he_RunHireMasterJob.c:112` |
| 5 | 1 Wait and request | tick | `due && building_found && can_pay && to_hire > 0` | 2 Wait for worker | The building asks for one new employee for the job at +0xac. cm_RequestAssignWorker(building, 1, 0, prototype byte 0x223 + job) is sent and its command id stored in +0xb8. The code falls through into case 0, which increments the state. |  | `cm_RequestAssignWorker` | `he_RunHireMasterJob.c:118` |
| 6 | 2 Wait for worker | tick | `!cmd_done` | 2 Wait for worker | The new character has not been created yet; keep waiting. |  | `cm_GetCommandStatus` | `he_RunHireMasterJob.c:121` |
| 7 | 2 Wait for worker | tick | `cmd_done && !worker_created` | Freed | Message 0x5f8 "Einwohnerlimit erreicht!" to the house. | `error = 2` | `cm_GetCommandResult` `he_PostEntityMessage` `he_FreeAction` | `he_RunHireMasterJob.c:134` |
| 8 | 2 Wait for worker | tick | `cmd_done && worker_created && !building_found` | Freed | The new employee exists but the building is gone, so nobody is given the job or paid. d2_BuildingUiRefreshNeeded = 1 and +0xbc = new character id were already written. |  | `gm_StartFilteredEntitySearch` `he_FreeAction` | `he_RunHireMasterJob.c:141` |
| 9 | 2 Wait for worker | tick | `cmd_done && worker_created && building_found && to_hire > 1` | 1 Wait and request | The new employee starts work and the building wants at least one more. The job goes into the character (+0x164, with +0x165 = 0), the house pays the wage and the character moves into the building. The next hire is due gm_RandomMod(10) + 10 minutes later. | `wage_notice = house_is_player && to_hire > 0`<br>`to_hire--`<br>`hired++` | `gm_GetHireWage` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestTransferCurrencyNoKill` `gm_QueryEntities` `cm_RequestChrMoveToUniverse` `gm_RandomMod` `gm_AddTime` | `he_RunHireMasterJob.c:214` |
| 10 | 2 Wait for worker | tick | `cmd_done && worker_created && building_found && to_hire <= 1` | Freed | Same as above for the last hire, then free. | `wage_notice = house_is_player && to_hire > 0`<br>`hired += to_hire > 0`<br>`to_hire = max(to_hire - 1, 0)` | `gm_GetHireWage` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestTransferCurrencyNoKill` `gm_QueryEntities` `cm_RequestChrMoveToUniverse` `he_FreeAction` | `he_RunHireMasterJob.c:210` |
| 11 | -1 / -2 Cancelled | tick |  | Freed | The hire was cancelled from outside; the record is freed. |  | `he_FreeAction` | `he_RunHireMasterJob.c:218` |
| 12 | 0 Start | cancel |  | -1 / -2 Cancelled | The hire is called off before it starts. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunHireMasterJob.c:216` |
| 13 | 1 Wait and request | cancel |  | -1 / -2 Cancelled | The hire is called off while the building waits to request the next employee. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunHireMasterJob.c:216` |
| 14 | 2 Wait for worker | cancel |  | -1 / -2 Cancelled | The hire is called off while the requested employee is being created, so no job is given and no wage paid. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunHireMasterJob.c:216` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunHireMasterJob(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `due` | input | bool | 0 |  | gm_CompareGameTime(+0x52, gm_GameTime) < 0. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0x10) finds the building. |
| `can_pay` | input | bool | 1 |  | gm_GetHireWage(slot, building type, job, -1) <= gm_AccumulateTyped2(slot). |
| `cmd_done` | input | bool | 0 |  | cm_GetCommandStatus(+0xb8) != 0. |
| `worker_created` | input | bool | 1 |  | cm_GetCommandResult(+0xb8) returned a record. |
| `house_is_player` | input | bool | 1 |  | The house slot kind is 6 or 7. Gates message 0x5f2 with text 0x1bb1. |
| `to_hire` | internal | int | 1 | 0.. | +0xb0: hires still wanted. Set by the creator of the action. |
| `hired` | output | int | 0 |  | Characters hired and paid. |
| `wage_notice` | output | bool | 0 |  | Message 0x5f2 with text 0x1bb1 (wage, new character, building) was posted to the house for the last hire. Only houses of slot kind 6 or 7 get it; the wage is paid either way. |
| `error` | output | int | 0 | 0 = none, 1 = cannot pay (text 0x1a41), 2 = Einwohnerlimit erreicht! (resident limit) | Why the action ended early. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHireMasterJob` | C source | RELOC | GOLDTL `0x0055cc80` | [`he_RunHireMasterJob.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHireMasterJob.c) |
| `he_InitAction0x07Kugel` | C source | RELOC | GOLDTL `0x0055cc40` | [`he_InitAction0x07Kugel.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x07Kugel.c) |

## Notes

- The loops over +0xb0 run for one element only (count < 1); the sibling action kind 6 (action-hire-worker-job) uses 12 counters.
- The move target in state 2 depends on +0xb4: 0 looks up the object with the building id in the building object list, -1 looks up object type 0xfd, any other value is used as the target id (he_RunHireMasterJob.c:181).
- In state 2 the retry delay is added to the existing +0x52 value without resetting it to the current game time (line 212).
- he_InitAction0x07Kugel is the registered start handler for kind 7 (he_RegisterActionHandlers.c:114) despite its name.
- GOLD 0x00554ab0 and GOLDDETL 0x00542e90 are the same function, status RELOC.
