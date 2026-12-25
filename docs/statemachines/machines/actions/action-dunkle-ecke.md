# Dunkle Ecke (dark corner informant) action 0x74

Generated from [`data/actions/action-dunkle-ecke.json`](../../data/actions/action-dunkle-ecke.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Evidence hunt bought at a Dunkle Ecke (dark corner of a tavern). An informant character is spawned, walks to several buildings, returns to the home building and hands up to three crime records to the building owner as evidence. If the informant cannot be spawned the result is rolled directly one day later.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-dunkle-ecke)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 21 | `((HE_ACTION_RECORD*) dlg)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Dunkle Ecke (dark corner informant) action 0x74](../../svg/actions/action-dunkle-ecke.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Wait for informant spawn" as s1
    state "1 Pick next building" as s2
    state "2 Walk to building and listen" as s3
    state "3 Walk home and report" as s4
    state "4 Report without informant" as s5
    state "-1 Finished or cancelled" as s6
    state "-2 Cancelled by framework" as s7
    state "Record freed" as s8
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [replica]
    s0 --> s6: create [duplicate || !corner_object]
    s0 --> s1: create
    any_state --> s7: cancel
    s6 --> s8: tick
    s7 --> s8: tick
    s1 --> s2: tick [!replica && cmd_done && spawn_status == 1]
    s1 --> s5: tick [!replica && cmd_done && spawn_status != 1]
    s2 --> s6: tick [!replica && cmd_done && (!target_found || !info…]
    s2 --> s3: tick [!replica && cmd_done && 1]
    s3 --> s6: tick [!replica && cmd_done && !target_exists]
    s3 --> s6: tick [!replica && cmd_done && !informant_alive]
    s3 --> s3: tick [!replica && cmd_done && !arrived]
    s3 --> s6: tick [!replica && cmd_done && !home_valid]
    s3 --> s4: tick [!replica && cmd_done && (evidence + (evidence ＜…]
    s3 --> s2: tick [!replica && cmd_done && 1]
    s4 --> s6: tick [!replica && cmd_done && !home_valid]
    s4 --> s4: tick [!replica && cmd_done && informant_alive && !arr…]
    s4 --> s6: tick [!replica && cmd_done && 1]
    s5 --> s6: tick [!replica && cmd_done && !home_valid]
    s5 --> s6: tick [!replica && cmd_done && 1]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The record was just allocated by he_CreateEventFromRequest and the create handler is about to run. |  |
| 0 Wait for informant spawn | `0` | normal | The informant character has been requested at the home building. The action waits for the spawn result. |  |
| 1 Pick next building | `1` | normal | The informant needs a destination. The handler picks the next building to eavesdrop at. |  |
| 2 Walk to building and listen | `2` | normal | The informant walks to the chosen building and, once there, may pick up a piece of evidence. | [Dunkle Ecke evidence and visit counters](action-dunkle-ecke-evidence.md) |
| 3 Walk home and report | `3` | normal | The tour is over. The informant walks back to the home building and the result is reported to its owner. |  |
| 4 Report without informant | `4` | normal | Reached one day after a failed spawn. |  |
| -1 Finished or cancelled | `-1` | normal | Also the normal end: every path ends with cm_SendSetHE(-1). |  |
| -2 Cancelled by framework | `-2` | normal | The framework cancelled the action because its owner entity is gone. The next dispatch cleans up and frees the record. |  |
| Record freed |  | final | The action record slot is empty again and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `replica` | 0 Wait for informant spawn | This peer only holds a copy of the hunt, so it hires no informant. The create handler returns at once. |  |  | `he_InitDunkleEcke:7` |
| 1 | Record allocated | create | `duplicate \|\| !corner_object` | -1 Finished or cancelled | This building already has a running evidence hunt, or its Dunkle Ecke object is missing, so the new action ends at once. | `visits_left = visits_init`<br>`evidence = 0` | `gm_RandomMod` `gm_AddTime` `he_StartHandlungSearch` `he_fn_Handlung` `gm_ResolveEntityById` `gm_QueryEntities` `cm_SendSetHE` | `he_InitDunkleEcke:44` |
| 2 | Record allocated | create |  | 0 Wait for informant spawn | The owner of the Dunkle Ecke (dark corner) hires an informant, who appears at the home building. +0xc4 = random start slot, +0xc8 = random stride, +0xb8 = -1, start time +0x44 = now, due in 1 minute. Stamps the current day into the corner object (+0x28) and requests a character of type 0xe; the command id goes to +0xac. | `visits_left = visits_init`<br>`evidence = 0` | `gm_RandomMod` `gm_AddTime` `he_StartHandlungSearch` `he_fn_Handlung` `gm_ResolveEntityById` `gm_QueryEntities` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `cm_SendLogAction` `cm_SendAllocCharacter` `cm_SendSetHE` `cm_SendTraceEnd` | `he_InitDunkleEcke:38` |
| 3 | any state | cancel |  | -2 Cancelled by framework | The framework found the owner entity of the record invalid before the dispatch and marks the action as cancelled. |  |  | `he_CancelInvalidBuildingAction:41` |
| 4 | -1 Finished or cancelled | tick |  | Record freed | The hunt is over and the informant disappears from the town. The cleanup at 0x00557de9 removes the informant if still alive (only with flags & 2), then frees the record. | `informant_removed = creator && informant_alive` | `cm_SendCancelCharacterActions` `cm_RequestKillSpieler` `he_FreeAction` | `0x00557e1c` |
| 5 | -2 Cancelled by framework | tick |  | Record freed | The framework cancelled the hunt. The informant character is removed from the world and the record is released. | `informant_removed = creator && informant_alive` | `cm_SendCancelCharacterActions` `cm_RequestKillSpieler` `he_FreeAction` | `0x00557e1c` |
| 6 | 0 Wait for informant spawn | tick | `!replica && cmd_done && spawn_status == 1` | 1 Pick next building | The informant is there and sets out to look for evidence. +0xac becomes the informant's entity id. Due + 1 minute. |  | `cm_GetCommandResult` `gm_AddTime` `cm_SendSetHE` | `0x005574fa` |
| 7 | 0 Wait for informant spawn | tick | `!replica && cmd_done && spawn_status != 1` | 4 Report without informant | No informant could be found, so the result will be rolled without one a day later. Due + 24 hours. |  | `gm_AddTime` `cm_SendSetHE` | `0x00557525` |
| 8 | 1 Pick next building | tick | `!replica && cmd_done && (!target_found \|\| !informant_alive)` | -1 Finished or cancelled | No suitable building other than the home was found in 0x100 tries, or the informant is gone, so the hunt ends. Due + 1 minute; the scan position +0xc4 is advanced in both cases. |  | `gm_AddTime` `cm_SendSetHE` | `0x00557619` |
| 9 | 1 Pick next building | tick | `!replica && cmd_done && 1` | 2 Walk to building and listen | Sends the informant to the building, +0xb8 = building id. Due + 5 minutes. |  | `io_FormatTextBuffer` `gm_LookupEntityRecordById` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `0x0055769b` |
| 10 | 2 Walk to building and listen | tick | `!replica && cmd_done && !target_exists` | -1 Finished or cancelled | The building the informant was sent to no longer exists, so the hunt is abandoned. |  | `gm_ResolveEntityById` `cm_SendSetHE` | `0x005576f5` |
| 11 | 2 Walk to building and listen | tick | `!replica && cmd_done && !informant_alive` | -1 Finished or cancelled | The informant character no longer exists, so the hunt is abandoned. |  | `gm_AddTime` `cm_SendSetHE` | `0x00557619` |
| 12 | 2 Walk to building and listen | tick | `!replica && cmd_done && !arrived` | 2 Walk to building and listen | The informant is still walking to the building. Writes action_state = 2 directly, adds 5 more minutes and sends mode 2. |  | `gm_IsEntityAtBuilding` `gm_AddTime` `cm_SendSetHE` | `0x00557744` |
| 13 | 2 Walk to building and listen | tick | `!replica && cmd_done && !home_valid` | -1 Finished or cancelled | The informant arrived, but the home building is gone or has no owner to report to. The hunt ends without a result. | `visits_left--`<br>`evidence += evidence < 1 ? 1 : skill_roll`<br>`visits_left = evidence > 2 ? 0 : visits_left` | `gm_GetEntitySkill` `cm_SendSetHE` | `0x00557b38` |
| 14 | 2 Walk to building and listen | tick | `!replica && cmd_done && (evidence + (evidence < 1 ? 1 : skill_roll) > 2 \|\| visits_left - 1 <= 0)` | 3 Walk home and report | Last visit done or three pieces gathered: the informant walks back to the home building. | `visits_left--`<br>`evidence += evidence < 1 ? 1 : skill_roll`<br>`visits_left = evidence > 2 ? 0 : visits_left` | `gm_GetEntitySkill` `cm_SendCancelCharacterActions` `ch_StartMovement` `cm_SendSetHE` | `0x00557841` |
| 15 | 2 Walk to building and listen | tick | `!replica && cmd_done && 1` | 1 Pick next building | The informant finished this visit and still has visits left, so a new destination is picked. | `visits_left--`<br>`evidence += evidence < 1 ? 1 : skill_roll` | `gm_GetEntitySkill` `cm_SendSetHE` | `0x0055785d` |
| 16 | 3 Walk home and report | tick | `!replica && cmd_done && !home_valid` | -1 Finished or cancelled | The home building is gone or has no owner, so there is nobody to report to and the hunt ends. |  | `gm_AddTime` `gm_ResolveEntityById` `cm_SendSetHE` | `0x00557b38` |
| 17 | 3 Walk home and report | tick | `!replica && cmd_done && informant_alive && !arrived` | 3 Walk home and report | The informant is still walking home with the results. Writes action_state = 3 directly and checks again 5 minutes later. |  | `gm_IsEntityAtBuilding` `gm_AddTime` `cm_SendSetHE` | `0x005578df` |
| 18 | 3 Walk home and report | tick | `!replica && cmd_done && 1` | -1 Finished or cancelled | Links each found crime record to the home owner, writes the three record ids into the corner object (+0x1c), posts the result box. | `evidence = min(max(evidence, 0), 3)`<br>`evidence = min(evidence, records_available)`<br>`message = evidence ? 0x18a9 : 0x18aa` | `cm_RequestLinkEvidence` `gm_QueryEntities` `cm_RequestChangeAttribute` `he_MessageBoxQuickjump` `cm_SendSetHE` | `0x00557b38` |
| 19 | 4 Report without informant | tick | `!replica && cmd_done && !home_valid` | -1 Finished or cancelled | One day after the failed spawn the home building is gone or has no owner, so the hunt ends without a result. |  | `gm_ResolveEntityById` `cm_SendSetHE` | `0x00557b38` |
| 20 | 4 Report without informant | tick | `!replica && cmd_done && 1` | -1 Finished or cancelled | Three skill rolls replace the walk. Due time = now before the cancel is sent (jump from 0x00557de4). | `evidence = min(skill_hits, records_available)`<br>`message = evidence ? 0x18a9 : 0x18aa` | `gm_GetEntitySkill` `cm_RequestLinkEvidence` `gm_QueryEntities` `cm_RequestChangeAttribute` `he_MessageBoxQuickjump` `cm_SendSetHE` | `0x00557b38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_InitDunkleEcke() | Create handler called from he_CreateEventFromRequest. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler, made when gm_GameTime has passed the record's due time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | The framework sets action_state = -2 and due_time = now when the owner entity slot is no longer valid. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): the record is a replica on a peer that does not drive the action. |
| `cmd_done` | input | bool | 1 |  | pending_command_id (+0x84) is -1 or cm_GetCommandStatus(pending_command_id) != 0. |
| `creator` | input | bool | 1 |  | flags & 2 (+0x78). The cleanup path only removes the informant when it is set. |
| `duplicate` | input | bool | 0 |  | Create only: another action of kind 0x74 with the same home building (+0xb0) exists. |
| `corner_object` | input | bool | 1 |  | Create only: the home building resolves and gm_QueryEntities(list, 2, 6, 0, 0x12c) finds its Dunkle Ecke object. |
| `spawn_status` | input | int | 1 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus of the cm_SendAllocCharacter command stored at +0xac. |
| `target_found` | input | bool | 1 |  | State 1: the scan of 0x100 building slots (start +0xc4, stride +0xc8) found a building whose prototype category is in mask 0xa7fcc3a6 or is 0x20, other than the home building. |
| `informant_alive` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) finds the informant. |
| `target_exists` | input | bool | 1 |  | State 2: the target building id at +0xb8 still resolves. |
| `arrived` | input | bool | 1 |  | gm_IsEntityAtBuilding(informant, building) is nonzero. |
| `home_valid` | input | bool | 1 |  | The home building (+0xb0) resolves and its owner slot index (+0x27) is not 0xffff. |
| `skill_roll` | input | bool | 1 |  | State 2: gm_RandomFloat01() * 0.5 < gm_GetEntitySkill(owner of the visited building, 2). |
| `skill_hits` | input | int | 1 | 0..3 | State 4: number of successes in three rolls gm_RandomFloat01() * 0.66 < gm_GetEntitySkill(home owner, 2). |
| `records_available` | input | int | 3 | 0..3 | Matching entries the cm_CrimeRecords scan (0x200 slots) can deliver: used, field +0x25 == 1, not committed by the home owner, not newer than the action's start time (+0x44). |
| `visits_init` | input | int | 5 | 5..8 | Create only: gm_RandomMod(4) + 5. |
| `visits_left` | internal | int | 0 |  | +0xbc: building visits remaining. |
| `evidence` | internal | int | 0 |  | +0xc0: evidence count gathered so far, then the number of crime records linked. |
| `message` | output | int | 0 | 0 = none, 6313 = 0x18a9 evidence found, 6314 = 0x18aa nothing found | Text id of the result message box sent to the home building owner. |
| `informant_removed` | output | bool | 0 |  | Cleanup cancelled the informant's actions and requested its removal (cm_RequestKillSpieler). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDunkleEcke` | native disassembly | RELOC | GOLDTL `0x00557460` | [`he_RunDunkleEcke.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDunkleEcke.c) |
| `he_InitDunkleEcke` | C source | RELOC | GOLDTL `0x00557270` | [`he_InitDunkleEcke.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitDunkleEcke.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Dunkle Ecke evidence and visit counters](action-dunkle-ecke-evidence.md): Two counters of the Dunkle Ecke record: remaining building visits (+0xbc) and gathered evidence (+0xc0). Each completed visit lowers the first and may raise the second; three pieces of evidence end the tour early.

## Notes

- The entry checks, the jump table at 0x00557e30, every cm_SendSetHE mode and the writes to +0x70, +0xbc and +0xc0 were checked against the GOLDTL disassembly at 0x00557460 and agree with he_RunDunkleEcke. The inner record scan loops were compared by their calls and constants only.
- Unlike most handlers this one does not reset pending_command_id to -1 after the command completed.
- State 0 treats a still pending spawn command (status 0) like a failed one and goes to state 4.
- he_ClearDunkleEcke (daily maintenance, he_ClearDunkleEcke) removes a corner object whose day stamp (+0x28, written by he_InitDunkleEcke) is more than one day old. It does not touch the action record.
- +0xb4 is the id of the room of the home building in which the Dunkle Ecke object (0x12c) stands; the informant walks to that room and the quickjump goes there. All three creators fill request +0x60 (record +0xb4) with it: d2_RunDunkleEckeOwnerDialog:152 with the context passed to d2_OpenDunkleEcke, which finds the corner object in that context's object list (d2_OpenDunkleEcke:5), ai_DispatchDunkleEcke with its third argument (an entity of type 1 inside a building of type 4, ai_RunDunkleEcke), and the debug key in d2_RunWirtshausContactMenu:77. Request +0x5c (record +0xb0) is the building.
