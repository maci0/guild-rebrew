# Walk on path action (kind 45)

Generated from [`data/characters/ch-walk-on-path.json`](../../data/characters/ch-walk-on-path.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 0x2d. The first call builds a grid path to the target cell, later calls start the walk animation, advance along the waypoints, turn the character and finish with a morph back to standing. The phase is spread over call counter (+0xc), started flag (+0x104), block time stamp (+0x154) and flag word (+0x160).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-walk-on-path)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![Walk on path action (kind 45)](../../svg/characters/ch-walk-on-path.svg)

```mermaid
stateDiagram-v2
    state "New entry (call counter 0)" as s0
    state "Walking along waypoints" as s1
    state "Blocked, waiting 225 ticks" as s2
    state "Waiting for the turn animation" as s3
    state "Path used up, walking to the exact end position" as s4
    state "Arrived, waiting for the stop morph" as s5
    state "Entry removed" as s6
    state "any state" as any_state
    [*] --> s0
    s5 --> s5: tick [morph_running]
    s5 --> s6: tick
    any_state --> s6: tick [cancel]
    s2 --> s2: tick [!block_elapsed]
    s2 --> s1: tick
    s0 --> s6: tick [scene_locked]
    s0 --> s6: tick [!path_ok]
    s0 --> s6: tick [!attach_ok]
    s0 --> s1: tick
    s3 --> s3: tick [turn_anim == 1]
    s3 --> s1: tick [turn_anim == 2]
    s3 --> s1: tick
    s1 --> s6: tick [rebuild_flag && scene_locked]
    s1 --> s6: tick [rebuild_flag && !path_ok]
    s1 --> s6: tick [rebuild_flag && !attach_ok]
    s1 --> s1: tick [rebuild_flag]
    s1 --> s2: tick [step_result == 1]
    s1 --> s6: tick [step_result == 2]
    s1 --> s6: tick [step_result == 4]
    s1 --> s4: tick [step_result == 3]
    s1 --> s1: tick
    s1 --> s1: rebuild-request
    s1 --> s3: turn-request
    s4 --> s5: tick [anim_arrived && exact_flag]
    s4 --> s4: tick
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New entry (call counter 0) | `zustand 0` | initial | The walk action was just queued and has no path yet. |  |
| Walking along waypoints | `+0x104 = 1` | normal | The character plays the walk animation and moves from waypoint to waypoint. | [Waypoint advance (ch_WalkOnPathHandlePath)](ch-walk-waypoint-advance.md) |
| Blocked, waiting 225 ticks | `+0x154 != -1` | normal | Another character blocks the way and this one stands still for a short time before trying again. |  |
| Waiting for the turn animation | `+0x160 & 0x40` | normal | The character plays a turn animation before it continues to walk. |  |
| Path used up, walking to the exact end position | `+0xf4 = 0, +0x160 & 0x10` | normal | The grid path is used up and the character walks the last piece to the exact target position. |  |
| Arrived, waiting for the stop morph | `+0x160 & 0x80` | normal | The character arrived and blends from walking back to standing. |  |
| Entry removed |  | final | The walk action is gone from the queue, either finished or given up. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Arrived, waiting for the stop morph | tick | `morph_running` | Arrived, waiting for the stop morph | The blend back to standing is still running. |  |  | `ch_WalkOnPath:15` |
| 1 | Arrived, waiting for the stop morph | tick |  | Entry removed | The blend to standing ended, so the walk action is finished and removed. |  | `ch_DeleteAction` | `ch_WalkOnPath:19` |
| 2 | any state | tick | `cancel` | Entry removed | The walk animation is removed without a morph and the waypoint buffer is freed. |  | `d3_RemoveObjectAnimation` `ch_SetCharacterHeight` `m_free_debug` `ch_DeleteAction` | `ch_WalkOnPath:22` |
| 3 | Blocked, waiting 225 ticks | tick | `!block_elapsed` | Blocked, waiting 225 ticks | The wait after a blocked step is not over yet. |  |  | `ch_WalkOnPath:46` |
| 4 | Blocked, waiting 225 ticks | tick |  | Walking along waypoints | Animation speed (+0x60) is reset to 1.0 and the time stamp to -1. The call continues with the walking step. |  |  | `ch_WalkOnPath:53` |
| 5 | New entry (call counter 0) | tick | `scene_locked` | Entry removed | The scene's path grid is locked, so the walk is given up before it starts. |  | `ch_DeleteAction` | `ch_WalkOnPath:60` |
| 6 | New entry (call counter 0) | tick | `!path_ok` | Entry removed | No grid cell under the character, wrong context index or pf_FindPath returned -1. The optional failure callback at +0x15c runs on the pf_FindPath failure. |  | `ch_WalkOnPathInit` `ch_DeleteAction` | `ch_WalkOnPathInit:125` |
| 7 | New entry (call counter 0) | tick | `!attach_ok` | Entry removed | The walk animation could not be started, so the walk is given up. |  | `ch_WalkOnPathAttachAni` `ch_DeleteAction` | `ch_WalkOnPathAttachAni:35` |
| 8 | New entry (call counter 0) | tick |  | Walking along waypoints | Path build and animation start happen in the same call, then the first walking step runs. | `started = 1`<br>`rebuild_flag = 0` | `ch_WalkOnPathInit` `ch_WalkOnPathAttachAni` | `ch_WalkOnPath:96` |
| 9 | Waiting for the turn animation | tick | `turn_anim == 1` | Waiting for the turn animation | The turn animation is still playing. |  |  | `ch_WalkOnPath:78` |
| 10 | Waiting for the turn animation | tick | `turn_anim == 2` | Walking along waypoints | The finished turn clip and the turn transform animation (+0x78) are released. |  | `d3_RemoveObjectAnimation` `d3_FreeObjectAnimation` | `ch_WalkOnPath:71` |
| 11 | Waiting for the turn animation | tick |  | Walking along waypoints | The turn animation ended and the character walks on. |  |  | `ch_WalkOnPath:80` |
| 12 | Walking along waypoints | tick | `rebuild_flag && scene_locked` | Entry removed | A new path was requested while the path grid is locked, so the walk is given up. |  | `ch_DeleteAction` | `ch_WalkOnPath:60` |
| 13 | Walking along waypoints | tick | `rebuild_flag && !path_ok` | Entry removed | A new path was requested but none was found, so the walk ends. |  | `ch_WalkOnPathInit` | `ch_WalkOnPathInit:125` |
| 14 | Walking along waypoints | tick | `rebuild_flag && !attach_ok` | Entry removed | A new path was found but the walk animation could not be restarted, so the walk ends. |  | `ch_WalkOnPathAttachAni` | `ch_WalkOnPathAttachAni:35` |
| 15 | Walking along waypoints | tick | `rebuild_flag` | Walking along waypoints | Flag 0x20 resets the call counter to 0, which rebuilds the path. | `rebuild_flag = 0` | `ch_WalkOnPathInit` `ch_WalkOnPathAttachAni` | `ch_WalkOnPath:56` |
| 16 | Walking along waypoints | tick | `step_result == 1` | Blocked, waiting 225 ticks | Animation speed drops to 0.01 and +0x154 takes ch_UpdateTime. |  | `ch_GetNewPath` | `ch_WalkOnPathHandlePath:83` |
| 17 | Walking along waypoints | tick | `step_result == 2` | Entry removed | The waypoint step reported that the path is finished, so the animation is ended and the action removed. |  | `ch_CreateMorph` `ch_DeleteAction` | `ch_WalkOnPathHandlePath:172` |
| 18 | Walking along waypoints | tick | `step_result == 4` | Entry removed | The waypoint step reported a dead end, so the path buffer is freed and the action removed. |  | `ch_CreateMorph` `m_free_debug` `ch_DeleteAction` | `ch_WalkOnPathHandlePath:95` |
| 19 | Walking along waypoints | tick | `step_result == 3` | Path used up, walking to the exact end position | The waypoint buffer is freed and the animation is aimed at the exact end position (+0x144). |  |  | `ch_WalkOnPathHandlePath:163` |
| 20 | Walking along waypoints | tick |  | Walking along waypoints | A normal walk frame: the character follows the ground, footsteps sound, the waypoint advances and the character turns toward it. |  | `ch_SetCharacterHeight` `ch_WalkOnPathSound` `ch_WalkOnPathHandlePath` `ch_WalkOnPathRotation` | `ch_WalkOnPath:119` |
| 21 | Walking along waypoints | rebuild-request |  | Walking along waypoints | Something changed on the map, so the walker is told to compute its path again. | `rebuild_flag = 1` |  | `ch_WalkOnPath:55` |
| 22 | Walking along waypoints | turn-request |  | Waiting for the turn animation | The next waypoint lies at a sharp angle, so the character turns on the spot first. |  |  | `ch_WalkOnPath:68` |
| 23 | Path used up, walking to the exact end position | tick | `anim_arrived && exact_flag` | Arrived, waiting for the stop morph | The character has reached its target and stops walking. Flag 0x80 is set and the character is placed exactly on the end position. |  | `ch_CreateMorph` `d3_SetObjectPosition` `ch_UpdateCharacterHeight` | `ch_WalkOnPath:131` |
| 24 | Path used up, walking to the exact end position | tick |  | Path used up, walking to the exact end position | The character keeps turning and walking toward the exact end position. With flag 0x10 cleared this repeats until the walk is cancelled or rebuilt, because the freed buffer keeps ch_WalkOnPathHandlePath from running and nothing else ends the walk. |  | `ch_WalkOnPathRotation` | `ch_WalkOnPath:141` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ch_WalkOnPath() | One handler call per ch_Update pass. |
| `rebuild-request` | flag 0x20 set | Set outside the reconstructed files. |
| `turn-request` | flag 0x40 set | Set outside the reconstructed files. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cancel` | input | bool | 0 |  | cancel_requested byte (+0x190) of the entry. |
| `scene_locked` | input | bool | 0 |  | Byte +0x3d5 of the character's scene. |
| `path_ok` | input | bool | 1 |  | ch_WalkOnPathInit found a path. It removes the entry itself on every failure. |
| `attach_ok` | input | bool | 1 |  | ch_WalkOnPathAttachAni attached bewegung/gehen or bewegung/karren_ziehen. |
| `block_elapsed` | input | bool | 0 |  | ch_UpdateTime reached the block time stamp plus 225. |
| `turn_anim` | input | int | 0 | 0 = none, 1 = running, 2 = finished | Animation in +0x70 while flag 0x40 is set. |
| `step_result` | input | int | 0 | 0 = continue, 1 = blocked, wait, 2 = path finished, 3 = retarget exact end position, 4 = replan found no way | Outcome of ch_WalkOnPathHandlePath in this call. |
| `anim_arrived` | input | bool | 0 |  | Bit 0x8 at +0x74 of the walk animation: the target point is reached. |
| `exact_flag` | input | bool | 1 |  | Flag 0x10 of +0x160 is still set. ch_WalkOnPathHandlePath clears it in the city after more than 4 retargets (ch_WalkOnPathHandlePath:129) and still enters the final approach. |
| `morph_running` | input | bool | 0 |  | Morph animation (+0x7c) exists and is not finished. |
| `rebuild_flag` | internal | bool | 0 |  | Flag 0x20 of +0x160: rebuild the path on the next call. |
| `started` | internal | bool | 0 |  | Field +0x104: the walk animation is attached. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_WalkOnPath` | C source | EXACT | GOLDTL `0x0040a600` | [`character.c`](../../../../src/Develop/Units/character/character.c) |
| `ch_WalkOnPathInit` | C source | EXACT | GOLDTL `0x004094c0` | [`character.c`](../../../../src/Develop/Units/character/character.c) |
| `ch_WalkOnPathAttachAni` | C source | EXACT | GOLDTL `0x00409ae0` | [`character.c`](../../../../src/Develop/Units/character/character.c) |
| `ch_WalkOnPathHandlePath` | C source | EXACT | GOLDTL `0x00409c90` | [`character.c`](../../../../src/Develop/Units/character/character.c) |
| `ch_SetCharacterHeight` | C source | EXACT | GOLDTL `0x00407610` | [`character.c`](../../../../src/Develop/Units/character/character.c) |

## Sub-machines

- [Footstep sound latch](ch-footstep-sound.md): ch_WalkOnPathSound plays one surface sample when the walk animation enters frame 4, 12, 18 or 24. Byte +0x100 of the walk entry latches the frame so that a frame sounds once, and ch_FootstepVoicesThisFrame limits the game to three footstep voices per ch_Update pass.
- [Walk rotation (ch_WalkOnPathRotation)](ch-walk-rotation.md): The sign of the yaw field (+0x108) of a walk entry selects the turn direction toward the current waypoint. At zero the character walks straight and the function only checks whether it overshot the waypoint.
- [Waypoint advance (ch_WalkOnPathHandlePath)](ch-walk-waypoint-advance.md): Advances the waypoint index (+0xf8) of a walk entry when the animation reached the current waypoint, replans around other walkers first, and decides how the walk ends when the index reaches the waypoint count (+0xf0).

## Notes

- No reconstructed C file sets flags 0x20 or 0x40 of +0x160. They are modeled as external events.
- ch_WalkOnPath:101-138 handle +0x104 == 0 after the start attempt: without an animation the entry is removed, with a foreign animation the call returns. ch_WalkOnPathInit zeroes +0x70, so this was not reached in the paths traced here.
- Walk animation speed (+0x60) per call: speed_scale * +0x1a0 * +0x1a4 * factor, factor 1.7 or 1.9 for slow walkers (flag 0x8 at +4) and 2.2 or 2.5 otherwise; the larger factor applies on cell types 6 and 0xb. Cell types 0 and 0xd leave the speed unchanged.
- The speed ramp +0x1a4 grows by 0.01 per call up to 1.0. ch_GetNewPath lowers it near blockers.
- ch_SceneDebugSwitch makes every removal path set flag 0x8 on the character.
- GOLD reads the model field at +0x200 where GOLDTL and GOLDDETL read +0x204.
