# Player character death animation, action 0x71

Generated from [`data/actions/action-death-animation.json`](../../data/actions/action-death-animation.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Plays the death of a player character (he_AllocDiePlayer / he_RunDeathAnimation). The steps stop the character's script, wait until it has exited, clear the character's action and home, queue the animation bewegung/zu_boden_sinken (sink to the ground), wait one hour and then request the kill of the player. Kind 0x71 is HE_DIE_PLAYER (the player character dies) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-death-animation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 16 | `((HE_ACTION_RECORD*) u)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Player character death animation, action 0x71](../../svg/actions/action-death-animation.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Stop script" as s1
    state "1 Wait for script exit" as s2
    state "2 Start collapse animation" as s3
    state "3 Kill player" as s4
    state "-2 Cancelled" as s5
    state "Record freed" as s6
    [*] --> s0
    s0 --> s6: create [!entity_found]
    s0 --> s1: create
    s1 --> s5: cancel
    s2 --> s5: cancel
    s3 --> s5: cancel
    s4 --> s5: cancel
    s5 --> s6: tick
    s1 --> s6: tick [!entity_found]
    s1 --> s2: tick
    s2 --> s6: tick [!entity_found]
    s2 --> s2: tick [script_running]
    s2 --> s3: tick
    s3 --> s6: tick [!entity_found]
    s3 --> s4: tick
    s4 --> s6: tick [entity_found && host]
    s4 --> s6: tick
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled, but the create handler of this action has not run yet. |  |
| 0 Stop script | `0` | normal | The dying player character is taken out of whatever it was doing: its running script is told to stop. |  |
| 1 Wait for script exit | `1` | normal | Waiting until the character's script has really ended, so the death animation does not fight with it. |  |
| 2 Start collapse animation | `2` | normal | The character is detached from its work and home and starts to sink to the ground. |  |
| 3 Kill player | `3` | normal | The collapse animation has had time to play. The player is now removed from the game. |  |
| -2 Cancelled | `-2` | normal | -1 is handled by the same case. |  |
| Record freed |  | final | The action is over. Its record slot is empty and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!entity_found` | Record freed | Logs "he_AllocDiePlayer: player not found!". |  | `ReportMessage` `he_FreeAction` | `he_AllocDiePlayer:8` |
| 1 | Record allocated | create |  | 0 Stop script | The player character is dead from this moment and the death scene can start. Clears the health byte +8 of the entity record and sets the due time to now. |  |  | `he_AllocDiePlayer:12` |
| 2 | 0 Stop script | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x71 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | 1 Wait for script exit | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x71 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 4 | 2 Start collapse animation | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x71 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 5 | 3 Kill player | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x71 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 6 | -2 Cancelled | tick |  | Record freed | Cleanup of a cancelled action: the record is released without further effect. |  | `he_FreeAction` | `he_RunDeathAnimation:51` |
| 7 | 0 Stop script | tick | `!entity_found` | Record freed | The character vanished before the animation could start, so the action is dropped. |  | `he_FreeAction` | `he_RunDeathAnimation:9` |
| 8 | 0 Stop script | tick |  | 1 Wait for script exit | Requests exit of the running script if there is one, then he_AssignActionSlot(0, 0, index, 0) clears the assigned action. |  | `evt_FindScriptById` `evt_RequestScriptExit` `he_AssignActionSlot` | `he_RunDeathAnimation:15` |
| 9 | 1 Wait for script exit | tick | `!entity_found` | Record freed | The character vanished while waiting, so the action is dropped. |  | `he_FreeAction` | `he_RunDeathAnimation:20` |
| 10 | 1 Wait for script exit | tick | `script_running` | 1 Wait for script exit | The dying character is still finishing what it was doing. The script is active, so the animation waits. |  |  | `he_RunDeathAnimation:22` |
| 11 | 1 Wait for script exit | tick |  | 2 Start collapse animation | The script has ended; the collapse can begin. |  |  | `he_RunDeathAnimation:23` |
| 12 | 2 Start collapse animation | tick | `!entity_found` | Record freed | The character vanished before the collapse, so the action is dropped. |  | `he_FreeAction` | `he_RunDeathAnimation:29` |
| 13 | 2 Start collapse animation | tick |  | 3 Kill player | The dead character loses its home and sinks to the ground. Clears byte +8 and the home pointer +0x16c. With a character object: cancels its action queue and queues character action 0x36 with animation bewegung/zu_boden_sinken. due = now + 1 hour. |  | `he_AssignActionSlot` `ch_CancelActionQueue` `ch_CreateAction` `gm_AddTime` | `he_RunDeathAnimation:41` |
| 14 | 3 Kill player | tick | `entity_found && host` | Record freed | The host tells all peers to kill the player character, then the action ends. | `kill_requested = 1` | `cm_RequestKillSpieler` `he_FreeAction` | `he_RunDeathAnimation:46` |
| 15 | 3 Kill player | tick |  | Record freed | On a peer that is not the host (or if the character is gone) the action just ends; the kill request comes from the host. |  | `he_FreeAction` | `he_RunDeathAnimation:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_AllocDiePlayer() | Create handler. |
| `tick` | he_RunDeathAnimation() | One dispatch from he_RunDueActions. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner slot is no longer valid. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the dying character. |
| `script_running` | input | bool | 1 |  | The character object (+0x184) exists and its script id (+0x28) is not -1. |
| `has_object` | input | bool | 1 |  | Field +0x184 of the entity record (character object) is nonzero. |
| `host` | input | bool | 1 |  | flags & 2 on the record. |
| `kill_requested` | output | bool | 0 |  | cm_RequestKillSpieler(entity id, 1) was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDeathAnimation` | C source | RELOC | GOLDTL `0x0056e170` | [`he_RunDeathAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDeathAnimation.c) |
| `he_AllocDiePlayer` | C source | RELOC | GOLDTL `0x0056e110` | [`he_AllocDiePlayer.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocDiePlayer.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- has_object only selects whether the collapse animation is queued in state 2; both paths go to state 3. It is declared for documentation and does not gate a transition.
- Kind 0x71 is not in the list of he_CancelInvalidBuildingAction, so the cancel event fires only when the owner slot no longer matches or has entity type 0xf.
- GOLD 0x00565e00 and GOLDDETL 0x00554170 are the same function (428 bytes each).
