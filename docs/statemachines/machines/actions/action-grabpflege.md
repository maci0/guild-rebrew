# Grabpflege (grave care) action

Generated from [`data/actions/action-grabpflege.json`](../../data/actions/action-grabpflege.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x8d, Grabpflege (tend a grave on the Friedhof, the cemetery). While action_state is 0 and the cemetery is open, each call adds care progress for the elapsed minutes and reduces the time budget at +0xb8. When the budget is used up, the grave is full, or a participant is missing, the same call writes -1, books the progress, informs the house and frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-grabpflege)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 8 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Grabpflege (grave care) action](../../svg/actions/action-grabpflege.svg)

```mermaid
stateDiagram-v2
    state "0 Tending" as s0
    state "-1 / -2 Ending" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s0: tick [!open]
    s0 --> s2: tick [open && !valid]
    s0 --> s2: tick [open && valid && !worker_found && grave_found &…]
    s0 --> s2: tick [open && valid && (!grave_found || (!worker_foun…]
    s0 --> s0: tick [open && valid && worker_found && grave_found &&…]
    s0 --> s2: tick [open && valid && worker_found && grave_found &&…]
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Tending | `0` | initial | A gravedigger is tending the grave while the cemetery is open. he_StartGrabpflege assigned the worker, set care = 0, time_left = 0x1fe (510 minutes), +0xbc = now and the first call to now + 5 minutes. |  |
| -1 / -2 Ending | `-1` | normal | Written and consumed inside one call by this function, or set from outside. |  |
| Freed |  | final | The work on the grave has ended and the gravedigger is free. he_FreeHandlungsEinheit released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Tending | tick | `!open` | 0 Tending | Cemetery closed: store now in +0xbc, push +0x52 by 5 and return. |  | `gm_time_GetRealSeason` `gm_AddTime` | `he_RunGrabpflege:19` |
| 1 | 0 Tending | tick | `open && !valid` | Freed | The record has no house or no owner, so it is freed at once. Why such a record would exist is not clear from the code. |  | `he_FreeHandlungsEinheit` | `he_RunGrabpflege:25` |
| 2 | 0 Tending | tick | `open && valid && !worker_found && grave_found && care > 0` | Freed | The gravedigger is gone, but the care already given still counts for the grave. action_state = -1 (he_RunGrabpflege:32), book the collected care, free without a message. | `booked = care` | `gv_RequestUpdateProductionProgress` `he_FreeHandlungsEinheit` | `he_RunGrabpflege:71` |
| 3 | 0 Tending | tick | `open && valid && (!grave_found \|\| (!worker_found && care <= 0))` | Freed | The grave is gone, or the gravedigger is gone before any care was given, so nothing is gained. action_state = -1 at he_RunGrabpflege:32,36,40. Release the worker if it exists, free. |  | `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `he_RunGrabpflege:97` |
| 4 | 0 Tending | tick | `open && valid && worker_found && grave_found && time_left - elapsed > 0 && grave_progress + care + (4 - grave_level) * elapsed / 10 < 0xff` | 0 Tending | The gravedigger tends the grave and its condition improves a little. Add care, schedule the next call 5 minutes later, store now in +0xbc. | `care += (4 - grave_level) * elapsed / 10`<br>`time_left -= elapsed` | `he_AssignActionSlot` `gv_GetSlotEntry` `gm_time_DeltaTime` `gm_AddTime` | `he_RunGrabpflege:49` |
| 5 | 0 Tending | tick | `open && valid && worker_found && grave_found && (time_left - elapsed <= 0 \|\| grave_progress + care + (4 - grave_level) * elapsed / 10 >= 0xff)` | Freed | The work on the grave is finished and the house is told. The time budget is used up (he_RunGrabpflege:55) or the grave is full (he_RunGrabpflege:58): action_state = -1, then the end block books the care when it is above 0, informs the house, releases the worker and frees. | `care += (4 - grave_level) * elapsed / 10`<br>`time_left -= elapsed`<br>`booked = care`<br>`message_shown = care > 0` | `gv_RequestUpdateProductionProgress` `gm_FindBuildingOwner` `io_sprintf` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `he_RunGrabpflege:55` |
| 6 | -1 / -2 Ending | tick |  | Freed | External -1 or -2: the opening hours test is skipped; the end block runs as above. | `booked = (grave_found && care > 0) ? care : 0`<br>`message_shown = grave_found && worker_found && care > 0` | `gv_RequestUpdateProductionProgress` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `he_RunGrabpflege:97` |
| 7 | 0 Tending | cancel |  | -1 / -2 Ending | The grave care is broken off from outside. Other code writes -1 or -2; the next call still books the care given so far. |  |  | `he_RunGrabpflege:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunGrabpflege(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open` | input | bool | 1 |  | The hour is inside gm_BuildingOpenHours[season] .. gm_BuildingCloseHours[season]. |
| `valid` | input | bool | 1 |  | house (+0x08) is not 0xffff and owner (+0x0c) is not -1. |
| `worker_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0x8c) finds the gravedigger. |
| `grave_found` | input | bool | 1 |  | The building at +0x10 and its grave slot (gv_GetSlotEntry(building +0x65, +0xb0, +0xb4)) exist. |
| `elapsed` | input | int | 5 | 0..600 | gm_time_DeltaTime(+0xbc, gm_GameTime). |
| `grave_level` | input | int | 0 | 0..4 | slot->f_0 of the grave. Progress per minute is (4 - grave_level) * 0.1. |
| `grave_progress` | input | int | 0 | 0..255 | slot->f_c, the care value already stored in the grave. |
| `time_left` | internal | int | 510 |  | f_b8 (+0xb8). he_StartGrabpflege sets 0x1fe. |
| `care` | internal | int | 0 |  | +0xac as float: progress collected by this action. he_StartGrabpflege sets 0. The 0.25 factor for roles 0x1b and 0x1c with bit 0 of +0x1b4 is not simulated (see character-script-flag). |
| `booked` | output | int | 0 |  | Value passed to gv_RequestUpdateProductionProgress. |
| `message_shown` | output | bool | 0 |  | Text 0x4126 was formatted for the house (quickjump message 0x5ec, sound _NACHRICHTEN_FRIEDHOF_02, shown when the house is a player and the building owner is absent or has bit 0 of +0x1b4 clear) (see character-script-flag). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunGrabpflege` | C source | EXACT | GOLDTL `0x00579de0` | [`he_friedhof.c`](../../../../src/Develop/DieGildeAddOn/messages/he_friedhof.c) |
| `he_StartGrabpflege` | C source | EXACT | GOLDTL `0x00579cf0` | [`he_friedhof.c`](../../../../src/Develop/DieGildeAddOn/messages/he_friedhof.c) |
| `he_HasActiveGrabpflege` | C source | EXACT | GOLDTL `0x0057b9d0` | [`he_friedhof.c`](../../../../src/Develop/DieGildeAddOn/messages/he_friedhof.c) |

## Notes

- The function keeps going after a failed building search: gv_GetSlotEntry at he_RunGrabpflege:38 dereferences the null building pointer. The machine folds building and slot into grave_found.
- he_StartGrabpflege frees the record at once when the worker or the building is missing.
- he_HasActiveGrabpflege, the duplicate check before a new action starts, scans active kind 0x8d actions for the same grave (+0xb0, +0xb4); it does not change state.
- action_state values below -2 or above 0 make the call return after the per-call checks (he_RunGrabpflege:61-66).
- GOLD 0x00571940 and GOLDDETL 0x0055fc40 are the same function, status RELOC.
