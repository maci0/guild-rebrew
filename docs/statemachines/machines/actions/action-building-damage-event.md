# Marauding mercenaries, kind 0x58 (HE_EVT_SOELDNER_MARODIEREN)

Generated from [`data/actions/action-building-damage-event.json`](../../data/actions/action-building-damage-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Mercenaries maraud and damage a building of a house. One-shot event, kind 0x58, HE_EVT_SOELDNER_MARODIEREN (marauding mercenaries) in he_ActionNames. The create handler drops the event with probability 1/2. Otherwise, when due, it picks one random building of category 6 owned by the house, lowers its condition by 50 and tells the owner if the owner slot has entity state 6.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-building-damage-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 5 | 8 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Marauding mercenaries, kind 0x58 (HE_EVT_SOELDNER_MARODIEREN)](../../svg/actions/action-building-damage-event.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Waiting for due time" as s1
    state "-1 Cancelled (not handled)" as s2
    state "-2 Owner invalid" as s3
    state "Record freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s4: create [roll_drop]
    s0 --> s1: create
    any_state --> s3: cancel
    any_state --> s2: abort
    s3 --> s4: tick
    s2 --> s2: tick
    s1 --> s4: tick [candidates ＞ 0]
    s1 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Waiting for due time | `0` | normal | The damage event is scheduled and waits for its start time. |  |
| -1 Cancelled (not handled) | `-1` | normal | Any state other than 0 and -2 returns without freeing. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `roll_drop` | Record freed | A coin flip at creation: half of these events are discarded before anything happens. |  | `gm_RandomMod` `he_FreeAction` | `he_AllocBuildingDamageEvent:5` |
| 1 | Record allocated | create |  | 0 Waiting for due time | Due time = start time (+0x44). |  |  | `he_AllocBuildingDamageEvent:3` |
| 2 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x58 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | any state | abort |  | -1 Cancelled (not handled) | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 4 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunBuildingDamageEvent:40` |
| 5 | -1 Cancelled (not handled) | tick |  | -1 Cancelled (not handled) | The called-off event does no damage, but its record is never removed. The handler returns without freeing. |  |  | `he_RunBuildingDamageEvent:11` |
| 6 | 0 Waiting for due time | tick | `candidates > 0` | Record freed | Text 0x10b8 with a quick jump to the building when the owner slot's entity state is 6. | `damaged = 1` | `gm_StartFilteredEntitySearch` `gm_GetBuildingTypeCategory` `gm_RandomMod` `gm_AdjustGebaeudeCondition` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunBuildingDamageEvent:22` |
| 7 | 0 Waiting for due time | tick |  | Record freed | No category 6 building: nothing happens. |  | `he_FreeAction` | `he_RunBuildingDamageEvent:40` |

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
| `roll_drop` | input | bool | 0 |  | gm_RandomMod(2) != 0 in the create handler. |
| `candidates` | input | int | 1 | 0..16 | Number of category 6 buildings of the house found (at most 16). |
| `damaged` | output | bool | 0 |  | gm_AdjustGebaeudeCondition(building, -0x32) ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunBuildingDamageEvent` | C source | RELOC | GOLDTL `0x00551050` | [`he_RunBuildingDamageEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunBuildingDamageEvent.c) |
| `he_AllocBuildingDamageEvent` | C source | RELOC | GOLDTL `0x00551010` | [`he_AllocBuildingDamageEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocBuildingDamageEvent.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- A record left in state -1 is never freed by this handler (he_RunBuildingDamageEvent:10).
