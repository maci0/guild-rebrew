# Einwanderung (immigration), kind 0x6d (HE_SIM_EINWANDERUNG): town population

Generated from [`data/actions/action-city-population-event.json`](../../data/actions/action-city-population-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Daily population balancing of the active town. Kind 0x6d, HE_SIM_EINWANDERUNG (simulate immigration) in he_ActionNames. Each cycle reads the city statistics, then either rolls hourly for a new inhabitant (immigration), rolls hourly for the death of a non-player character without a workplace (+0x16c), or goes straight to the evening rehousing pass. The record never finishes by itself: after the rehousing pass it returns to state 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-city-population-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 22 | `((HE_ACTION_RECORD*) p)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Einwanderung (immigration), kind 0x6d (HE_SIM_EINWANDERUNG): town population](../../svg/actions/action-city-population-event.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Start of cycle" as s1
    state "1 Evaluate city statistics" as s2
    state "2 Immigration rolls" as s3
    state "3 Wait for new character" as s4
    state "6 Death rolls" as s5
    state "7 Rehousing pass" as s6
    state "-1 Cancelled" as s7
    state "-2 Cancelled by framework" as s8
    state "Record freed" as s9
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [!replica]
    s0 --> s1: create [replica]
    any_state --> s8: cancel
    any_state --> s7: set-he-cancel
    s7 --> s9: tick
    s8 --> s9: tick
    s1 --> s2: tick [!replica]
    s2 --> s3: tick [!replica && stat_low]
    s2 --> s5: tick [!replica && !stat_low && stat_high]
    s2 --> s6: tick [!replica && !stat_low && !stat_high]
    s3 --> s6: tick [!replica && hour ≥ 20]
    s3 --> s4: tick [!replica && hour ＜ 20 && roll_hit]
    s3 --> s3: tick [!replica && hour ＜ 20 && !roll_hit]
    s4 --> s4: tick [!replica && alloc_status == 0]
    s4 --> s5: tick [!replica && (alloc_status == 2 || !alloc_result)]
    s4 --> s2: tick [!replica && alloc_status == 1 && alloc_result]
    s5 --> s6: tick [!replica && hour ≥ 20]
    s5 --> s2: tick [!replica && hour ＜ 20 && roll_hit]
    s5 --> s5: tick [!replica && hour ＜ 20 && !roll_hit]
    s6 --> s1: tick [!replica && due_minutes + 10 ＜ 1440 && (due_min…]
    s6 --> s1: tick [!replica && (due_minutes + 10 ≥ 1440 || (due_m…]
    s6 --> s6: tick [!replica]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The town's population cycle has been requested but not set up yet. he_CreateEventFromRequest wrote action_state = 0 and is about to call the create handler. |  |
| 0 Start of cycle | `0` | normal | A new population cycle begins. The per-cycle counters are cleared before the town is evaluated. |  |
| 1 Evaluate city statistics | `1` | normal | The handler reads the town statistics and decides whether the town should grow, shrink or only rehouse people this cycle. |  |
| 2 Immigration rolls | `2` | normal | One roll per hour until 20:00. |  |
| 3 Wait for new character | `3` | normal | Polls the cm_RequestAllocSpieler command once per second. |  |
| 6 Death rolls | `6` | normal | One roll per hour until 20:00. |  |
| 7 Rehousing pass | `7` | normal | Every 10 minutes: gives one homeless entity a Wohnsitz (residence), until the due hour reaches 22. |  |
| -1 Cancelled | `-1` | normal | The action is over or was cancelled. The next dispatch only cleans up and frees the record. |  |
| -2 Cancelled by framework | `-2` | normal | The framework cancelled the action because its owner entity is gone. The next dispatch cleans up and frees the record. |  |
| Record freed |  | final | The action record slot is empty again and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!replica` | 0 Start of cycle | The town starts to balance its population at once. Due time = now, +0xac = 0, +0xb0 = 0, cm_SendSetHE(0). | `changes = 0` | `cm_SendSetHE` | `he_InitAction0x6d:7` |
| 1 | Record allocated | create | `replica` | 0 Start of cycle | Replicas keep action_state 0 from he_CreateEventFromRequest and wait for cm_ExSetHE. |  |  | `he_InitAction0x6d:3` |
| 2 | any state | cancel |  | -2 Cancelled by framework | The framework found the owner entity of the record invalid before the dispatch and marks the action as cancelled. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | any state | set-he-cancel |  | -1 Cancelled | No code in he_RunCityPopulationEvent sends -1. The handler only tests for it. |  |  | `cm_ExSetHE:19` |
| 4 | -1 Cancelled | tick |  | Record freed | The handler sees a cancel value and releases the record. Nothing else happens in the game. |  | `he_FreeAction` | `0x005569f0` |
| 5 | -2 Cancelled by framework | tick |  | Record freed | The handler sees a cancel value and releases the record. Nothing else happens in the game. |  | `he_FreeAction` | `0x005569f0` |
| 6 | 0 Start of cycle | tick | `!replica` | 1 Evaluate city statistics | A new cycle starts with nobody added or killed, and the town is judged in a moment. Clears +0xac and +0xb4, multiplies +0xb0 by 0. Due in 5 seconds. | `changes = 0` | `gm_AddTime` `cm_SendSetHE` | `0x005561dc` |
| 7 | 1 Evaluate city statistics | tick | `!replica && stat_low` | 2 Immigration rolls | f = (int8 - int4) / int8 of the stats buffer. Threshold +0xb0 = (1 - f) * (2 - float9). Step +0xb4 = f / (changes + 2). Due in 1 hour. |  | `gm_GetCityStatsSummary` `gm_AddTime` `cm_SendSetHE` | `0x00556279` |
| 8 | 1 Evaluate city statistics | tick | `!replica && !stat_low && stat_high` | 6 Death rolls | Threshold +0xb0 = abs((float9 + 1) * (1 - f)), step = abs(step). Due in 1 hour. |  | `gm_GetCityStatsSummary` `gm_AddTime` `cm_SendSetHE` | `0x005562ca` |
| 9 | 1 Evaluate city statistics | tick | `!replica && !stat_low && !stat_high` | 7 Rehousing pass | Balanced town: due time = now with the hour forced to 15. | `due_minutes = 15 * 60` | `gm_GetCityStatsSummary` `cm_SendSetHE` | `0x00556347` |
| 10 | 2 Immigration rolls | tick | `!replica && hour >= 20` | 7 Rehousing pass | Due = now, minute field +0x58 incremented. | `due_minutes = hour * 60 + 1` | `cm_SendSetHE` | `0x00556347` |
| 11 | 2 Immigration rolls | tick | `!replica && hour < 20 && roll_hit` | 3 Wait for new character | Requests a new character aged gm_RandomMod(12) + 15, stores the command id at +0xb8. Due in 1 second. |  | `gm_RandomFloat01` `cm_RequestAllocSpieler` `gm_AddTime` `cm_SendSetHE` | `0x005563d7` |
| 12 | 2 Immigration rolls | tick | `!replica && hour < 20 && !roll_hit` | 2 Immigration rolls | Threshold -= step. Due in 1 hour. |  | `gm_RandomFloat01` `gm_AddTime` `cm_SendSetHE` | `0x00556438` |
| 13 | 3 Wait for new character | tick | `!replica && alloc_status == 0` | 3 Wait for new character | Command still pending. Due in 1 second. |  | `cm_GetCommandStatus` `gm_AddTime` `cm_SendSetHE` | `0x0055649a` |
| 14 | 3 Wait for new character | tick | `!replica && (alloc_status == 2 \|\| !alloc_result)` | 6 Death rolls | The new inhabitant never arrived, and the town goes on with the hourly death rolls instead. The command failed (0x005564c2) or returned no record (0x0055651b): +0xb8 = -1, due in 1 hour. |  | `cm_GetCommandStatus` `cm_GetCommandResult` `gm_AddTime` `cm_SendSetHE` | `0x005564dc` |
| 15 | 3 Wait for new character | tick | `!replica && alloc_status == 1 && alloc_result` | 1 Evaluate city statistics | Searches up to 0x100 buildings from a random index for a category 1 building with a free resident slot and assigns it as Wohnsitz. Gives the character (gm_RandomMod(50) + 51) * 32 money, paid by nobody (cm_RequestTransferCurrencyNoKill with -1 as payer), sets entity field +2 to 0 and +0xc to gm_RandomMod(2), 0 or 1 at random (0x00556500 to 0x00556648). Due in 1 hour. cm_SendSetHE(1) is pushed at 0x00556699. | `changes++`<br>`immigrants++` | `gm_GetBuildingSlotLimits` `cm_RequestSetWohnsitz` `cm_RequestTransferCurrencyNoKill` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `gm_AddTime` `cm_SendSetHE` | `0x00556347` |
| 16 | 6 Death rolls | tick | `!replica && hour >= 20` | 7 Rehousing pass | Same exit as state 2 (0x005566d3 jumps into its code). | `due_minutes = hour * 60 + 1` | `cm_SendSetHE` | `0x00556347` |
| 17 | 6 Death rolls | tick | `!replica && hour < 20 && roll_hit` | 1 Evaluate city statistics | Too many inhabitants sleep in the streets, and one character of kind 0 without a workplace (+0x16c = 0, checked at 0x00556732) dies; whether he has a Wohnsitz is not tested. Scans up to 0x300 entity slots from a random index and applies -2000 health to the first eligible one. +0xb8 = -1. Due in 30 minutes, then the town is judged again. | `changes += victim_found`<br>`deaths += victim_found` | `gm_RandomFloat01` `gm_ApplyEntityHealthDelta` `gm_AddTime` `cm_SendSetHE` | `0x005561dc` |
| 18 | 6 Death rolls | tick | `!replica && hour < 20 && !roll_hit` | 6 Death rolls | Threshold -= step. Due in 1 hour. |  | `gm_RandomFloat01` `gm_AddTime` `cm_SendSetHE` | `0x005567f1` |
| 19 | 7 Rehousing pass | tick | `!replica && due_minutes + 10 < 1440 && (due_minutes + 10) / 60 >= 22` | 0 Start of cycle | Due hour reached 22: due = tomorrow 06:00 (day +1, hour 6, minute 0), new cycle. | `due_minutes = 6 * 60`<br>`rehousing_passes++` | `cm_RequestSetWohnsitz` `gm_AddTime` `cm_SendSetHE` | `0x005569af` |
| 20 | 7 Rehousing pass | tick | `!replica && (due_minutes + 10 >= 1440 \|\| (due_minutes + 10) / 60 < 15)` | 0 Start of cycle | Due hour below 15: due = now with the minute incremented, new cycle. | `due_minutes = hour * 60 + 1`<br>`rehousing_passes++` | `cm_RequestSetWohnsitz` `gm_AddTime` `cm_SendSetHE` | `0x005569ea` |
| 21 | 7 Rehousing pass | tick | `!replica` | 7 Rehousing pass | Due hour 15 to 21: repeat in 10 minutes. The pass picks the first used, alive entity slot of kind 0 or 1 whose field +0x170 is 0 and assigns a free category 1 building as Wohnsitz. | `due_minutes += 10`<br>`rehousing_passes++` | `cm_RequestSetWohnsitz` `gm_AddTime` `cm_SendSetHE` | `0x00556347` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_InitAction0x6d() | Create handler called from he_CreateEventFromRequest. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler, made when gm_GameTime has passed the record's due time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | The framework sets action_state = -2 and due_time = now when the owner entity slot is no longer valid. |
| `set-he-cancel` | cm_ExSetHE with mode -1 | Another function cancels the record with cm_SendSetHE(-1). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): the record is a replica on a peer that does not drive the action. |
| `stat_low` | input | bool | 0 |  | Homelessness (float 3 of the city statistics) is below 0.1: fewer than 10 % of the inhabitants have no Wohnsitz (+0x170). Selects the immigration branch. |
| `stat_high` | input | bool | 0 |  | Homelessness (float 3 of the city statistics) is above 0.3: more than 30 % of the inhabitants have no Wohnsitz. Selects the death branch. Read only when stat_low is 0. |
| `hour` | input | int | 8 | 0..23 | Hour of gm_GameTime (word at gm_GameTime+4). |
| `roll_hit` | input | bool | 0 |  | gm_RandomFloat01() > chance threshold at +0xb0. On a miss the threshold drops by the step at +0xb4 and the state repeats one hour later. |
| `alloc_status` | input | int | 1 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus of the cm_RequestAllocSpieler command stored at +0xb8. |
| `alloc_result` | input | bool | 1 |  | cm_GetCommandResult returned a non-null character record. |
| `victim_found` | input | bool | 1 |  | State 6 scan of 0x300 entity slots found a used, alive slot of kind 0 whose field +0x16c is 0. |
| `due_minutes` | internal | int | 0 | 0..1439 | Hour and minute of the due time (+0x56, +0x58) as minutes of the day. Only state 7 reads the hour. |
| `changes` | output | int | 0 |  | +0xac: inhabitants added or killed in this cycle. Divides the threshold step in state 1 (step = f / (changes + 2)). |
| `immigrants` | output | int | 0 |  | Characters created by state 3. |
| `deaths` | output | int | 0 |  | Entities given -2000 health by state 6. |
| `rehousing_passes` | output | int | 0 |  | Runs of the state 7 residence search. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunCityPopulationEvent` | native disassembly | RELOC | GOLDTL `0x00556170` | [`he_RunCityPopulationEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunCityPopulationEvent.c) |
| `he_InitAction0x6d` | C source | RELOC | GOLDTL `0x00556110` | [`he_InitAction0x6d.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x6d.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- All transitions were checked against the GOLDTL disassembly at 0x00556170 (jump table at 0x00556a00). The C body in he_RunCityPopulationEvent shows the same states and cm_SendSetHE modes.
- States 4 and 5 are jump table entries that return without action. No writer of 4 or 5 was found in this function.
- This handler does not gate on pending_command_id. It only stores the cm_SendSetHE result there.
- gm_GetCityStatsSummary copies gm_CityStatsBuffer, which gm_UpdateEconomyStats fills each round from gm_CollectOccupancyStats (checked in GOLDTL 0x004faed0): int 4 (+0x10) is the number of inhabitant slots of kind 0 or 1 (0x004fb15f), int 8 (+0x20) the sum of gm_GetBuildingSlotLimits over all buildings, at least twice the word at 0x696180 (0x004fb126 to 0x004fb162), float 1 (+0x4) is 1 - (inhabitants with a workplace +0x16c) / inhabitants, the unemployment rate (0x004fb1b5), float 3 (+0xc) is 1 - (inhabitants with a Wohnsitz +0x170) / inhabitants, the homelessness rate (0x004fb1a4), and float 9 (+0x24) the satisfaction value. The town statistics dialog shows them with texts 0x1f21 (unemployment), 0x1f22 (inhabitants sleeping in the streets) and 0x1f15 (satisfaction). So f = (int 8 - int 4) / int 8 is the free share of those building slots, and an unhappy town (low float 9) raises the threshold that the hourly roll must beat, so fewer people move in.
- due_minutes is a simulation aid. The code compares the hour word of the due time at +0x56; the minute part is approximated.
- GOLDDETL uses different addresses for the entity slot fields (0x79cd48, 0x79ceac, 0x79ceb0); the logic is the same per the shared C source.
