# Ueberfall (highway ambush) action (kind 0x48)

Generated from [`data/actions/he-run-ueberfall.json`](../../data/actions/he-run-ueberfall.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Up to 8 raiders walk to an ambush point named at +0xac and wait there. Each wait tick rolls for an attack; a hit stages a fight cutscene packet and the action follows the cutscene until it ends. The wait ends 48 hours after the start (deadline at +0xcc). Kind 0x48 is HE_UEBERFALL (ambush) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-ueberfall)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 12 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Ueberfall (highway ambush) action (kind 0x48)](../../svg/actions/he-run-ueberfall.svg)

```mermaid
stateDiagram-v2
    state "0 March out" as s0
    state "1 Lie in wait" as s1
    state "2 Await cutscene packet" as s2
    state "3 Cutscene running" as s3
    state "-1 / -2 Return home" as s4
    state "Freed" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s4: cancel
    s0 --> s4: step [cmd_done && authority && raiders == 0]
    s0 --> s1: step [cmd_done]
    s1 --> s2: step [cmd_done && authority && point_found && !cutsce…]
    s1 --> s5: step [cmd_done && authority && point_found && !cutsce…]
    s1 --> s1: step [cmd_done && before_deadline]
    s1 --> s4: step [cmd_done]
    s2 --> s1: step [cmd_done && packet_done && !packet_result]
    s2 --> s3: step [cmd_done && packet_done && packet_result]
    s3 --> s3: step [cmd_done && cutscene_running]
    s3 --> s4: step [cmd_done]
    s4 --> s5: step [cmd_done]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 March out | `0` | initial | A robber band has been ordered to ambush travellers and is about to leave its hideout. he_StartUeberfall seeded due = start + 1 second and the deadline +0xcc = start + 48 hours. |  |
| 1 Lie in wait | `1` | normal | The band lies in wait at the ambush point and keeps checking for a chance to strike. |  |
| 2 Await cutscene packet | `2` | normal | An attack was triggered and the game is waiting for the fight scene to be set up. |  |
| 3 Cutscene running | `3` | normal | The ambush fight is being played out as a cutscene. |  |
| -1 / -2 Return home | `-1` | normal | The ambush is over or called off and the band heads back home. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1 / -2 Return home | The ambush is called off from outside or ended by one of its own steps. |  |  | `0x0056bee1` |
| 1 | 0 March out | step | `cmd_done && authority && raiders == 0` | -1 / -2 Return home | None of the assigned raiders exists any more, so the ambush is called off. No raider resolves: cm_SendSetHE(-1), +0xe4 = 0. |  | `cm_SendSetHE` | `0x0056b835` |
| 2 | 0 March out | step | `cmd_done` | 1 Lie in wait | The raiders are committed to the ambush and walk out to the ambush point. With authority every raider gets the action slot and walks to the point (tag "Ueberfall"); +0xe4 = average of the raiders' level byte. Due = now + 30 minutes. action_state is incremented directly. |  | `he_AssignActionSlot` `ch_StartMovement` `gm_AddTime` | `0x0056b81d` |
| 3 | 1 Lie in wait | step | `cmd_done && authority && point_found && !cutscene_busy && attack_roll && home_found` | 2 Await cutscene packet | The band strikes: a fight cutscene is requested with the raiders and any suitable transports passing nearby as victims. Builds a kind 3 cutscene packet (sub type 0xa2, mode 2) with the raiders, up to 3 victim transporters and the home Gebaeude, start time now + 15 minutes (native pushes gm_AddTime(time, 0, 0xf, 0) at 0x0056bcc1; see findings). The packet id goes to +0xdc and action_state is set to 2 directly. | `attacks++` | `d3_FindSceneObject` `he_CharacterBehavior` `he_StartHandlungSearch` `he_fn_Handlung` `gm_CalcEntityInventoryStats` `gm_QueryEntities` `gm_EquipDuelist` `cm_EnqueueStagedPacket` | `0x0056bd0f` |
| 4 | 1 Lie in wait | step | `cmd_done && authority && point_found && !cutscene_busy && attack_roll && !home_found` | Freed | The band would strike but its home building is gone, so the ambush is dropped on the spot. The record is freed directly: the raiders are neither sent home nor released from their action slots. |  | `he_FreeAction` | `0x0056bb65` |
| 5 | 1 Lie in wait | step | `cmd_done && before_deadline` | 1 Lie in wait | No attack this time; the band keeps waiting and checks again a little later. Due = now + gm_AddTime(0, gm_RandomMod(5) + 10, 0). |  | `gm_RandomMod` `gm_AddTime` | `0x0056bd67` |
| 6 | 1 Lie in wait | step | `cmd_done` | -1 / -2 Return home | The band waited the whole allotted time without a fight and gives up. Deadline passed: cm_SendSetHE(-1). |  | `cm_SendSetHE` | `0x0056bd91` |
| 7 | 2 Await cutscene packet | step | `cmd_done && packet_done && !packet_result` | 1 Lie in wait | The fight scene could not be created, so the band goes back to waiting. The packet produced no cutscene: cm_SendSetHE(1). |  | `cm_GetCommandResult` `cm_SendSetHE` | `0x0056bdd7` |
| 8 | 2 Await cutscene packet | step | `cmd_done && packet_done && packet_result` | 3 Cutscene running | The fight scene was created and is now running. +0xe0 = cutscene id from the result, due = now + 1 minute. |  | `cm_GetCommandResult` `gm_AddTime` | `0x0056be31` |
| 9 | 3 Cutscene running | step | `cmd_done && cutscene_running` | 3 Cutscene running | The fight is still going on; check again later. Due = now + 5 minutes. |  | `cut_FindCutsceneById` `gm_AddTime` | `0x0056be87` |
| 10 | 3 Cutscene running | step | `cmd_done` | -1 / -2 Return home | The fight is finished, so the ambush ends. Cutscene gone: action_state = -1 written directly, due = now + 1 second. |  | `gm_AddTime` | `0x0056bed3` |
| 11 | -1 / -2 Return home | step | `cmd_done` | Freed | The raiders walk home, are released for other work, and the ambush is removed. With authority every raider walks back to the Gebaeude at +0x10 (when it resolves) and its action slot is cleared. |  | `gm_StartFilteredEntitySearch` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `0x0056bf5f` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 or -2 | Both values share one case. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd_done` | input | bool | 1 |  | pending_command_id (+0x84) is -1 or finished. Otherwise the call returns at once. |
| `authority` | input | bool | 1 |  | flags & 2 at +0x78. |
| `raiders` | input | int | 3 | 0..8 | Actor ids at +0x8c..+0xa8 that resolve to an entity record. |
| `point_found` | input | bool | 1 |  | d3_FindSceneObject(0, 0x100, 0, +0xac) finds the ambush point in scene context 0. |
| `cutscene_busy` | input | bool | 0 |  | cut_FindCutscene(3, -1) != 0. |
| `attack_roll` | input | bool | 0 |  | gm_RandomMod(100) > limit. limit is 0x1e when an action of kind 0x51 exists, else 0x50, and 0 when gm_AllEntitiesControllable is set. |
| `home_found` | input | bool | 1 |  | The Gebaeude at +0x10 resolves. |
| `before_deadline` | input | bool | 1 |  | gm_CompareGameTime(gm_GameTime, +0xcc) < 0. |
| `packet_done` | input | bool | 0 |  | cm_GetCommandStatus(+0xdc) is nonzero. |
| `packet_result` | input | bool | 1 |  | cm_GetCommandResult(+0xdc) is not null. |
| `cutscene_running` | input | bool | 1 |  | cut_FindCutsceneById(+0xe0) != 0. |
| `attacks` | output | int | 0 |  | Cutscene packets staged. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunUeberfall` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0056b700` | [`he_RunUeberfall.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunUeberfall.c) |
| `he_StartUeberfall` | C source | RELOC | GOLDTL `0x0056b680` | [`he_StartUeberfall.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartUeberfall.c) |

