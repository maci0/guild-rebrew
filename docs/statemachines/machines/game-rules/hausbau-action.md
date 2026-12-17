# Hausbau construction action

Generated from [`data/game-rules/hausbau-action.json`](../../data/game-rules/hausbau-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](../game-core/game-core-overview.md) / [Gebaeude (building) record lifecycle](../game-core/gm-gebaeude-lifecycle.md)

Hausbau (house building) action record. Each tick of gm_HandleHausbau runs the step for action_state: pay, request the building record, create the scene model, clear the lot, then raise the build stages until the building is complete. Steps that change shared data advance through cm_SendSetHE, so the new state arrives with the processed command.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/hausbau-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 22 | `HE_ACTION_RECORD.action_state (+0x70)` |

Reviewed: a second reader compared every transition with the code.

![Hausbau construction action](../../svg/game-rules/hausbau-action.svg)

```mermaid
stateDiagram-v2
    state "0 Pay" as s0
    state "1 Await payment" as s1
    state "2 Request building record" as s2
    state "3 Await building record" as s3
    state "4 Create scene model" as s4
    state "5 Start lot clearing" as s5
    state "6 Wait for lot clearing" as s6
    state "7 Raise build stages" as s7
    state "-1 / -2 Abort" as s8
    state "Action freed" as s9
    [*] --> s0
    s0 --> s8: tick [!pending_busy && due && authoritative && !payer…]
    s0 --> s1: tick [!pending_busy && due && authoritative && payer_…]
    s0 --> s1: tick [!pending_busy && due && authoritative]
    s1 --> s8: tick [!pending_busy && !flag4 && cmd_status == 2]
    s1 --> s2: tick [!pending_busy && !flag4 && cmd_status == 1]
    s2 --> s3: tick [!pending_busy && authoritative]
    s3 --> s8: tick [!pending_busy && !flag4 && cmd_status == 2]
    s3 --> s8: tick [!pending_busy && !flag4 && cmd_status == 1 && !…]
    s3 --> s4: tick [!pending_busy && !flag4 && cmd_status == 1]
    s4 --> s8: tick [!pending_busy && !building_ok]
    s4 --> s8: tick [!pending_busy && !model_ok]
    s4 --> s5: tick [!pending_busy && 1]
    s5 --> s8: tick [!pending_busy && (!building_ok || !lot_ok)]
    s5 --> s6: tick [!pending_busy && 1]
    s6 --> s6: clear-script-done [clearing ＞ 0]
    s6 --> s6: tick [!pending_busy && clearing ＞ 0]
    s6 --> s8: tick [!pending_busy && clearing == 0 && !lot_ok]
    s6 --> s7: tick [!pending_busy && clearing == 0]
    s7 --> s9: tick [!pending_busy && work_ready && stage + stages_g…]
    s7 --> s7: tick [!pending_busy && work_ready]
    s7 --> s7: tick [!pending_busy && !work_ready]
    s8 --> s9: tick [!pending_busy && 1]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Pay | `0` | initial | Waits for the due time, then debits the builder or the city treasury. |  |
| 1 Await payment | `1` | normal | The payment command is on its way. Building goes on only if the payer could afford it. |  |
| 2 Request building record | `2` | normal | Paid. The host is about to be asked for a new Gebaeude (building) record. |  |
| 3 Await building record | `3` | normal | Waits for the host to create the building record. |  |
| 4 Create scene model | `4` | normal | The record exists. The construction site model is about to appear in the 3D town. |  |
| 5 Start lot clearing | `5` | normal | The site model is placed. Trees and plants on the lot are about to be removed. |  |
| 6 Wait for lot clearing | `6` | normal | The player sees the vegetation on the lot being cleared by scripts. |  |
| 7 Raise build stages | `7` | normal | The building grows stage by stage as work time accumulates. |  |
| -1 / -2 Abort | `-1` | normal | Construction failed. The site is taken down. Jump table cases 0 and 1 share one handler. |  |
| Action freed |  | final | The construction action no longer exists, after completion or abort. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Pay | tick | `!pending_busy && due && authoritative && !payer_is_city && !payer_found` | -1 / -2 Abort | The builder who should pay no longer exists, so construction is cancelled (state -1 sent at 0x0057469c). |  | `cm_SendSetHE` | `0x0057455c` |
| 1 | 0 Pay | tick | `!pending_busy && due && authoritative && payer_is_city` | 1 Await payment | The town builds: the price comes out of the city treasury. The debit command id is kept in +0xcc. |  | `gm_DebitCityTreasury` `cm_SendSetHE` | `0x005745aa` |
| 2 | 0 Pay | tick | `!pending_busy && due && authoritative` | 1 Await payment | The builder is charged the price in +0xb4. The amount is also added to the builder's statistics entry (+0x54). |  | `cm_RequestMoveCredits` `gm_GetEntityTableEntry` `cm_SendSetHE` | `0x00574577` |
| 3 | 1 Await payment | tick | `!pending_busy && !flag4 && cmd_status == 2` | -1 / -2 Abort | The payment failed, for example for lack of money. Construction is cancelled. |  | `cm_SendSetHE` | `0x00574600` |
| 4 | 1 Await payment | tick | `!pending_busy && !flag4 && cmd_status == 1` | 2 Request building record | The builder or the town has paid for the house, so the building itself can be requested. |  | `cm_SendSetHE` | `0x005746e5` |
| 5 | 2 Request building record | tick | `!pending_busy && authoritative` | 3 Await building record | Asks the host for a building record of the type in byte +0xb0 owned by the builder (+0xac). |  | `cm_RequestAllocRaum` `cm_SendSetHE` | `0x00574634` |
| 6 | 3 Await building record | tick | `!pending_busy && !flag4 && cmd_status == 2` | -1 / -2 Abort | The host refused to create the building. Construction is cancelled. |  | `cm_SendSetHE` | `0x0057469c` |
| 7 | 3 Await building record | tick | `!pending_busy && !flag4 && cmd_status == 1 && !building_ok` | -1 / -2 Abort | The command finished but returned no building, for example because all 256 slots are taken. Construction is cancelled. |  | `cm_SendSetHE` | `0x005746cb` |
| 8 | 3 Await building record | tick | `!pending_busy && !flag4 && cmd_status == 1` | 4 Create scene model | The new building exists. Its id is stored in the action (+0xb8 and +0x10). |  | `cm_GetCommandResult` `cm_SendSetHE` | `0x005746d4` |
| 9 | 4 Create scene model | tick | `!pending_busy && !building_ok` | -1 / -2 Abort | The building record vanished before the model was made. The action aborts locally, without a command. |  | `gm_ResolveEntityById` | `0x00574722` |
| 10 | 4 Create scene model | tick | `!pending_busy && !model_ok` | -1 / -2 Abort | The 3D model of the building could not be created. Construction is cancelled. |  | `gm_ResolveEntityById` `he_CreateGebaeudeSceneModel` `cm_SendSetHE` `d3_SelectSceneContext` | `0x00574755` |
| 11 | 4 Create scene model | tick | `!pending_busy && 1` | 5 Start lot clearing | The construction site appears in the town and the state advances locally, without a command. The time per build stage is set from the prototype's build time divided by the number of stage meshes (10 minutes per stage in the all controllable debug mode); the next tick is due in 1 minute. | `stage = 0` | `gm_ResolveEntityById` `he_CreateGebaeudeSceneModel` `d3_BindEntitySceneObject` `d3_CountBuildStageMeshes` `gm_AddTime` | `0x0057480f` |
| 12 | 5 Start lot clearing | tick | `!pending_busy && (!building_ok \|\| !lot_ok)` | -1 / -2 Abort | The building, its Bauplatz (building lot) or a nearby building with a door object cannot be found. Construction is cancelled. |  | `d3_SelectSceneContext` `gm_ResolveEntityById` `lc_GetGebaeudeBauplatz` `d3_TransformPoint` `d3_FindSceneObject` `cm_SendSetHE` | `0x00574954` |
| 13 | 5 Start lot clearing | tick | `!pending_busy && 1` | 6 Wait for lot clearing | One removal script (SpecialEvents\Hausbau.esc) starts for each counted plant or tree on the lot, with d3_AnimateBuildStage as its completion callback. The state advances locally and the next check is due in 10 minutes. | `clearing = lot_objects` | `lc_GetGebaeudeBauplatz` `d3_FindSceneObject` `d3_VisitSceneObjects` `evt_LoadGfxScript` `evt_CallScriptFunction` `evt_RunGfxScript` `gm_AddTime` `d3_SelectSceneContext` | `0x00574aaa` |
| 14 | 6 Wait for lot clearing | clear-script-done | `clearing > 0` | 6 Wait for lot clearing | One plant has finished its removal script: the callback moves it by 1.47 units on x and counts it off. | `clearing--` | `d3_AnimateObjectTransform` | `d3_AnimateBuildStage.c:21` |
| 15 | 6 Wait for lot clearing | tick | `!pending_busy && clearing > 0` | 6 Wait for lot clearing | Clearing scripts are still running. The due time is pushed on by 20 minutes and nothing else happens. State 6 does not test the due time. |  | `gm_AddTime` | `0x00574ad2` |
| 16 | 6 Wait for lot clearing | tick | `!pending_busy && clearing == 0 && !lot_ok` | -1 / -2 Abort | The building or its lot disappeared while it was being cleared. Construction is cancelled. |  | `gm_AddTime` `d3_SelectSceneContext` `gm_ResolveEntityById` `lc_GetGebaeudeBauplatz` `cm_SendSetHE` | `0x00574b1c` |
| 17 | 6 Wait for lot clearing | tick | `!pending_busy && clearing == 0` | 7 Raise build stages | The lot is clear. The plant objects are deleted, the work clock (+0x60) starts at the current time with no carried minutes (+0xb4 = 0), and the state advances locally. The next check is due in 10 minutes. |  | `gm_AddTime` `d3_SelectSceneContext` `gm_ResolveEntityById` `lc_GetGebaeudeBauplatz` `d3_VisitSceneObjects` `d3_RemoveSubTreeFromCellTree` `d3_DestroyObject` | `0x00574c1d` |
| 18 | 7 Raise build stages | tick | `!pending_busy && work_ready && stage + stages_gained > stage_count` | Action freed | The building is finished: the crane script stops, the building gets its final look with season textures, a pennant when the owner is kind 5, 6 or 7, and the geb_bauen effect, and it is joined to the road map. Only the authoritative side clears mask 1 of the 2-byte field +0x5a (under construction), stamps residences (types 4 to 7) with the current time at +0x69, sends news 0x1c2f or 0x1c27 with sound NeuesGebaeude_s to an owner of kind 6, sends news 0x1c30 to every other kind 6 or 7 character when the owner is kind 5 or 6, and requests system message 0xc. On every side a residence becomes the owner's home when the owner has none or the current home's type byte is not higher. | `stage += stages_gained`<br>`freed = 1` | `gm_CalcWorkMinutesBetween` `evt_LoadGfxScript` `evt_CallScriptFunction` `evt_RunGfxScript` `gm_AddTime` `d3_UpdateBuildStageMeshes` `evt_FindScriptById` `evt_RequestScriptExit` `gm_GetSeason` `d3_ApplySeasonTextureSet` `d3_CreateEntityFlagPennant` `d3_ReleaseUnusedSceneObjects` `rd_ConnectBuildingToSupermap` `cm_RequestChangeBits` `cm_RequestChangeAttribute` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `sb_PlayVoice` `cm_RequestSysMessage` `sim_PriorityUpdate` `he_FreeAction` | `0x00575358` |
| 19 | 7 Raise build stages | tick | `!pending_busy && work_ready` | 7 Raise build stages | Enough work time has passed for another stage, so the building visibly grows; leftover minutes go to +0xb4 and the next check is due after one stage period. Once the stage count is 2 or more and no crane script is recorded, the crane script SpecialEvents\Hausbau_2.esc starts (id in +0xbc). When the stage becomes exactly 2 in the main scene context, the authoritative side requests system message 0xc. | `stage += stages_gained` | `gm_CalcWorkMinutesBetween` `gm_ResolveEntityById` `evt_LoadGfxScript` `evt_CallScriptFunction` `evt_RunGfxScript` `gm_AddTime` `d3_UpdateBuildStageMeshes` `cm_RequestSysMessage` | `0x00574e6a` |
| 20 | 7 Raise build stages | tick | `!pending_busy && !work_ready` | 7 Raise build stages | Not enough work time yet. The action checks again in 30 minutes. |  | `gm_AddTime` | `0x00574c6a` |
| 21 | -1 / -2 Abort | tick | `!pending_busy && 1` | Action freed | The crane script stops, the scaffolding is hidden (stage set past the last one) and, when the building record still exists, the authoritative side has it destroyed and requests system message 0xc. | `freed = 1` | `gm_ResolveEntityById` `d3_SelectSceneContext` `evt_FindScriptById` `evt_RequestScriptExit` `d3_UpdateBuildStageMeshes` `cm_RequestDestroyBuilding` `cm_RequestSysMessage` `he_FreeAction` | `0x0057540c` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | gm_HandleHausbau(action) | Action update. |
| `clear-script-done` | d3_AnimateBuildStage callback | A lot clearing script finished one object. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pending_busy` | input | bool | 0 |  | pending_command_id (+0x84) is set and cm_GetCommandStatus is still 0. The tick returns at once. |
| `due` | input | bool | 1 |  | gm_CompareGameTime(action +0x52, gm_GameTime) <= 0. |
| `authoritative` | input | bool | 1 |  | Mask 2 of action flags +0x78. Only this side sends requests, messages and the destroy command. |
| `flag4` | input | bool | 0 |  | Mask 4 of action flags +0x78. Blocks the two wait states. Its meaning was not established. |
| `payer_is_city` | input | bool | 0 |  | Action +0xac equals the city entity id: the town itself builds. |
| `payer_found` | input | bool | 1 |  | gm_LookupEntityRecordById(action +0xac) is not null. |
| `cmd_status` | input | int | 1 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus of the command id in +0xcc. |
| `building_ok` | input | bool | 1 |  | The building record exists (command result, or lookup by id +0xb8). |
| `model_ok` | input | bool | 1 |  | he_CreateGebaeudeSceneModel succeeded. |
| `lot_ok` | input | bool | 1 |  | gm_ResolveEntityById finds the building, lc_GetGebaeudeBauplatz finds its lot, and (state 5 only) the nearest building with a dummy_TUER (door) object exists. |
| `lot_objects` | input | int | 2 | 0..32 | Vegetation objects that lc_CollectVegetationObjects finds on the lot and whose field +0x218 is not 1; each gets one clearing script. Objects with +0x218 equal to 1 are not counted. |
| `clearing` | internal | int | 0 | 0..32 | Byte +0xd0, running lot clearing scripts. |
| `work_ready` | input | bool | 1 |  | Work minutes since +0x60 plus carry +0xb4 reach the stage period +0xc0. |
| `stage` | internal | int | 0 | 0..40 | Field +0xc8, finished build stages. |
| `stage_count` | input | int | 4 | 1..32 | Field +0xc4, d3_CountBuildStageMeshes. |
| `stages_gained` | input | int | 1 | 1..8 | Accumulated minutes divided by the period. |
| `freed` | output | bool | 0 |  | he_FreeAction was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleHausbau` | native disassembly | NEAR_MATCHING | GOLDTL `0x005744c0` | [`gm_HandleHausbau.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleHausbau.c) |
| `d3_AnimateBuildStage` | C source | RELOC | GOLDTL `0x00573d90` | [`d3_AnimateBuildStage.c`](../../../../src/Develop/Units/d3/d3_AnimateBuildStage.c) |

## Notes

- Read from GoldTL 0x005744c0 (C status NEAR_MATCHING). The switch is on action_state + 2 with a 10 entry jump table at 0x00575420: cases 0 and 1 (states -2, -1) go to 0x0057536b, cases 2..9 (states 0..7) to 0x0057451b, 0x005745be, 0x00574619, 0x0057465e, 0x005746fe, 0x0057481d, 0x00574ac0, 0x00574c39. Larger states return.
- cm_SendSetHE(mode, action) sends packet 0x1d with the new state. The model applies it at once. In the game the tick returns until that command is processed (pending_busy).
- In state 0 a tick before the due time or on the non authoritative side does nothing.
- The stage period is prototype period * 0x3fc / stage count.
- Compared with the GoldTL listing after masking absolute addresses: GoldDETL 0x0055a440 has the same 1215 instructions plus table padding. Gold 0x0056c0d0 differs only in two scene model details of the completion step and in register choice; every state test, command and jump target matches, so the machine holds for all three editions.
- State 5 counts a plant in +0xd0 even when SpecialEvents\Hausbau.esc fails to load (0x00574a43 runs after the failed load at 0x00574a14). No callback then counts it off, so the action would stay in state 6 for good, pushing its due time on by 20 minutes per tick.
