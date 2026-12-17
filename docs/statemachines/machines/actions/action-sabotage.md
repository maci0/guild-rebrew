# Sabotage action

Generated from [`data/actions/action-sabotage.json`](../../data/actions/action-sabotage.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x19. A hired saboteur character is created, walks to the target building and, unless a patrol catches him, a skill duel between the two houses decides whether the building is damaged. Each call first waits for the pending command at +0xc8 (character creation, movement, crime record), then runs the step for action_state. Kind 0x19 is HE_SABOTAGE (sabotage) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-sabotage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 12 | 47 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Sabotage action](../../svg/actions/action-sabotage.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Wait for saboteur character" as s1
    state "1 Send to target" as s2
    state "2 Walking to target" as s3
    state "3 At target, patrol check" as s4
    state "4 Skill duel" as s5
    state "5 Explosion" as s6
    state "6 Walking home" as s7
    state "7 Caught, crime being recorded" as s8
    state "8 Held by patrol" as s9
    state "-1 / -2 Cleanup" as s10
    state "Freed" as s11
    [*] --> s0
    s0 --> s1: schedule
    s1 --> s1: tick [!cmd_done]
    s2 --> s2: tick [!cmd_done]
    s3 --> s3: tick [!cmd_done]
    s4 --> s4: tick [!cmd_done]
    s5 --> s5: tick [!cmd_done]
    s6 --> s6: tick [!cmd_done]
    s7 --> s7: tick [!cmd_done]
    s8 --> s8: tick [!cmd_done]
    s9 --> s9: tick [!cmd_done]
    s10 --> s10: tick [!cmd_done]
    s1 --> s2: tick [spawn_ok]
    s1 --> s10: tick
    s2 --> s10: tick [!target_found]
    s2 --> s3: tick
    s3 --> s10: tick [!saboteur_found]
    s3 --> s3: tick [saboteur_moving]
    s3 --> s4: tick
    s4 --> s10: tick [!target_found || !target_owned]
    s4 --> s8: tick [patrol_near]
    s4 --> s5: tick
    s5 --> s5: tick [!due]
    s5 --> s10: tick [!target_found || !target_owned]
    s5 --> s6: tick [duel_won && !protected]
    s5 --> s6: tick [protected]
    s5 --> s10: tick
    s6 --> s7: tick [fx_count ≥ 1]
    s6 --> s10: tick [!target_found]
    s6 --> s6: tick
    s7 --> s10: tick [!saboteur_found]
    s7 --> s7: tick [saboteur_moving]
    s7 --> s10: tick
    s8 --> s10: tick [!target_found || !patrol_action_found || !patro…]
    s8 --> s9: tick
    s9 --> s10: tick [!patrol_action_found]
    s9 --> s9: tick [patrol_holds]
    s9 --> s7: tick
    s10 --> s11: tick
    s1 --> s10: cancel
    s2 --> s10: cancel
    s3 --> s10: cancel
    s4 --> s10: cancel
    s5 --> s10: cancel
    s6 --> s10: cancel
    s7 --> s10: cancel
    s8 --> s10: cancel
    s9 --> s10: cancel
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not yet run. |  |
| 0 Wait for saboteur character | `0` | normal | The saboteur character has been requested. The action waits until the game has created him. |  |
| 1 Send to target | `1` | normal | The saboteur exists and is about to be sent from the origin building to the target building. |  |
| 2 Walking to target | `2` | normal | The saboteur is walking to the target building. The action polls every 4 minutes until he stops moving. |  |
| 3 At target, patrol check | `3` | normal | The saboteur stands at the target. A nearby patrol catches him here, otherwise he plants the charge and turns back. |  |
| 4 Skill duel | `4` | normal | Once the time at +0x52 is due, a skill duel between the saboteur's house and the building owner decides the outcome. |  |
| 5 Explosion | `5` | normal | The explosion is shown at the building and the damage record is sent, once. | [Sabotage explosion pass counter (+0xc2)](action-sabotage-effect-counter.md) |
| 6 Walking home | `6` | normal | The saboteur walks back to the origin building. When he arrives the action ends. |  |
| 7 Caught, crime being recorded | `7` | normal | A patrol saw the saboteur. The action waits for the crime record so it can be linked to the patrol as evidence. |  |
| 8 Held by patrol | `8` | normal | The patrol's action still holds the saboteur. He is let go when that action no longer names this sabotage. |  |
| -1 / -2 Cleanup | `-1` | normal | The sabotage is over or was aborted. The next call removes the saboteur character and frees the record. |  |
| Freed |  | final | The sabotage is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | schedule |  | 0 Wait for saboteur character | A house orders a sabotage and a saboteur is hired for it. +0x52 is set one minute ahead. If no origin building is given (+0x10 == -1) a building of class 5 and type 0x16 is picked, or one of type 0xf when no type 0x16 building exists. The saboteur id is cleared (+0xc4 = -1) and cm_SendAllocCharacter(..., 0x174, "SABOTAGE") requests the character; the command id goes to +0xc8. | `cmd_done = 0` | `gm_AddTime` `gm_StartFilteredEntitySearch` `cm_SendAllocCharacter` | `he_ScheduleSabotage.c:25` |
| 1 | 0 Wait for saboteur character | tick | `!cmd_done` | 0 Wait for saboteur character | The saboteur has not been created yet, so the action waits. The command id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 2 | 1 Send to target | tick | `!cmd_done` | 1 Send to target | The saboteur is not sent off while a command is still open. The id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. State 0 clears +0xc8, so this wait is not expected here. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 3 | 2 Walking to target | tick | `!cmd_done` | 2 Walking to target | The saboteur's order to walk to the target has not been carried out yet, so the action waits. The movement command id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 4 | 3 At target, patrol check | tick | `!cmd_done` | 3 At target, patrol check | The saboteur does nothing at the target while a command is still open. The id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. State 2 clears +0xc8, so this wait is not expected here. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 5 | 4 Skill duel | tick | `!cmd_done` | 4 Skill duel | The outcome of the sabotage is not decided while a command is still open. The id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. State 2 clears +0xc8, so this wait is not expected here. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 6 | 5 Explosion | tick | `!cmd_done` | 5 Explosion | The explosion is held back while a command is still open. The id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. State 2 clears +0xc8, so this wait is not expected here. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 7 | 6 Walking home | tick | `!cmd_done` | 6 Walking home | The saboteur's way home is not checked while a command is still open. The id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 8 | 7 Caught, crime being recorded | tick | `!cmd_done` | 7 Caught, crime being recorded | The saboteur has been caught and his crime has not been recorded yet, so the action waits. The crime command id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 9 | 8 Held by patrol | tick | `!cmd_done` | 8 Held by patrol | The patrol's hold on the saboteur is not checked while a command is still open. The id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. State 7 has already waited for the crime command, so this wait is not expected here. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 10 | -1 / -2 Cleanup | tick | `!cmd_done` | -1 / -2 Cleanup | The saboteur is not removed while a command is still open. The id at +0xc8 is not -1 and cm_GetCommandStatus reports it unfinished. |  | `cm_GetCommandStatus` | `0x005613a9` |
| 11 | 0 Wait for saboteur character | tick | `spawn_ok` | 1 Send to target | Reads the new character from cm_GetCommandResult, stores its id in +0xc4, adds the cost (+0xd0) to the house's table entry field +0x28, binds the character's slot to this action and transfers the cost from the house. | `cost_paid = 1` | `cm_GetCommandResult` `gm_GetEntityTableEntry` `he_AssignActionSlot` `cm_RequestTransferCurrencyNoKill` | `0x0056147b` |
| 12 | 0 Wait for saboteur character | tick |  | -1 / -2 Cleanup | No saboteur could be created, so the sabotage is called off. There is no command result: saboteur id = -1, state = -1. |  | `cm_GetCommandResult` | `0x0056148f` |
| 13 | 1 Send to target | tick | `!target_found` | -1 / -2 Cleanup | Target building (+0xac) not found. |  | `gm_StartFilteredEntitySearch` | `0x005614b4` |
| 14 | 1 Send to target | tick |  | 2 Walking to target | Walks the saboteur to the target; the movement command id goes to +0xc8. |  | `ch_StartMovement` | `0x005614e9` |
| 15 | 2 Walking to target | tick | `!saboteur_found` | -1 / -2 Cleanup | The saboteur character no longer exists while walking to the target, so the sabotage is aborted. |  | `gm_LookupEntityRecordById` | `0x00561510` |
| 16 | 2 Walking to target | tick | `saboteur_moving` | 2 Walking to target | Character instance +0x128 nonzero: check again in 4 minutes. |  | `gm_AddTime` | `0x0056156b` |
| 17 | 2 Walking to target | tick |  | 3 At target, patrol check | The saboteur has stopped moving, which the code takes as having reached the target building. |  |  | `0x00561b52` |
| 18 | 3 At target, patrol check | tick | `!target_found \|\| !target_owned` | -1 / -2 Cleanup | The target building is gone or has no owner any more, so there is nothing to sabotage and the action is aborted. |  |  | `0x005615a0` |
| 19 | 3 At target, patrol check | tick | `patrol_near` | 7 Caught, crime being recorded | A patrol near the target catches the saboteur before he can act. he_DetectNearbyPatrolAction (radius 4000.0) found it. Crime 0x18 is recorded against the house (command id to +0xc8), the patrol's id stored in +0xcc, state 7 set and +0x52 stamped with the game time. |  | `he_DetectNearbyPatrolAction` `gm_TryRecordCrime` | `0x00561624` |
| 20 | 3 At target, patrol check | tick |  | 4 Skill duel | Plays the pickup animation and sends the saboteur back to the origin building (+0x10). |  | `cm_RequestPlayAnimation` `ch_StartMovement` | `0x00561690` |
| 21 | 4 Skill duel | tick | `!due` | 4 Skill duel | The moment of the sabotage has not come yet. gm_CompareGameTime(+0x52, now) >= 0. |  | `gm_CompareGameTime` | `0x0056182e` |
| 22 | 4 Skill duel | tick | `!target_found \|\| !target_owned` | -1 / -2 Cleanup | The target building is gone or ownerless when the duel is due, so the sabotage is aborted without a result. | `fx_count = 0` |  | `0x00561852` |
| 23 | 4 Skill duel | tick | `duel_won && !protected` | 5 Explosion | The sabotage succeeds and the explosion follows. gm_RandomFloat01() + gm_CalcSkillDuelScore(house, owner, 2) >= 1.0 and the owner has no active special object 0x2c0. The house gets text 0x1735. A human owner gets text 0x1736 (voice _NACHRICHTEN_HS_18), a computer owner cm_RequestCopyEntityData(house, owner, -0x19, 1). Crime 0x18 is recorded and every other human player gets text 0x1737. Next run in 10 minutes. | `fx_count = 0`<br>`result = 1` | `gm_CalcSkillDuelScore` `gm_RandomFloat01` `gm_HasActiveSpecialObject` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestCopyEntityData` `gm_TryRecordCrime` `gm_AddTime` | `0x00561a38` |
| 24 | 4 Skill duel | tick | `protected` | 5 Explosion | The owner has special object 0x2c0 (also taken when the duel was won). The saboteur's house loses 1 action point; human parties get texts 0x1013 and 0x1011 (voice _NACHRICHTEN_HS_17). The state still advances to 5. | `fx_count = 0`<br>`result = 3` | `gm_HasActiveSpecialObject` `gm_ModifyHealth` `io_FormatTextBuffer` `he_PostEntityMessage` | `0x00561b52` |
| 25 | 4 Skill duel | tick |  | -1 / -2 Cleanup | The sabotage fails and the building is not damaged, but the deed is recorded. The duel is lost and the owner has no protection: texts 0x1738 (house) and 0x1739 (owner), crime 0x18 recorded, state = -1. | `fx_count = 0`<br>`result = 2` | `io_FormatTextBuffer` `he_MessageBoxQuickjump` `gm_TryRecordCrime` | `0x00561c21` |
| 26 | 5 Explosion | tick | `fx_count >= 1` | 6 Walking home | The explosion has been shown, so only the saboteur's way home is left. The counter at +0xc2 is 1 or more. |  |  | `0x0056211d` |
| 27 | 5 Explosion | tick | `!target_found` | -1 / -2 Cleanup | The target building vanished before the explosion could be shown, so the action is aborted. |  |  | `0x00561d51` |
| 28 | 5 Explosion | tick |  | 5 Explosion | If the building has a scene object (+0x61): sends an event record of kind 0x4f for the building with value rand(16) + 20 - 3 * building prototype byte +0x247, and, when the caller's scene context is 0, plays the Explosion sound and spawns smoke, rock debris and an explosion emitter at it. Then stamps +0x52 with now + rand(2) minutes and increments the byte at +0xc2. | `damage_sent = scene_object`<br>`fx_count++` | `sb_PrepareVoice` `d3snd_PlayObjectSound` `d3_SelectSceneContext` `gm_RandomMod` `cm_SendCopyEntityData` `d3_TransformPoint` `d3_CreateSmokeEmitter` `d3_SpawnRockDebrisEffect` `d3_CreateExplosionEmitter` `gm_AddTime` | `0x00562096` |
| 29 | 6 Walking home | tick | `!saboteur_found` | -1 / -2 Cleanup | The saboteur character no longer exists on the way home, so the action goes straight to cleanup. |  |  | `0x005620c2` |
| 30 | 6 Walking home | tick | `saboteur_moving` | 6 Walking home | Still walking home: check again in 4 minutes. |  | `gm_AddTime` | `0x0056211d` |
| 31 | 6 Walking home | tick |  | -1 / -2 Cleanup | The saboteur is home again and his job is done. state = -1. |  |  | `0x005620de` |
| 32 | 7 Caught, crime being recorded | tick | `!target_found \|\| !patrol_action_found \|\| !patrol_holds \|\| !crime_cmd_valid` | -1 / -2 Cleanup | Target gone, the patrol's action (+0xcc) gone, its +0xd4 no longer names this action's serial, or no crime command id. |  | `gm_StartFilteredEntitySearch` `he_StartHandlungSearch` | `0x005616e0` |
| 33 | 7 Caught, crime being recorded | tick |  | 8 Held by patrol | Links the recorded crime to the patrol as evidence (cm_RequestLinkEvidence) when both results exist. Next run in 10 minutes. |  | `gm_LookupEntityRecordById` `cm_GetCommandResult` `cm_RequestLinkEvidence` `gm_AddTime` | `0x0056173f` |
| 34 | 8 Held by patrol | tick | `!patrol_action_found` | -1 / -2 Cleanup | The patrol's action no longer exists, so nobody holds the saboteur and the sabotage is ended. |  | `he_StartHandlungSearch` | `0x0056177a` |
| 35 | 8 Held by patrol | tick | `patrol_holds` | 8 Held by patrol | The patrol action still names this action in +0xd4: wait 6 more minutes. |  | `gm_AddTime` | `0x0056179f` |
| 36 | 8 Held by patrol | tick |  | 6 Walking home | Released by the patrol: walks the saboteur home (+0x10), next check in 4 minutes. |  | `ch_StartMovement` `gm_AddTime` | `0x00561805` |
| 37 | -1 / -2 Cleanup | tick |  | Freed | Removes the saboteur character (cm_RequestKillSpieler(id, 1)) if +0xc4 is not -1 and frees the record. |  | `cm_RequestKillSpieler` `he_FreeAction` | `0x00562145` |
| 38 | 0 Wait for saboteur character | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |
| 39 | 1 Send to target | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |
| 40 | 2 Walking to target | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |
| 41 | 3 At target, patrol check | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |
| 42 | 4 Skill duel | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |
| 43 | 5 Explosion | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |
| 44 | 6 Walking home | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |
| 45 | 7 Caught, crime being recorded | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |
| 46 | 8 Held by patrol | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x00562158` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `schedule` | he_ScheduleSabotage(action) | Start handler registered for action kind 0x19. |
| `tick` | he_RunSabotage(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function ends the action. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd_done` | input | bool | 1 |  | The command id at +0xc8 is -1 or cm_GetCommandStatus reports it finished. |
| `spawn_ok` | input | bool | 1 |  | cm_GetCommandResult returned the created saboteur. |
| `target_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) found the target building. |
| `target_owned` | input | bool | 1 |  | The target's owner slot (+0x27) is not 0xffff. |
| `saboteur_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xc4) found the saboteur. |
| `saboteur_moving` | input | bool | 0 |  | The saboteur's character instance has +0x128 nonzero. |
| `patrol_near` | input | bool | 0 |  | he_DetectNearbyPatrolAction found a patrol within 4000.0 of the target. |
| `patrol_action_found` | input | bool | 1 |  | he_StartHandlungSearch(1, 1, +0xcc) found the patrol's action. |
| `patrol_holds` | input | bool | 1 |  | The patrol action's +0xd4 equals this action's serial. |
| `crime_cmd_valid` | input | bool | 1 |  | +0xc8 (result of gm_TryRecordCrime) is not -1. |
| `due` | input | bool | 1 |  | The time at +0x52 has passed. Only state 4 tests it itself. |
| `duel_won` | input | bool | 1 |  | gm_RandomFloat01() + gm_CalcSkillDuelScore(house, owner, 2) >= 1.0. |
| `protected` | input | bool | 0 |  | gm_HasActiveSpecialObject(owner, 0x2c0) is nonzero. |
| `scene_object` | input | bool | 1 |  | The target building has a scene object pointer at +0x61. |
| `fx_count` | internal | int | 0 | 0.. | Byte at +0xc2: effect passes played in state 5. Cleared by state 4. |
| `cost_paid` | output | bool | 0 |  | The cost at +0xd0 was transferred from the house. |
| `damage_sent` | output | bool | 0 |  | The kind 0x4f event record for the building was sent. |
| `result` | output | int | 0 | 0 = none, 1 = sabotage succeeded, 2 = saboteur failed and was reported, 3 = owner protected by special object 0x2c0 | Outcome of the duel in state 4. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSabotage` | native disassembly | NEAR_MATCHING | GOLDTL `0x00561380` | [`he_RunSabotage.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSabotage.c) |
| `he_ScheduleSabotage` | C source | RELOC | GOLDTL `0x005612e0` | [`he_ScheduleSabotage.c`](../../../../src/Develop/DieGildeAddOn/game/he_ScheduleSabotage.c) |

## Sub-machines

- [Sabotage explosion pass counter (+0xc2)](action-sabotage-effect-counter.md): Byte at +0xc2 of the Sabotage action record. State 4 clears it, state 5 plays the explosion once and increments it, and the next state 5 call sees it at 1 and moves on to state 6. Kind 0x19 is HE_SABOTAGE (sabotage) in he_ActionNames.

## Findings

Native code differs from the recovered C source here.

- he_RunSabotage.c:305 skips only the success texts and the crime record when the owner holds special object 0x2c0 after a won duel and still sends text 0x1737 to the other players and advances with +10 minutes; native GOLDTL 0x005618d1 jumps to the failure block (0x00561a7a) instead, so the saboteur's house loses 1 action point, texts 0x1013 and 0x1011 are posted and the state advances without a new due time.

## Notes

- he_RunSabotage is NEAR_MATCHING in GOLDTL and GOLDDETL (0x00547550), so every transition was read from the GOLDTL disassembly (jump table at 0x00562158, index action_state + 2, range -2 to 8).
- In the protected case state 4 still advances to state 5, so the explosion step and the kind 0x4f event record follow. This is what the native code does (0x00561b4d). Kind 0x4f is the house fire (he_RegisterActionHandlers.c:245: he_StartHausbrand, he_RunHausbrand; see action-hausbrand): the request (he_RunSabotage.c:484-497) names the target building in +0x58 and fuel rand(16) + 20 - 3 * prototype byte +0x247 in +0x5c. he_RunHausbrand stops the fire only for building state_flags bit 0 and never tests special object 0x2c0, so a protected building still burns.
- State 5 has a second effect branch for +0xc2 != 0 (random dummy_TUER, dummy_FAHNE or dummy_RAUCH_0 anchor). It is unreachable because the state is left as soon as +0xc2 >= 1 (0x00561c33).
- Only state 4 compares +0x52 with the game time. The other waits rely on the scheduler honoring +0x52, which is outside this function.
- States 3 (to 4), 5 and 6 do not test the saboteur's arrival before acting; state 4 uses the time at +0x52 left by state 2.
- The handler of the kind 0x4f event record (building damage) is outside this slice part.
- he_ScheduleSabotage carries only a GOLDDETL ADDRESS annotation in its file; functions.tsv lists GOLD 0x005590c0, GOLDTL 0x005612e0 and GOLDDETL 0x005474b0, all RELOC. he_RunSabotage has no GOLD entry.
