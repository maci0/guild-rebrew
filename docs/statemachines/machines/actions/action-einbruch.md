# Einbruch (burglary) action, kind 0x3f (HE_EINBRUCH)

Generated from [`data/actions/action-einbruch.json`](../../data/actions/action-einbruch.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x3f, Einbruch (burglary). Up to eight thieves (actor ids at +0x8c) walk from their home building (+0xb0) to the target building (+0xac). Once all have arrived the action checks for a patrol (Streife) within 5000 units. A patrol leads to the caught branch (states 3 and 4: crime evidence, a payment, injured thieves). Without a patrol the break-in takes 15 minutes and state 5 rolls for success, moves money and goods and reports to both owners. States -1 and -2 send the thieves home and free the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-einbruch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 21 | `((HE_ACTION_RECORD*) action_record)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Einbruch (burglary) action, kind 0x3f (HE_EINBRUCH)](../../svg/actions/action-einbruch.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Send thieves" as s1
    state "1 Thieves walking to target" as s2
    state "2 Patrol check" as s3
    state "3 Seen by patrol, crime command pending" as s4
    state "4 Patrol handling the burglars" as s5
    state "5 Break-in resolves" as s6
    state "-1 Abort, thieves go home" as s7
    state "-2 Cancelled by framework" as s8
    state "Record freed" as s9
    state "any state" as any_state
    [*] --> s0
    s0 --> s7: create [duplicate]
    s0 --> s1: create [!duplicate]
    s1 --> s7: tick [!target_found]
    s1 --> s2: tick [target_found]
    s2 --> s7: tick [!target_found]
    s2 --> s2: tick [!all_arrived]
    s2 --> s3: tick [all_arrived]
    s3 --> s4: tick [target_found && patrol_near]
    s3 --> s6: tick [!(target_found && patrol_near)]
    s4 --> s4: tick [!crime_cmd_done]
    s4 --> s7: tick [!target_found || !patrol_found || !patrol_bound…]
    s4 --> s5: tick [target_found && patrol_found && patrol_bound &&…]
    s5 --> s7: tick [!patrol_found]
    s5 --> s5: tick [patrol_found && patrol_bound]
    s5 --> s7: tick [patrol_found && !patrol_bound]
    s6 --> s7: tick [!target_found || !boss_found]
    s6 --> s9: tick [target_found && boss_found && roll_success && n…]
    s6 --> s9: tick [target_found && boss_found && !(roll_success &&…]
    any_state --> s8: cancel
    s7 --> s9: tick
    s8 --> s9: tick
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The burglary order has just been issued and the record exists, but no thief has moved yet. |  |
| 0 Send thieves | `0` | normal | The burglary is accepted and the thieves are about to be sent from their hideout to the target building. |  |
| 1 Thieves walking to target | `1` | normal | Rechecked every 4 minutes. |  |
| 2 Patrol check | `2` | normal | All thieves stand at the target. The game checks once whether a Streife (patrol) is close enough to notice them. |  |
| 3 Seen by patrol, crime command pending | `3` | normal | A patrol saw the thieves. The crime has been reported and the action waits for the crime record so it can be attached as evidence. |  |
| 4 Patrol handling the burglars | `4` | normal | Rechecked every 6 minutes while the patrol action still names this record. |  |
| 5 Break-in resolves | `5` | normal | Reached 15 minutes after the patrol check. |  |
| -1 Abort, thieves go home | `-1` | normal | The burglary is over without loot: target lost, duplicate order, or the thieves were caught. The thieves are sent home on the next call. |  |
| -2 Cancelled by framework | `-2` | normal | The record's owner stopped being valid, so the framework called the burglary off. Cleanup is the same as for an abort. |  |
| Record freed |  | final | The burglary is finished and reported. The record slot is released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `duplicate` | -1 Abort, thieves go home | Another gang is already breaking into this building, so the second burglary is rejected. action_state = -1, due_time = now + 1 second. | `result = 4` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` | `he_StartEinbruch:15` |
| 1 | Record allocated | create | `!duplicate` | 0 Send thieves | The burglary is on and the thieves leave in a moment. due_time = now + 1 second. |  | `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` | `he_StartEinbruch:20` |
| 2 | 0 Send thieves | tick | `!target_found` | -1 Abort, thieves go home | The target building no longer exists before the thieves set out, so the burglary is called off. | `result = 4` |  | `0x0056a046` |
| 3 | 0 Send thieves | tick | `target_found` | 1 Thieves walking to target | The thieves drop what they are doing and walk to the target building. For each actor id != -1 that resolves: he_AssignActionSlot(target, 0, thief, record), cancel its character actions, ch_StartMovement to the target with tag "Einbruch" (burglary). due_time = now + 4 minutes. | `thieves_assigned = 1` | `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `0x0056a0e7` |
| 4 | 1 Thieves walking to target | tick | `!target_found` | -1 Abort, thieves go home | The target building disappeared while the thieves were on their way, so the burglary is called off. | `result = 4` |  | `0x0056a112` |
| 5 | 1 Thieves walking to target | tick | `!all_arrived` | 1 Thieves walking to target | A thief is not at the building yet: due_time = now + 4 minutes. |  | `gm_IsEntityAtBuilding` `gm_AddTime` | `0x0056a1dd` |
| 6 | 1 Thieves walking to target | tick | `all_arrived` | 2 Patrol check | All thieves stand at the target building, and next they find out whether a patrol is near. due_time = now + 1 second. |  | `gm_IsEntityAtBuilding` `gm_AddTime` | `0x0056a19a` |
| 7 | 2 Patrol check | tick | `target_found && patrol_near` | 3 Seen by patrol, crime command pending | A patrol near the building sees the thieves and the burglary goes on record as a crime. +0xb4 = gm_TryRecordCrime(0x17, 1, owner of this record, target's owner, target). +0xb8 = serial of the patrol action, +0xbc = its field +0xb0. due_time = now. |  | `gm_StartFilteredEntitySearch` `he_DetectNearbyPatrolAction` `gm_TryRecordCrime` | `0x0056a29a` |
| 8 | 2 Patrol check | tick | `!(target_found && patrol_near)` | 5 Break-in resolves | No patrol (or no target): due_time = now + 15 minutes. |  | `gm_AddTime` | `0x0056a2d2` |
| 9 | 3 Seen by patrol, crime command pending | tick | `!crime_cmd_done` | 3 Seen by patrol, crime command pending | The crime report has not been processed yet. Wait for it before linking evidence. |  | `cm_GetCommandStatus` | `0x0056a331` |
| 10 | 3 Seen by patrol, crime command pending | tick | `!target_found \|\| !patrol_found \|\| !patrol_bound \|\| !crime_recorded` | -1 Abort, thieves go home | The caught branch cannot continue: the target or the patrol is gone, the patrol is no longer chasing these thieves, or no crime was recorded. The burglary is aborted. | `result = 4` |  | `0x0056a3f7` |
| 11 | 3 Seen by patrol, crime command pending | tick | `target_found && patrol_found && patrol_bound && crime_recorded` | 4 Patrol handling the burglars | The patrol's owner now holds evidence of the burglary. Links the recorded crime to that owner (cm_RequestLinkEvidence with the command result). due_time += 10 minutes. |  | `cm_GetCommandResult` `cm_RequestLinkEvidence` `gm_AddTime` | `0x0056a3ba` |
| 12 | 4 Patrol handling the burglars | tick | `!patrol_found` | -1 Abort, thieves go home | The patrol that caught the thieves no longer exists, so the burglary ends without the payment. | `result = 4` |  | `0x0056a3f7` |
| 13 | 4 Patrol handling the burglars | tick | `patrol_found && patrol_bound` | 4 Patrol handling the burglars | The patrol is still busy with the thieves. The action looks again later: due_time += 6 minutes. |  | `gm_AddTime` | `0x0056a420` |
| 14 | 4 Patrol handling the burglars | tick | `patrol_found && !patrol_bound` | -1 Abort, thieves go home | The patrol has dealt with the thieves and lets them go, hurt and empty-handed. If the target, the burglars' employer and the patrol's owner slot resolve: amount = gm_ConvertUnitsToAmount(550 + random(0..199)), messages 0x19ea (employer) and 0x19eb (patrol owner), cm_RequestTransferCurrencyNoKill(patrol owner, employer, town, amount) at 0x0056a54e: the burglars' employer pays the fine to the patrol's owner ('You must pay a fine of %T', 'That brings you %T'), attribute 0x65 of the entity at +0xbc set to the amount. Every thief loses 100 to 199 health. The thieves are sent home with tag "Entdeckt" (discovered). | `result = 3` | `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `gm_RandomMod` `gm_ConvertUnitsToAmount` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_RequestTransferCurrencyNoKill` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_ApplyEntityHealthDelta` `gm_SetupEntityQuery` `cm_SendCancelCharacterActions` `ch_StartMovement` | `0x0056a642` |
| 15 | 5 Break-in resolves | tick | `!target_found \|\| !boss_found` | -1 Abort, thieves go home | The target building or the thieves' employer is gone when the break-in should resolve, so it is aborted. | `result = 4` |  | `0x0056a6aa` |
| 16 | 5 Break-in resolves | tick | `target_found && boss_found && roll_success && no_action_0x62` | Record freed | Thieves are sent home and unassigned. Crime 0x17 recorded. Money = inventory value of the target * (1 + random(0..49) * 0.001) * (1 + tech * 0.0025) with tech = gm_GetBuildingTechEffect(burglars' home building, 1, 1), floored at 0, moved with cm_RequestTransferCurrencyNoKill; attribute 0x69 of the home building set. Each object in the linked container is taken, quantity max(1, amount * 0.1 * gm_GetMsgField), with a roll of random(0..99) > 50 unless its type is 0x1c1 to 0x1c7, 0x2af or 0x2b0 (cm_SendSellObjekt). Messages 0x19e6 (employer, with loot list) and 0x19e8 (victim). The type 0xca link object is removed, then he_FreeAction. | `result = 1`<br>`thieves_assigned = 0` | `gm_SetupEntityQuery` `gm_QueryEntities` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_GetScaledEntitySkill` `he_AssignActionSlot` `gm_GetBuildingTechEffect` `gm_RandomFloat01` `he_HasNoActiveAction0x62` `gm_TryRecordCrime` `gm_EvalEntityInventoryValue` `cm_RequestTransferCurrencyNoKill` `cm_RequestChangeAttribute` `gm_GetMsgField` `cm_SendSellObjekt` `gm_GetSeasonPrice` `gm_GetEntityTableEntry` `he_MessageBoxQuickjump` `cm_SendRemoveLinkedObject` `he_FreeAction` | `0x0056ad0b` |
| 17 | 5 Break-in resolves | tick | `target_found && boss_found && !(roll_success && no_action_0x62)` | Record freed | Thieves are sent home and unassigned. Crime 0x17 recorded. Messages 0x19e7 (employer, if a player) and 0x19e9 (victim, if a player). The type 0xca link object is removed, then he_FreeAction. | `result = 2`<br>`thieves_assigned = 0` | `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `gm_SetupEntityQuery` `gm_QueryEntities` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_GetScaledEntitySkill` `he_AssignActionSlot` `gm_GetBuildingTechEffect` `gm_RandomFloat01` `he_HasNoActiveAction0x62` `gm_TryRecordCrime` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_SendRemoveLinkedObject` `he_FreeAction` | `0x0056ad1e` |
| 18 | any state | cancel |  | -2 Cancelled by framework | The framework found the action's owner gone and marked the record cancelled so the handler cleans up on its next call. | `result = 4` |  | `he_CancelInvalidBuildingAction:41` |
| 19 | -1 Abort, thieves go home | tick |  | Record freed | Each thief found: character actions cancelled, ch_StartMovement to the home building (or to -1 if it is gone) with tag "Einbruch", he_AssignActionSlot(0, 0, thief, 0). Then he_FreeAction. | `thieves_assigned = 0` | `gm_StartFilteredEntitySearch` `gm_SetupEntityQuery` `gm_LookupEntityRecordById` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `0x0056ae76` |
| 20 | -2 Cancelled by framework | tick |  | Record freed | Cleanup after a framework cancel: the thieves stop what they do, walk home and are detached from the burglary, then the record is freed. | `thieves_assigned = 0` | `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `0x0056ae76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartEinbruch() | Create handler, called once from he_CreateEventFromRequest. |
| `tick` | he_RunEinbruch() | Dispatch call from he_RunDueActions once due_time has passed. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner entity slot no longer matches the record or is of type 0xf. Kind 0x3f is not in the dead owner list. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duplicate` | input | bool | 0 |  | At creation another kind 0x3f record already has the same target id at +0xac. |
| `target_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) found the target building. |
| `all_arrived` | input | bool | 0 |  | No thief with a character instance (+0x184) fails gm_IsEntityAtBuilding(thief, target). |
| `patrol_near` | input | bool | 0 |  | he_DetectNearbyPatrolAction found a patrol action within radius 5000.0 of the target. |
| `crime_cmd_done` | input | bool | 1 |  | +0xb4 is -1 or cm_GetCommandStatus(+0xb4) != 0. +0xb4 holds the gm_TryRecordCrime command id. |
| `crime_recorded` | input | bool | 1 |  | +0xb4 != -1: gm_TryRecordCrime returned a command id. |
| `patrol_found` | input | bool | 1 |  | he_StartHandlungSearch(1, 1, +0xb8) still finds the patrol action. |
| `patrol_bound` | input | bool | 1 |  | Field +0xd4 of the patrol action equals this record's serial: the patrol is still dealing with this burglary. |
| `boss_found` | input | bool | 1 |  | The home building (+0xb0) exists and the entity that owns it was found. That entity is the burglars' employer. |
| `roll_success` | input | bool | 1 |  | gm_RandomFloat01() < chance - tech * 0.01 * 0.35, with chance = max(0.001, field +0x37 of the type 0xca object linked to this target * 0.01) and tech = gm_GetBuildingTechEffect(target, 7, 1). |
| `no_action_0x62` | input | bool | 1 |  | he_HasNoActiveAction0x62(target) != 0: no running Schutzgeld (kind 0x62) record on the target has the answer 'pay' (+0xb8 == 1). A zero result forces failure. |
| `result` | output | int | 0 | 0 = running, 1 = loot taken, 2 = break-in failed, 3 = caught by patrol, 4 = aborted | Outcome of the burglary. |
| `thieves_assigned` | output | bool | 0 |  | The thieves' entity slots point at this record (he_AssignActionSlot). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartEinbruch` | C source | RELOC | GOLDTL `0x00569f70` | [`he_RunEinbruch.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEinbruch.c) |
| `he_RunEinbruch` | native disassembly | RELOC | GOLDTL `0x00569ff0` | [`he_RunEinbruch.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEinbruch.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- Verified against the 3772 native bytes at GOLDTL 0x00569ff0: the jump table at 0x0056ae8c (-2 and -1 to 0x0056adc4, 0 to 0x0056a02d, 1 to 0x0056a0f9, 2 to 0x0056a1f0, 3 to 0x0056a31b, 4 to 0x0056a3de, 5 to 0x0056a654), every write to +0x70, the full call sequence and the branch conditions of states 0 to 4 and the entry, success roll and exit of state 5 agree with the C body.
- State 5 (0x0056a8cb to 0x0056acc7) was checked instruction by instruction. Money: (gm_RandomMod(0x32) * [0x662a2c] (float 0.001) + [0x6629c8] (double 1.0)) * inventory value, truncated, then * (gm_GetBuildingTechEffect(home building, 1, 1) * [0x662a70] (float 0.0025) + 1.0), truncated and floored at 0 (0x0056a92e to 0x0056a983). Per object: max(1, (int)(amount * [0x6629f8] (double 0.1) * gm_GetMsgField(target, object))) (0x0056aac6 to 0x0056aae4); the season price times that quantity is summed and added to home building +0x4d and to +0x14 of its entity table entry. Messages: 0x19e6 (0x19c1, victim, target) plus the loot list to the employer with _NACHRICHTEN_HS_74, 0x19e8 (target, sum) to the victim with _NACHRICHTEN_HS_27. The C body computes the same values; it looks the home building up once more than native code.
- cm_RequestTransferCurrencyNoKill names the receiver first: cm_ExTransferCurrency (RELOC) subtracts the amount from the second id and adds it to the first. In state 5 the loot goes from the victim to the burglars' employer. In state 4 the native code passes the patrol's owner first (0x0056a54e), so the employer pays the fine, as texts 0x19ea ('You must pay a fine of %T to X') and 0x19eb ('That brings you %T') say and as in Raubzug (he_RunRaubzug:192).
- State 5 also writes action_state = -1 at 0x0056a6d6 when the address of the victim's slot record is NULL. That address is a table base plus an offset and cannot be NULL, so the transition is omitted.
- The handler never calls cm_SendSetHE: action_state is written locally. Whether other peers run this record was not determined from these two functions.
- he_HasNoActiveAction0x62 (RELOC in all three clients) returns 0 when a kind 0x62 Schutzgeld (protection money) record targets this building (+0xb0 = building id) with answer +0xb8 == 1, that is the owner has agreed to pay the collector; otherwise 1 (he_HasNoActiveAction0x62:4-9). So a burglary fails while a paid Schutzgeld demand on the target is still running. It does not test building bit 0x100, which marks the paid protection for 0x30 hours.
- GoldDETL and Gold differ only in the addresses of the amount format string and the empty loot text (macro EINBRUCH_EMPTY_LOOT_TEXT).
- Create handler registered for action kind 0x3f; the per-step handler is he_RunEinbruch, which owns the states after this decision.
- he_StartEinbruch: GOLD 0x00561c40, GOLDDE 0x005619a0, GOLDTL 0x00569f70 and GOLDDETL 0x0054ffb0. he_RunEinbruch: GOLD 0x00561cc0, GOLDDE 0x00561a20, GOLDTL 0x00569ff0 and GOLDDETL 0x00550030.
