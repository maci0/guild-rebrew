# Razzia (raid on a building) action

Generated from [`data/actions/action-razzia.json`](../../data/actions/action-razzia.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 68 (0x44), Razzia: up to eight actors from the building at +0xb0 march to the target building at +0xac, a roll decides whether they get in, a fight cutscene or an uncontested seizure follows, and the actors walk home. Only the instance with flag mask 2 (bit 1) at +0x78 drives the action; most state changes are sent as SetHE commands (cm_SendSetHE), whose execution (cm_ExSetHE) writes action_state on every client. Kind 0x44 is HE_RAZZIA (raid by the guards) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-razzia)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 35 | `((HE_ACTION_RECORD*) e)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Razzia (raid on a building) action](../../svg/actions/action-razzia.svg)

```mermaid
stateDiagram-v2
    state "0 March out" as s0
    state "1 Return home" as s1
    state "2 Marching" as s2
    state "3 Entry roll" as s3
    state "4 Wait for fight packet" as s4
    state "5 Fight cutscene running" as s5
    state "-1 Finish" as s6
    state "-2 Cancelled" as s7
    state "Freed" as s8
    [*] --> s0
    s7 --> s8: tick [!driver]
    s7 --> s7: tick [driver && cmd_pending]
    s7 --> s8: tick [driver && !cmd_pending && home_found]
    s7 --> s6: tick [driver && !cmd_pending && !home_found]
    s0 --> s0: tick [cmd_pending]
    s1 --> s1: tick [cmd_pending]
    s2 --> s2: tick [cmd_pending]
    s3 --> s3: tick [cmd_pending]
    s4 --> s4: tick [cmd_pending]
    s5 --> s5: tick [cmd_pending]
    s6 --> s6: tick [cmd_pending]
    s0 --> s6: tick [!target_ok]
    s0 --> s2: tick [target_ok]
    s1 --> s1: tick [!driver]
    s1 --> s6: tick [driver && !home_found]
    s1 --> s6: tick [driver && home_found]
    s2 --> s2: tick [actor_moving]
    s2 --> s3: tick [!actor_moving]
    s3 --> s3: tick [!driver]
    s3 --> s4: tick [driver && roll_passes && has_attackers && has_d…]
    s3 --> s1: tick [driver && roll_passes && !(has_attackers && has…]
    s3 --> s6: tick [driver && !roll_passes]
    s4 --> s4: tick [!fight_cmd_done]
    s4 --> s5: tick [fight_cmd_done]
    s5 --> s5: tick [cutscene_alive]
    s5 --> s1: tick [!cutscene_alive]
    s6 --> s8: tick [!driver]
    s6 --> s8: tick [driver]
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
| 0 March out | `0` | initial | The Razzia (raid) has been ordered and the men are about to march out. he_StartRazzia sent SetHE(0) with a due time of now + 1 second. |  |
| 1 Return home | `1` | normal | The raid is over and the actors are to walk back to their home building. |  |
| 2 Marching | `2` | normal | Re-sent every 2 minutes while any actor is still walking. |  |
| 3 Entry roll | `3` | normal | The actors stand at the target. A roll against the target's defence decides whether they get in. |  |
| 4 Wait for fight packet | `4` | normal | The fight between raiders and defenders has been requested. The action waits for the command that creates the fight cutscene. |  |
| 5 Fight cutscene running | `5` | normal | The fight cutscene is running. The action polls every 5 minutes until it has ended. |  |
| -1 Finish | `-1` | normal | The raid has ended. The next call sends any remaining actors home and releases the record. |  |
| -2 Cancelled | `-2` | normal | The raid was cancelled from outside because its owner is no longer valid. The driving instance still sends the actors home; other instances just drop the record. |  |
| Freed |  | final | The raid is over on this client. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -2 Cancelled | tick | `!driver` | Freed | A cancelled raid on an instance that does not drive it is simply dropped; the driving instance handles the actors. |  | `he_FreeAction` | `he_RunRazzia.c:68` |
| 1 | -2 Cancelled | tick | `driver && cmd_pending` | -2 Cancelled | The raid was cancelled while a command was still open, so the clean-up has to wait. The code writes action_state = 1 before the pending-command test, so the record actually sits in state 1 with the local n lost; see notes. | `freed_after_cancel = 1` |  | `he_RunRazzia.c:76` |
| 2 | -2 Cancelled | tick | `driver && !cmd_pending && home_found` | Freed | The cancelled raid sends its men home and ends. The state is forced to 1, and the record is freed in the same call. |  | `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `he_RunRazzia.c:165` |
| 3 | -2 Cancelled | tick | `driver && !cmd_pending && !home_found` | -1 Finish | The raid was cancelled but the men have no home building to return to. The state is forced to 1; +0x52 = now + 1 minute, SetHE(-1). |  | `cm_SendSetHE` | `he_RunRazzia.c:421` |
| 4 | 0 March out | tick | `cmd_pending` | 0 March out | A command is still in flight: nothing happens. |  | `cm_GetCommandStatus` | `he_RunRazzia.c:76` |
| 5 | 1 Return home | tick | `cmd_pending` | 1 Return home | A command is still in flight: nothing happens. |  | `cm_GetCommandStatus` | `he_RunRazzia.c:76` |
| 6 | 2 Marching | tick | `cmd_pending` | 2 Marching | A command is still in flight: nothing happens. |  | `cm_GetCommandStatus` | `he_RunRazzia.c:76` |
| 7 | 3 Entry roll | tick | `cmd_pending` | 3 Entry roll | A command is still in flight: nothing happens. |  | `cm_GetCommandStatus` | `he_RunRazzia.c:76` |
| 8 | 4 Wait for fight packet | tick | `cmd_pending` | 4 Wait for fight packet | A command is still in flight: nothing happens. |  | `cm_GetCommandStatus` | `he_RunRazzia.c:76` |
| 9 | 5 Fight cutscene running | tick | `cmd_pending` | 5 Fight cutscene running | A command is still in flight: nothing happens. |  | `cm_GetCommandStatus` | `he_RunRazzia.c:76` |
| 10 | -1 Finish | tick | `cmd_pending` | -1 Finish | A command is still in flight: nothing happens. |  | `cm_GetCommandStatus` | `he_RunRazzia.c:76` |
| 11 | 0 March out | tick | `!target_ok` | -1 Finish | The target building is gone or has no owner, so the men do not march out. +0x52 = now + 1 minute, SetHE(-1). |  | `gm_StartFilteredEntitySearch` `gm_AddTime` `cm_SendSetHE` | `he_RunRazzia.c:92` |
| 12 | 0 March out | tick | `target_ok` | 2 Marching | Each live actor is bound to the action slot, has its actions cancelled and starts walking to the target building. Dead ids are set to -1. +0x52 = now + 2 minutes, SetHE(2). |  | `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `he_RunRazzia.c:120` |
| 13 | 1 Return home | tick | `!driver` | 1 Return home | Only the driving instance sends the actors home; other instances wait for its SetHE command. |  |  | `he_RunRazzia.c:125` |
| 14 | 1 Return home | tick | `driver && !home_found` | -1 Finish | The men's home building is gone, so the raid ends without a return march. +0x52 = now + 1 minute, SetHE(-1). |  | `cm_SendSetHE` | `he_RunRazzia.c:135` |
| 15 | 1 Return home | tick | `driver && home_found` | -1 Finish | Actors with health above 0 walk back to the home building (to its object 0x146); the others are dropped from the list. +0x52 = now + 2 minutes, SetHE(-1). |  | `gm_QueryEntities` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `cm_SendSetHE` | `he_RunRazzia.c:168` |
| 16 | 2 Marching | tick | `actor_moving` | 2 Marching | Some of the men are still marching to the target. +0x52 = now + 2 minutes, SetHE(2). |  | `gm_AddTime` `cm_SendSetHE` | `he_RunRazzia.c:205` |
| 17 | 2 Marching | tick | `!actor_moving` | 3 Entry roll | Everyone arrived: +0x52 = now + 2 minutes, SetHE(3). |  | `gm_AddTime` `cm_SendSetHE` | `he_RunRazzia.c:202` |
| 18 | 3 Entry roll | tick | `!driver` | 3 Entry roll | Only the driving instance rolls for the raid; other instances wait for its result. |  |  | `he_RunRazzia.c:210` |
| 19 | 3 Entry roll | tick | `driver && roll_passes && has_attackers && has_defenders` | 4 Wait for fight packet | The men get in and meet defenders, so a fight is arranged. A staged packet (type 3, code 0xa2) with up to 6 attackers and up to 6 defenders is due in 30 minutes. Its command id goes to +0xb4, +0x52 = now + 1 second and action_state = 4 is written directly. | `result = 1` | `cm_EnqueueStagedPacket` `gm_AddTime` | `he_RunRazzia.c:288` |
| 20 | 3 Entry roll | tick | `driver && roll_passes && !(has_attackers && has_defenders)` | 1 Return home | Nobody to fight: gm_TransferAndSellAssets moves the target's goods, text 0x1c54 goes to the target's owner and 0x1c55 to the raiding house (player types 6 and 7 only). Direct write of state 1, +0x52 = now + 1 second. | `result = 2` | `gm_TransferAndSellAssets` `he_MessageBoxQuickjump` `he_PostEntityMessage` | `he_RunRazzia.c:328` |
| 21 | 3 Entry roll | tick | `driver && !roll_passes` | -1 Finish | Raid fails: text 0x114b to the raiding house, 0x1c56 to the target's owner. Direct write of state -1. | `result = 3` | `cut_GetBuildingCombatType` `he_PostEntityMessage` `he_MessageBoxQuickjump` | `he_RunRazzia.c:357` |
| 22 | 4 Wait for fight packet | tick | `!fight_cmd_done` | 4 Wait for fight packet | The fight has not been created yet; the action keeps waiting. |  |  | `he_RunRazzia.c:367` |
| 23 | 4 Wait for fight packet | tick | `fight_cmd_done` | 5 Fight cutscene running | The fight at the target building has been created and is now watched until it ends. The command result (cutscene id) goes to +0xb8, +0x52 = now + 1 minute. |  | `cm_GetCommandStatus` `cm_GetCommandResult` `gm_AddTime` | `he_RunRazzia.c:365` |
| 24 | 5 Fight cutscene running | tick | `cutscene_alive` | 5 Fight cutscene running | Raiders and defenders are still fighting. The next check is 5 minutes from now (+0x52). |  | `cut_FindCutsceneById` `gm_AddTime` | `he_RunRazzia.c:372` |
| 25 | 5 Fight cutscene running | tick | `!cutscene_alive` | 1 Return home | Fight over: +0x52 = now + 1 second, direct write of state 1. |  |  | `he_RunRazzia.c:376` |
| 26 | -1 Finish | tick | `!driver` | Freed | The raid has ended on an instance that does not drive it, so the record is released without moving anyone. |  | `he_FreeAction` | `he_RunRazzia.c:416` |
| 27 | -1 Finish | tick | `driver` | Freed | Every listed actor that still exists is sent to the home building and unbound from the action slot, then the record is freed. |  | `gm_SetupEntityQuery` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `he_RunRazzia.c:416` |
| 28 | 0 March out | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 29 | 1 Return home | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 30 | 2 Marching | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 31 | 3 Entry roll | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 32 | 4 Wait for fight packet | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 33 | 5 Fight cutscene running | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |
| 34 | -1 Finish | cancel |  | -2 Cancelled | The owning house was removed or replaced while the action ran, so the scheduler marks the record cancelled before its handler is called. |  |  | `he_CancelInvalidBuildingAction.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunRazzia(e) | One call from the action dispatcher. |
| `cancel` | action_state = -2 (owner invalid) | he_CancelInvalidBuildingAction writes -2 when the action's house entity no longer matches its owner id or has type 0xf. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `driver` | input | bool | 1 |  | Mask 2 (bit 1) of the flags byte at +0x78: this instance drives the action. |
| `cmd_pending` | input | bool | 0 |  | pending_command_id (+0x84) is not -1 and cm_GetCommandStatus says the command has not run yet. Checked before the switch on every call. |
| `target_ok` | input | bool | 1 |  | State 0: the target building +0xac exists and its slot_index is not 0xffff. |
| `home_found` | input | bool | 1 |  | State 1: the home building +0xb0 exists. |
| `actor_moving` | input | bool | 0 |  | State 2: at least one listed actor (+0x8c, 8 ids) still has a nonzero +0x128 in its character instance. |
| `roll_passes` | input | bool | 1 |  | State 3: f * 100 + gm_RandomMod(0x4b) > limit * 125, where f comes from the home building's object 0xca that names the target (default 1.0, 5.0 when gm_AllEntitiesControllable is set) and limit = 1.0 + 0.01 * gm_GetBuildingTechEffect(target, 5, 1). |
| `has_attackers` | input | bool | 1 |  | State 3: at least one actor id in +0x8c is not -1. |
| `has_defenders` | input | bool | 1 |  | State 3: at least one entity record has a nonzero byte +0x08 (health) and its building pointer +0x16c is the target building (at most 6 are taken). |
| `fight_cmd_done` | input | bool | 0 |  | State 4: cm_GetCommandStatus(+0xb4) is nonzero, the staged fight packet was executed. |
| `cutscene_alive` | input | bool | 0 |  | State 5: cut_FindCutsceneById(+0xb8) still finds the fight cutscene. |
| `result` | output | int | 0 | 0 = none, 1 = fight staged, 2 = assets seized without a fight, 3 = raid repelled | Outcome of the raid. |
| `freed_after_cancel` | internal | bool | 0 |  | Local n: set when the call started in state -2 on the driver; state 1 then frees the record instead of sending SetHE(-1). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunRazzia` | C source | RELOC | GOLDTL `0x0054e390` | [`he_RunRazzia.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunRazzia.c) |
| `he_StartRazzia` | C source | RELOC | GOLDTL `0x0054e2d0` | [`he_StartRazzia.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartRazzia.c) |
| `cm_SendSetHE` | C source | RELOC | GOLDTL `0x004c5620` | [`cm_SendSetHE.c`](../../../../src/Develop/DieGildeAddOn/command/cm_SendSetHE.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Razzia: create decision (kind 0x44)](he-start-razzia.md): Create handler of the Razzia (raid) action. A record with flags & 2 requests state 0 one second ahead; a missing target building also sends a cancel first. Kind 0x44 is HE_RAZZIA (raid by the guards) in he_ActionNames. Create step of the parent machine action-razzia.

## Notes

- cm_SendSetHE(n, e) queues packet 0x1d; cm_ExSetHE (command.c:5557, GOLDTL 0x004c9340) later writes action_state = n and copies the times and the 0xa0 payload bytes. Transitions that send SetHE are drawn as immediate; in the game the new state appears when the command runs, and the pending-command test blocks calls until then.
- Cases 0 and 2 test `!e[0x78] & 2`, which is always 0, so non-driver instances also run those cases. Cases 1, 3 and -1 test `!(e[0x78] & 2)` correctly. This matches the native code (status RELOC).
- On a cancelled driver record the code overwrites -2 with 1 before the pending-command test. If a command is pending, that call returns with state 1 stored and the local n lost, so the later state 1 call sends SetHE(-1) instead of freeing directly. The sm2 self loop approximates this.
- States 4 and 5 are not guarded by the driver flag.
- he_RunDueActions (he_RunDueActions.c:23) calls a handler only when gm_GameTime is past the due time at +0x52; the +0x52 writes listed in the transitions are the delays until the next tick. That gate is not modelled here.
- he_StartRazzia (creation handler): on the driver, when the target building is missing it sends SetHE(-1) and then still sends SetHE(0); pending_command_id keeps only the second command id.
- In state 3 the target building pointer is used without a null check.
- GOLD 0x00546410 and GOLDDETL 0x00534830 have the same size (2676) and status RELOC. The C reads gm_AllEntitiesControllable in all editions.
