# Ernten (harvest) action

Generated from [`data/actions/he-update-ernten.json`](../../data/actions/he-update-ernten.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x28: a worker harvests one plant of a building's plant map. he_StartErnten claims the plant and binds the worker; he_UpdateErnten then steps action_state 0 to 3, one state per call, with the due time at +0x52 setting the waits. Kind 0x28 is HE_ERNTEN (harvest) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-ernten)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 14 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Ernten (harvest) action](../../svg/actions/he-update-ernten.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Wait for claim, start script" as s1
    state "1 Set harvest duration" as s2
    state "2 Harvest done, end script" as s3
    state "3 Collect crop" as s4
    state "-1 / -2 End requested" as s5
    state "Freed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: start [start_ok]
    s0 --> s6: start
    s1 --> s6: step [!(building_ok && plant_ok && worker_ok && claim…]
    s2 --> s6: step [!(building_ok && plant_ok && worker_ok && claim…]
    s3 --> s6: step [!(building_ok && plant_ok && worker_ok && claim…]
    s4 --> s6: step [!(building_ok && plant_ok && worker_ok && claim…]
    s5 --> s6: step [!(building_ok && plant_ok && worker_ok && claim…]
    s1 --> s1: step [!cmd_done]
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s6: step
    s5 --> s6: step
    any_state --> s5: cancel
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not run yet. |  |
| 0 Wait for claim, start script | `0` | normal | The worker has been assigned to the plant. The game waits until the server confirms that the plant is reserved, then starts the harvesting animation script if the field is visible. |  |
| 1 Set harvest duration | `1` | normal | The harvest has begun. This step computes how long the work takes from the plant's growth stage. |  |
| 2 Harvest done, end script | `2` | normal | The working time is over. The harvesting animation is replaced by the finishing animation. |  |
| 3 Collect crop | `3` | normal | The crop is put into the building's storage, the plant is released and the worker is freed for the next job. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The harvest job is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `start_ok` | 0 Wait for claim, start script | Binds the worker to the action, sends the plant claim (lookup mode 1) and stores the command id in +0xc0. Due time is now plus 1 second. |  | `gm_AddTime` `gm_StartFilteredEntitySearch` `plt_FindRecordById` `gm_LookupEntityRecordById` `gm_QueryEntities` `he_AssignActionSlot` `cm_SendChainRecordLookup` | `he_StartErnten.c:49` |
| 1 | Created | start |  | Freed | The worker cannot harvest this plant, so the job is dropped. The building, plant or worker is missing, the plant is already claimed (+0x10 != -1) or the worker's task_state is already 0x28. When the building exists but the plant is missing or claimed, a found worker is first released with he_AssignActionSlot(building, 0, worker, 0); a worker already busy with task 0x28 is left bound. | `result = 3` | `gm_AddTime` `gm_StartFilteredEntitySearch` `plt_FindRecordById` `gm_LookupEntityRecordById` `he_AssignActionSlot` `he_FreeAction` | `he_StartErnten.c:67` |
| 2 | 0 Wait for claim, start script | step | `!(building_ok && plant_ok && worker_ok && claim_ok)` | Freed | A lookup failed or the plant is claimed by another action. The worker slot is released if the worker and building still exist. | `result = 3` | `he_AssignActionSlot` `he_FreeAction` | `0x00566085` |
| 3 | 1 Set harvest duration | step | `!(building_ok && plant_ok && worker_ok && claim_ok)` | Freed | A lookup failed or the plant is claimed by another action. The worker slot is released if the worker and building still exist. | `result = 3` | `he_AssignActionSlot` `he_FreeAction` | `0x00566085` |
| 4 | 2 Harvest done, end script | step | `!(building_ok && plant_ok && worker_ok && claim_ok)` | Freed | A lookup failed or the plant is claimed by another action. The worker slot is released if the worker and building still exist. | `result = 3` | `he_AssignActionSlot` `he_FreeAction` | `0x00566085` |
| 5 | 3 Collect crop | step | `!(building_ok && plant_ok && worker_ok && claim_ok)` | Freed | A lookup failed or the plant is claimed by another action. The worker slot is released if the worker and building still exist. | `result = 3` | `he_AssignActionSlot` `he_FreeAction` | `0x00566085` |
| 6 | -1 / -2 End requested | step | `!(building_ok && plant_ok && worker_ok && claim_ok)` | Freed | A lookup failed or the plant is claimed by another action. The worker slot is released if the worker and building still exist. | `result = 3` | `he_AssignActionSlot` `he_FreeAction` | `0x00566085` |
| 7 | 0 Wait for claim, start script | step | `!cmd_done` | 0 Wait for claim, start script | Claim command not acknowledged yet. |  |  | `0x00565b72` |
| 8 | 0 Wait for claim, start script | step |  | 1 Set harvest duration | If the building scene is the current 3D context, loads Ernten_start_<plant>_<building>.esc and stores its id in +0xb4. Otherwise sets +0xc0 to -1. Next call after 1 second. | `script_running = in_scene` | `evt_LoadScript` `evt_CallScriptFunction` `gm_AddTime` | `0x00565e70` |
| 9 | 1 Set harvest duration | step |  | 2 Harvest done, end script | The worker harvests the plant, and a further grown plant takes longer. +0xc0 is set to -1 and the due time to now plus gm_AddTime(0, growth stage * object prototype value_022 * 0.25, 0). |  | `gm_AddTime` | `0x00565d11` |
| 10 | 2 Harvest done, end script | step |  | 3 Collect crop | Stops the start script if +0xb4 is not -1, loads Ernten_end_<plant>_<building>.esc when in scene. Next call after 10 minutes. | `script_running = in_scene` | `evt_RequestScriptExit` `evt_LoadScript` `evt_CallScriptFunction` `gm_AddTime` | `0x00565e70` |
| 11 | 3 Collect crop | step |  | Freed | Releases the plant (lookup with type 0 and serial -1), adds 1 << (stage - 1) units of the crop to the storage object 0x2a, queues a new kind 0x28 action for one neighbouring plant of the same type with at least the same stage, releases the worker slot. | `result = 1` | `cm_SendChainRecordLookup` `cm_SendSellObjekt` `cm_SendCopyEntityData` `he_AssignActionSlot` `he_FreeAction` | `0x0056603d` |
| 12 | -1 / -2 End requested | step |  | Freed | Resends the plant lookup with mode 0 and this action's serial, then frees. Unlike the other exits it does not release the worker slot. | `result = 2` | `cm_SendChainRecordLookup` `he_FreeAction` | `0x00566072` |
| 13 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `0x00565b5a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | start handler | The start handler runs once when the record is created. |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_ok` | input | bool | 1 |  | he_StartErnten: building, plant and worker found, plant unclaimed, worker task_state not 0x28. |
| `building_ok` | input | bool | 1 |  | gm_StartFilteredEntitySearch finds the building (+0xac). |
| `plant_ok` | input | bool | 1 |  | plt_FindRecordById finds the plant record (+0xb8). |
| `worker_ok` | input | bool | 1 |  | gm_LookupEntityRecordById finds the worker (+0xb0). |
| `claim_ok` | input | bool | 1 |  | Plant field +0x10 is -1 or equals this action's serial. |
| `cmd_done` | input | bool | 1 |  | cm_GetCommandStatus(+0xc0) is nonzero. |
| `in_scene` | input | bool | 0 |  | d3_CurrentContextIndex equals the building's scene slot. |
| `script_running` | internal | bool | 0 |  | A harvest gfx script id is stored in +0xb4. |
| `result` | output | int | 0 | 0 = running, 1 = harvested, 2 = cancelled, 3 = aborted | How the action ended. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateErnten` | native disassembly | RELOC | GOLDTL `0x00565ab0` | [`he_UpdateErnten.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateErnten.c) |
| `he_StartErnten` | C source | RELOC | GOLDTL `0x00565980` | [`he_StartErnten.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartErnten.c) |

## Notes

- he_UpdateErnten was NEAR_MATCHING at the time in GOLDTL and GOLDDETL and SIZE_MISMATCH in GOLD. The transitions were checked against the GOLDTL disassembly at 0x00565ab0 (jump table at 0x005660b0, index action_state + 2). The C body in he_UpdateErnten.c shows the same control flow.
- States 0 and 2 share the tail at 0x00565e37 that copies gm_GameTime to +0x52, calls gm_AddTime and increments action_state.
- script_running is a simplification: the script id is only stored when the script file exists and loads.
- Registered in he_RegisterActionHandlers.c:189 as kind 0x28.
