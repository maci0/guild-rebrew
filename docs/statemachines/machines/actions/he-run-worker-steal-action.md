# Worker steals from the workplace action (kind 0x34)

Generated from [`data/actions/he-run-worker-steal-action.json`](../../data/actions/he-run-worker-steal-action.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

One-shot action. A worker whose relation to the employer is -26 or worse removes one random item from the workplace storage and the house is told what was taken and its price. Kind 0x34 is HE_PERSONAL_STEHLEN (staff steals) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-worker-steal-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Worker steals from the workplace action (kind 0x34)](../../svg/actions/he-run-worker-steal-action.svg)

```mermaid
stateDiagram-v2
    state "0 Pending" as s0
    state "-1 / -2 End" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s1: cancel
    s1 --> s2: step
    s0 --> s2: step [employed && unhappy && storage_found && items ＞…]
    s0 --> s2: step
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Pending | `0` | initial | An unhappy employee is about to steal from the employer's storage. he_StartWorkerStealAction set the due time +0x52 to the start time +0x44. |  |
| -1 / -2 End | `-1` | normal | The action was cancelled or told to end; the next handler call only cleans up. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Pending | cancel |  | -1 / -2 End | The action is cancelled from outside before it finished its work. |  |  | `he_RunWorkerStealAction.c:37` |
| 1 | -1 / -2 End | step |  | Freed | A cancelled action is dropped without doing anything more. |  | `he_FreeAction` | `he_RunWorkerStealAction.c:39` |
| 2 | 0 Pending | step | `employed && unhappy && storage_found && items > 0` | Freed | The employee steals one random item from the storage and the employer is told what is missing and what it was worth. Random item: cm_SendSellObjekt(-1, storage id, item, 1, active town, 0), then text 0x1bb9 with the item and its season price (code 0x5f2, _NACHRICHTEN_HS_09). | `stolen = 1` | `gm_LookupEntityRecordById` `gm_GetEntityRelation` `gm_QueryEntities` `gm_FindBuildingPrimarySlot` `gm_NextEntityQueryMatch` `gm_RandomMod` `gm_GetSeasonPrice` `cm_SendSellObjekt` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunWorkerStealAction.c:64` |
| 3 | 0 Pending | step |  | Freed | No theft: the employee is gone or content enough, or the storage is missing or empty. |  | `gm_LookupEntityRecordById` `gm_GetEntityRelation` `gm_QueryEntities` `gm_FindBuildingPrimarySlot` `gm_NextEntityQueryMatch` `he_FreeAction` | `he_RunWorkerStealAction.c:90` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 or -2 | Something outside the handler (a cancel command or a cm_SendSetHE(-1) from another step) ends the action early. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `employed` | input | bool | 1 |  | The person at +0xac exists and has a home_building (workplace) record. |
| `unhappy` | input | bool | 1 |  | gm_GetEntityRelation(employer slot, person) <= -26. |
| `storage_found` | input | bool | 1 |  | The workplace has an object of type 0x2a or 0x116 (gm_QueryEntities(list, 2, 6, ..)). |
| `items` | input | int | 3 | 0..32 | Items found in that storage (at most 32 are listed). |
| `stolen` | output | bool | 0 |  | cm_SendSellObjekt removed one item. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunWorkerStealAction` | C source | RELOC | GOLDTL `0x00566950` | [`he_RunWorkerStealAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunWorkerStealAction.c) |

## Notes

- RELOC in GOLD 0x0055e670, GOLDTL 0x00566950 and GOLDDETL 0x0054c9e0.
- The item list buffer holds 32 pointers and the fill loop has no bound (he_RunWorkerStealAction.c:60).
