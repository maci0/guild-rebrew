# Rohstoffsuchen (raw material search) action

Generated from [`data/actions/action-rohstoffsuchen.json`](../../data/actions/action-rohstoffsuchen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x8c, registered with the Friedhof (cemetery) handlers and also used by the Zigeuner (gypsy) building category 0x1f. Up to four workers search for the item named at +0xac. While the building is open, every call adds elapsed minutes / 60 times a tech factor per working actor (one unit per worker hour at factor 1) to a float yield at +0xb0 and subtracts the elapsed minutes from a 360 minute budget at +0xb4. When the budget is used up, or the workers, building or store are gone, the same call pays out the yield, reports to the owner and frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-rohstoffsuchen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 14 | `((HE_ACTION_RECORD*) event)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Rohstoffsuchen (raw material search) action](../../svg/actions/action-rohstoffsuchen.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Searching" as s1
    state "-1 Finishing" as s2
    state "-2 Stopped from outside" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s4: start [workers_at_start == 0]
    s0 --> s1: start [workers_at_start ＞ 0]
    s1 --> s1: tick [closed]
    s1 --> s4: tick [!record_valid]
    s1 --> s2: tick [workers == 0]
    s1 --> s2: tick [!building_found || !store_found]
    s1 --> s2: tick [time_left - elapsed ＜ 0]
    s1 --> s1: tick
    s2 --> s4: [actors_left && building_found && store_found]
    s2 --> s4
    s3 --> s4: tick [!record_valid]
    s3 --> s4: tick [workers ＞ 0 && building_found && store_found]
    s3 --> s2: tick
    s1 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not yet run. |  |
| 0 Searching | `0` | normal | Accumulates yield every call while the building is open. |  |
| -1 Finishing | `-1` | choice | Written and handled inside the same run call: pays out, reports and frees. |  |
| -2 Stopped from outside | `-2` | normal | The next run call skips the opening hours test and the yield update and goes to the payout. |  |
| Freed |  | final | The search is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `workers_at_start == 0` | Freed | None of the four actor ids resolves: the record is freed. |  | `gm_LookupEntityRecordById` `he_FreeAction` | `he_StartRohstoffsuchen.c:40` |
| 1 | Created | start | `workers_at_start > 0` | 0 Searching | Binds each resolved actor to the action through he_AssignActionSlot(building, object found by gm_QueryEntities(list, 2, 0, 0xfd, 6), actor, action), clears the yield, sets the budget to 0x168 minutes, stamps +0xb8 and schedules the first run 5 minutes later. | `time_left = 0x168`<br>`acc = 0` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `he_AssignActionSlot` `gm_AddTime` | `he_StartRohstoffsuchen.c:47` |
| 2 | 0 Searching | tick | `closed` | 0 Searching | Outside opening hours: pushes the time at +0x52 on by 5 minutes and returns. |  | `gm_GetSeason` `gm_AddTime` | `0x0057993b` |
| 3 | 0 Searching | tick | `!record_valid` | Freed | House or owner is unset: frees the record without payout and without releasing the actor slots. |  | `he_FreeAction` | `0x00579812` |
| 4 | 0 Searching | tick | `workers == 0` | -1 Finishing | None of the searching workers exists any more, so the search ends without a yield. The function writes -1. |  |  | `0x00579876` |
| 5 | 0 Searching | tick | `!building_found \|\| !store_found` | -1 Finishing | Building or store object missing: writes -1. |  |  | `0x005798cd` |
| 6 | 0 Searching | tick | `time_left - elapsed < 0` | -1 Finishing | Last update: the budget at +0xb4 drops below 0 and the state becomes -1. | `acc += elapsed * (100 + tech_pct) * max(0, workers - idle_workers)`<br>`time_left -= elapsed` | `gm_GetElapsedMinutes` `gm_GetBuildingTechEffect` `gm_AddTime` | `0x00579a1f` |
| 7 | 0 Searching | tick |  | 0 Searching | The workers keep searching and their find grows with the time worked. The yield is added, the elapsed minutes are subtracted from the budget, +0xb8 and +0x52 are stamped with the game time and the next run is 5 minutes later. | `acc += elapsed * (100 + tech_pct) * max(0, workers - idle_workers)`<br>`time_left -= elapsed` | `gm_GetElapsedMinutes` `gm_GetBuildingTechEffect` `gm_AddTime` | `0x005799a5` |
| 8 | -1 Finishing | automatic | `actors_left && building_found && store_found` | Freed | Yield is the integer part of +0xb0, at least 1. Sells it into the store and builds the report (Zigeuner texts 0x4222 to 0x4225 for category 0x1f, Friedhof texts 0x412c to 0x412f otherwise). The message box is shown only when the house slot kind is 6 or 7 and the building owner is absent or has +0x1b4 bit 0 clear. Then releases the four actor slots and frees the record. | `delivered = store_room ? max(1, acc / 6000) : 0`<br>`message = store_room ? 1 : 2` | `he_CountActionActors` `gm_FindBuildingOwner` `gm_eval_SlotVoll` `cm_SendSellObjekt` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeAction` | `0x00579a37` |
| 9 | -1 Finishing | automatic |  | Freed | No actors left (the yield is forced to -1), or building or store missing: no payout and no message. Releases the actor slots and frees the record. |  | `he_CountActionActors` `he_AssignActionSlot` `he_FreeAction` | `0x00579c9f` |
| 10 | -2 Stopped from outside | tick | `!record_valid` | Freed | The search was stopped from outside and the record has no house or owner: it is freed without payout or report. |  | `he_FreeAction` | `0x00579812` |
| 11 | -2 Stopped from outside | tick | `workers > 0 && building_found && store_found` | Freed | The search was stopped from outside, but what the workers found so far is still delivered. The state stays -2, so he_CountActionActors is not asked. Payout, report and release are the same as in state -1. | `delivered = store_room ? max(1, acc / 6000) : 0`<br>`message = store_room ? 1 : 2` | `gm_FindBuildingOwner` `gm_eval_SlotVoll` `cm_SendSellObjekt` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeAction` | `0x00579a2c` |
| 12 | -2 Stopped from outside | tick |  | -1 Finishing | Workers, building or store missing: the state is overwritten with -1 and handled in the same call. |  |  | `0x00579876` |
| 13 | 0 Searching | cancel |  | -2 Stopped from outside | External write of -2 to action_state (not in these files). |  |  | `0x0057992a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartRohstoffsuchen(action) | Start handler registered for action kind 0x8c. |
| `tick` | he_RunRohstoffsuchen(action) | One call from the action scheduler. |
| `cancel` | action_state = -2 | Code outside these functions writes -2 into action_state. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `workers_at_start` | input | int | 2 | 0..4 | Number of the four actor ids at +0x8c that he_StartRohstoffsuchen can resolve. |
| `closed` | input | bool | 0 |  | The current hour is at or after gm_BuildingCloseHours[season] or before gm_BuildingOpenHours[season] (float tables at 0x696550 and 0x696540). |
| `record_valid` | input | bool | 1 |  | house (+0x08) is not 0xffff and owner (+0x0c) is not -1. |
| `workers` | input | int | 2 | 0..4 | Actor ids at +0x8c that still resolve during the run call. |
| `idle_workers` | input | int | 0 | 0..4 | Resolved actors with role 0x1b or 0x1c whose +0x1b4 bit 0 is set. They do not add yield (see character-script-flag). |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0x10) found the building. |
| `store_found` | input | bool | 1 |  | gm_QueryEntities(building list, 2, 6, 0, 0x2a) found the store object. |
| `elapsed` | input | int | 5 | 0..120 | gm_GetElapsedMinutes since the last update time at +0xb8. |
| `tech_pct` | input | int | 0 | -50..200 | gm_GetBuildingTechEffect in percent (tech 0x12 for building category 0x1d, tech 0x1e otherwise). In season 3 without building flag 0x2000 the other categories lose 50 points. |
| `actors_left` | input | bool | 1 |  | he_CountActionActors(action) > 0. Only read when the state is -1. |
| `store_room` | input | bool | 1 |  | gm_eval_SlotVoll(store, item, yield) returned a nonzero amount. |
| `time_left` | internal | int | 360 |  | f_b4 (+0xb4): remaining minutes, set to 0x168 by the start handler. |
| `acc` | internal | int | 0 |  | Yield at +0xb0 (a float in the game) scaled by 6000. Each call adds elapsed * (100 + tech_pct) per working actor; the game multiplies by the constant flt_0_01667 (1/60). |
| `delivered` | output | int | 0 |  | Units passed to cm_SendSellObjekt for the store. |
| `message` | output | int | 0 | 0 = none, 1 = found items (0x412c or 0x4222), 2 = found nothing or store full (0x412f or 0x4225) | Report text shown to the owner. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunRohstoffsuchen` | native disassembly | NEAR_MATCHING | GOLDTL `0x005797a0` | [`he_RunRohstoffsuchen.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunRohstoffsuchen.c) |
| `he_StartRohstoffsuchen` | C source | RELOC | GOLDTL `0x00579690` | [`he_StartRohstoffsuchen.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartRohstoffsuchen.c) |

## Notes

- he_RunRohstoffsuchen is SIZE_MISMATCH in GOLDTL and GOLDDETL (0x0055f600), so the run transitions were read from the GOLDTL disassembly. Its control flow agrees with the C body.
- The yield is a float in the game. The simulator keeps it as an integer scaled by 6000 (minutes times percent).
- The return value of gm_eval_SlotVoll (RELOC, GOLDTL 0x0050e000) is used as the delivered amount (he_RunRohstoffsuchen.c:160-170). It is the part of the yield that fits: min(yield, slot capacity - held) when the store already has an entry for the item, 0 when it has none and all its stack slots are used, else min(slot capacity, yield). A partial delivery therefore happens when the entry is nearly full; the rest of the yield is lost. The simulator models only room (full yield) or no room (0).
- The code that writes -2 into action_state is outside these functions; the cancel event stands for it. A -1 written from outside is handled like the internal -1.
- The run handler has no ADDRESS annotation for GOLD and functions.tsv lists none.
