# Entlassen (dismiss worker) action

Generated from [`data/actions/action-entlassen.json`](../../data/actions/action-entlassen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x31, Entlassen (dismissal of an employee). The create handler schedules the record one second ahead. The single dispatch detaches the worker at +0xac from the workplace, lowers the relation to the employer to -30, cancels the worker's current event and sends the worker to a public building, then frees the record. Kind 0x31 is HE_ENTLASSEN (dismiss) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-entlassen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 7 | `((HE_ACTION_RECORD*) event)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Entlassen (dismiss worker) action](../../svg/actions/action-entlassen.svg)

```mermaid
stateDiagram-v2
    state "Not created" as s0
    state "0 Pending dismissal" as s1
    state "-1 Worker invalid" as s2
    state "-2 Owner invalid" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    any_state --> s3: cancel
    s1 --> s2: tick [!worker_ok]
    s1 --> s4: tick [has_workplace]
    s1 --> s4: tick
    s2 --> s4: tick
    s3 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not created |  | initial | The action does not exist yet. A request for this kind has not been turned into a record. |  |
| 0 Pending dismissal | `0` | normal | The employee has been dismissed but still stands at the workplace for a moment. due_time = now + 1 second. |  |
| -1 Worker invalid | `-1` | normal | Written directly by the handler, without cm_SendSetHE. |  |
| -2 Owner invalid | `-2` | normal | The framework called the action off because the character it belongs to no longer exists. It waits to be removed. |  |
| Freed |  | final | The action is over. Its record slot is cleared and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not created | create |  | 0 Pending dismissal | The dismissal is queued to happen almost at once (one smallest time step later). |  | `gm_AddTime` | `he_InitEntlassen:3` |
| 1 | any state | cancel |  | -2 Owner invalid | The owning character no longer exists, so the framework calls the action off before the handler runs. Kind 0x31 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | 0 Pending dismissal | tick | `!worker_ok` | -1 Worker invalid | The worker no longer exists or is dead, so there is nobody to dismiss. The action marks itself ended and is removed on the next dispatch. |  |  | `he_HandleEntlassen:15` |
| 3 | 0 Pending dismissal | tick | `has_workplace` | Freed | The worker loses the job. Clears the worker's home_building (+0x16c) by attribute command. If the relation to the employer is above -30 it requests the difference down to -30. Then clears the assigned action, cancels the entity event and starts the walk tagged 'Entlassen'. | `dismissed = 1`<br>`sent_away = fallback_found` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `gm_GetEntityRelation` `cm_RequestCopyEntityData` `cm_RequestChangePlayerHe` `cm_RequestCancelEntityEvent` `gm_FindFallbackPublicBuilding` `ch_StartMovement` `he_FreeAction` | `he_HandleEntlassen:19` |
| 4 | 0 Pending dismissal | tick |  | Freed | The worker has no workplace on record, so only the current task is cancelled and the worker walks off to a public building. | `dismissed = 1`<br>`sent_away = fallback_found` | `cm_RequestChangePlayerHe` `cm_RequestCancelEntityEvent` `gm_FindFallbackPublicBuilding` `ch_StartMovement` `he_FreeAction` | `he_HandleEntlassen:43` |
| 5 | -1 Worker invalid | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_HandleEntlassen:57` |
| 6 | -2 Owner invalid | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_HandleEntlassen:57` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest() | The create handler runs once with action_state = 0. |
| `tick` | dispatch from he_RunDueActions() | One call of the dispatch handler after due_time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework finds the owner entity gone and writes action_state = -2 with due_time = now. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `worker_ok` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the worker and its health byte is not 0. |
| `has_workplace` | input | bool | 1 |  | The worker's home_building pointer is not 0. |
| `fallback_found` | input | bool | 1 |  | gm_FindFallbackPublicBuilding found a building to walk to. |
| `dismissed` | output | bool | 0 |  | The dismissal commands were sent. |
| `sent_away` | output | bool | 0 |  | ch_StartMovement toward the fallback building was started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_InitEntlassen` | C source | RELOC | GOLDTL `0x005660d0` | [`he_InitEntlassen.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitEntlassen.c) |
| `he_HandleEntlassen` | C source | RELOC | GOLDTL `0x00566110` | [`he_HandleEntlassen.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleEntlassen.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- he_InitEntlassen has a row in GOLDTL only (0x005660d0); he_HandleEntlassen is in all four clients (GOLD 0x0055de60, GOLDDE 0x0055dbe0, GOLDTL 0x00566110 and GOLDDETL 0x0054c220).
- The handler has no replica (flags & 4) check and no pending-command gate.
- States other than 0, -1 and -2 are ignored by the switch.
- ch_StartMovement gets mode 0 with the object id when gm_FindFallbackPublicBuilding returns an object, otherwise mode 1 with object -1.
