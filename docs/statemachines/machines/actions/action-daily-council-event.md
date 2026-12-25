# Daily office candidate event (action 0x86)

Generated from [`data/actions/action-daily-council-event.json`](../../data/actions/action-daily-council-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs every day at 17:00. While an Amt (public office) still wants applicants it spawns one or two candidate characters, waits for both spawn commands, files their applications and looks for the next office 5 minutes later. When no office is left it sleeps until 17:00 of the next day. The record never finishes by itself.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-daily-council-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 11 | `e->state (+0x70)` |

Reviewed: a second reader compared every transition with the code.

![Daily office candidate event (action 0x86)](../../svg/actions/action-daily-council-event.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Find office wanting applicants" as s1
    state "1 Wait for candidate spawns" as s2
    state "-1 Cancelled" as s3
    state "-2 Cancelled by framework" as s4
    state "Record freed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [replica]
    s0 --> s1: create
    any_state --> s4: cancel
    any_state --> s3: set-he-cancel
    s3 --> s5: tick
    s4 --> s5: tick
    s1 --> s1: tick [!replica && cmd_done && search_arg == 0]
    s1 --> s1: tick [!replica && cmd_done && !office_found]
    s1 --> s2: tick [!replica && cmd_done && 1]
    s2 --> s1: tick [!replica && cmd_done && (!slot1 || status1 != 0…]
    s2 --> s2: tick [!replica && cmd_done && 1]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The record was just allocated by he_CreateEventFromRequest and the create handler is about to run. |  |
| 0 Find office wanting applicants | `0` | normal | The event looks for an Amt (public office) that still wants applicants. |  |
| 1 Wait for candidate spawns | `1` | normal | Candidate characters were requested for the office. The event waits until both requests are answered. | [Office candidate spawn slot](action-daily-council-candidate-slot.md) |
| -1 Cancelled | `-1` | normal | The action is over or was cancelled. The next dispatch only cleans up and frees the record. |  |
| -2 Cancelled by framework | `-2` | normal | The framework cancelled the action because its owner entity is gone. The next dispatch cleans up and frees the record. |  |
| Record freed |  | final | The action record slot is empty again and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `replica` | 0 Find office wanting applicants | On a peer that does not drive the event nothing is set up. The record waits for state updates from the driving peer. |  |  | `he_AllocDailyCouncilEvent:3` |
| 1 | Record allocated | create |  | 0 Find office wanting applicants | The town will look for applicants for its vacant offices every day at 17:00. Due today at 17:00, or tomorrow when the current hour is 17 or later. +0xac = 0, +0xb0 = 0x1b, +0xb4 = +0xb8 = -1. | `search_arg = 27`<br>`slot1 = 0`<br>`slot2 = 0` | `gm_AddTime` `cm_SendSetHE` | `he_AllocDailyCouncilEvent:16` |
| 2 | any state | cancel |  | -2 Cancelled by framework | The framework found the owner entity of the record invalid before the dispatch and marks the action as cancelled. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | any state | set-he-cancel |  | -1 Cancelled | Another part of the game ends the event through a state update. No sender was found in the reviewed code. |  |  | `cm_ExSetHE:19` |
| 4 | -1 Cancelled | tick |  | Record freed | The handler sees a cancel value and releases the record. Nothing else happens in the game. |  | `he_FreeAction` | `he_RunDailyCouncilEvent:7` |
| 5 | -2 Cancelled by framework | tick |  | Record freed | The handler sees a cancel value and releases the record. Nothing else happens in the game. |  | `he_FreeAction` | `he_RunDailyCouncilEvent:7` |
| 6 | 0 Find office wanting applicants | tick | `!replica && cmd_done && search_arg == 0` | 0 Find office wanting applicants | Same reschedule as the next transition. Not reachable through the writers in these two functions. | `search_arg = 27`<br>`days_slept++` | `gm_AddTime` `cm_SendSetHE` | `he_RunDailyCouncilEvent:27` |
| 7 | 0 Find office wanting applicants | tick | `!replica && cmd_done && !office_found` | 0 Find office wanting applicants | No office wants applicants: due + 24 hours at 17:00, fields reset, cm_SendSetHE(0). | `days_slept++` | `amt_FindOfficeWantingApplicants` `gm_AddTime` `cm_SendSetHE` | `he_RunDailyCouncilEvent:39` |
| 8 | 0 Find office wanting applicants | tick | `!replica && cmd_done && 1` | 1 Wait for candidate spawns | Spawns one candidate and, in 2 of 3 cases, a second one for the office at +0xac. Due = now. | `slot1 = 1`<br>`slot2 = second_candidate` | `amt_FindOfficeWantingApplicants` `amt_SpawnOfficeCandidate` `gm_RandomMod` `cm_SendSetHE` | `he_RunDailyCouncilEvent:90` |
| 9 | 1 Wait for candidate spawns | tick | `!replica && cmd_done && (!slot1 \|\| status1 != 0) && (!slot2 \|\| status2 != 0)` | 0 Find office wanting applicants | Every candidate who was created applies for the office; then the next office is looked for. Both commands are resolved (n == 2). Due in 5 minutes. | `applications += (slot1 && status1 == 1) + (slot2 && status2 == 1)`<br>`slot1 = 0`<br>`slot2 = 0` | `cm_GetCommandStatus` `cm_GetCommandResult` `amt_PurchaseOfficeApplication` `gm_AddTime` `cm_SendSetHE` | `he_RunDailyCouncilEvent:82` |
| 10 | 1 Wait for candidate spawns | tick | `!replica && cmd_done && 1` | 1 Wait for candidate spawns | At least one command still pending. Due = now, cm_SendSetHE(1) again. | `applications += (slot1 && status1 == 1) + (slot2 && status2 == 1)`<br>`slot1 = slot1 && status1 == 0`<br>`slot2 = slot2 && status2 == 0` | `cm_GetCommandStatus` `cm_GetCommandResult` `amt_PurchaseOfficeApplication` `cm_SendSetHE` | `he_RunDailyCouncilEvent:90` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_AllocDailyCouncilEvent() | Create handler called from he_CreateEventFromRequest. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler, made when gm_GameTime has passed the record's due time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | The framework sets action_state = -2 and due_time = now when the owner entity slot is no longer valid. |
| `set-he-cancel` | cm_ExSetHE with mode -1 | Another function cancels the record. The handler itself never sends -1. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): the record is a replica on a peer that does not drive the action. |
| `cmd_done` | input | bool | 1 |  | pending_command_id (+0x84) is -1 or cm_GetCommandStatus(pending_command_id) != 0. |
| `search_arg` | internal | int | 27 |  | +0xb0: argument of amt_FindOfficeWantingApplicants. Every writer in these two functions stores 0x1b. |
| `office_found` | input | bool | 1 |  | amt_FindOfficeWantingApplicants(+0xb0) returned a nonzero office (stored at +0xac). |
| `second_candidate` | input | bool | 1 |  | gm_RandomMod(3) != 0: a second candidate is spawned. amt_SpawnOfficeCandidate returns -1 instead of a command id when amt_GetRankLimits fails (amt_SpawnOfficeCandidate:8); the slot then counts as resolved, which the model ignores (slot1 = 1 always). |
| `status1` | input | int | 1 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus of the first spawn command (+0xb4). |
| `status2` | input | int | 1 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus of the second spawn command (+0xb8). |
| `slot1` | internal | bool | 0 |  | +0xb4 != -1: first spawn command outstanding. |
| `slot2` | internal | bool | 0 |  | +0xb8 != -1: second spawn command outstanding. |
| `applications` | output | int | 0 |  | Calls of amt_PurchaseOfficeApplication (candidate applies for the office). |
| `days_slept` | output | int | 0 |  | Times the event rescheduled itself to 17:00 of the next day. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDailyCouncilEvent` | C source | RELOC | GOLDTL `0x0055aca0` | [`he_RunDailyCouncilEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDailyCouncilEvent.c) |
| `he_AllocDailyCouncilEvent` | C source | RELOC | GOLDTL `0x0055ac00` | [`he_AllocDailyCouncilEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocDailyCouncilEvent.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Sub-machines

- [Office candidate spawn slot](action-daily-council-candidate-slot.md): One of the two candidate command slots (+0xb4, +0xb8) of the daily office candidate event. A slot holds the id of an amt_SpawnOfficeCandidate command until the command finishes, then files the application and returns to -1.

## Notes

- he_RunDailyCouncilEvent and he_AllocDailyCouncilEvent are RELOC in GOLDTL; the C bodies are the evidence.
- The name DailyCouncilEvent is the reconstruction's. The code only shows office applicant handling through amt_FindOfficeWantingApplicants, amt_SpawnOfficeCandidate and amt_PurchaseOfficeApplication.
- 0x1b is the highest office type the search covers. amt_FindOfficeWantingApplicants (amt_FindOfficeWantingApplicants:1, RELOC) clamps its argument to 0x1b and walks the office types downward to 1, returning the first whose slot (amt_FindOfficeSlotByType) has status 3 and field +0xc at most 1, or 0. Office types 0x1c and above, which include the Zunft offices 0x1e to 0x21, are never filled this way. +0xb0 is never lowered, so every pass starts again at type 0x1b.
