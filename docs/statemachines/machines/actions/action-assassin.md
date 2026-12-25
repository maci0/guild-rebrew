# Assassin action (kind 0x99)

Generated from [`data/actions/action-assassin.json`](../../data/actions/action-assassin.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs a hired assassin, kind 0x99. An assassin character is spawned at the home building (+0xb0). In modes 1, 2 and 4 he walks to the target building (+0xac), waits an hour, performs the job on the victim (+0xb4) and walks home. In mode 3 he hunts spies: he looks for kind 0x18 (Spionage) records and runs he_RunSpyKillerCheck on them for up to 0x5a0 minutes. At the end the character is removed and the record cancels itself.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-assassin)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 11 | 48 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Assassin action (kind 0x99)](../../svg/actions/action-assassin.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Wait for spawn" as s1
    state "1 Walk to target" as s2
    state "3 Do the job" as s3
    state "4 Send home" as s4
    state "5 Walk home" as s5
    state "6 Spy hunt∶ search" as s6
    state "7 Spy hunt∶ check spy" as s7
    state "-1 Finished or cancelled" as s8
    state "-2 Owner invalid" as s9
    state "Record freed" as s10
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [replica]
    s0 --> s10: create [duplicate]
    s0 --> s1: create
    any_state --> s9: cancel
    any_state --> s8: abort
    s8 --> s10: tick
    s9 --> s10: tick
    s1 --> s1: tick [replica]
    s1 --> s1: tick [!cmd_done]
    s2 --> s2: tick [replica]
    s2 --> s2: tick [!cmd_done]
    s3 --> s3: tick [replica]
    s3 --> s3: tick [!cmd_done]
    s4 --> s4: tick [replica]
    s4 --> s4: tick [!cmd_done]
    s5 --> s5: tick [replica]
    s5 --> s5: tick [!cmd_done]
    s6 --> s6: tick [replica]
    s6 --> s6: tick [!cmd_done]
    s7 --> s7: tick [replica]
    s7 --> s7: tick [!cmd_done]
    s1 --> s6: tick [spawn_ok && mode == 3]
    s1 --> s8: tick [spawn_ok && !building_found]
    s1 --> s2: tick [spawn_ok]
    s1 --> s8: tick
    s2 --> s8: tick [!assassin_found]
    s2 --> s2: tick [walking]
    s2 --> s8: tick [!building_found]
    s2 --> s3: tick
    s3 --> s8: tick [!assassin_found]
    s3 --> s4: tick [refs_ok && mode == 1]
    s3 --> s4: tick [refs_ok && mode == 2]
    s3 --> s4: tick [refs_ok && mode == 3]
    s3 --> s4: tick [refs_ok && mode == 4]
    s3 --> s4: tick
    s4 --> s8: tick [!assassin_found]
    s4 --> s5: tick
    s5 --> s8: tick [!assassin_found]
    s5 --> s5: tick [walking]
    s5 --> s8: tick
    s6 --> s4: tick [elapsed_gt_1440]
    s6 --> s8: tick [!assassin_found]
    s6 --> s7: tick [spy_found]
    s6 --> s6: tick
    s7 --> s8: tick [!assassin_found]
    s7 --> s4: tick [elapsed_gt_1440]
    s7 --> s7: tick [spy_check == 0]
    s7 --> s6: tick
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Wait for spawn | `0` | normal | The assassin character was requested at the client's home building. The action waits for the spawn to be confirmed. |  |
| 1 Walk to target | `1` | normal | The assassin is walking to the target building. |  |
| 3 Do the job | `3` | normal | The assassin has been at the target for an hour and now carries out the job on the victim. |  |
| 4 Send home | `4` | normal | The job is done or given up. The assassin is told to walk home. |  |
| 5 Walk home | `5` | normal | The assassin is walking home. On arrival he is removed and the action ends after a cooldown. |  |
| 6 Spy hunt: search | `6` | normal | Spy killer mode: the assassin roams and looks for a running Spionage (spying) action against his client. |  |
| 7 Spy hunt: check spy | `7` | normal | Spy killer mode: the assassin walked to a spy's location and checks whether he catches the spy. |  |
| -1 Finished or cancelled | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `replica` | 0 Wait for spawn | Replica: the create handler returns at once. |  |  | `he_StartAssassinAction:7` |
| 1 | Record allocated | create | `duplicate` | Record freed | The house already has a kind 0x99 record: text 0x3ff7 to the owner, cm_SendSetHE(-1), he_FreeAction. |  | `he_StartHandlungSearch` `he_PostEntityMessage` `cm_SendSetHE` `he_FreeAction` | `he_StartAssassinAction:21` |
| 2 | Record allocated | create |  | 0 Wait for spawn | Start time and due time = now, due + 1 minute. +0xcc = cm_SendAllocCharacter(0xd, +0xb0, -1, 0x2d, 0, 0, ASSASSIN). pending_command_id = cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendAllocCharacter` `cm_SendSetHE` | `he_StartAssassinAction:30` |
| 3 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x99 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 4 | any state | abort |  | -1 Finished or cancelled | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 5 | -1 Finished or cancelled | tick |  | Record freed | With flags & 2: removes the assassin character if it exists and posts the stored end message (txt_TextEntries[0x3ff9]) to the owner. | `assassin_removed = host` | `gm_LookupEntityRecordById` `cm_RequestKillSpieler` `he_PostEntityMessage` `he_FreeAction` | `he_RunAssassinAction:251` |
| 6 | -2 Owner invalid | tick |  | Record freed | Same cleanup without the message. | `assassin_removed = host` | `gm_LookupEntityRecordById` `cm_RequestKillSpieler` `he_FreeAction` | `he_RunAssassinAction:251` |
| 7 | 0 Wait for spawn | tick | `replica` | 0 Wait for spawn | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunAssassinAction:16` |
| 8 | 0 Wait for spawn | tick | `!cmd_done` | 0 Wait for spawn | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunAssassinAction:20` |
| 9 | 1 Walk to target | tick | `replica` | 1 Walk to target | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunAssassinAction:16` |
| 10 | 1 Walk to target | tick | `!cmd_done` | 1 Walk to target | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunAssassinAction:20` |
| 11 | 3 Do the job | tick | `replica` | 3 Do the job | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunAssassinAction:16` |
| 12 | 3 Do the job | tick | `!cmd_done` | 3 Do the job | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunAssassinAction:20` |
| 13 | 4 Send home | tick | `replica` | 4 Send home | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunAssassinAction:16` |
| 14 | 4 Send home | tick | `!cmd_done` | 4 Send home | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunAssassinAction:20` |
| 15 | 5 Walk home | tick | `replica` | 5 Walk home | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunAssassinAction:16` |
| 16 | 5 Walk home | tick | `!cmd_done` | 5 Walk home | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunAssassinAction:20` |
| 17 | 6 Spy hunt: search | tick | `replica` | 6 Spy hunt: search | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunAssassinAction:16` |
| 18 | 6 Spy hunt: search | tick | `!cmd_done` | 6 Spy hunt: search | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunAssassinAction:20` |
| 19 | 7 Spy hunt: check spy | tick | `replica` | 7 Spy hunt: check spy | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunAssassinAction:16` |
| 20 | 7 Spy hunt: check spy | tick | `!cmd_done` | 7 Spy hunt: check spy | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunAssassinAction:20` |
| 21 | 0 Wait for spawn | tick | `spawn_ok && mode == 3` | 6 Spy hunt: search | The assassin character was spawned and is hired to kill spies, so he goes straight on the hunt instead of to a target building. +0xb8 = id of the spawned assassin. Mode 3: due time = now, cm_SendSetHE(6). |  | `cm_GetCommandResult` `cm_SendSetHE` | `he_RunAssassinAction:32` |
| 22 | 0 Wait for spawn | tick | `spawn_ok && !building_found` | -1 Finished or cancelled | The target building no longer exists, so the contract is cancelled. |  | `cm_SendSetHE` | `he_RunAssassinAction:38` |
| 23 | 0 Wait for spawn | tick | `spawn_ok` | 1 Walk to target | Walks the assassin to the target building (+0xac). +0xcc = movement command id. cm_SendSetHE(1) without storing the command id. |  | `gm_StartFilteredEntitySearch` `ch_StartMovement` `cm_SendSetHE` | `he_RunAssassinAction:43` |
| 24 | 0 Wait for spawn | tick |  | -1 Finished or cancelled | Spawn command not finished with status 1 or no result. |  | `cm_SendSetHE` | `he_RunAssassinAction:47` |
| 25 | 1 Walk to target | tick | `!assassin_found` | -1 Finished or cancelled | The assassin character no longer exists, so the job is abandoned and the action cancels itself. |  | `cm_SendSetHE` | `he_RunAssassinAction:54` |
| 26 | 1 Walk to target | tick | `walking` | 1 Walk to target | The assassin is still walking to the target building. The action looks again in 4 minutes (due time = now + 4 minutes). |  | `gm_AddTime` | `he_RunAssassinAction:59` |
| 27 | 1 Walk to target | tick | `!building_found` | -1 Finished or cancelled | The target building disappeared while the assassin was on his way. The contract is cancelled. |  | `cm_SendSetHE` | `he_RunAssassinAction:64` |
| 28 | 1 Walk to target | tick |  | 3 Do the job | Arrived. Due time = now + 1 hour, cm_SendSetHE(3). |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAssassinAction:69` |
| 29 | 3 Do the job | tick | `!assassin_found` | -1 Finished or cancelled | The assassin character no longer exists, so the job is abandoned and the action cancels itself. |  | `cm_SendSetHE` | `he_RunAssassinAction:75` |
| 30 | 3 Do the job | tick | `refs_ok && mode == 1` | 4 Send home | The assassin attacks the victim. Both sides learn how it went. Mode 1: gm_ApplyAssassinDamage(owner, victim, +0xc0). Success: texts 0x4004 to the owner and 0x4006 to the victim. Failure: 0x4005 and 0x400a. | `outcome = hit_success ? 1 : 2` | `gm_ApplyAssassinDamage` `he_PostEntityMessage` `cm_SendSetHE` | `he_RunAssassinAction:117` |
| 31 | 3 Do the job | tick | `refs_ok && mode == 2` | 4 Send home | The assassin gathers evidence against the victim and only his employer is told the result. Mode 2: gm_RecordAssassinEvidence. Text 0x4019 on success, 0x401a on failure, to the owner. | `outcome = hit_success ? 3 : 4` | `gm_RecordAssassinEvidence` `he_PostEntityMessage` `cm_SendSetHE` | `he_RunAssassinAction:117` |
| 32 | 3 Do the job | tick | `refs_ok && mode == 3` | 4 Send home | An assassin hired to hunt spies has nothing to do here and is sent home. Mode 3: +0xc4 = -1, +0xc8 = 0, cm_SendSetHE(6), then the common cm_SendSetHE(4) after the inner switch. Both packets are sent; the later one sets 4. |  | `cm_SendSetHE` | `he_RunAssassinAction:117` |
| 33 | 3 Do the job | tick | `refs_ok && mode == 4` | 4 Send home | The assassin tries to weaken the victim, whose skills count only half for two days if it works (follow-up action 0x9b). Both sides are told whether it worked, unless the victim already has a 0x9b record or the home building is gone; then nothing happens. Mode 4: he_TryTriggerAction0x9b(home building id, victim). | `outcome = 5` | `he_TryTriggerAction0x9b` `cm_SendSetHE` | `he_RunAssassinAction:117` |
| 34 | 3 Do the job | tick |  | 4 Send home | Owner, victim (+0xb4) or home building (+0xb0) missing: nothing is done. cm_SendSetHE(4). |  | `cm_SendSetHE` | `he_RunAssassinAction:117` |
| 35 | 4 Send home | tick | `!assassin_found` | -1 Finished or cancelled | The assassin character no longer exists, so the job is abandoned and the action cancels itself. |  | `cm_SendSetHE` | `he_RunAssassinAction:123` |
| 36 | 4 Send home | tick |  | 5 Walk home | Walks the assassin back to the home building (+0xb0). cm_SendSetHE(5). |  | `ch_StartMovement` `cm_SendSetHE` | `he_RunAssassinAction:128` |
| 37 | 5 Walk home | tick | `!assassin_found` | -1 Finished or cancelled | The assassin character no longer exists, so the job is abandoned and the action cancels itself. |  | `cm_SendSetHE` | `he_RunAssassinAction:134` |
| 38 | 5 Walk home | tick | `walking` | 5 Walk home | The assassin is still on his way home. The action looks again in 4 minutes (due time = now + 4 minutes). |  | `gm_AddTime` | `he_RunAssassinAction:139` |
| 39 | 5 Walk home | tick |  | -1 Finished or cancelled | Due time = now + max(limit - elapsed minutes, 5), limit 0x5a0 for modes 1 and 3, 0x21c for mode 2, 0xb40 for mode 4. Removes the assassin character, cm_SendSetHE(-1). The record is freed at that later due time. | `assassin_removed = 1` | `gm_GetElapsedMinutes` `gm_AddTime` `cm_RequestKillSpieler` `cm_SendSetHE` | `he_RunAssassinAction:165` |
| 40 | 6 Spy hunt: search | tick | `elapsed_gt_1440` | 4 Send home | More than 0x5a0 minutes since the start: give up and go home. |  | `cm_SendSetHE` | `he_RunAssassinAction:171` |
| 41 | 6 Spy hunt: search | tick | `!assassin_found` | -1 Finished or cancelled | The assassin character no longer exists, so the job is abandoned and the action cancels itself. |  | `cm_SendSetHE` | `he_RunAssassinAction:177` |
| 42 | 6 Spy hunt: search | tick | `spy_found` | 7 Spy hunt: check spy | The assassin has found someone spying on his employer and walks to the building being spied on. he_FindNearestAction0x18 found a kind 0x18 (Spionage) record: +0xac = its +0xb4, +0xc4 = its serial, +0xc8 = 1. Due time = now + 5 minutes, cm_SendSetHE(7). |  | `he_FindNearestAction0x18` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `he_RunAssassinAction:189` |
| 43 | 6 Spy hunt: search | tick |  | 6 Spy hunt: search | No spy found: picks a place with ai_FindEntityInFavorRange, walks there, due time = now + 15 minutes, cm_SendSetHE(6). |  | `ai_FindEntityInFavorRange` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `he_RunAssassinAction:202` |
| 44 | 7 Spy hunt: check spy | tick | `!assassin_found` | -1 Finished or cancelled | The assassin character no longer exists, so the job is abandoned and the action cancels itself. |  | `cm_SendSetHE` | `he_RunAssassinAction:209` |
| 45 | 7 Spy hunt: check spy | tick | `elapsed_gt_1440` | 4 Send home | A full day (0x5a0 minutes) has passed since the contract began. The spy hunt ends and the assassin goes home. |  | `cm_SendSetHE` | `he_RunAssassinAction:214` |
| 46 | 7 Spy hunt: check spy | tick | `spy_check == 0` | 7 Spy hunt: check spy | The spy is still too far away to be caught, so the assassin keeps after him and is redirected when the spy's target building changed. he_RunSpyKillerCheck returned 0 (it also added 1 to +0xc4): the 6 minutes added by gm_AddTime are overwritten, due time = now, cm_SendSetHE(7). |  | `he_StartHandlungSearch` `he_RunSpyKillerCheck` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `he_RunAssassinAction:222` |
| 47 | 7 Spy hunt: check spy | tick |  | 6 Spy hunt: search | Result 1: the spy was caught; his Spionage action is cancelled with cm_SendSetHE(-1), text 0x4028 goes to the spy's employer and 0x4029 to the assassin's employer. Result -1: no catch. Either way the assassin goes back to the search with cm_SendSetHE(6). |  | `he_StartHandlungSearch` `he_RunSpyKillerCheck` `cm_SendSetHE` `he_PostEntityMessage` | `he_RunAssassinAction:227` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest | The create handler runs once when the record is allocated, with action_state = 0. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler. he_RunDueActions calls it when the record's due time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | Before a dispatch the framework sets action_state = -2 and due time = now when the owner entity slot no longer matches, is type 0xf, or (for listed kinds) has health <= 0. |
| `abort` | cm_SendSetHE(-1) from another function | Another function sets action_state = -1 through cm_SendSetHE(-1, rec) or a direct write (he_AssignActionSlot). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (action+0x78): this peer holds a copy of the record and does not drive it. |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or cm_GetCommandStatus(pending_command_id) != 0. |
| `host` | input | bool | 1 |  | flags & 2 (action+0x78) is set on this peer. |
| `duplicate` | input | bool | 0 |  | Create handler: another kind 0x99 record has the same house. |
| `mode` | input | int | 1 | 1 = attack victim (gm_ApplyAssassinDamage), 2 = collect evidence (gm_RecordAssassinEvidence), 3 = spy killer, 4 = he_TryTriggerAction0x9b | +0xbc: job type. |
| `spawn_ok` | input | bool | 1 |  | cm_GetCommandStatus(+0xcc) == 1 and cm_GetCommandResult(+0xcc) != 0. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) found the target building. |
| `assassin_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb8) found the assassin character's entity. |
| `walking` | input | bool | 0 |  | Assassin's character+0x128 != 0. |
| `refs_ok` | input | bool | 1 |  | Owner slot, victim (+0xb4) and home building (+0xb0) all exist in state 3. |
| `hit_success` | input | bool | 0 |  | Return value of gm_ApplyAssassinDamage or gm_RecordAssassinEvidence. |
| `elapsed_gt_1440` | input | bool | 0 |  | gm_GetElapsedMinutes(start time +0x44, now) > 0x5a0. |
| `spy_found` | input | bool | 0 |  | he_FindNearestAction0x18(owner, assassin, +0xc4) returned a record. |
| `spy_check` | input | int | 0 | 0 = spy 1850 units or more away: the assassin follows the spy's current target building, 1 = spy caught: the Spionage action is cancelled, -1 = no check: no kind 0x18 record, +0xc4 not below 0x14, spy character missing, or the spy won the skill test | Return value of he_RunSpyKillerCheck (spy record looked up by the serial in +0xc4). |
| `outcome` | output | int | 0 | 0 = none, 1 = mode 1 success, 2 = mode 1 failure, 3 = mode 2 success, 4 = mode 2 failure, 5 = mode 4 attempted | How the hired assassin's job ended. The mode says which job was ordered: 1 attack the victim, 2 gather evidence against the victim, 4 trigger a follow-up action against the victim. |
| `assassin_removed` | output | bool | 0 |  | cm_RequestKillSpieler(+0xb8, 1) was sent for the assassin character. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAssassinAction` | C source | RELOC | GOLDTL `0x00576c90` | [`he_RunAssassinAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAssassinAction.c) |
| `he_StartAssassinAction` | C source | RELOC | GOLDTL `0x00576b40` | [`he_StartAssassinAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAssassinAction.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Sub-machines

- [Assassin spy hunt check](he-run-spy-killer-check.md): Helper of the assassin action state 7 (he_RunAssassinAction:218). Each call counts one attempt in f_c4 of the assassin action, up to 0x14. Within 1850 units of the spy the two skill sums are compared and a win cancels the Spionage action; farther away the assassin is redirected to the spy's current target building.
- [Assassin: create decision (kind 0x99)](he-start-assassin-action.md): Create handler of the assassin action. A house may run one assassin at a time; otherwise the action requests an ASSASSIN character and is armed. Create step of the parent machine action-assassin.

## Notes

- No code path writes state 2.
- Every state change goes through cm_SendSetHE, so the new state is visible only after the command round-trip. In states 0 (to 1) and the mode branches the command id is not always stored in pending_command_id.
- Mode 3 in state 3 sends cm_SendSetHE(6) and then cm_SendSetHE(4) in the same call (he_RunAssassinAction:110,117). The machine follows the later packet. In practice mode 3 leaves state 0 directly for state 6 and does not pass state 3.
- he_RunSpyKillerCheck treats +0xc4 as a check counter: it checks only while +0xc4 < 0x14 and adds 1 to it (he_RunSpyKillerCheck:19-20), but state 6 stores the spy record's serial there (he_RunAssassinAction:183). Serials come from the global he_NextEventSerial, so once a game has created 20 actions every check returns -1 at once and the spy killer never catches a spy. With a lower serial the increment makes the next state 7 lookup search for serial + 1. In state 6, he_FindNearestAction0x18 skips the record whose serial equals +0xc4, so the assassin alternates between spies or roams.
- On a replica the handler returns before the switch; the state follows the driving peer's packets.
- All clients pass the movement label "Spy Killer" (ADDR_6A7E3C in the C file).
