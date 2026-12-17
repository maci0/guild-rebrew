# Walk on path action (kind 45)

Generated from [`data/characters/ch-walk-on-path.json`](../../data/characters/ch-walk-on-path.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 0x2d. The first call builds a grid path to the target cell, later calls start the walk animation, advance along the waypoints, turn the character and finish with a morph back to standing. The phase is spread over the call counter (+0xc), the started flag (+0x104), the block time stamp (+0x154) and the flag word (+0x160).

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
| Walking along waypoints | `+0x104 = 1` | normal | The character plays the walk animation and moves from waypoint to waypoint. | [Waypoint advance (ch_UpdateWalkOnPath)](ch-walk-waypoint-advance.md) |
| Blocked, waiting 225 ticks | `+0x154 != -1` | normal | Another character blocks the way and this one stands still for a short time before trying again. |  |
| Waiting for the turn animation | `+0x160 & 0x40` | normal | The character plays a turn animation before it continues to walk. |  |
| Path used up, walking to the exact end position | `+0xf4 = 0, +0x160 & 0x10` | normal | The grid path is used up and the character walks the last piece to the exact target position. |  |
| Arrived, waiting for the stop morph | `+0x160 & 0x80` | normal | The character arrived and blends from walking back to standing. |  |
| Entry removed |  | final | The walk action is gone from the queue, either finished or given up. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Arrived, waiting for the stop morph | tick | `morph_running` | Arrived, waiting for the stop morph | The blend back to standing is still running. |  |  | `ch_WalkOnPath.c:71` |
| 1 | Arrived, waiting for the stop morph | tick |  | Entry removed | The blend to standing ended, so the walk action is finished and removed. |  | `ch_RemoveQueueEntry` | `ch_WalkOnPath.c:75` |
| 2 | any state | tick | `cancel` | Entry removed | The walk animation is removed without a morph and the waypoint buffer is freed. |  | `d3_RemoveObjectAnimation` `ch_AdjustHeightToGround` `m_FreeTracked` `ch_RemoveQueueEntry` | `ch_WalkOnPath.c:78` |
| 3 | Blocked, waiting 225 ticks | tick | `!block_elapsed` | Blocked, waiting 225 ticks | The wait after a blocked step is not over yet. |  |  | `ch_WalkOnPath.c:102` |
| 4 | Blocked, waiting 225 ticks | tick |  | Walking along waypoints | Animation speed (+0x60) is reset to 1.0 and the time stamp to -1. The call continues with the walking step. |  |  | `ch_WalkOnPath.c:109` |
| 5 | New entry (call counter 0) | tick | `scene_locked` | Entry removed | The scene's path grid is locked, so the walk is given up before it starts. |  | `ch_RemoveQueueEntry` | `ch_WalkOnPath.c:116` |
| 6 | New entry (call counter 0) | tick | `!path_ok` | Entry removed | No grid cell under the character, wrong context index or FindPath returned -1. The optional failure callback at +0x15c runs on the FindPath failure. |  | `ch_BuildWalkPath` `ch_RemoveQueueEntry` | `ch_BuildWalkPath.c:176` |
| 7 | New entry (call counter 0) | tick | `!attach_ok` | Entry removed | The walk animation could not be started, so the walk is given up. |  | `ch_StartWalkAnimation` `ch_RemoveQueueEntry` | `ch_StartWalkAnimation.c:76` |
| 8 | New entry (call counter 0) | tick |  | Walking along waypoints | Path build and animation start happen in the same call, then the first walking step runs. | `started = 1`<br>`rebuild_flag = 0` | `ch_BuildWalkPath` `ch_StartWalkAnimation` | `ch_WalkOnPath.c:152` |
| 9 | Waiting for the turn animation | tick | `turn_anim == 1` | Waiting for the turn animation | The turn animation is still playing. |  |  | `ch_WalkOnPath.c:134` |
| 10 | Waiting for the turn animation | tick | `turn_anim == 2` | Walking along waypoints | The finished turn clip and the turn transform animation (+0x78) are released. |  | `d3_RemoveObjectAnimation` `d3_FreeObjectAnimation` | `ch_WalkOnPath.c:127` |
| 11 | Waiting for the turn animation | tick |  | Walking along waypoints | The turn animation ended and the character walks on. |  |  | `ch_WalkOnPath.c:136` |
| 12 | Walking along waypoints | tick | `rebuild_flag && scene_locked` | Entry removed | A new path was requested while the path grid is locked, so the walk is given up. |  | `ch_RemoveQueueEntry` | `ch_WalkOnPath.c:116` |
| 13 | Walking along waypoints | tick | `rebuild_flag && !path_ok` | Entry removed | A new path was requested but none was found, so the walk ends. |  | `ch_BuildWalkPath` | `ch_BuildWalkPath.c:176` |
| 14 | Walking along waypoints | tick | `rebuild_flag && !attach_ok` | Entry removed | A new path was found but the walk animation could not be restarted, so the walk ends. |  | `ch_StartWalkAnimation` | `ch_StartWalkAnimation.c:76` |
| 15 | Walking along waypoints | tick | `rebuild_flag` | Walking along waypoints | Flag 0x20 resets the call counter to 0, which rebuilds the path. | `rebuild_flag = 0` | `ch_BuildWalkPath` `ch_StartWalkAnimation` | `ch_WalkOnPath.c:112` |
| 16 | Walking along waypoints | tick | `step_result == 1` | Blocked, waiting 225 ticks | Animation speed drops to 0.01 and +0x154 takes ch_UpdateTime. |  | `ch_ReplanBlockedPath` | `ch_UpdateWalkOnPath.c:115` |
| 17 | Walking along waypoints | tick | `step_result == 2` | Entry removed | The waypoint step reported that the path is finished, so the animation is ended and the action removed. |  | `ch_FinishAni` `ch_RemoveQueueEntry` | `ch_UpdateWalkOnPath.c:203` |
| 18 | Walking along waypoints | tick | `step_result == 4` | Entry removed | The waypoint step reported a dead end, so the path buffer is freed and the action removed. |  | `ch_FinishAni` `m_FreeTracked` `ch_RemoveQueueEntry` | `ch_UpdateWalkOnPath.c:127` |
| 19 | Walking along waypoints | tick | `step_result == 3` | Path used up, walking to the exact end position | The waypoint buffer is freed and the animation is aimed at the exact end position (+0x144). |  |  | `ch_UpdateWalkOnPath.c:194` |
| 20 | Walking along waypoints | tick |  | Walking along waypoints | A normal walk frame: the character follows the ground, footsteps sound, the waypoint advances and the character turns toward it. |  | `ch_AdjustHeightToGround` `ch_PlayFootstepSound` `ch_UpdateWalkOnPath` `ch_WalkOnPathRotation` | `ch_WalkOnPath.c:175` |
| 21 | Walking along waypoints | rebuild-request |  | Walking along waypoints | Something changed on the map, so the walker is told to compute its path again. | `rebuild_flag = 1` |  | `ch_WalkOnPath.c:111` |
| 22 | Walking along waypoints | turn-request |  | Waiting for the turn animation | The next waypoint lies at a sharp angle, so the character turns on the spot first. |  |  | `ch_WalkOnPath.c:124` |
| 23 | Path used up, walking to the exact end position | tick | `anim_arrived && exact_flag` | Arrived, waiting for the stop morph | The character has reached its target and stops walking. Flag 0x80 is set and the character is placed exactly on the end position. |  | `ch_FinishAni` `d3_SetNodePosition` `ch_PlaceOnGround` | `ch_WalkOnPath.c:187` |
| 24 | Path used up, walking to the exact end position | tick |  | Path used up, walking to the exact end position | The character keeps turning and walking toward the exact end position. With flag 0x10 cleared this repeats until the walk is cancelled or rebuilt, because the freed buffer keeps ch_UpdateWalkOnPath from running and nothing else ends the walk. |  | `ch_WalkOnPathRotation` | `ch_WalkOnPath.c:197` |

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
| `path_ok` | input | bool | 1 |  | ch_BuildWalkPath found a path. It removes the entry itself on every failure. |
| `attach_ok` | input | bool | 1 |  | ch_StartWalkAnimation attached bewegung/gehen or bewegung/karren_ziehen. |
| `block_elapsed` | input | bool | 0 |  | ch_UpdateTime reached the block time stamp plus 225. |
| `turn_anim` | input | int | 0 | 0 = none, 1 = running, 2 = finished | Animation in +0x70 while flag 0x40 is set. |
| `step_result` | input | int | 0 | 0 = continue, 1 = blocked, wait, 2 = path finished, 3 = retarget exact end position, 4 = replan found no way | Outcome of ch_UpdateWalkOnPath in this call. |
| `anim_arrived` | input | bool | 0 |  | Bit 0x8 at +0x74 of the walk animation: the target point is reached. |
| `exact_flag` | input | bool | 1 |  | Flag 0x10 of +0x160 is still set. ch_UpdateWalkOnPath clears it in the city after more than 4 retargets (ch_UpdateWalkOnPath.c:160) and still enters the final approach. |
| `morph_running` | input | bool | 0 |  | Morph animation (+0x7c) exists and is not finished. |
| `rebuild_flag` | internal | bool | 0 |  | Flag 0x20 of +0x160: rebuild the path on the next call. |
| `started` | internal | bool | 0 |  | Field +0x104: the walk animation is attached. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_WalkOnPath` | C source | RELOC | GOLDTL `0x0040a600` | [`ch_WalkOnPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_WalkOnPath.c) |
| `ch_BuildWalkPath` | C source | RELOC | GOLDTL `0x004094c0` | [`ch_BuildWalkPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_BuildWalkPath.c) |
| `ch_StartWalkAnimation` | C source | RELOC | GOLDTL `0x00409ae0` | [`ch_StartWalkAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StartWalkAnimation.c) |
| `ch_UpdateWalkOnPath` | C source | RELOC | GOLDTL `0x00409c90` | [`ch_UpdateWalkOnPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateWalkOnPath.c) |
| `ch_AdjustHeightToGround` | C source | RELOC | GOLDTL `0x00407610` | [`ch_walk_ground.c`](../../../../src/Develop/DieGildeAddOn/game/ch_walk_ground.c) |

## Sub-machines

- [Footstep sound latch](ch-footstep-sound.md): ch_PlayFootstepSound plays one surface sample when the walk animation enters frame 4, 12, 18 or 24. Byte +0x100 of the walk entry latches the frame so that a frame sounds once, and ch_FootstepVoicesThisFrame limits the game to three footstep voices per ch_Update pass.
- [Walk rotation (ch_WalkOnPathRotation)](ch-walk-rotation.md): The sign of the yaw field (+0x108) of a walk entry selects the turn direction toward the current waypoint. At zero the character walks straight and the function only checks whether it overshot the waypoint.
- [Waypoint advance (ch_UpdateWalkOnPath)](ch-walk-waypoint-advance.md): Advances the waypoint index (+0xf8) of a walk entry when the animation reached the current waypoint, replans around other walkers first, and decides how the walk ends when the index reaches the waypoint count (+0xf0).

## Notes

- No reconstructed C file sets flags 0x20 or 0x40 of +0x160. They are modeled as external events.
- ch_WalkOnPath.c:157 to 174 handle +0x104 == 0 after the start attempt: without an animation the entry is removed, with a foreign animation the call returns. ch_BuildWalkPath zeroes +0x70, so this was not reached in the paths traced here.
- Walk animation speed (+0x60) per call: speed_scale * +0x1a0 * +0x1a4 * factor, factor 1.7 or 1.9 for slow walkers (flag 0x8 at +4) and the two constants g_6629b4 or 2.5 otherwise; the larger factor applies on cell types 6 and 0xb. Cell types 0 and 0xd leave the speed unchanged.
- The speed ramp +0x1a4 grows by 0.01 per call up to 1.0. ch_ReplanBlockedPath lowers it near blockers.
- ch_SceneDebugSwitch makes every removal path set flag 0x8 on the character.
- GOLD reads the model field at +0x200 where GOLDTL and GOLDDETL read +0x204.
