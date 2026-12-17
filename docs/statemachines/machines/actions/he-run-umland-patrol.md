# Umland (countryside) patrol action (kind 101)

Generated from [`data/actions/he-run-umland-patrol.json`](../../data/actions/he-run-umland-patrol.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Up to 6 patrol members walk to a patrol point named at +0xac, patrol there for 24 hours and then return. During the patrol an ambush action (kind 0x48, HE_UEBERFALL) of another house at the same point can trigger a fight cutscene. Kind 0x65 is HE_UMLAND_PATROL (countryside patrol) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-umland-patrol)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 17 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Umland (countryside) patrol action (kind 101)](../../svg/actions/he-run-umland-patrol.svg)

```mermaid
stateDiagram-v2
    state "0 March out" as s0
    state "1 Wait for arrival" as s1
    state "2 Patrol" as s2
    state "3 Await fight packet" as s3
    state "4 Fight cutscene" as s4
    state "5 Return" as s5
    state "-2 Abort requested" as s6
    state "-1 End" as s7
    state "Freed" as s8
    state "any state" as any_state
    [*] --> s0
    any_state --> s7: cancel
    any_state --> s6: abort
    s6 --> s8: step [hold]
    s6 --> s8: step
    s7 --> s8: step
    s0 --> s1: step [!hold]
    s1 --> s1: step [!hold && walking]
    s1 --> s2: step [!hold]
    s2 --> s5: step [!hold && patrol_over]
    s2 --> s3: step [!hold && rival_found && coin]
    s2 --> s2: step [!hold]
    s3 --> s3: step [!hold && !packet_done]
    s3 --> s4: step [!hold && packet_result]
    s3 --> s5: step [!hold]
    s4 --> s4: step [!hold && cutscene_running]
    s4 --> s5: step [!hold]
    s5 --> s7: step [!hold]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 March out | `0` | initial | A patrol of up to six men has been ordered into the countryside and is about to leave. |  |
| 1 Wait for arrival | `1` | normal | The patrol is walking to its patrol point. |  |
| 2 Patrol | `2` | normal | The patrol is on duty at its point and watches for raiders of another house lying in wait there. |  |
| 3 Await fight packet | `3` | normal | A clash with a rival band was triggered and the game is waiting for the fight scene to be set up. |  |
| 4 Fight cutscene | `4` | normal | The clash is being played out as a cutscene. |  |
| 5 Return | `5` | normal | Duty is over and the patrol is sent home. |  |
| -2 Abort requested | `-2` | normal | The patrol was ordered to break off immediately. |  |
| -1 End | `-1` | normal | The patrol has finished and only the record is left to remove. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1 End | The patrol is ended from outside or by its own return step. |  |  | `0x005541bb` |
| 1 | any state | abort |  | -2 Abort requested | The patrol is ordered to break off at once. |  |  | `0x0055418a` |
| 2 | -2 Abort requested | step | `hold` | Freed | The patrol is on hold while it is broken off, so it is dropped without sending anyone home. |  | `he_FreeAction` | `0x00554196` |
| 3 | -2 Abort requested | step |  | Freed | The patrol breaks off: the men are released, sent home, and the patrol is removed in the same step. action_state is set to 5 and the case 5 body runs in the same call (members released and sent home), then he_FreeAction instead of cm_SendSetHE(-1). |  | `gm_LookupEntityRecordById` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_FreeAction` | `0x0055471b` |
| 4 | -1 End | step |  | Freed | The finished patrol is removed. |  | `he_FreeAction` | `0x005541c1` |
| 5 | 0 March out | step | `!hold` | 1 Wait for arrival | The men are committed to the patrol and walk out to the patrol point. Each of the 6 members with a scene object gets the action slot and walks to the point (tag "Patrol"). Due = now + 5 minutes, cm_SendSetHE(1). |  | `gm_LookupEntityRecordById` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `0x0055431c` |
| 6 | 1 Wait for arrival | step | `!hold && walking` | 1 Wait for arrival | Some men are still on the way; wait a little longer. Due = now + 4 minutes, cm_SendSetHE(1). |  | `gm_AddTime` `cm_SendSetHE` | `0x0055430a` |
| 7 | 1 Wait for arrival | step | `!hold` | 2 Patrol | Everyone has arrived and the duty period starts now. +0x44 = now (patrol start), due = now + 10 minutes, cm_SendSetHE(2). |  | `gm_AddTime` `cm_SendSetHE` | `0x005542f1` |
| 8 | 2 Patrol | step | `!hold && patrol_over` | 5 Return | The duty period is over without incident and the patrol turns for home. Due = now + 2 minutes, cm_SendSetHE(5). |  | `gm_AddTime` `gm_CompareGameTime` `cm_SendSetHE` | `0x00554388` |
| 9 | 2 Patrol | step | `!hold && rival_found && coin` | 3 Await fight packet | Raiders of another house (an ambush action, kind 0x48) lie in wait at the same point and a coin toss comes up fight: a fight cutscene is requested. Stages a kind 3 cutscene packet (sub type 0xa2, mode 2, flag byte 4) with both houses and both member lists, start now + 30 minutes (native gm_AddTime(time, 0, 0x1e, 0) at 0x00554558; see findings). Packet id to +0xd8, action_state = 3 written directly, due = now + 10 minutes, cm_SendSetHE(3). | `fights++` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_RandomMod` `cm_EnqueueStagedPacket` `gm_AddTime` `cm_SendSetHE` | `0x0055459e` |
| 10 | 2 Patrol | step | `!hold` | 2 Patrol | Nothing happens; the men mill around the point and the patrol checks again later. Due = now + 10 minutes. In scene context 0 the members get new idle behavior around the point. cm_SendSetHE(2). |  | `gm_AddTime` `d3_FindSceneObject` `d3_TransformPoint` `he_CharacterBehavior` `cm_SendSetHE` | `0x0055461b` |
| 11 | 3 Await fight packet | step | `!hold && !packet_done` | 3 Await fight packet | The fight scene is not ready yet; keep waiting. Due = now + 1 minute, cm_SendSetHE(3). |  | `gm_AddTime` `cm_GetCommandStatus` `cm_SendSetHE` | `0x00554640` |
| 12 | 3 Await fight packet | step | `!hold && packet_result` | 4 Fight cutscene | The fight scene was created and is now running. +0xd4 = cutscene id from the result, cm_SendSetHE(4). |  | `gm_AddTime` `cm_GetCommandStatus` `cm_GetCommandResult` `cm_SendSetHE` | `0x00554664` |
| 13 | 3 Await fight packet | step | `!hold` | 5 Return | The fight scene could not be created, so the patrol goes home. No result: cm_SendSetHE(5). |  | `gm_AddTime` `cm_GetCommandStatus` `cm_GetCommandResult` `cm_SendSetHE` | `0x0055465b` |
| 14 | 4 Fight cutscene | step | `!hold && cutscene_running` | 4 Fight cutscene | The fight is still going on; check again later. Due = now + 5 minutes, cm_SendSetHE(4). |  | `gm_AddTime` `cut_FindCutsceneById` `cm_SendSetHE` | `0x0055468f` |
| 15 | 4 Fight cutscene | step | `!hold` | 5 Return | The fight is finished and the patrol goes home. |  | `gm_AddTime` `cut_FindCutsceneById` `cm_SendSetHE` | `0x0055465b` |
| 16 | 5 Return | step | `!hold` | -1 End | The men are released for other work and walk back to where they came from; the patrol then ends. Each member's action slot is cleared and it walks to the target stored at +0xcc / +0xd0. Due = now + 2 minutes, cm_SendSetHE(-1). |  | `gm_LookupEntityRecordById` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `0x0055472e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 | An outside writer (cm_SendSetHE(-1) or a cancel command) sets action_state to -1. |
| `abort` | action_state := -2 | An outside writer sets action_state to -2 (abort request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78. Blocks every state body; with -2 it frees the record at once. |
| `walking` | input | bool | 0 |  | At least one member's scene object still has a running character action (+0x128 != 0). |
| `patrol_over` | input | bool | 0 |  | gm_GameTime is later than +0x44 + 24 hours. |
| `rival_found` | input | bool | 0 |  | An action of kind 0x48 with the same point name at +0xac and a different house exists. |
| `coin` | input | bool | 0 |  | gm_RandomMod(2) != 0. |
| `packet_done` | input | bool | 0 |  | cm_GetCommandStatus(+0xd8) is nonzero. |
| `packet_result` | input | bool | 1 |  | cm_GetCommandResult(+0xd8) is not null. |
| `cutscene_running` | input | bool | 1 |  | cut_FindCutsceneById(+0xd4) != 0. |
| `fights` | output | int | 0 |  | Fight cutscene packets staged. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunUmlandPatrol` | native disassembly | NEAR_MATCHING | GOLDTL `0x00554170` | [`he_RunUmlandPatrol.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunUmlandPatrol.c) |

