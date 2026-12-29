# Kraeuter (herb gathering) action

Generated from [`data/actions/action-kraeuter.json`](../../data/actions/action-kraeuter.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x14, Kraeuter (workers gather herbs). During opening hours the workers listed at +0x8c walk to the nearest gathering site (1), the action waits until all have arrived (2), sends them back to their building (3), waits for their return and stores a random amount of the goods at +0xae (4). Then the record is freed. Kind 0x14 is HE_KRAEUTER_SAMMELN (gather herbs) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-kraeuter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 25 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Kraeuter (herb gathering) action](../../svg/actions/action-kraeuter.svg)

```mermaid
stateDiagram-v2
    state "1 Find site" as s0
    state "2 Walking to site" as s1
    state "3 Send back" as s2
    state "4 Walking back" as s3
    state "-1 / -2 Ending" as s4
    state "Freed" as s5
    [*] --> s0
    s0 --> s0: tick [!open]
    s1 --> s1: tick [!open]
    s2 --> s2: tick [!open]
    s3 --> s3: tick [!open]
    s0 --> s5: tick [!valid]
    s1 --> s5: tick [!valid]
    s2 --> s5: tick [!valid]
    s3 --> s5: tick [!valid]
    s4 --> s5: tick
    s0 --> s4: tick [!building_found || !site_found]
    s0 --> s1: tick [building_found && site_found]
    s1 --> s4: tick [!site_found]
    s1 --> s1: tick [site_found && !all_arrived]
    s1 --> s2: tick [site_found && all_arrived]
    s2 --> s4: tick [!building_found]
    s2 --> s5: tick [building_found && !any_worker]
    s2 --> s3: tick [building_found && any_worker]
    s3 --> s5: tick [!building_found]
    s3 --> s3: tick [building_found && !all_arrived]
    s3 --> s5: tick [building_found && all_arrived && !storage_found]
    s3 --> s5: tick [building_found && all_arrived && storage_found]
    s0 --> s4: cancel
    s1 --> s4: cancel
    s2 --> s4: cancel
    s3 --> s4: cancel
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 1 Find site | `1` | initial | The workers are assigned to gather herbs and the game has yet to pick the place. he_AllocKraeuterSammeln set action_state = 1 and the first call to 5 minutes from now. |  |
| 2 Walking to site | `2` | normal | The workers are walking to the gathering site. |  |
| 3 Send back | `3` | normal | Entered with a wait of 10 minutes, the gathering time. |  |
| 4 Walking back | `4` | normal | The workers are walking back to their building with the herbs. |  |
| -1 / -2 Ending | `-1` | normal | Written by states 1 to 3 on failure or from outside. |  |
| Freed |  | final | The gathering trip is over, with or without herbs. he_FreeHandlungsEinheit released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 1 Find site | tick | `!open` | 1 Find site | Closed hours: push +0x52 by 5 and return. |  | `gm_time_GetRealSeason` `gm_AddTime` | `0x0056032b` |
| 1 | 2 Walking to site | tick | `!open` | 2 Walking to site | Closed hours: the workers pause and the action checks again in 5 minutes. |  | `gm_AddTime` | `0x0056032b` |
| 2 | 3 Send back | tick | `!open` | 3 Send back | Closed hours: the workers pause and the action checks again in 5 minutes. |  | `gm_AddTime` | `0x0056032b` |
| 3 | 4 Walking back | tick | `!open` | 4 Walking back | Closed hours: the workers pause and the action checks again in 5 minutes. |  | `gm_AddTime` | `0x0056032b` |
| 4 | 1 Find site | tick | `!valid` | Freed | The record has no house or no owner, so it is freed at once. |  | `he_FreeHandlungsEinheit` | `0x005602e8` |
| 5 | 2 Walking to site | tick | `!valid` | Freed | The record has no house or no owner, so it is freed at once. |  | `he_FreeHandlungsEinheit` | `0x005602e8` |
| 6 | 3 Send back | tick | `!valid` | Freed | The record has no house or no owner, so it is freed at once. |  | `he_FreeHandlungsEinheit` | `0x005602e8` |
| 7 | 4 Walking back | tick | `!valid` | Freed | The record has no house or no owner, so it is freed at once. |  | `he_FreeHandlungsEinheit` | `0x005602e8` |
| 8 | -1 / -2 Ending | tick |  | Freed | The opening hours test is skipped. If the house is valid and the building exists every remaining worker is sent back to it (target object +0xb0, tag str_Kraeuter). Free. |  | `gm_StartFilteredEntitySearch` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_FreeHandlungsEinheit` | `0x00560904` |
| 9 | 1 Find site | tick | `!building_found \|\| !site_found` | -1 / -2 Ending | The workers' building is gone or there is no place to gather herbs, so nobody sets out. action_state = -1. |  | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` | `0x005603ef` |
| 10 | 1 Find site | tick | `building_found && site_found` | 2 Walking to site | Pick the site with the smallest distance to the building, store its id at +0xb4, send every worker there, action_state++. |  | `d3r_World` `gm_FindNextFilteredEntity` `cm_SendCancelCharacterActions` `ch_StartMovement` | `0x00560461` |
| 11 | 2 Walking to site | tick | `!site_found` | -1 / -2 Ending | The gathering site vanished while the workers were walking to it, so the trip is broken off. action_state = -1. |  |  | `0x00560486` |
| 12 | 2 Walking to site | tick | `site_found && !all_arrived` | 2 Walking to site | At least one worker has not reached the site, so the others wait. action_state stays 2, next check in 5 minutes. |  | `gm_IsEntityAtBuilding` `gm_AddTime` | `0x005604e3` |
| 13 | 2 Walking to site | tick | `site_found && all_arrived` | 3 Send back | All workers are at the site and start gathering herbs, which takes 10 minutes. action_state = 3, +0x52 += 10 minutes. |  | `gm_AddTime` | `0x005604d5` |
| 14 | 3 Send back | tick | `!building_found` | -1 / -2 Ending | The workers' building is gone, so there is nowhere to bring the herbs and the trip is broken off. action_state = -1. |  |  | `0x00560509` |
| 15 | 3 Send back | tick | `building_found && !any_worker` | Freed | None of the workers exists any more, so nobody can bring herbs home and the record is freed. |  | `he_FreeHandlungsEinheit` | `0x00560588` |
| 16 | 3 Send back | tick | `building_found && any_worker` | 4 Walking back | The gathering time is over and the workers walk home with the herbs (target object +0xb0). action_state = 4, next check in 5 minutes. |  | `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `0x0056058e` |
| 17 | 4 Walking back | tick | `!building_found` | Freed | The home building is gone, so the herbs are lost and the record is freed. |  | `he_FreeHandlungsEinheit` | `0x005605ae` |
| 18 | 4 Walking back | tick | `building_found && !all_arrived` | 4 Walking back | A worker is still on the way: retry in 5 minutes (shared block at 0x0056058e). |  | `gm_IsEntityAtBuilding` `gm_AddTime` | `0x005605e1` |
| 19 | 4 Walking back | tick | `building_found && all_arrived && !storage_found` | Freed | Workers are released from the action; no storage object, so nothing is stored. |  | `he_AssignActionSlot` `gm_ff_Objekt` `he_FreeHandlungsEinheit` | `0x00560650` |
| 20 | 4 Walking back | tick | `building_found && all_arrived && storage_found` | Freed | Release the workers, compute the amount, cm_SendSellObjekt when something fits, and show message 0x5ec to a player house whose building owner is absent or has bit 0 of +0x1b4 clear (see character-script-flag). Free. | `stored = amount`<br>`text_id = amount ? 0x1802 : 0x1804` | `he_AssignActionSlot` `gm_time_GetRealSeason` `gm_GetBuildingTechEffect` `gm_RandomMod` `gm_eval_SlotVoll` `gm_FindBuildingOwner` `cm_SendSellObjekt` `io_sprintf` `he_MessageBoxQuickjump` `he_FreeHandlungsEinheit` | `0x00560882` |
| 21 | 1 Find site | cancel |  | -1 / -2 Ending | The trip is called off before the workers leave. Outside code writes -1 (he_AssignActionSlot, when a worker is taken off the action) or -2 (scheduler, when the acting house is gone). |  |  | `0x00560317` |
| 22 | 2 Walking to site | cancel |  | -1 / -2 Ending | The trip is called off while the workers walk to the site. Outside code writes -1 (he_AssignActionSlot, when a worker is taken off the action) or -2 (scheduler, when the acting house is gone). |  |  | `0x00560317` |
| 23 | 3 Send back | cancel |  | -1 / -2 Ending | The trip is called off while the workers gather. Outside code writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `0x00560317` |
| 24 | 4 Walking back | cancel |  | -1 / -2 Ending | The trip is called off while the workers walk home, so no herbs are stored. Outside code writes -1 or -2; the scheduler writes -2 when the acting house is gone. |  |  | `0x00560317` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunKraeuterSammeln(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open` | input | bool | 1 |  | The hour is inside gm_BuildingOpenHours[season] .. gm_BuildingCloseHours[season]. |
| `valid` | input | bool | 1 |  | house (+0x08) is not 0xffff and owner (+0x0c) is not -1. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0x10) finds the workers' building. |
| `site_found` | input | bool | 1 |  | State 1: a filtered search (1, 5, 0xb) yields a nearest site. State 2: the site stored at +0xb4 still exists. |
| `all_arrived` | input | bool | 0 |  | gm_IsEntityAtBuilding holds for every listed worker that still exists. |
| `any_worker` | input | bool | 1 |  | At least one listed worker still exists. |
| `storage_found` | input | bool | 1 |  | gm_ff_Objekt(object list, 2, 6, 0, 0x2a) finds the storage object. |
| `amount` | input | int | 9 | 0.. | Result of gm_eval_SlotVoll for (gm_RandomMod(6) + 9) * worker count * (1 + tech effect / 90), halved in season 3 unless building byte +0x5b has bit 0x20. 0 means nothing fits. |
| `stored` | output | int | 0 |  | Quantity passed to cm_SendSellObjekt. |
| `text_id` | output | int | 0 | 0 = none, 6146 = 0x1802 goods delivered, 6148 = 0x1804 nothing stored | Report text. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunKraeuterSammeln` | native disassembly | EXACT | GOLDTL `0x00560290` | [`he_actions.c`](../../../../src/Develop/DieGildeAddOn/game/he_actions.c) |
| `he_AllocKraeuterSammeln` | C source | EXACT | GOLDTL `0x005601e0` | [`he_actions.c`](../../../../src/Develop/DieGildeAddOn/game/he_actions.c) |

## Notes

- Transitions were read from the GOLDTL disassembly at 0x00560290 (jump table at 0x00560918 indexed by action_state + 2). The C body in he_RunKraeuterSammeln shows the same states.
- action_state 0 has no case: the table entry for 0 is the plain return at 0x0056090c. he_AllocKraeuterSammeln starts the action in state 1.
- In state 4, when the goods id at +0xae is 0 the record is freed after gm_eval_SlotVoll without storing or reporting (0x00560756).
- The tech effect index is 0x1e when the building prototype category is 0x20 and 0xb otherwise (0x0056067e).
- he_AllocKraeuterSammeln frees the record when none of the listed workers exists.
- GOLD 0x00558070 is 1712 bytes against 1700 in GOLDTL and GOLDDETL. Disassembled: its 564 instructions equal GOLDTL apart from addresses and the _ftol calls, the extra 12 bytes are nop padding at 0x00558714, and the double constants 1/90, 1.0 and 0.5 have the same values.
