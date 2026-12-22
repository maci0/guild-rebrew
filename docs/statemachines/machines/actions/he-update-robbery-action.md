# Streife (patrol) action, kind 0x43 (HE_STREIFE)

Generated from [`data/actions/he-update-robbery-action.json`](../../data/actions/he-update-robbery-action.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A Streife (patrol) guards a building and its surroundings. Kind 0x43 (67), HE_STREIFE (patrol) in he_ActionNames, started by he_InitStreife. Up to four members walk from their start building to a target, then around up to four nearby waypoints, lap after lap, until 480 minutes (8 hours) have passed. They then walk home and the house earns money for the shift. State changes go through cm_SendSetHE.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-robbery-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 46 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Streife (patrol) action, kind 0x43 (HE_STREIFE)](../../svg/actions/he-update-robbery-action.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Walk to target" as s1
    state "2 Wait for arrival" as s2
    state "3 Next waypoint" as s3
    state "0x400 Offender caught" as s4
    state "1 Return home and get paid" as s5
    state "-2 Abort requested" as s6
    state "-1 End requested" as s7
    state "Freed" as s8
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: start [hold]
    s0 --> s1: start
    s1 --> s1: step [hold]
    s1 --> s7: step [!members_alive]
    s1 --> s4: step [interrupt && moving]
    s1 --> s3: step [interrupt]
    s1 --> s1: interrupt
    s5 --> s5: step [hold]
    s5 --> s7: step [!members_alive]
    s5 --> s4: step [interrupt && moving]
    s5 --> s3: step [interrupt]
    s5 --> s5: interrupt
    s2 --> s2: step [hold]
    s2 --> s7: step [!members_alive]
    s2 --> s4: step [interrupt && moving]
    s2 --> s3: step [interrupt]
    s2 --> s2: interrupt
    s3 --> s3: step [hold]
    s3 --> s7: step [!members_alive]
    s3 --> s4: step [interrupt && moving]
    s3 --> s3: step [interrupt]
    s3 --> s3: interrupt
    s4 --> s4: step [hold]
    s4 --> s7: step [!members_alive]
    s4 --> s4: step [interrupt && moving]
    s4 --> s3: step [interrupt]
    s4 --> s4: interrupt
    s1 --> s7: step [!bld_found]
    s1 --> s2: step
    s2 --> s2: step [moving]
    s2 --> s3: step
    s3 --> s5: step [elapsed_over]
    s3 --> s5: step [wp ＜ waypoints && !bld_found]
    s3 --> s2: step [wp ＜ waypoints]
    s3 --> s1: step
    s5 --> s7: step [!bld_found]
    s5 --> s7: step
    s6 --> s8: step [hold]
    s6 --> s7: step [!members_alive]
    s6 --> s4: step [interrupt && moving]
    s6 --> s3: step [interrupt]
    s6 --> s7: step [!bld_found]
    s6 --> s8: step
    s7 --> s8: step
    any_state --> s7: cancel
    any_state --> s6: abort
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The action record exists but its start handler has not run yet. |  |
| 0 Walk to target | `0` | normal | The Streife (patrol) sets out. All members walk to the building they are meant to guard. |  |
| 2 Wait for arrival | `2` | normal | The members are on their way. The patrol waits until nobody is walking any more. |  |
| 3 Next waypoint | `3` | normal | The patrol stands at a stop of its round and decides where to go next: another nearby building, a new lap, or home when the shift is over. | [Streife waypoint cursor](he-update-robbery-action-waypoints.md) |
| 0x400 Offender caught | `0x400` | normal | The patrol has caught an offender and deals with him. It waits until no member is moving, then resumes at state 3. |  |
| 1 Return home and get paid | `1` | normal | The shift is over. The members walk back to their home building and the house that sent the patrol receives money for it. |  |
| -2 Abort requested | `-2` | normal | The patrol is called off from outside. The members are sent home and the house earns nothing. |  |
| -1 End requested | `-1` | normal | The patrol has finished or was cancelled. The next call removes the record. |  |
| Freed |  | final | The patrol is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `hold` | Created | The record is on hold (flag 4 at +0x78), so the handler leaves it untouched this call. |  |  | `he_InitStreife.c:35` |
| 1 | Created | start |  | 0 Walk to target | Records the start time at +0x44, collects the first eight buildings found within 950 units of the target (not the target, not the start building +0xb0, not type 0x47) and stores up to four of them in shuffled order as waypoints (+0xb4), clears +0xd8, +0xdc and +0xd4 and sends cm_SendSetHE(0). |  | `gm_GenerateShuffledIndices` `gm_AddTime` `cm_SendSetHE` `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` | `he_InitStreife.c:81` |
| 2 | 0 Walk to target | step | `hold` | 0 Walk to target | The record is on hold (flag 4 at +0x78), so the handler leaves it untouched this call. |  |  | `he_UpdateRobberyAction.c:59` |
| 3 | 0 Walk to target | step | `!members_alive` | -1 End requested | No member id at +0xc4 resolves: cm_SendSetHE(-1). |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:76` |
| 4 | 0 Walk to target | step | `interrupt && moving` | 0x400 Offender caught | The patrol has caught an offender, so it breaks off before walking to its target, and its members are still moving. +0xd4 is not -1 (he_DetectNearbyPatrolAction stores the offender's action serial there), so action_state is forced to 0x400. cm_SendSetHE(0x400) after 4 minutes. |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:211` |
| 5 | 0 Walk to target | step | `interrupt` | 3 Next waypoint | The patrol has finished with the offender it caught and picks its next stop instead of setting out anew. +0xd4 = -1 and cm_SendSetHE(3). | `interrupt = 0` | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:221` |
| 6 | 0 Walk to target | interrupt |  | 0 Walk to target | The patrol catches an offender before it sets out for its target. The round pauses on the next call. | `interrupt = 1` |  | `he_UpdateRobberyAction.c:83` |
| 7 | 1 Return home and get paid | step | `hold` | 1 Return home and get paid | The record is on hold (flag 4 at +0x78), so the handler leaves it untouched this call. |  |  | `he_UpdateRobberyAction.c:59` |
| 8 | 1 Return home and get paid | step | `!members_alive` | -1 End requested | No member id at +0xc4 resolves: cm_SendSetHE(-1). |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:76` |
| 9 | 1 Return home and get paid | step | `interrupt && moving` | 0x400 Offender caught | The patrol has caught an offender at the end of its shift, so the walk home waits while members are still moving. +0xd4 is not -1, so action_state is forced to 0x400. cm_SendSetHE(0x400) after 4 minutes. |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:211` |
| 10 | 1 Return home and get paid | step | `interrupt` | 3 Next waypoint | The patrol has finished with the offender it caught. It goes back to choosing a next stop, where the shift time is tested again. +0xd4 = -1 and cm_SendSetHE(3). | `interrupt = 0` | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:221` |
| 11 | 1 Return home and get paid | interrupt |  | 1 Return home and get paid | The patrol catches an offender at the end of its shift. The walk home pauses on the next call. | `interrupt = 1` |  | `he_UpdateRobberyAction.c:83` |
| 12 | 2 Wait for arrival | step | `hold` | 2 Wait for arrival | The record is on hold (flag 4 at +0x78), so the handler leaves it untouched this call. |  |  | `he_UpdateRobberyAction.c:59` |
| 13 | 2 Wait for arrival | step | `!members_alive` | -1 End requested | No member id at +0xc4 resolves: cm_SendSetHE(-1). |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:76` |
| 14 | 2 Wait for arrival | step | `interrupt && moving` | 0x400 Offender caught | The patrol has caught an offender on its way to a stop, and its members are still moving. +0xd4 is not -1, so action_state is forced to 0x400. cm_SendSetHE(0x400) after 4 minutes. |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:211` |
| 15 | 2 Wait for arrival | step | `interrupt` | 3 Next waypoint | The patrol has finished with the offender it caught on the way and picks its next stop. +0xd4 = -1 and cm_SendSetHE(3). | `interrupt = 0` | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:221` |
| 16 | 2 Wait for arrival | interrupt |  | 2 Wait for arrival | The patrol catches an offender on its way to a stop. The round pauses on the next call. | `interrupt = 1` |  | `he_UpdateRobberyAction.c:83` |
| 17 | 3 Next waypoint | step | `hold` | 3 Next waypoint | The record is on hold (flag 4 at +0x78), so the handler leaves it untouched this call. |  |  | `he_UpdateRobberyAction.c:59` |
| 18 | 3 Next waypoint | step | `!members_alive` | -1 End requested | No member id at +0xc4 resolves: cm_SendSetHE(-1). |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:76` |
| 19 | 3 Next waypoint | step | `interrupt && moving` | 0x400 Offender caught | The patrol has caught an offender before choosing its next stop, and its members are still moving. +0xd4 is not -1, so action_state is forced to 0x400. cm_SendSetHE(0x400) after 4 minutes. |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:211` |
| 20 | 3 Next waypoint | step | `interrupt` | 3 Next waypoint | The patrol has finished with the offender it caught and can now choose its next stop. +0xd4 = -1 and cm_SendSetHE(3). | `interrupt = 0` | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:221` |
| 21 | 3 Next waypoint | interrupt |  | 3 Next waypoint | The patrol catches an offender while it chooses its next stop. The round pauses on the next call. | `interrupt = 1` |  | `he_UpdateRobberyAction.c:83` |
| 22 | 0x400 Offender caught | step | `hold` | 0x400 Offender caught | The record is on hold (flag 4 at +0x78), so the handler leaves it untouched this call. |  |  | `he_UpdateRobberyAction.c:59` |
| 23 | 0x400 Offender caught | step | `!members_alive` | -1 End requested | No member id at +0xc4 resolves: cm_SendSetHE(-1). |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:76` |
| 24 | 0x400 Offender caught | step | `interrupt && moving` | 0x400 Offender caught | The patrol is still busy with the offender it caught, because a member is still moving. +0xd4 is not -1, so action_state is forced to 0x400. cm_SendSetHE(0x400) after 4 minutes. |  | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:211` |
| 25 | 0x400 Offender caught | step | `interrupt` | 3 Next waypoint | Nobody in the patrol is moving any more, so it lets the offender go and resumes its round. +0xd4 = -1 and cm_SendSetHE(3). | `interrupt = 0` | `gm_AddTime` `cm_SendSetHE` `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:221` |
| 26 | 0x400 Offender caught | interrupt |  | 0x400 Offender caught | A new offender serial arrives while the patrol is already busy with one. he_DetectNearbyPatrolAction skips patrols whose +0xd4 is not -1, so this does not happen through that function. | `interrupt = 1` |  | `he_UpdateRobberyAction.c:83` |
| 27 | 0 Walk to target | step | `!bld_found` | -1 End requested | The building to guard no longer exists, so the patrol ends. |  | `cm_SendSetHE` `gm_StartFilteredEntitySearch` `gm_AddTime` | `he_UpdateRobberyAction.c:161` |
| 28 | 0 Walk to target | step |  | 2 Wait for arrival | All members walk to the target building (+0xac), movement name Streife. cm_SendSetHE(2) after 2 minutes. |  | `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `cm_SendSetHE` `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `gm_AddTime` | `he_UpdateRobberyAction.c:182` |
| 29 | 2 Wait for arrival | step | `moving` | 2 Wait for arrival | A member's character instance field +0x128 is nonzero. |  | `gm_LookupEntityRecordById` | `he_UpdateRobberyAction.c:192` |
| 30 | 2 Wait for arrival | step |  | 3 Next waypoint | Everybody has arrived. The patrol decides on its next stop. |  | `cm_SendSetHE` `gm_LookupEntityRecordById` `gm_AddTime` | `he_UpdateRobberyAction.c:200` |
| 31 | 3 Next waypoint | step | `elapsed_over` | 1 Return home and get paid | More than 480 minutes (8 hours) since the start time at +0x44. |  | `cm_SendSetHE` `gm_GetElapsedMinutes` `gm_AddTime` | `he_UpdateRobberyAction.c:229` |
| 32 | 3 Next waypoint | step | `wp < waypoints && !bld_found` | 1 Return home and get paid | The next building of the round was removed. The patrol gives up the round and goes home. | `wp++` | `cm_SendSetHE` `gm_GetElapsedMinutes` `gm_StartFilteredEntitySearch` `gm_AddTime` | `he_UpdateRobberyAction.c:237` |
| 33 | 3 Next waypoint | step | `wp < waypoints` | 2 Wait for arrival | Members walk to waypoint +0xb4[wp] and queue a random gestik/* animation. | `wp++` | `ch_StartMovement` `cm_RequestPlayAnimation` `cm_SendSetHE` `gm_GetElapsedMinutes` `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `gm_RandomMod` `gm_AddTime` | `he_UpdateRobberyAction.c:264` |
| 34 | 3 Next waypoint | step |  | 0 Walk to target | Waypoints used up: next lap starts at the target again. | `wp = 0`<br>`laps++` | `cm_SendSetHE` `gm_GetElapsedMinutes` `gm_AddTime` | `he_UpdateRobberyAction.c:278` |
| 35 | 1 Return home and get paid | step | `!bld_found` | -1 End requested | The home building no longer exists. The patrol ends without the walk home and without a payment. |  | `cm_SendSetHE` `gm_StartFilteredEntitySearch` `gm_AddTime` | `he_UpdateRobberyAction.c:161` |
| 36 | 1 Return home and get paid | step |  | -1 End requested | The shift ends and the house is paid. Members walk back to the start building (+0xb0, object 0x146). If at least one member has a character instance, the house receives a random amount scaled by each such member's level: cm_RequestMoveCredits(house, -1, town, amount), receiver first (message 0x1a6a). cm_SendSetHE(-1). | `rewarded = 1` | `ch_StartMovement` `he_AssignActionSlot` `he_MessageBoxQuickjump` `cm_RequestMoveCredits` `cm_SendSetHE` `gm_StartFilteredEntitySearch` `gm_QueryEntities` `gm_LookupEntityRecordById` `gm_RandomMod` `cm_SendCancelCharacterActions` `gm_ConvertUnitsToAmount` `io_FormatTextBuffer` `gm_AddTime` | `he_UpdateRobberyAction.c:152` |
| 37 | -2 Abort requested | step | `hold` | Freed | The record is on hold but an abort was requested: it is removed at once. |  | `he_FreeAction` | `he_UpdateRobberyAction.c:61` |
| 38 | -2 Abort requested | step | `!members_alive` | -1 End requested | No patrol member is left alive, so there is nobody to send home. The record is ended. |  | `cm_SendSetHE` `gm_LookupEntityRecordById` `gm_AddTime` | `he_UpdateRobberyAction.c:76` |
| 39 | -2 Abort requested | step | `interrupt && moving` | 0x400 Offender caught | The patrol has caught an offender and members are still walking: the abort is lost and the patrol waits (see notes). |  | `cm_SendSetHE` `gm_LookupEntityRecordById` `gm_AddTime` | `he_UpdateRobberyAction.c:211` |
| 40 | -2 Abort requested | step | `interrupt` | 3 Next waypoint | The patrol has just finished with an offender: the abort is lost and the patrol resumes its round (see notes). | `interrupt = 0` | `cm_SendSetHE` `gm_LookupEntityRecordById` `gm_AddTime` | `he_UpdateRobberyAction.c:221` |
| 41 | -2 Abort requested | step | `!bld_found` | -1 End requested | The home building is gone, so the aborted patrol just ends. |  | `cm_SendSetHE` `gm_StartFilteredEntitySearch` `gm_AddTime` | `he_UpdateRobberyAction.c:161` |
| 42 | -2 Abort requested | step |  | Freed | Runs the walk home of state 1 without the payment, then frees. Each member is bound to the record with he_AssignActionSlot just before the record is freed. |  | `ch_StartMovement` `he_FreeAction` `gm_StartFilteredEntitySearch` `gm_QueryEntities` `gm_LookupEntityRecordById` `gm_RandomMod` `cm_SendCancelCharacterActions` `he_AssignActionSlot` | `he_UpdateRobberyAction.c:126` |
| 43 | -1 End requested | step |  | Freed | The finished patrol is removed. |  | `he_FreeAction` | `he_UpdateRobberyAction.c:54` |
| 44 | any state | cancel |  | -1 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `he_UpdateRobberyAction.c:53` |
| 45 | any state | abort |  | -2 Abort requested | The patrol is called off from outside with the abort value -2. |  |  | `he_UpdateRobberyAction.c:79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | start handler | The start handler runs once when the record is created. |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |
| `abort` | abort (-2) | action_state is set to -2 from outside. |
| `interrupt` | offender caught (+0xd4 set) | he_DetectNearbyPatrolAction, called by an offender's action such as the Einbruch (burglary), finds this patrol close by. It stores the serial of that action in +0xd4, turns the members toward the offender, sets the due time 8 minutes ahead and sends cm_SendSetHE(0x400). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78. |
| `members_alive` | input | bool | 1 |  | At least one of the four member ids at +0xc4 resolves. |
| `moving` | input | bool | 0 |  | A member's character instance has a nonzero field +0x128. |
| `bld_found` | input | bool | 1 |  | The building lookup of the current state succeeds. |
| `elapsed_over` | input | bool | 0 |  | gm_GetElapsedMinutes(+0x44, now) > 0x1e0. |
| `waypoints` | input | int | 4 | 0..4 | Number of valid waypoint ids at +0xb4. |
| `interrupt` | internal | bool | 0 |  | +0xd4 is not -1: the patrol has caught an offender. he_DetectNearbyPatrolAction stores the serial of the offender's action there. |
| `wp` | internal | int | 0 | 0..4 | Waypoint cursor at +0xd8. |
| `laps` | output | int | 0 |  | Lap counter byte at +0xdc. |
| `rewarded` | output | bool | 0 |  | The house was credited with the earnings of the patrol. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateRobberyAction` | C source | RELOC | GOLDTL `0x0054da10` | [`he_UpdateRobberyAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateRobberyAction.c) |
| `he_InitStreife` | C source | RELOC | GOLDTL `0x0054d840` | [`he_InitStreife.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitStreife.c) |

## Sub-machines

- [Streife waypoint cursor](he-update-robbery-action-waypoints.md): Cursor +0xd8 into the four waypoint ids at +0xb4 of a Streife action. State 3 of the patrol reads the cursor, sends the members to that waypoint and advances it; when the cursor passes the last valid waypoint it is reset and the lap counter at +0xdc goes up. Kind 0x43 is HE_STREIFE (patrol) in he_ActionNames.

## Notes

- The file and function are named he_UpdateRobberyAction, but the handler is registered for kind 67 together with he_InitStreife (he_RegisterEventHandlers.c:135) and all its strings say Streife (patrol).
- A -2 abort is handled by running state 1 with a flag that frees the record before the payment. If +0xd4 is set at that moment the abort is lost: the function overwrites action_state with 0x400 first (lines 79 to 85).
- The source of he_InitStreife carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0054d840 as RELOC.
- The sprintf calls that build GOTO_START, GOTO_TARGET and GOTO_NEXT texts have no consumer in the function.
