# Getier fangen (catch small animals) action

Generated from [`data/actions/action-getier.json`](../../data/actions/action-getier.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x15, Getier. State 0 sends every listed worker to its home building and picks a random delay. State 1 waits for the delay, then sells a random quantity of the goods at +0xae into the building and tells the owner. The function sets action_state to -1 itself; the next call releases the workers and frees the record. Kind 0x15 is HE_GETIER_FANGEN (catch small animals) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-getier)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 8 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Getier fangen (catch small animals) action](../../svg/actions/action-getier.svg)

```mermaid
stateDiagram-v2
    state "0 Send workers" as s0
    state "1 Waiting" as s1
    state "-1 / -2 Ending" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: tick
    s1 --> s1: tick [!due]
    s1 --> s2: tick [due && !building_found]
    s1 --> s2: tick [due && building_found && !storage_found]
    s1 --> s2: tick [due && building_found && storage_found]
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Send workers | `0` | initial | The workers picked to catch vermin are about to go. he_StartGetier assigned the +0xac workers listed at +0x8c to the action and set +0x52 to +0x44 plus 1 minute. |  |
| 1 Waiting | `1` | normal | The workers are out catching; the action waits for the random delay to pass. |  |
| -1 / -2 Ending | `-1` | normal | Written by state 1 (-1) or from outside. |  |
| Freed |  | final | The hunt is over and the workers are free. he_FreeHandlungsEinheit released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Send workers | tick |  | 1 Waiting | For each worker with a home building (+0x16c): cancel its actions and walk it there (tag str_Getier). Next call at now + 2 hours and 0 to 29 minutes. |  | `gm_LookupEntityRecordById` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_RandomMod` `gm_AddTime` | `he_RunGetierFangen:36` |
| 1 | 1 Waiting | tick | `!due` | 1 Waiting | The catching delay has not passed yet. |  |  | `he_RunGetierFangen:59` |
| 2 | 1 Waiting | tick | `due && !building_found` | -1 / -2 Ending | The home building no longer exists, so the catch is dropped and the action ends. |  | `gm_StartFilteredEntitySearch` | `he_RunGetierFangen:64` |
| 3 | 1 Waiting | tick | `due && building_found && !storage_found` | -1 / -2 Ending | The building has no storage object for the catch, so nothing is delivered and the action ends. |  | `gm_ff_Objekt` `gm_FindBuildingPrimarySlot` | `he_RunGetierFangen:72` |
| 4 | 1 Waiting | tick | `due && building_found && storage_found` | -1 / -2 Ending | The catch is brought into the building's storage and the owner is told. cm_SendSellObjekt(object, -1, goods at +0xae, quantity, town, 0), then the message when notify holds. | `quantity = roll + 5`<br>`message_shown = notify` | `gm_FindBuildingOwner` `gm_GetBuildingTechEffect` `gm_RandomMod` `cm_SendSellObjekt` `io_sprintf` `he_MessageBoxQuickjump` | `he_RunGetierFangen:103` |
| 5 | -1 / -2 Ending | tick |  | Freed | Release every listed worker from the action slot, then free. |  | `gm_LookupEntityRecordById` `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `he_RunGetierFangen:53` |
| 6 | 0 Send workers | cancel |  | -1 / -2 Ending | The hunt is called off before the workers set out. Other code writes -1 or -2. |  |  | `he_RunGetierFangen:40` |
| 7 | 1 Waiting | cancel |  | -1 / -2 Ending | The hunt is called off while the workers are out, so there is no catch. Other code writes -1 or -2. |  |  | `he_RunGetierFangen:40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunGetierFangen(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `due` | input | bool | 0 |  | gm_VergleicheDatum(+0x52, gm_GameTime) < 0: the delay has passed. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0x10) finds the building. |
| `storage_found` | input | bool | 1 |  | gm_ff_Objekt(object list, 2, 6, 0, 0x2a) finds the target object. |
| `notify` | input | bool | 1 |  | The house slot has state 6 or 7 and the building owner is absent or has bit 0 of +0x1b4 clear (see character-script-flag). |
| `roll` | input | int | 0 | 0..4 | gm_RandomMod(5). |
| `quantity` | output | int | 0 |  | Quantity passed to cm_SendSellObjekt: (roll + 5) * (1.0 + 0.01 * gm_GetBuildingTechEffect(building, 0xb, 1)). The simulator leaves out the tech factor. |
| `message_shown` | output | bool | 0 |  | Quickjump message 0x5ec with texts 0x1809 and 0x180a. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunGetierFangen` | C source | EXACT | GOLDTL `0x005609c0` | [`he_actions.c`](../../../../src/Develop/DieGildeAddOn/game/he_actions.c) |
| `he_StartGetier` | C source | EXACT | GOLDTL `0x00560940` | [`he_actions.c`](../../../../src/Develop/DieGildeAddOn/game/he_actions.c) |

## Notes

- gm_ff_Objekt(list, 1, 0, 0xdd) looks up the jump target object, falling back to gm_FindBuildingPrimarySlot. If found, the message box gets -1 as the second jump id; if null, the native code at 0x560c80 still reads its +2 field (comment at he_RunGetierFangen:106).
- he_RunGetierFangen: GOLD 0x005587a0, GOLDDE 0x00558550, GOLDTL 0x005609c0 and GOLDDETL 0x00546b90.
