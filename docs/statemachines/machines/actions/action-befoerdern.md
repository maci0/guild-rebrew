# Befoerdern (promote worker) action (kind 0x32)

Generated from [`data/actions/action-befoerdern.json`](../../data/actions/action-befoerdern.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs Befoerdern (promote an employee), kind 0x32. It applies the role change, waits for that command, stops the character's running script, then destroys and respawns the character model at the same place with the promotion effect and clears the entity's busy bit 0x1000000 at +0x1cc. Kind 0x32 is HE_BEFOERDERN (promote) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-befoerdern)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 8 | 28 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Befoerdern (promote worker) action (kind 0x32)](../../svg/actions/action-befoerdern.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Apply role change" as s1
    state "1 Wait for role command" as s2
    state "2 Stop character script" as s3
    state "3 Respawn character" as s4
    state "-1 Cancelled" as s5
    state "-2 Owner invalid" as s6
    state "Record freed" as s7
    state "any state" as any_state
    [*] --> s0
    s0 --> s7: create [duplicate]
    s0 --> s7: create [!target_found]
    s0 --> s1: create
    any_state --> s6: cancel
    any_state --> s5: abort
    any_state --> s7: tick [cmd_done && !target_found]
    s5 --> s5: tick [!cmd_done]
    s6 --> s6: tick [!cmd_done]
    s5 --> s5: tick [other_scene]
    s6 --> s6: tick [other_scene]
    s5 --> s7: tick
    s6 --> s7: tick
    s1 --> s1: tick [!cmd_done]
    s1 --> s1: tick [other_scene]
    s1 --> s2: tick
    s2 --> s2: tick [!cmd_done]
    s2 --> s2: tick [other_scene]
    s2 --> s2: tick [replica]
    s2 --> s2: tick [!role_cmd_done]
    s2 --> s3: tick
    s3 --> s3: tick [!cmd_done]
    s3 --> s3: tick [other_scene]
    s3 --> s7: tick [!has_character]
    s3 --> s4: tick
    s4 --> s4: tick [!cmd_done]
    s4 --> s4: tick [other_scene]
    s4 --> s4: tick [!script_done]
    s4 --> s7: tick
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Apply role change | `0` | normal | The promotion was ordered. The employee's new role has not been applied yet. |  |
| 1 Wait for role command | `1` | normal | The role change was sent. The action waits until the game has confirmed it. |  |
| 2 Stop character script | `2` | normal | The role is changed. The employee's visible character must now stop what it is doing. |  |
| 3 Respawn character | `3` | normal | The character's script is ending. When it is gone the model is swapped for the one of the new rank. |  |
| -1 Cancelled | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `duplicate` | Record freed | This employee is already being promoted, so the second order is dropped. |  | `he_StartHandlungSearch` `he_FreeAction` | `he_StartBefoerdern:8` |
| 1 | Record allocated | create | `!target_found` | Record freed | The employee does not exist, so the order is dropped. |  | `he_FreeAction` | `he_StartBefoerdern:17` |
| 2 | Record allocated | create |  | 0 Apply role change | The promotion starts and the employee is marked as busy. +0xb0 = -1, due time = now + 1 second. With flags & 2 it sets bit 0x1000000 at entity+0x1cc. | `busy_bit = host` | `gm_AddTime` `cm_RequestChangeBits` | `he_StartBefoerdern:21` |
| 3 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x32 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 4 | any state | abort |  | -1 Cancelled | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 5 | any state | tick | `cmd_done && !target_found` | Record freed | Target entity gone: free without clearing the bit. |  | `he_FreeAction` | `he_RunBefoerdern:128` |
| 6 | -1 Cancelled | tick | `!cmd_done` | -1 Cancelled | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBefoerdern:21` |
| 7 | -2 Owner invalid | tick | `!cmd_done` | -2 Owner invalid | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBefoerdern:21` |
| 8 | -1 Cancelled | tick | `other_scene` | -1 Cancelled | The employee's character belongs to another scene than the one of this action. The handler does nothing until that changes. |  |  | `he_RunBefoerdern:29` |
| 9 | -2 Owner invalid | tick | `other_scene` | -2 Owner invalid | The employee's character belongs to another scene than the one of this action. The handler does nothing until that changes. |  |  | `he_RunBefoerdern:29` |
| 10 | -1 Cancelled | tick |  | Record freed | The cancelled action is removed and its record slot released. | `busy_bit = host ? 0 : busy_bit` | `cm_RequestChangeBits` `he_FreeAction` | `he_RunBefoerdern:121` |
| 11 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. | `busy_bit = host ? 0 : busy_bit` | `cm_RequestChangeBits` `he_FreeAction` | `he_RunBefoerdern:121` |
| 12 | 0 Apply role change | tick | `!cmd_done` | 0 Apply role change | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBefoerdern:21` |
| 13 | 0 Apply role change | tick | `other_scene` | 0 Apply role change | The employee's character is in another scene. The promotion waits. |  |  | `he_RunBefoerdern:29` |
| 14 | 0 Apply role change | tick |  | 1 Wait for role command | With flags & 2: +0xb0 = gm_ApplyPromotionRoleChange(entity). action_state++ written directly. |  | `gm_ApplyPromotionRoleChange` | `he_RunBefoerdern:38` |
| 15 | 1 Wait for role command | tick | `!cmd_done` | 1 Wait for role command | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBefoerdern:21` |
| 16 | 1 Wait for role command | tick | `other_scene` | 1 Wait for role command | The employee's character is in another scene. The promotion waits. |  |  | `he_RunBefoerdern:29` |
| 17 | 1 Wait for role command | tick | `replica` | 1 Wait for role command | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunBefoerdern:42` |
| 18 | 1 Wait for role command | tick | `!role_cmd_done` | 1 Wait for role command | The role change command is still on its way through the network. The promotion waits for it. |  |  | `he_RunBefoerdern:46` |
| 19 | 1 Wait for role command | tick |  | 2 Stop character script | The employee holds the new role; now the visible character has to change too. +0xb0 = -1, pending_command_id = cm_SendSetHE(2). |  | `cm_SendSetHE` | `he_RunBefoerdern:49` |
| 20 | 2 Stop character script | tick | `!cmd_done` | 2 Stop character script | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBefoerdern:21` |
| 21 | 2 Stop character script | tick | `other_scene` | 2 Stop character script | The employee's character is in another scene. The promotion waits. |  |  | `he_RunBefoerdern:29` |
| 22 | 2 Stop character script | tick | `!has_character` | Record freed | No character model to replace. | `busy_bit = host ? 0 : busy_bit` | `cm_RequestChangeBits` `he_FreeAction` | `he_RunBefoerdern:56` |
| 23 | 2 Stop character script | tick |  | 3 Respawn character | Requests exit of the character's script (character+0x28) when one is attached. action_state++ written directly. |  | `evt_FindScriptById` `evt_RequestScriptExit` | `he_RunBefoerdern:62` |
| 24 | 3 Respawn character | tick | `!cmd_done` | 3 Respawn character | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBefoerdern:21` |
| 25 | 3 Respawn character | tick | `other_scene` | 3 Respawn character | The employee's character is in another scene. The promotion waits. |  |  | `he_RunBefoerdern:29` |
| 26 | 3 Respawn character | tick | `!script_done` | 3 Respawn character | Script still attached: return. |  |  | `he_RunBefoerdern:67` |
| 27 | 3 Respawn character | tick |  | Record freed | Saves position, rotation, link ids and attachment name, destroys the character, spawns the new one, restores the links and starts the befoerdern effect script. | `respawned = 1`<br>`busy_bit = host ? 0 : busy_bit` | `d3_GetContextIndex` `d3_SelectSceneContext` `ch_DestroyCharacter` `ch_SpawnEntityCharacter` `ch_SetBodyAttachment` `evt_LoadGfxScript` `evt_CallScriptFunction` `cm_RequestChangeBits` `he_FreeAction` | `he_RunBefoerdern:117` |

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
| `duplicate` | input | bool | 0 |  | Another kind 0x32 record targets the same entity (+0xac). |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the entity. |
| `other_scene` | input | bool | 0 |  | The entity has a character instance whose +0x2c differs from the table 67 entry of +0x10. The handler returns without work. |
| `role_cmd_done` | input | bool | 1 |  | +0xb0 is -1 or cm_GetCommandStatus(+0xb0) != 0. |
| `has_character` | input | bool | 1 |  | entity->character_instance != 0. |
| `script_done` | input | bool | 0 |  | character+0x28 == -1: no script is attached to the character. |
| `busy_bit` | output | bool | 0 |  | Bit 0x1000000 at entity+0x1cc as requested by this action. |
| `respawned` | output | bool | 0 |  | The character was destroyed and spawned again with Effekte befoerdern. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunBefoerdern` | C source | RELOC | GOLDTL `0x00566360` | [`he_RunBefoerdern.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunBefoerdern.c) |
| `he_StartBefoerdern` | C source | RELOC | GOLDTL `0x005662a0` | [`he_StartBefoerdern.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartBefoerdern.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- State 3 reads character_instance+0x28 before the null check at he_RunBefoerdern:69. A missing character in state 3 is not handled separately by the code.
- States 0 to 1 and 2 to 3 are local writes; only state 2 is sent with cm_SendSetHE.
- Any other state value returns without freeing (default case, he_RunBefoerdern:125).
