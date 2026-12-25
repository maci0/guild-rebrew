# Betriebspruefung (business inspection) action (kind 0x64)

Generated from [`data/actions/action-betriebs-pruefung.json`](../../data/actions/action-betriebs-pruefung.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs a Betriebspruefung (business inspection), kind 0x64. The inspector entity (+0xac) walks to the building (+0xb0), the building is checked for bad mood and for a matching object with condition below 0x50, a fine goes from the building owner to the action owner when the check fails, and the inspector walks back. Kind 0x64 is HE_BETRIEBS_PRUEFUNG (business inspection) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-betriebs-pruefung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Betriebspruefung (business inspection) action (kind 0x64)](../../svg/actions/action-betriebs-pruefung.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Send inspector" as s1
    state "1 Inspect on arrival" as s2
    state "2 Send inspector back" as s3
    state "-1 Cancelled (not handled)" as s4
    state "-2 Owner invalid" as s5
    state "Record freed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    any_state --> s5: cancel
    any_state --> s4: abort
    any_state --> s6: tick [!refs_ok]
    s5 --> s6: tick
    s4 --> s4: tick
    s1 --> s2: tick
    s2 --> s2: tick [walking]
    s2 --> s3: tick [violation]
    s2 --> s3: tick
    s3 --> s6: tick
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Send inspector | `0` | normal | An inspection of the business was ordered. The inspector has not left yet. |  |
| 1 Inspect on arrival | `1` | normal | The inspector is on his way to the business or has just arrived. On arrival the business is judged. |  |
| 2 Send inspector back | `2` | normal | The verdict is given. The inspector still has to be released and sent back. |  |
| -1 Cancelled (not handled) | `-1` | normal | No case handles -1. The record stays until a lookup fails or the framework writes -2. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Send inspector | Due time = now + 2 minutes. Sets bit 0x800 at building+0x5a when the building exists. |  | `gm_StartFilteredEntitySearch` `gm_AddTime` `cm_RequestChangeBits` | `he_AllocBetriebsPruefung:7` |
| 1 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x64 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | any state | abort |  | -1 Cancelled (not handled) | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 3 | any state | tick | `!refs_ok` | Record freed | The inspector, the building or the building's owner no longer exists, so the inspection is dropped. |  | `he_FreeAction` | `he_RunBetriebsPruefung:20` |
| 4 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunBetriebsPruefung:20` |
| 5 | -1 Cancelled (not handled) | tick |  | -1 Cancelled (not handled) | The switch has no case for -1. |  |  | `he_RunBetriebsPruefung:23` |
| 6 | 0 Send inspector | tick |  | 1 Inspect on arrival | Assigns the record to the inspector's entity slot, cancels his actions, starts the walk to the building. Due time = now + 10 minutes. |  | `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `he_RunBetriebsPruefung:39` |
| 7 | 1 Inspect on arrival | tick | `walking` | 1 Inspect on arrival | Due time = now + 4 minutes, state stays 1. |  |  | `he_RunBetriebsPruefung:46` |
| 8 | 1 Inspect on arrival | tick | `violation` | 2 Send inspector back | Fine = gm_CalculateGebaeudeValue(building, 100) * f * 0.07. Text 0x1a75 to the action owner and 0x1a77 to the building owner, each only for entity type 6 or 7. | `fined = 1` | `gm_GetEntityMood` `gm_QueryEntities` `gm_CalculateGebaeudeValue` `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` `he_MessageBoxQuickjump` | `he_RunBetriebsPruefung:86` |
| 9 | 1 Inspect on arrival | tick |  | 2 Send inspector back | Text 0x1a76 to the action owner, 0x1a78 to the building owner. | `passed = 1` | `gm_GetEntityMood` `gm_QueryEntities` `he_PostEntityMessage` `he_MessageBoxQuickjump` | `he_RunBetriebsPruefung:64` |
| 10 | 2 Send inspector back | tick |  | Record freed | The inspector is done and walks back. Clears the slot assignment and walks him to the place stored in +0xb4 and +0xb8, then frees the record. |  | `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_FreeAction` | `he_RunBetriebsPruefung:100` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest | The create handler runs once when the record is allocated, with action_state = 0. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler. he_RunDueActions calls it when the record's due time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | Before a dispatch the framework sets action_state = -2 and due time = now when the owner entity slot no longer matches, is type 0xf, or (for listed kinds) has health <= 0. |
| `abort` | cm_SendSetHE(-1) from another function | Another function sets action_state = -1 through cm_SendSetHE(-1, rec) or a direct write (he_AssignActionSlot). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `refs_ok` | input | bool | 1 |  | Inspector entity (+0xac) and building (+0xb0) exist and the building has an owner slot (slot_index != 0xffff). |
| `walking` | input | bool | 0 |  | character_instance+0x128 != 0: the inspector is still moving. |
| `violation` | input | bool | 0 |  | (100 - gm_GetEntityMood(building)) * 0.01 > 0.2, or gm_QueryEntities(0, 2, 7, 4, 0x1d) finds an object of this building with f_12 < 0x50. |
| `fined` | output | bool | 0 |  | cm_RequestTransferCurrencyNoKill moved the fine (building value * mood deficit * 0.07) from the building owner to the action owner. |
| `passed` | output | bool | 0 |  | Texts 0x1a76 and 0x1a78 were posted: nothing found. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunBetriebsPruefung` | C source | RELOC | GOLDTL `0x00553cd0` | [`he_RunBetriebsPruefung.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunBetriebsPruefung.c) |
| `he_AllocBetriebsPruefung` | C source | RELOC | GOLDTL `0x00553c60` | [`he_AllocBetriebsPruefung.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocBetriebsPruefung.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- All state changes are direct writes; the handler never calls cm_SendSetHE and has no replica check.
- The create handler sets bit 0x800 at building+0x5a. The run handler never clears it; where it is cleared is outside these files.
- State -1 is not freed by this handler (he_RunBetriebsPruefung:19 tests only -2).