## Findings

Native code differs from the recovered C source here.

- he_RunUeberfall.c:350 calls gm_AddTime(packet time, 0xf, 0, 0), 15 hours, but GOLDTL native at 0x0056bca8..0x0056bcd3 pushes (0, 0xf, 0), so the cutscene packet start time is now + 15 minutes.

## Notes

- SIZE_MISMATCH in GOLD 0x005633d0, GOLDTL 0x0056b700 and GOLDDETL 0x00551700. The state dispatch (jump table 0x0056bf74, index action_state + 2), all state writes and all exits were read from GOLDTL native code and agree with the C body.
- The attack roll does not depend on victims being present. Victim selection only fills the packet: when all raiders are within 25000.0 of the point, transport actions (kind 0x0f) of other houses whose cargo value fits a band chosen by +0xe4 * flt_inv_42 (0: 101..499, 1: 201..749, 2: 301..999, 3: 501..1499, 4: 601..1749, 5: above 700), or that are within 1500.0 of the point, are taken, at most 3 and all from the first victim's house. The value bands were compared with the native constants at 0x0056ba20..0x0056ba94.
- A selected transport action gets byte +0xf0 = 1 so that it is not picked again (he_RunUeberfall.c:296). No reset of this flag was found in the files read.
- Without authority, state 1 skips the attack logic and only runs the deadline test.
