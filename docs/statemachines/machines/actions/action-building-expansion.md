# Build storage slots in a building (kind 0x12)

Generated from [`data/actions/action-building-expansion.json`](../../data/actions/action-building-expansion.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x12, which grows an object of a building (id at +0xac) step by step. Two hours after the start it adds one unit to the first size byte (+0x1c) per step while the counter at +0xb0 lasts, then to the second (+0x1d) while +0xb4 lasts, one step every 15 minutes, then reports to the owner and frees the record. Kind 0x12 is HE_LAGERSLOTS_BAUEN (build storage slots) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-building-expansion)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 13 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Build storage slots in a building (kind 0x12)](../../svg/actions/action-building-expansion.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Setup" as s1
    state "1 Growing" as s2
    state "-1 Cancelled" as s3
    state "-2 Owner invalid" as s4
    state "Record freed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    any_state --> s4: cancel
    any_state --> s3: abort
    s3 --> s5: tick
    s4 --> s5: tick
    s1 --> s2: tick
    s2 --> s2: tick [!due]
    s2 --> s5: tick [!object_found]
    s2 --> s5: tick [!building_found]
    s2 --> s2: tick [steps_a ＞ 0 && (steps_a ＞ 1 || steps_b != 0)]
    s2 --> s5: tick [steps_a == 1]
    s2 --> s2: tick [steps_b ＞ 1]
    s2 --> s5: tick
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Setup | `0` | normal | The extension was ordered. The first dispatch only arms the work phase. |  |
| 1 Growing | `1` | normal | Construction is under way. Every 15 minutes the object grows by one unit until both counters are used up. |  |
| -1 Cancelled | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Setup | Due time = start time (+0x44) + 2 hours. |  | `gm_AddTime` | `he_StartBuildingExpansion:4` |
| 1 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x12 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | any state | abort |  | -1 Cancelled | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 3 | -1 Cancelled | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunBuildingExpansion:105` |
| 4 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunBuildingExpansion:105` |
| 5 | 0 Setup | tick |  | 1 Growing | The first dispatch, two hours after the order, starts the work phase. |  |  | `he_RunBuildingExpansion:17` |
| 6 | 1 Growing | tick | `!due` | 1 Growing | The next building step is not due yet. |  |  | `he_RunBuildingExpansion:21` |
| 7 | 1 Growing | tick | `!object_found` | Record freed | The object that was being extended no longer exists, so the work is dropped. |  | `he_FreeAction` | `he_RunBuildingExpansion:25` |
| 8 | 1 Growing | tick | `!building_found` | Record freed | The building no longer exists, so the work is dropped. |  | `he_FreeAction` | `he_RunBuildingExpansion:30` |
| 9 | 1 Growing | tick | `steps_a > 0 && (steps_a > 1 \|\| steps_b != 0)` | 1 Growing | The builders finish one more storage slot (kind 0x12 is HE_LAGERSLOTS_BAUEN, build storage slots, in he_ActionNames). Adds 1 to object+0x1c when it is below the prototype limit (dimension_240, or dimension_242 for object type 0x116). Due time = now + 15 minutes. | `steps_a--` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_AddTime` | `he_RunBuildingExpansion:60` |
| 10 | 1 Growing | tick | `steps_a == 1` | Record freed | Last step of the first counter with nothing left in the second: the last unit is added to object+0x1c (when below the limit), then the owner gets text 0x1bba as in the final transition below and the record is freed. | `steps_a--`<br>`reported = 1` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_FindBuildingOwner` `gm_FindBuildingPrimarySlot` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunBuildingExpansion:100` |
| 11 | 1 Growing | tick | `steps_b > 1` | 1 Growing | The slots of the first kind are finished and the builders enlarge the storage in its second size. What separates the two sizes in the game is unknown. Adds 1 to object+0x1d when it is below dimension_241 (or dimension_242 for object type 0x116). | `steps_b--` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_AddTime` | `he_RunBuildingExpansion:60` |
| 12 | 1 Growing | tick |  | Record freed | Both counters are 0: text 0x1bba to the owner, message type 0x5f6, or 0x60b when the building owner has bit 0 of +0x1b4 set (master runs the business, see character-script-flag). Then he_FreeAction. | `steps_b = max(steps_b - 1, 0)`<br>`reported = 1` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_FindBuildingOwner` `gm_FindBuildingPrimarySlot` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunBuildingExpansion:100` |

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
| `due` | input | bool | 1 |  | gm_CompareGameTime(action+0x52, gm_GameTime) < 0. |
| `object_found` | input | bool | 1 |  | gm_ResolveEntityById found the object named by +0xac. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0x10) found the building. |
| `steps_a` | internal | int | 2 | 0..255 | Counter at +0xb0: remaining steps for size byte +0x1c. |
| `steps_b` | internal | int | 1 | 0..255 | Counter at +0xb4: remaining steps for size byte +0x1d. |
| `reported` | output | bool | 0 |  | Text 0x1bba was sent to the owner with a quick jump to the building. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunBuildingExpansion` | C source | RELOC | GOLDTL `0x0055fd10` | [`he_RunBuildingExpansion.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunBuildingExpansion.c) |
| `he_StartBuildingExpansion` | C source | RELOC | GOLDTL `0x0055fcd0` | [`he_StartBuildingExpansion.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartBuildingExpansion.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The initial counter values come from the request payload; the simulator defaults (2 and 1) are examples.
- The handler compares the due time itself in state 1 (he_RunBuildingExpansion:20) in addition to the framework check.
- No cm_SendSetHE and no replica check: every peer steps the record on its own.
