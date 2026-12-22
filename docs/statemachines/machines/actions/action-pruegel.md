# Pruegel (hired beating) action

Generated from [`data/actions/action-pruegel.json`](../../data/actions/action-pruegel.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x1a, Pruegel (pay a thug to beat up a person). The record waits for the thug character to be allocated, walks him to the victim's building, checks for a nearby patrol and resolves the beating by a skill check, then removes him. Only a thug released by a patrol (state 9) is sent home first; after a beating no walk is started, so state 5 normally finds him standing and ends the action. Each he_RunPruegel call handles the current action_state. Kind 0x1a is HE_PRUEGEL (beating) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-pruegel)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 11 | 42 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Pruegel (hired beating) action](../../svg/actions/action-pruegel.svg)

```mermaid
stateDiagram-v2
    state "0 Wait for thug" as s0
    state "1 Send thug to victim" as s1
    state "2 Walking to victim" as s2
    state "4 Resolve beating" as s3
    state "5 Wait until thug stops" as s4
    state "7 Patrol check" as s5
    state "8 Caught, wait for crime record" as s6
    state "9 Held by patrol" as s7
    state "-1 Abort or done" as s8
    state "-2 Cancelled" as s9
    state "Freed" as s10
    [*] --> s0
    s0 --> s0: tick [cmd_pending]
    s0 --> s1: tick [!cmd_pending && cmd_ok]
    s0 --> s8: tick [!cmd_pending && !cmd_ok]
    s1 --> s10: tick [!fighter_id_set]
    s1 --> s2: tick [dest_found]
    s1 --> s3: tick [!dest_found]
    s2 --> s10: tick [!fighter_id_set]
    s2 --> s8: tick [!fighter_found]
    s2 --> s2: tick [fighter_found && fighter_moving]
    s2 --> s5: tick [fighter_found && !fighter_moving]
    s5 --> s10: tick [!fighter_id_set]
    s5 --> s6: tick [dest_found && target_found && patrol_detected]
    s5 --> s3: tick [!(dest_found && target_found && patrol_detected)]
    s6 --> s10: tick [!fighter_id_set]
    s6 --> s6: tick [cmd_pending]
    s6 --> s7: tick [!cmd_pending && arrest_valid]
    s6 --> s8: tick [!cmd_pending && !arrest_valid]
    s7 --> s10: tick [!fighter_id_set]
    s7 --> s8: tick [patrol_holds == 2]
    s7 --> s7: tick [patrol_holds == 1]
    s7 --> s4: tick [patrol_holds == 0]
    s3 --> s10: tick [!fighter_id_set]
    s3 --> s3: tick [!due]
    s3 --> s8: tick [due && !target_found]
    s3 --> s4: tick [due && target_found && target_has_2c0]
    s3 --> s4: tick [due && target_found && !target_has_2c0 && targe…]
    s3 --> s4: tick [due && target_found && !target_has_2c0 && !targ…]
    s3 --> s4: tick [due && target_found && !target_has_2c0 && !targ…]
    s4 --> s10: tick [!fighter_id_set]
    s4 --> s8: tick [!fighter_found]
    s4 --> s4: tick [fighter_found && fighter_moving]
    s4 --> s8: tick [fighter_found && !fighter_moving]
    s8 --> s10: tick
    s9 --> s10: tick
    s0 --> s9: cancel
    s1 --> s9: cancel
    s2 --> s9: cancel
    s3 --> s9: cancel
    s4 --> s9: cancel
    s5 --> s9: cancel
    s6 --> s9: cancel
    s7 --> s9: cancel
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Wait for thug | `0` | initial | A house has ordered a beating and waits for the thug to appear. he_AllocPruegelAction queued cm_SendAllocCharacter(0x11, ..., "PRUEGEL") and stored the command id in +0xcc. |  |
| 1 Send thug to victim | `1` | normal | The thug exists and has been paid. He is about to be sent to the building where the victim is. |  |
| 2 Walking to victim | `2` | normal | Polls the thug every 4 minutes until he stops moving. |  |
| 4 Resolve beating | `4` | normal | The thug has reached the victim. Once the wait time is over, the beating is decided by a skill check and by protective items the victim holds. |  |
| 5 Wait until thug stops | `5` | normal | Polls the thug every 4 minutes until he stops moving. Only the state 9 exit starts a walk home; after the beating in state 4 nothing starts one, so the thug is usually already standing. |  |
| 7 Patrol check | `7` | normal | The thug has arrived. The game checks whether a patrol is close enough to catch him before he can strike. |  |
| 8 Caught, wait for crime record | `8` | normal | A patrol saw the thug. The action waits until the crime has been recorded so the evidence can be linked to the patrol. |  |
| 9 Held by patrol | `9` | normal | The patrol holds the thug. The action waits until the patrol action lets go of him. |  |
| -1 Abort or done | `-1` | normal | Written by this function. The next call removes the thug and frees the record. |  |
| -2 Cancelled | `-2` | normal | Written by he_CancelInvalidBuildingAction, or by the pre-switch check in the same call. |  |
| Freed |  | final | The beating is over or was called off. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Wait for thug | tick | `cmd_pending` | 0 Wait for thug | Character allocation still pending. |  | `cm_GetCommandStatus` | `he_RunPruegel.c:67` |
| 1 | 0 Wait for thug | tick | `!cmd_pending && cmd_ok` | 1 Send thug to victim | Thug exists. Adds the fee +0xd8 to field +0x28 of the house's table entry, stores the thug id in +0xc8, transfers the fee, binds the action slot, clears +0xcc. |  | `cm_GetCommandResult` `gm_GetEntityTableEntry` `cm_RequestTransferCurrencyNoKill` `he_AssignActionSlot` | `he_RunPruegel.c:84` |
| 2 | 0 Wait for thug | tick | `!cmd_pending && !cmd_ok` | -1 Abort or done | No thug could be found for the job, so the beating is called off. The character allocation failed. |  |  | `he_RunPruegel.c:88` |
| 3 | 1 Send thug to victim | tick | `!fighter_id_set` | Freed | Pre-switch check writes -2 and the -2 case frees the record in the same call. cm_RequestKillSpieler runs only if +0xc8 is not -1. |  | `he_FreeAction` | `he_RunPruegel.c:61` |
| 4 | 1 Send thug to victim | tick | `dest_found` | 2 Walking to victim | Starts the walk to the building +0xd0 and stores the movement command in +0xcc. |  | `gm_StartFilteredEntitySearch` `ch_StartMovement` | `he_RunPruegel.c:102` |
| 5 | 1 Send thug to victim | tick | `!dest_found` | 4 Resolve beating | No destination building: goes straight to the resolution. |  |  | `he_RunPruegel.c:146` |
| 6 | 2 Walking to victim | tick | `!fighter_id_set` | Freed | The thug's entity id is missing, so the action cannot continue. It is cancelled and released in the same call. |  | `he_FreeAction` | `he_RunPruegel.c:61` |
| 7 | 2 Walking to victim | tick | `!fighter_found` | -1 Abort or done | The thug no longer exists, so the beating is called off. |  |  | `he_RunPruegel.c:110` |
| 8 | 2 Walking to victim | tick | `fighter_found && fighter_moving` | 2 Walking to victim | The thug is still walking to the victim. The next check is 4 minutes from now (+0x52). |  | `gm_AddTime` | `he_RunPruegel.c:117` |
| 9 | 2 Walking to victim | tick | `fighter_found && !fighter_moving` | 7 Patrol check | The thug has stopped walking: he is at the victim's building and the patrol check follows. |  |  | `he_RunPruegel.c:120` |
| 10 | 7 Patrol check | tick | `!fighter_id_set` | Freed | The thug's entity id is missing, so the action cannot continue. It is cancelled and released in the same call. |  | `he_FreeAction` | `he_RunPruegel.c:61` |
| 11 | 7 Patrol check | tick | `dest_found && target_found && patrol_detected` | 8 Caught, wait for crime record | A patrol saw the thug. Records crime 0x15 (command id to +0xcc), stores the patrol entity id in +0xd4, sets +0x52 to now. | `crime_recorded = 1` | `he_DetectNearbyPatrolAction` `gm_TryRecordCrime` | `he_RunPruegel.c:139` |
| 12 | 7 Patrol check | tick | `!(dest_found && target_found && patrol_detected)` | 4 Resolve beating | No patrol nearby, or the building or victim is missing: the thug proceeds to the beating unobserved. |  |  | `he_RunPruegel.c:146` |
| 13 | 8 Caught, wait for crime record | tick | `!fighter_id_set` | Freed | The thug's entity id is missing, so the action cannot continue. It is cancelled and released in the same call. |  | `he_FreeAction` | `he_RunPruegel.c:61` |
| 14 | 8 Caught, wait for crime record | tick | `cmd_pending` | 8 Caught, wait for crime record | Crime record command still pending. |  |  | `he_RunPruegel.c:151` |
| 15 | 8 Caught, wait for crime record | tick | `!cmd_pending && arrest_valid` | 9 Held by patrol | Links the evidence to the patrol entity if both exist, adds 10 minutes to +0x52. |  | `he_StartHandlungSearch` `cm_GetCommandResult` `cm_RequestLinkEvidence` `gm_AddTime` | `he_RunPruegel.c:162` |
| 16 | 8 Caught, wait for crime record | tick | `!cmd_pending && !arrest_valid` | -1 Abort or done | The arrest cannot be completed because the building, the patrol or the crime record is gone, so the action is aborted. |  |  | `he_RunPruegel.c:166` |
| 17 | 9 Held by patrol | tick | `!fighter_id_set` | Freed | The thug's entity id is missing, so the action cannot continue. It is cancelled and released in the same call. |  | `he_FreeAction` | `he_RunPruegel.c:61` |
| 18 | 9 Held by patrol | tick | `patrol_holds == 2` | -1 Abort or done | The patrol action that held the thug no longer exists, so the action is aborted and the thug removed. |  | `he_StartHandlungSearch` | `he_RunPruegel.c:171` |
| 19 | 9 Held by patrol | tick | `patrol_holds == 1` | 9 Held by patrol | The patrol still holds the thug. The next check is 6 minutes later (added to +0x52). |  | `gm_AddTime` | `he_RunPruegel.c:175` |
| 20 | 9 Held by patrol | tick | `patrol_holds == 0` | 5 Wait until thug stops | Patrol let go: thug walks back to +0x10, +0x52 = now + 4 minutes. |  | `ch_StartMovement` `gm_AddTime` | `he_RunPruegel.c:181` |
| 21 | 4 Resolve beating | tick | `!fighter_id_set` | Freed | The thug's entity id is missing, so the action cannot continue. It is cancelled and released in the same call. |  | `he_FreeAction` | `he_RunPruegel.c:61` |
| 22 | 4 Resolve beating | tick | `!due` | 4 Resolve beating | The thug is still waiting for the moment of the beating. |  |  | `he_RunPruegel.c:189` |
| 23 | 4 Resolve beating | tick | `due && !target_found` | -1 Abort or done | The victim no longer exists, so there is nobody to beat and the action is aborted. |  |  | `he_RunPruegel.c:195` |
| 24 | 4 Resolve beating | tick | `due && target_found && target_has_2c0` | 5 Wait until thug stops | Victim holds object 0x2c0: the house entity loses 1 action point. Messages 0x1012 (to the instigator) and 0x1010 (to the victim) go only to entity types 6 and 7. | `outcome = 1`<br>`attacker_ap_delta = -1` | `gm_EvalSkill3PrivilegeCheck` `gm_HasActiveSpecialObject` `gm_ModifyHealth` `he_PostEntityMessage` | `he_RunPruegel.c:209` |
| 25 | 4 Resolve beating | tick | `due && target_found && !target_has_2c0 && target_has_17c` | 5 Wait until thug stops | Victim holds object 0x17c: no damage, message 0xff3 to the instigator. | `outcome = 2` | `gm_EvalSkill3PrivilegeCheck` `gm_HasActiveSpecialObject` `he_PostEntityMessage` | `he_RunPruegel.c:217` |
| 26 | 4 Resolve beating | tick | `due && target_found && !target_has_2c0 && !target_has_17c && skill_win` | 5 Wait until thug stops | Success: messages 0x173b and 0x173a, victim loses 2 action points (1 with object 0x2b4), crime 0x15 recorded, cm_RequestCopyEntityData(-0x19) unless the victim is type 6 or 7. | `outcome = 3`<br>`target_ap_delta = target_has_2b4 ? -1 : -2`<br>`crime_recorded = 1` | `gm_EvalSkill3PrivilegeCheck` `gm_ModifyHealth` `gm_TryRecordCrime` `cm_RequestCopyEntityData` | `he_RunPruegel.c:260` |
| 27 | 4 Resolve beating | tick | `due && target_found && !target_has_2c0 && !target_has_17c && !skill_win` | 5 Wait until thug stops | Failure: messages 0x173d and 0x173c, no damage, crime 0x15 still recorded, and cm_RequestCopyEntityData(-0x19) unless the victim is type 6 or 7, as on success. | `outcome = 4`<br>`crime_recorded = 1` | `gm_EvalSkill3PrivilegeCheck` `gm_TryRecordCrime` `cm_RequestCopyEntityData` | `he_RunPruegel.c:260` |
| 28 | 5 Wait until thug stops | tick | `!fighter_id_set` | Freed | The thug's entity id is missing, so the action cannot continue. It is cancelled and released in the same call. |  | `he_FreeAction` | `he_RunPruegel.c:61` |
| 29 | 5 Wait until thug stops | tick | `!fighter_found` | -1 Abort or done | The thug is gone before reaching home; the action ends. |  |  | `he_RunPruegel.c:265` |
| 30 | 5 Wait until thug stops | tick | `fighter_found && fighter_moving` | 5 Wait until thug stops | The thug is still walking. The next check is 4 minutes from now (+0x52). |  | `gm_AddTime` | `he_RunPruegel.c:271` |
| 31 | 5 Wait until thug stops | tick | `fighter_found && !fighter_moving` | -1 Abort or done | The thug has stopped moving (home again after a patrol release, or still at the victim after a beating) and his job is done. |  |  | `he_RunPruegel.c:273` |
| 32 | -1 Abort or done | tick |  | Freed | The job is over or failed: the hired thug is removed from the game and the record is released. | `fighter_killed = fighter_id_set` | `cm_RequestKillSpieler` `he_FreeAction` | `he_RunPruegel.c:280` |
| 33 | -2 Cancelled | tick |  | Freed | The action was cancelled: the hired thug is removed from the game and the record is released. | `fighter_killed = fighter_id_set` | `cm_RequestKillSpieler` `he_FreeAction` | `he_RunPruegel.c:280` |
| 34 | 0 Wait for thug | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 35 | 1 Send thug to victim | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 36 | 2 Walking to victim | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 37 | 4 Resolve beating | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 38 | 5 Wait until thug stops | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 39 | 7 Patrol check | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 40 | 8 Caught, wait for crime record | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 41 | 9 Held by patrol | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunPruegel(action) | One call from the action dispatcher. |
| `cancel` | action_state = -2 (owner invalid) | he_CancelInvalidBuildingAction runs before every dispatch. Kind 0x1a is on its list: when the owning house entity no longer matches or its health is 0 or less, it writes -2 and sets +0x52 to the current game time. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fighter_id_set` | input | bool | 1 |  | +0xc8 (thug entity id) is neither 0 nor -1. Checked before the switch whenever action_state > 0; if it is not set the state becomes -2 in the same call. |
| `cmd_pending` | input | bool | 0 |  | +0xcc is not -1 and cm_GetCommandStatus(+0xcc) == 0: the queued command has not finished. |
| `cmd_ok` | input | bool | 1 |  | cm_GetCommandResult(+0xcc) returned a result record (state 0: the allocated thug). |
| `dest_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xd0) found the building where the victim is. |
| `fighter_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xc8) found the thug. |
| `fighter_moving` | input | bool | 0 |  | Field +0x128 of the thug's object (+0x184) is nonzero: he is still walking. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb4) found the victim. |
| `patrol_detected` | input | bool | 0 |  | he_DetectNearbyPatrolAction found a patrol action near the building (radius constant 0x457a0000 = 4000.0f). |
| `arrest_valid` | input | bool | 1 |  | State 8: the building +0xac exists, the patrol action +0xd4 exists, its +0xd4 equals this action's serial and +0xcc is not -1. |
| `patrol_holds` | input | int | 1 | 0 = released, 1 = still holding, 2 = gone | State 9: 1 = patrol action exists and its +0xd4 still equals this serial, 0 = it exists but points elsewhere, 2 = patrol action no longer exists. |
| `due` | input | bool | 0 |  | gm_CompareGameTime(action+0x52, gm_GameTime) < 0: the wait time has passed. |
| `target_has_2c0` | input | bool | 0 |  | gm_HasActiveSpecialObject(victim, 0x2c0): the beating backfires. |
| `target_has_17c` | input | bool | 0 |  | gm_HasActiveSpecialObject(victim, 0x17c): the beating has no effect. |
| `skill_win` | input | bool | 0 |  | gm_EvalSkill3PrivilegeCheck(house entity, victim) returned nonzero: the beating succeeds. |
| `target_has_2b4` | input | bool | 0 |  | gm_HasActiveSpecialObject(victim, 0x2b4): damage is 1 instead of 2. |
| `outcome` | output | int | 0 | 0 = none, 1 = backfired (0x2c0), 2 = blocked (0x17c), 3 = beaten, 4 = failed | Result of the state 4 resolution. |
| `target_ap_delta` | output | int | 0 |  | Change of the victim's action points (gm_ModifyHealth). |
| `attacker_ap_delta` | output | int | 0 |  | Change of the action points of the instigating house entity. |
| `crime_recorded` | output | bool | 0 |  | gm_TryRecordCrime(0x15, 1, ...) was called. |
| `fighter_killed` | output | bool | 0 |  | cm_RequestKillSpieler(+0xc8, 1) removed the thug when the record was freed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunPruegel` | C source | RELOC | GOLDTL `0x00562ba0` | [`he_RunPruegel.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunPruegel.c) |
| `he_AllocPruegelAction` | C source | RELOC | GOLDTL `0x00562a60` | [`he_AllocPruegelAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocPruegelAction.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- Case 3 (he_RunPruegel.c:183) starts the walk back to +0x10 and advances to 4, but nothing in he_RunPruegel writes 3: states 1 and 7 go straight to 4, so the walk home is started from state 9 only. State 3 is left out of the machine because it is unreachable. State 6 has no case.
- States 2, 5 and 9 have no due-time test of their own; they only move +0x52 forward. he_RunDueActions (he_RunDueActions.c:23) calls a handler only when gm_GameTime is past the record's due time at +0x52, so those writes set the delay until the next tick. That gate is not modelled here.
- The pre-switch check treats +0xc8 == 0 as unset but the -1/-2 case only skips cm_RequestKillSpieler for -1, so a 0 id is passed to cm_RequestKillSpieler. fighter_killed approximates this.
- he_AllocPruegelAction (creation handler for kind 0x1a) sets +0xc8 = -1, queues the thug allocation and picks the destination building +0xd0.
- GOLD 0x0055a980 and GOLDDETL 0x00548d70 have the same size (2104) and status RELOC.
- gm_ModifyHealth changes entity field +0x194, the action points (0 to 50, main_RundenBeginn.c adds 4 plus a personal bonus each round), not the life of the character; the word Health in its name is wrong.
