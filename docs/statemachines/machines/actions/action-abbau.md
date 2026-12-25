# Abbau (mining) action

Generated from [`data/actions/action-abbau.json`](../../data/actions/action-abbau.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs HE_ABBAU (kind 3, mining a resource in a Betrieb, a workshop). While workers are assigned it burns down a work counter in steps of 5 game seconds and books one batch of the mined ware each time the counter reaches zero. When the last worker leaves it moves to state 2 and frees itself on the next dispatch unless a worker came back; it also frees itself when the building or the deposit is gone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-abbau)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Abbau (mining) action](../../svg/actions/action-abbau.svg)

```mermaid
stateDiagram-v2
    state "0 Created" as s0
    state "1 Mining" as s1
    state "2 No workers" as s2
    state "-2 Owner invalid" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s4: tick [!building_found]
    s0 --> s1: tick
    s1 --> s2: tick [workers == 0]
    s1 --> s4: tick [due && work_left ≤ 1 && !deposit_found]
    s1 --> s1: tick [due && work_left ≤ 1]
    s1 --> s1: tick [due]
    s1 --> s1: tick
    s2 --> s1: tick [workers ＞ 0]
    s2 --> s4: tick
    any_state --> s3: cancel
    s3 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Created | `0` | initial | The mining job was just ordered, but nobody has dug yet. he_StartAbbau loaded the work counter, set the favor bonus (+0xc4) and made the job due one time step after its start time. Its he_AssignActionSlot loop only reaches entities that already point at this record, for which the call changes nothing. |  |
| 1 Mining | `1` | normal | Workers present. Every 60 worked minutes the favor bonus is recomputed and worker fatigue is copied. |  |
| 2 No workers | `2` | normal | Both worker counts are zero. The next dispatch, normally the next game tick since the due time is not moved, frees the job unless a worker was assigned meanwhile. |  |
| -2 Owner invalid | `-2` | normal | The owner of the mining job no longer exists. The next dispatch releases the workers. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | Mining has stopped and the workers are free. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `!building_found` | Freed | Building +0xb8 no longer resolves: detach every entity whose assigned action is this record and free. |  | `he_AssignActionSlot` `he_FreeAction` | `he_RunAbbau:17` |
| 1 | 0 Created | tick |  | 1 Mining | First dispatch after creation: mining starts. |  |  | `he_RunAbbau:39` |
| 2 | 1 Mining | tick | `workers == 0` | 2 No workers | The last worker was taken off the job. Mining pauses. |  |  | `he_RunAbbau:42` |
| 3 | 1 Mining | tick | `due && work_left <= 1 && !deposit_found` | Freed | The batch is due but the deposit holds none of the ware. | `exhausted_msg = 1` | `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeAction` | `he_RunAbbau:83` |
| 4 | 1 Mining | tick | `due && work_left <= 1` | 1 Mining | Counter at or below zero: move min(prototype value_036, deposit quantity) units from +0xbc to +0xc0 and add value_022 to the counter. | `batches++`<br>`work_left = 3` | `cm_SendSellObjekt` `gm_AddTime` | `he_RunAbbau:114` |
| 5 | 1 Mining | tick | `due` | 1 Mining | The miners work on the current batch; more workers, better equipment and happier workers make it go faster. f_b0 -= worked minutes * (f_18 + 2 * f_14) * (1 + tech effect / 100 + favor bonus). due_time advances 5 seconds per loop pass. | `work_left--` | `gm_CalcElapsedWorkMinutes` `gm_AddTime` | `he_RunAbbau:78` |
| 6 | 1 Mining | tick |  | 1 Mining | The miners keep working. The next 5 second step is not due yet, so nothing is booked. |  |  | `he_RunAbbau:70` |
| 7 | 2 No workers | tick | `workers > 0` | 1 Mining | A worker was assigned again. Mining resumes. |  |  | `he_RunAbbau:130` |
| 8 | 2 No workers | tick |  | Freed | Nobody has taken up the work again, so the mining job is given up: the record is detached from all entities and freed. The node == 0 branch at he_RunAbbau:136 that would write -1 cannot run because he_RunAbbau:17 already returned. |  | `he_AssignActionSlot` `he_FreeAction` | `he_RunAbbau:139` |
| 9 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x03 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 10 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_AssignActionSlot` `he_FreeAction` | `he_RunAbbau:153` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_found` | input | bool | 1 |  | gm_ResolveEntityById found the building named by +0xb8. |
| `workers` | input | int | 1 | 0..8 | f_14 + f_18 (+0x14, +0x18): assigned worker counts. The work rate is f_18 + 2 * f_14. |
| `due` | input | bool | 1 |  | gm_CompareGameTime(action+0x52, gm_GameTime) < 0: at least one 5 second step is pending. |
| `deposit_found` | input | bool | 1 |  | gm_QueryEntities found ware +0xac in the source object +0xbc. |
| `work_left` | internal | int | 3 | 0.. | f_b0 (+0xb0): work units left for the current batch. Reloaded from the ware prototype value_022. The simulator burns one unit per step. |
| `batches` | output | int | 0 |  | Batches booked with cm_SendSellObjekt. |
| `exhausted_msg` | output | bool | 0 |  | 1 after message 0x1bb7 (deposit exhausted) went to the owner. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAbbau` | C source | RELOC | GOLDTL `0x00571240` | [`he_RunAbbau.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAbbau.c) |
| `he_StartAbbau` | C source | RELOC | GOLDTL `0x00571140` | [`he_StartAbbau.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAbbau.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- The file header comment in he_RunAbbau describes a ball flight machine and does not match this body. The model follows the code.
- State -1 is handled like -2 (he_RunAbbau:152) but has no reachable writer for this kind: he_RunAbbau:136 cannot run, and he_AssignActionSlot writes -1 directly only for kind 40 and sends it with cm_SendSetHE only for kinds 20, 21, 72, 73, 117, 140 and 161. It is left out of the state list.
- Kind 3 is not in the kind list of he_CancelInvalidBuildingAction, so the cancel event fires only when the owner slot no longer matches or has type 0xf, not on health <= 0.
- GOLD (0x00568e80) and GOLDDETL (0x005571f0) build from the same file.
