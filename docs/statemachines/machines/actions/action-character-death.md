# Character death (kind 0x72)

Generated from [`data/actions/action-character-death.json`](../../data/actions/action-character-death.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs the death of an entity (+0xac), kind 0x72, created by he_AllocKillPlayer. The character stops its script and collapses, a player entity gets a staged death cutscene, then the buildings pass to the heir chosen by gm_SelectEntityHeir or to the city and cm_RequestKillSpieler removes the entity. Kind 0x72 is HE_KILL_PLAYER (kill a player character) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-character-death)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 12 | 34 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Character death (kind 0x72)](../../svg/actions/action-character-death.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Stop character" as s1
    state "1 Wait for script exit" as s2
    state "2 Collapse animation" as s3
    state "3 Choose cutscene or direct" as s4
    state "4 Inheritance" as s5
    state "5 No heir" as s6
    state "6 Wait for cutscene command" as s7
    state "7 Cutscene running" as s8
    state "-1 Cancelled" as s9
    state "-2 Owner invalid" as s10
    state "Record freed" as s11
    state "any state" as any_state
    [*] --> s0
    s0 --> s11: create [!target_found]
    s0 --> s11: create [duplicate]
    s0 --> s1: create
    any_state --> s10: cancel
    any_state --> s9: abort
    s9 --> s11: tick
    any_state --> s11: tick [!target_found]
    s1 --> s1: tick [in_cutscene]
    s2 --> s2: tick [in_cutscene]
    s3 --> s3: tick [in_cutscene]
    s4 --> s4: tick [in_cutscene]
    s5 --> s5: tick [in_cutscene]
    s6 --> s6: tick [in_cutscene]
    s8 --> s8: tick [in_cutscene]
    s10 --> s10: tick [in_cutscene]
    s10 --> s11: tick
    s1 --> s11: tick [!has_character && !host]
    s1 --> s4: tick [!has_character]
    s1 --> s2: tick
    s2 --> s2: tick [has_character && script_running]
    s2 --> s3: tick
    s3 --> s11: tick [replica]
    s3 --> s4: tick
    s4 --> s7: tick [is_player]
    s4 --> s5: tick
    s5 --> s6: tick [!heir_found]
    s5 --> s11: tick
    s6 --> s11: tick
    s7 --> s7: tick [cmd_status == 0]
    s7 --> s5: tick [cmd_status == 2]
    s7 --> s8: tick
    s8 --> s11: tick [alive]
    s8 --> s5: tick [!cutscene_running]
    s8 --> s8: tick
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Stop character | `0` | normal | The entity has just died. Its character must stop what it is doing first. |  |
| 1 Wait for script exit | `1` | normal | The character's running script was told to stop. The action waits until it is gone. |  |
| 2 Collapse animation | `2` | normal | The character is free. It is about to sink to the ground. |  |
| 3 Choose cutscene or direct | `3` | normal | The body lies on the ground. A player's death gets a cutscene, everyone else is settled directly. |  |
| 4 Inheritance | `4` | normal | The estate is settled: the buildings go to an heir if one exists. |  |
| 5 No heir | `5` | normal | Nobody can inherit. The buildings fall to the city. |  |
| 6 Wait for cutscene command | `6` | normal | A death cutscene for a player was requested. The action waits for the request to be answered. |  |
| 7 Cutscene running | `7` | normal | The death cutscene is playing. The action waits for it to end. |  |
| -1 Cancelled | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!target_found` | Record freed | The entity that should die does not exist. The request is logged and dropped. |  | `ReportMessage` `he_FreeAction` | `he_AllocKillPlayer:7` |
| 1 | Record allocated | create | `duplicate` | Record freed | Another kind 0x72 record already targets this entity. |  | `he_StartHandlungSearch` `he_FreeAction` | `he_AllocKillPlayer:12` |
| 2 | Record allocated | create |  | 0 Stop character | A character is about to die and the steps from collapse to inheritance are prepared. +0xb4 = -1, +0xb0 = -1, pending_command_id = -1, due time = start time (+0x44). |  |  | `he_AllocKillPlayer:19` |
| 3 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x72 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 4 | any state | abort |  | -1 Cancelled | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 5 | -1 Cancelled | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunCharacterDeath:14` |
| 6 | any state | tick | `!target_found` | Record freed | The dying entity has already disappeared, so there is nothing left to do. |  | `he_FreeAction` | `he_RunCharacterDeath:18` |
| 7 | 0 Stop character | tick | `in_cutscene` | 0 Stop character | The dying character still appears in a cutscene, so the death waits before the character is stopped. entity+0x20c != -1: due time = now + 5 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:22` |
| 8 | 1 Wait for script exit | tick | `in_cutscene` | 1 Wait for script exit | The dying character still appears in a cutscene, so the wait for its script goes on. entity+0x20c != -1: due time = now + 5 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:22` |
| 9 | 2 Collapse animation | tick | `in_cutscene` | 2 Collapse animation | The dying character still appears in a cutscene and cannot collapse yet. entity+0x20c != -1: due time = now + 5 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:22` |
| 10 | 3 Choose cutscene or direct | tick | `in_cutscene` | 3 Choose cutscene or direct | The dead character still appears in another cutscene, so its own death scene has to wait. entity+0x20c != -1: due time = now + 5 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:22` |
| 11 | 4 Inheritance | tick | `in_cutscene` | 4 Inheritance | The dead character still appears in a cutscene, so the heirs have to wait. entity+0x20c != -1: due time = now + 5 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:22` |
| 12 | 5 No heir | tick | `in_cutscene` | 5 No heir | The dead character still appears in a cutscene, so the city does not get the buildings yet. entity+0x20c != -1: due time = now + 5 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:22` |
| 13 | 7 Cutscene running | tick | `in_cutscene` | 7 Cutscene running | The character is still shown in the cutscene, so nobody is declared dead yet. entity+0x20c != -1: due time = now + 5 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:22` |
| 14 | -2 Owner invalid | tick | `in_cutscene` | -2 Owner invalid | The death was called off, but the character still appears in a cutscene, so the cleanup waits. entity+0x20c != -1: due time = now + 5 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:22` |
| 15 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunCharacterDeath:28` |
| 16 | 0 Stop character | tick | `!has_character && !host` | Record freed | No visible character on a peer that does not own the action: nothing to animate here, the copy is dropped. |  | `he_FreeAction` | `he_RunCharacterDeath:33` |
| 17 | 0 Stop character | tick | `!has_character` | 3 Choose cutscene or direct | No character model: skip the animation. |  |  | `he_RunCharacterDeath:35` |
| 18 | 0 Stop character | tick |  | 1 Wait for script exit | The dying character drops all work and the employer learns of the loss. Stops the character's script, clears the entity's assigned action, and with flags & 2 sends text 0x42f4 to the owner of the workplace (entity+0x16c) when that owner has entity state 6 or 7. Then entity+0x16c = 0. |  | `evt_FindScriptById` `evt_RequestScriptExit` `he_AssignActionSlot` `he_MessageBoxQuickjump` | `he_RunCharacterDeath:72` |
| 19 | 1 Wait for script exit | tick | `has_character && script_running` | 1 Wait for script exit | The character's script is still winding down. |  |  | `he_RunCharacterDeath:77` |
| 20 | 1 Wait for script exit | tick |  | 2 Collapse animation | The character is idle now and can play the collapse animation. |  |  | `he_RunCharacterDeath:79` |
| 21 | 2 Collapse animation | tick | `replica` | Record freed | A replica plays the collapse animation and frees its copy. |  | `ch_CancelActionQueue` `ch_CreateAction` `he_FreeAction` | `he_RunCharacterDeath:94` |
| 22 | 2 Collapse animation | tick |  | 3 Choose cutscene or direct | Queues character action 0x36 with the animation bewegung zu boden sinken. Due time = now + 30 minutes. |  | `ch_CancelActionQueue` `ch_CreateAction` `gm_AddTime` | `he_RunCharacterDeath:92` |
| 23 | 3 Choose cutscene or direct | tick | `is_player` | 6 Wait for cutscene command | A player's character has died, so a death cutscene is ordered for 30 minutes later. Stages a packet (byte 8 = 8, byte 0x26 = 0xa0) for the dying entity and stores the command id in +0xb4. Due time += 1 minute. |  | `cm_EnqueueStagedPacket` `gm_AddTime` | `he_RunCharacterDeath:118` |
| 24 | 3 Choose cutscene or direct | tick |  | 4 Inheritance | The dead character is not a player, so there is no death cutscene and the estate is settled at once. Due time += 2 minutes. |  | `gm_AddTime` | `he_RunCharacterDeath:101` |
| 25 | 4 Inheritance | tick | `!heir_found` | 5 No heir | No heir was found. The estate goes to the city on the next dispatch. |  |  | `he_RunCharacterDeath:123` |
| 26 | 4 Inheritance | tick |  | Record freed | Buildings go to the heir. For entity type 5, 6 or 7 the byte at +0xd is copied to the heir when the heir's is lower. | `killed = 1`<br>`heir = 1` | `gm_SelectEntityHeir` `gm_TransferEntityBuildings` `cm_RequestChangeAttribute` `cm_RequestKillSpieler` `gm_CanDeleteEntity` `he_FreeAction` | `he_RunCharacterDeath:134` |
| 27 | 5 No heir | tick |  | Record freed | No heir: buildings go to gm_CityEntity. | `killed = 1`<br>`heir = 2` | `gm_TransferEntityBuildings` `cm_RequestKillSpieler` `gm_CanDeleteEntity` `he_FreeAction` | `he_RunCharacterDeath:139` |
| 28 | 6 Wait for cutscene command | tick | `cmd_status == 0` | 6 Wait for cutscene command | The cutscene request has not been answered yet. |  |  | `he_RunCharacterDeath:144` |
| 29 | 6 Wait for cutscene command | tick | `cmd_status == 2` | 4 Inheritance | Command failed: due time = now. |  |  | `he_RunCharacterDeath:148` |
| 30 | 6 Wait for cutscene command | tick |  | 7 Cutscene running | The death cutscene has been created and the estate waits until it has been shown. +0xb0 = cutscene id from the command result. Due time = now + 2 hours. |  | `cm_GetCommandResult` `gm_AddTime` | `he_RunCharacterDeath:154` |
| 31 | 7 Cutscene running | tick | `alive` | Record freed | entity+8 (health) > 0: the record is dropped without a kill. |  | `he_FreeAction` | `he_RunCharacterDeath:159` |
| 32 | 7 Cutscene running | tick | `!cutscene_running` | 4 Inheritance | The death cutscene is over and the estate can be settled. +0xb4 = -1, +0xb0 = -1, due time = now. |  |  | `he_RunCharacterDeath:165` |
| 33 | 7 Cutscene running | tick |  | 7 Cutscene running | Cutscene still exists: due time = now + 2 hours. |  | `gm_AddTime` | `he_RunCharacterDeath:169` |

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
| `host` | input | bool | 1 |  | flags & 2 (action+0x78) is set on this peer. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the entity. |
| `duplicate` | input | bool | 0 |  | Create handler: another kind 0x72 record has the same +0xac. |
| `in_cutscene` | input | bool | 0 |  | entity+0x20c != -1. Blocks every state except 6. |
| `has_character` | input | bool | 1 |  | entity+0x184 (character instance) != 0. |
| `script_running` | input | bool | 0 |  | character+0x28 != -1. |
| `is_player` | input | bool | 0 |  | Entity type byte (+2) is 6 or 7. |
| `heir_found` | input | bool | 1 |  | gm_SelectEntityHeir returned an entity. |
| `cmd_status` | input | int | 0 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus(+0xb4). |
| `alive` | input | bool | 0 |  | entity+8 > 0 in state 7. |
| `cutscene_running` | input | bool | 0 |  | cut_FindCutsceneById(+0xb0) != 0. |
| `killed` | output | bool | 0 |  | cm_RequestKillSpieler was sent. |
| `heir` | output | int | 0 | 0 = nobody, 1 = selected heir, 2 = city | Who received the buildings. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunCharacterDeath` | C source | RELOC | GOLDTL `0x0056e3c0` | [`he_RunCharacterDeath.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunCharacterDeath.c) |
| `he_AllocKillPlayer` | C source | RELOC | GOLDTL `0x0056e320` | [`he_AllocKillPlayer.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocKillPlayer.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- State changes are direct writes; the handler never calls cm_SendSetHE.
- State -2 is freed only after the entity lookup and the +0x20c check (he_RunCharacterDeath:20-27), so a busy entity delays it.
- Entity field +0x20c (labelled in_cutscene here) is the id of the cutscene the person is in, -1 for none: command 0x59 joins and 0x58 ends it (see cm-cutscene-entity-lock). The meaning of the staged packet bytes 8 and 0xa0 is inferred from use, not from a header.
- Kind 0x71 (he_AllocDiePlayer, he_RunDeathAnimation) is a separate action handled by another fork.