## Findings

Native code differs from the recovered C source here.

- he_RunUmlandPatrol.c:166 calls gm_AddTime(packet time, 0x1e, 0, 0), 30 hours, but GOLDTL native at 0x0055453e..0x0055457f pushes (0, 0x1e, 0), so the fight cutscene packet start time is now + 30 minutes.

## Notes

- SIZE_MISMATCH in GOLDTL 0x00554170 and GOLDDETL 0x0053a520; no GOLD address is recorded. All transitions were read from GOLDTL native code (jump table 0x0055474c).
- The rival search (he_StartHandlungSearch(1, 0, 0x48) at 0x005543a1) looks for ambush actions. he_RegisterActionHandlers.c:234 (kind 0x48, he_RunUeberfall) and he_RegisterEventHandlers.c:219 (kind 101, this handler) both go through he_RegisterHandler (GOLDTL 0x00545580), which fills the single he_EventCreateHandlers/he_EventDispatchHandlers pair indexed by kind, so the kinds share one number space. 0x005543c9-0x00554409 then requires the same point name at +0xac and a different house at +8, so the patrol fights a raiding band (HE_UEBERFALL) of another house that lies in wait at its point.
- Every state body first copies gm_GameTime to +0x52, so each gm_AddTime delay is relative to the current time.
- The record is allocated by he_AllocMultiActorAction, which belongs to another part of the slice.
