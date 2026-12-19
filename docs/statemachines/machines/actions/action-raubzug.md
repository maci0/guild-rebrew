# Raubzug (robbery raid) action

Generated from [`data/actions/action-raubzug.json`](../../data/actions/action-raubzug.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x75, Raubzug: up to eight actors (ids at +0x8c) walk from their home building (+0xb0) to the target building (+0xac). If a patrol is near they are caught, held and fined. Otherwise they threaten the occupants for 15 minutes and then loot 35 percent of the inventory value plus part of the stored goods, unless the victim is protected. Each he_RunRaubzug call handles the current action_state.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-raubzug)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 25 | `((HE_ACTION_RECORD*) actionRecord)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Raubzug (robbery raid) action](../../svg/actions/action-raubzug.svg)

```mermaid
stateDiagram-v2
    state "0 Set out" as s0
    state "1 Walking to target" as s1
    state "2 Arrived, patrol check" as s2
    state "3 Caught, wait for crime record" as s3
    state "4 Held by patrol" as s4
    state "5 Threatening, then loot" as s5
    state "-1 Abort" as s6
    state "-2 Cancelled" as s7
    state "Freed" as s8
    [*] --> s0
    s0 --> s8: tick [!target_found]
    s0 --> s1: tick [target_found]
    s1 --> s1: tick [!all_arrived]
    s1 --> s2: tick [all_arrived]
    s2 --> s3: tick [target_found && patrol_detected]
    s2 --> s5: tick [!(target_found && patrol_detected)]
    s3 --> s3: tick [cmd_pending]
    s3 --> s4: tick [!cmd_pending && arrest_valid]
    s3 --> s6: tick [!cmd_pending && !arrest_valid]
    s4 --> s6: tick [patrol_holds == 2]
    s4 --> s4: tick [patrol_holds == 1]
    s4 --> s8: tick [patrol_holds == 0 && home_found]
    s4 --> s8: tick [patrol_holds == 0 && !home_found]
    s5 --> s7: tick [!target_found || !house_entity_found]
    s5 --> s8: tick [target_found && house_entity_found && home_foun…]
    s5 --> s8: tick [target_found && house_entity_found && !(home_fo…]
    s6 --> s8: tick
    s7 --> s8: tick
    s0 --> s7: cancel
    s1 --> s7: cancel
    s2 --> s7: cancel
    s3 --> s7: cancel
    s4 --> s7: cancel
    s5 --> s7: cancel
    s6 --> s7: cancel
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Set out | `0` | initial | The raiders have their orders and are about to leave. he_InitRaubzug set +0x52 to now + 1 second. |  |
| 1 Walking to target | `1` | normal | Re-checked every 4 minutes. |  |
| 2 Arrived, patrol check | `2` | normal | All raiders stand at the target building. The game checks whether a patrol is close enough to catch them. |  |
| 3 Caught, wait for crime record | `3` | normal | A patrol caught the raiders. The action waits until the crime has been recorded so the evidence can be linked to the patrol. |  |
| 4 Held by patrol | `4` | normal | The patrol holds the raiders. When it lets go they are fined, hurt and sent home. |  |
| 5 Threatening, then loot | `5` | normal | Entered with +0x52 = now + 15 minutes. |  |
| -1 Abort | `-1` | normal | The raid was abandoned after the arrest could not be completed. The next call sends the raiders home and ends the action. |  |
| -2 Cancelled | `-2` | normal | The raid was cancelled, either by this handler when the target or the raiding house vanished or from outside. The next call sends the raiders home and ends the action. |  |
| Freed |  | final | The raid is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Set out | tick | `!target_found` | Freed | Target building missing: frees the record at once. | `result = 4` | `gm_StartFilteredEntitySearch` `he_FreeAction` | `0x0056ef52` |
| 1 | 0 Set out | tick | `target_found` | 1 Walking to target | Binds each existing actor to the action slot, cancels its actions and starts its walk to the target. +0x52 = now + 4 minutes. |  | `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `0x0056efe7` |
| 2 | 1 Walking to target | tick | `!all_arrived` | 1 Walking to target | Some raiders are still on the way to the target. The next check is 4 minutes from now (+0x52). |  | `gm_IsEntityAtBuilding` `gm_AddTime` | `0x0056f096` |
| 3 | 1 Walking to target | tick | `all_arrived` | 2 Arrived, patrol check | All raiders have reached the target building. The patrol check follows 1 second from now (+0x52). |  | `gm_AddTime` | `0x0056f084` |
| 4 | 2 Arrived, patrol check | tick | `target_found && patrol_detected` | 3 Caught, wait for crime record | Records crime 0x17 (command id to +0xb4), stores the patrol action's serial in +0xb8 and its +0xb0 in +0xbc, +0x52 = now. | `crime_recorded = 1` | `he_DetectNearbyPatrolAction` `gm_TryRecordCrime` | `0x0056f184` |
| 5 | 2 Arrived, patrol check | tick | `!(target_found && patrol_detected)` | 5 Threatening, then loot | Each actor moves into the target and plays one of three random gestures (gestik_mit_faust_droh, gestikg_herranwinken, spezial_meckern). +0x52 = now + 15 minutes. |  | `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_RandomMod` `cm_RequestPlayAnimation` `gm_AddTime` | `0x0056f236` |
| 6 | 3 Caught, wait for crime record | tick | `cmd_pending` | 3 Caught, wait for crime record | The crime record for the caught raid is still being processed. |  | `cm_GetCommandStatus` | `0x0056f297` |
| 7 | 3 Caught, wait for crime record | tick | `!cmd_pending && arrest_valid` | 4 Held by patrol | Links the crime evidence to the patrol entity when both exist, adds 10 minutes to +0x52. |  | `he_StartHandlungSearch` `cm_GetCommandResult` `cm_RequestLinkEvidence` `gm_AddTime` | `0x0056f313` |
| 8 | 3 Caught, wait for crime record | tick | `!cmd_pending && !arrest_valid` | -1 Abort | The arrest cannot be completed because the target, the patrol or the crime record is gone, so the raid is aborted. |  |  | `0x0056f337` |
| 9 | 4 Held by patrol | tick | `patrol_holds == 2` | -1 Abort | The patrol action that held the raiders no longer exists, so the raid is aborted. |  | `he_StartHandlungSearch` | `0x0056f360` |
| 10 | 4 Held by patrol | tick | `patrol_holds == 1` | 4 Held by patrol | The patrol still holds the raiders. The next check is 6 minutes later (added to +0x52). |  | `gm_AddTime` | `0x0056f387` |
| 11 | 4 Held by patrol | tick | `patrol_holds == 0 && home_found` | Freed | If the target exists and the raiding house resolves, the game requests a fine transfer and sends texts 0x19ea and 0x19eb. If building +0xbc resolves, it sends the fine as a delta to attribute 0x65; when the raiding house does not resolve, that delta comes from an uninitialized local. Every actor takes a health delta of -(100 + gm_RandomMod(100)). Actors walk home and the record is freed. | `result = 3` | `gm_ConvertUnitsToAmount` `he_PostEntityMessage` `cm_RequestTransferCurrencyNoKill` `cm_RequestChangeAttribute` `gm_ApplyEntityHealthDelta` `gm_SetupEntityQuery` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_FreeAction` | `0x0056f5a2` |
| 12 | 4 Held by patrol | tick | `patrol_holds == 0 && !home_found` | Freed | The same conditional fine and health loss apply, but the missing home building leaves the actors without a walk home. | `result = 3` | `gm_ApplyEntityHealthDelta` `he_FreeAction` | `0x0056f54b` |
| 13 | 5 Threatening, then loot | tick | `!target_found \|\| !house_entity_found` | -2 Cancelled | The target building or the raiding house is gone, so the raiders leave without loot. The function writes action_state = -2 itself. |  |  | `0x0056fb6e` |
| 14 | 5 Threatening, then loot | tick | `target_found && house_entity_found && home_found && victim_unprotected` | Freed | Actors walk home and are unbound, crime 0x17 is recorded. Loot: 35 percent of gm_EvalEntityInventoryValue(target) moved with cm_RequestMoveCredits and attribute 0x69 of the target changed by it; if the home has storage (object 0x116) each good in the target's store (object 0x2a) is taken with a gm_RandomMod(100) > 0x32 roll, quantity scaled by 0.1 per actor, minimum 1 (cm_SendSellObjekt); without storage the text "Leider besitzt Ihr keinen Lagerraum..." is used. The money plus the season price of every taken good is added to field +0x14 of the raiding house's table entry (gm_GetEntityTableEntry). Texts 0x1a85 (raider) and 0x1a86 (victim) go to player types 6 and 7. | `result = 1`<br>`crime_recorded = 1` | `gm_TryRecordCrime` `he_HasNoActiveAction0x62` `gm_EvalEntityInventoryValue` `cm_RequestMoveCredits` `cm_RequestChangeAttribute` `gm_GetMsgField` `cm_SendSellObjekt` `gm_GetSeasonPrice` `gm_GetEntityTableEntry` `he_MessageBoxQuickjump` `he_FreeAction` | `0x0056fa7f` |
| 15 | 5 Threatening, then loot | tick | `target_found && house_entity_found && !(home_found && victim_unprotected)` | Freed | No loot. If the home building exists the actors still walk home and crime 0x17 is recorded. Texts 0x19e7 (raider) and 0x19e9 (victim) go to player types 6 and 7. | `result = 2`<br>`crime_recorded = home_found` | `he_HasNoActiveAction0x62` `he_MessageBoxQuickjump` `he_FreeAction` | `0x0056fb59` |
| 16 | -1 Abort | tick |  | Freed | Each existing actor has its actions cancelled, walks to the home building (or to -1 if it is missing) and is unbound from the slot. | `result = result ? result : 4` | `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `0x0056fc30` |
| 17 | -2 Cancelled | tick |  | Freed | Same cleanup as -1 (shared jump table target 0x56fb7e). | `result = result ? result : 4` | `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `0x0056fc30` |
| 18 | 0 Set out | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 19 | 1 Walking to target | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 20 | 2 Arrived, patrol check | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 21 | 3 Caught, wait for crime record | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 22 | 4 Held by patrol | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 23 | 5 Threatening, then loot | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 24 | -1 Abort | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:74` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunRaubzug(action) | One call from the action dispatcher. |
| `cancel` | action_state = -2 (owner invalid) | he_CancelInvalidBuildingAction writes -2 when the action's house entity no longer matches its owner id or has type 0xf. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) finds the target building. |
| `home_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xb0) finds the raiders' home building. |
| `house_entity_found` | input | bool | 1 |  | State 5: gm_LookupEntityRecordById finds the entity of the action's house. |
| `all_arrived` | input | bool | 0 |  | State 1: no listed actor with a character instance fails gm_IsEntityAtBuilding(actor, target). |
| `patrol_detected` | input | bool | 0 |  | State 2: he_DetectNearbyPatrolAction finds a patrol near the target (radius constant 0x451c4000 = 2500.0f). |
| `cmd_pending` | input | bool | 0 |  | State 3: +0xb4 is not -1 and cm_GetCommandStatus(+0xb4) == 0. |
| `arrest_valid` | input | bool | 1 |  | State 3: target building and patrol action (+0xb8) exist, the patrol action's +0xd4 equals this serial and +0xb4 is not -1. |
| `patrol_holds` | input | int | 1 | 0 = released, 1 = still holding, 2 = gone | State 4: 1 = patrol action exists and its +0xd4 still equals this serial, 0 = it points elsewhere, 2 = patrol action is gone. |
| `victim_unprotected` | input | bool | 1 |  | State 5: he_HasNoActiveAction0x62(victim's entity row) returned nonzero. |
| `result` | output | int | 0 | 0 = none, 1 = looted, 2 = repelled or no home building, 3 = caught and released, 4 = aborted | How the raid ended: the raiders took loot, were repelled, were caught and released by a patrol, or the target no longer existed. |
| `crime_recorded` | output | bool | 0 |  | gm_TryRecordCrime(0x17, 1, ...) was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunRaubzug` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0056ee80` | [`he_RunRaubzug.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunRaubzug.c) |
| `he_InitRaubzug` | C source | RELOC | GOLDTL `0x0056ee40` | [`he_InitRaubzug.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitRaubzug.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- he_RunRaubzug is SIZE_MISMATCH in GOLDTL (3556 bytes), so the machine was read from the native code: dispatch at 0x56ef21 (action_state + 2, jump table at 0x56fc44 with 8 entries for -2..5), every write to +0x70 (0x56efe7, 0x56f084, 0x56f184, 0x56f236, 0x56f313, 0x56f337, 0x56f360, 0x56fb6e) and every branch that leads to he_FreeAction. The C body in he_RunRaubzug.c agrees with that control flow. The arithmetic inside the state 5 loot loop (0x56f858 to 0x56f958) was checked only at call level.
- No state tests the due time in this function; the states only write +0x52. he_RunDueActions (he_RunDueActions.c:22) calls a handler only when gm_GameTime is past +0x52, so each write sets the delay until the next tick. That gate is not modelled here.
- In state 2, when the target building is missing, the native code still runs the actor loop with a null building pointer (0x56f1bc).
- GOLD 0x00566ad0 is 12 bytes larger (3568) and also SIZE_MISMATCH. Disassembled: its 1160 instructions equal GOLDTL apart from addresses, the CRT helpers and the crime call, which GOLD names gm_SubmitCrimeReport (0x004f2e30, the same 424-byte function as GOLDTL gm_TryRecordCrime); the extra 12 bytes are nop padding at 0x005678b4 and the constants 0.35 and 0.1 are equal. GOLDDETL 0x00554e40 has the same size as GOLDTL.
- he_InitRaubzug is the creation handler for kind 0x75 (he_RegisterActionHandlers.c:267).
