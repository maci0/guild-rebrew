# Cutscene action dispatch (command 0x55)

Generated from [`data/commands/cm-ex-dispatch-cutscene-action.json`](../../data/commands/cm-ex-dispatch-cutscene-action.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x55 replays one actor action of the running cutscene on every client. The packet names the cutscene, the action kind and the actor. It is ignored unless it belongs to the cutscene that is active locally.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-ex-dispatch-cutscene-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![Cutscene action dispatch (command 0x55)](../../svg/commands/cm-ex-dispatch-cutscene-action.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Not the active cutscene, returns 1" as s1
    state "1 queue hide character" as s2
    state "2 start combat attack" as s3
    state "3 update conquer flag" as s4
    state "4 start ground collect action" as s5
    state "5 start ground pickup animation" as s6
    state "6 cancel entity action queue" as s7
    state "7 cancel actor actions" as s8
    state "No action taken" as s9
    [*] --> s0
    s0 --> s1: exec [!active_match]
    s0 --> s2: exec [kind == 1 && ent_live]
    s2 --> s0: return
    s0 --> s3: exec [kind == 2 && ent_live]
    s3 --> s0: return
    s0 --> s4: exec [kind == 3 && ent_live]
    s4 --> s0: return
    s0 --> s5: exec [kind == 4 && ent_live]
    s5 --> s0: return
    s0 --> s6: exec [kind == 5 && ent_live]
    s6 --> s0: return
    s0 --> s7: exec [kind == 6 && ent_live]
    s7 --> s0: return
    s0 --> s8: exec [kind == 7]
    s8 --> s0: return
    s0 --> s9: exec
    s9 --> s0: return
    s1 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No cutscene action is being replayed. |  |
| Not the active cutscene, returns 1 |  | normal | The action belongs to a cutscene this machine is not showing (any more). It is ignored. |  |
| 1 queue hide character | `1` | normal | Runs only when the entity's byte +8 is nonzero. |  |
| 2 start combat attack | `2` | normal | Runs only when the entity's byte +8 is nonzero. |  |
| 3 update conquer flag | `3` | normal | Runs only when the entity's byte +8 is nonzero. |  |
| 4 start ground collect action | `4` | normal | Runs only when the entity's byte +8 is nonzero. |  |
| 5 start ground pickup animation | `5` | normal | Runs only when the entity's byte +8 is nonzero. |  |
| 6 cancel entity action queue | `6` | normal | Runs only when the entity's byte +8 is nonzero. |  |
| 7 cancel actor actions | `7` | normal | Runs without the entity test. |  |
| No action taken |  | normal | Unknown kind, or the entity's byte +8 is 0. The result record still gets status 1 and kind 8. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec | `!active_match` | Not the active cutscene, returns 1 | The cutscene named in the packet is not the one running here. | `ret = 1` |  | `cm_ExDispatchCutsceneAction.c:20` |
| 1 | Idle | exec | `kind == 1 && ent_live` | 1 queue hide character | The actor is hidden, for example when it leaves the scene. | `ret = 0` | `cut_QueueHideCharacter` | `cm_ExDispatchCutsceneAction.c:47` |
| 2 | 1 queue hide character | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:77` |
| 3 | Idle | exec | `kind == 2 && ent_live` | 2 start combat attack | The actor attacks, as in a duel or robbery scene. It is first put at the exact position the sending machine had. | `ret = 0` | `cut_SyncEntityTransform` `cut_StartCombatAttack` | `cm_ExDispatchCutsceneAction.c:25` |
| 4 | 2 start combat attack | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:77` |
| 5 | Idle | exec | `kind == 3 && ent_live` | 3 update conquer flag | The flag that shows a building as conquered is updated at the actor's position. | `ret = 0` | `cut_SyncEntityTransform` `d3_UpdateConquerFlag` | `cm_ExDispatchCutsceneAction.c:65` |
| 6 | 3 update conquer flag | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:77` |
| 7 | Idle | exec | `kind == 4 && ent_live` | 4 start ground collect action | The actor starts collecting something from the ground. | `ret = 0` | `gm_StartGroundCollectAction` | `cm_ExDispatchCutsceneAction.c:52` |
| 8 | 4 start ground collect action | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:77` |
| 9 | Idle | exec | `kind == 5 && ent_live` | 5 start ground pickup animation | The actor plays the animation of picking something up. | `ret = 0` | `gm_StartGroundPickupAnimation` | `cm_ExDispatchCutsceneAction.c:57` |
| 10 | 5 start ground pickup animation | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:77` |
| 11 | Idle | exec | `kind == 6 && ent_live` | 6 cancel entity action queue | Everything the actor still had queued is cancelled, after its position is corrected. | `ret = 0` | `cut_SyncEntityTransform` `gm_CancelEntityActionQueue` | `cm_ExDispatchCutsceneAction.c:36` |
| 12 | 6 cancel entity action queue | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:77` |
| 13 | Idle | exec | `kind == 7` | 7 cancel actor actions | All actions of the actor are cancelled, even when it is no longer active. | `ret = 0` | `cut_CancelActorActions` | `cm_ExDispatchCutsceneAction.c:62` |
| 14 | 7 cancel actor actions | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:77` |
| 15 | Idle | exec |  | No action taken | The kind is unknown or the actor is no longer active. Nothing is shown. | `ret = 0` |  | `cm_ExDispatchCutsceneAction.c:76` |
| 16 | No action taken | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:77` |
| 17 | Not the active cutscene, returns 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExDispatchCutsceneAction.c:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `active_match` | input | bool | 1 |  | cut_ActiveCutscene is set and its id equals the dword at +0x10. |
| `kind` | input | int | 1 | 0..255 | Byte at +0x14. |
| `ent_live` | input | bool | 1 |  | Byte +8 of the actor's entity record is nonzero. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExDispatchCutsceneAction` | C source | RELOC | GOLDTL `0x004cd330` | [`cm_ExDispatchCutsceneAction.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExDispatchCutsceneAction.c) |
| `cm_SendCutCommand55` | C source | RELOC | GOLDTL `0x004c6940` | [`cm_EnqueueClientPacket.c`](../../../../src/Develop/DieGildeAddOn/command/cm_EnqueueClientPacket.c) |

## Notes

- Kinds 2, 3 and 6 first move the actor to the position and rotation carried in the packet (cut_SyncEntityTransform).
- The enum names in cutscene_action_ids.h are inferred from the callees.
- The actor record is looked up before the switch and dereferenced without a null test (cm_ExDispatchCutsceneAction.c:23-26).
- The server relays command 0x55 through cm_InitDefaultResponse without looking at it.
