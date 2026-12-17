# Scene update cycle (d3_UpdateScene)

Generated from [`data/engine3d/d3-scene-update-cycle.json`](../../data/engine3d/d3-scene-update-cycle.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

One call of d3_UpdateScene. It takes the scene render lock, and when the force argument is set it advances the texture scroll offsets, walks the active scene with the animation callback, optionally walks the object lists of every other scene context, and refreshes both frame rate counters. It always ends with d3_IncrementScenePass and releases the lock.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-update-cycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 11 | `d3_SceneRenderLock` |

Reviewed: a second reader compared every transition with the code.

![Scene update cycle (d3_UpdateScene)](../../svg/engine3d/d3-scene-update-cycle.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Entry gate" as s1
    state "Lock taken" as s2
    state "Texture scroll offsets" as s3
    state "Walk active scene" as s4
    state "Walk other scene contexts" as s5
    state "Frame rate counters" as s6
    state "Scene pass" as s7
    [*] --> s0
    s0 --> s1: call
    s1 --> s0: [!initialized || lock != 0 || !camera]
    s1 --> s2
    s2 --> s7: step [!force]
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step [deep]
    s4 --> s6: step
    s5 --> s6: step
    s6 --> s7: step
    s7 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The world is not being animated at this moment. No update is running. A negative lock value is reset to 0 on entry of the next call. |  |
| Entry gate |  | choice | Decides whether the 3D world may be animated right now: the engine must be started, a camera must exist and nobody else may be editing the scene. |  |
| Lock taken | `1` | normal | The scene belongs to this update. Other code that wants to change it must wait. d3_SceneRenderLock is set to 1. | [Scene render lock counter](d3-scene-render-lock.md) |
| Texture scroll offsets |  | normal | Moving textures such as water and smoke are shifted by the time that passed since the last update. | [Texture scroll offsets](d3-texture-scroll-offsets.md) |
| Walk active scene |  | normal | Models, cameras and effects of the scene the player sees are animated. d3_VisitSceneObjects(d3_ActiveScene, 0, flags \| 0x181, d3_UpdateSceneObjectAnimCallback, now). | [Model animation slot playback](d3-anim-slot-playback.md) |
| Walk other scene contexts |  | normal | Scenes the player does not see right now (other rooms, the town while indoors) are animated as well. For each context entry from 0x1043340 (stride 0x3dc) except d3_CurrentContextIndex, every node of its list is visited with the tick ORed with 0x80000000. The high bit makes the callback skip d3_UpdateAnimatedTextures. | [Object path animation playback](d3-path-anim-playback.md) |
| Frame rate counters |  | normal | The two updates-per-second figures of the scene are refreshed. | [Scene frame rate counters](d3-scene-frame-rate-counters.md) |
| Scene pass |  | normal | The update is closed: the pass counter moves on and the scene is given back. d3_IncrementScenePass(mode), then the lock is decremented. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Entry gate | The game loop asks the engine to animate the world for the current game tick. | `lock = lock < 0 ? 0 : lock`<br>`walked_contexts = 0` |  | `0x0043b170` |
| 1 | Entry gate | automatic | `!initialized \|\| lock != 0 \|\| !camera` | Idle | The engine is not ready, has no camera, or the scene is in use, so this update is skipped entirely. Returns without touching the lock. A call made while the lock is held is dropped. |  |  | `0x0043b180` |
| 2 | Entry gate | automatic |  | Lock taken | The scene is claimed so that loading, saving or lighting code cannot change it while it is animated. | `lock = 1` |  | `0x0043b1ab` |
| 3 | Lock taken | step | `!force` | Scene pass | The caller only wants the pass counter advanced, so all animation work is skipped. |  |  | `0x0043b1b5` |
| 4 | Lock taken | step |  | Texture scroll offsets | Animation starts with the scrolling textures. |  | `d3_UpdateTextureScrollOffsets` | `0x0043b1c4` |
| 5 | Texture scroll offsets | step |  | Walk active scene | Every object of the visible scene gets its animations and path movement advanced. |  | `d3_VisitSceneObjects` `d3_UpdateSceneObjectAnimCallback` | `0x0043b1e2` |
| 6 | Walk active scene | step | `deep` | Walk other scene contexts | The caller asked for a deep update, so scenes that are not shown (other rooms and maps) keep animating too. | `walked_contexts = 1` | `d3_VisitSceneObjects` `d3_UpdateSceneObjectAnimCallback` | `0x0043b236` |
| 7 | Walk active scene | step |  | Frame rate counters | Only the visible scene is animated. Hidden scenes stay frozen. |  |  | `0x0043b1f0` |
| 8 | Walk other scene contexts | step |  | Frame rate counters | All hidden scenes are done. The statistics follow. |  |  | `0x0043b269` |
| 9 | Frame rate counters | step |  | Scene pass | Statistics are done. The scene pass is advanced next. |  |  | `0x0043b2fd` |
| 10 | Scene pass | step |  | Idle | The update is over and the scene is released for other code. | `lock--` | `d3_IncrementScenePass` | `0x0043b302` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | d3_UpdateScene(flags, force, mode, deep) | One request from the game loop to animate the 3D world. |
| `step` | next phase | The phases run back to back inside one call. The event only splits them for viewing. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `initialized` | input | bool | 1 |  | d3_Initialized. |
| `camera` | input | bool | 1 |  | d3_ActiveCamera is not null. |
| `force` | input | bool | 1 |  | Second argument. Zero skips every phase except the scene pass. |
| `deep` | input | bool | 0 |  | Fourth argument. Nonzero also walks the other scene contexts. |
| `lock` | internal | int | 0 |  | d3_SceneRenderLock. |
| `walked_contexts` | output | bool | 0 |  | The other scene contexts were walked in this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateScene` | native disassembly | NEAR_MATCHING | GOLDTL `0x0043b170` | [`d3_UpdateScene.c`](../../../../src/Develop/Units/d3/d3_UpdateScene.c) |

## Sub-machines

- [Model animation slot playback](d3-anim-slot-playback.md): Playback state of one animation slot (0x7c bytes, three per draw part) of a scene object. d3_AttachAnimationToContext fills a free slot. On every scene update the callback advances the slot clock, moves the frame cursor forward or backward, and at the range end either stops, turns around (ping-pong), or wraps. A stopped slot is removed or kept frozen.
- [Object path animation playback](d3-path-anim-playback.md): Playback of the keyframe path attached to a scene object at object+0x1d0 (records of 0x58 bytes: duration, position, rotation, tangents). Each scene update places the object between the current and next record (Hermite spline when bit 0x04 of state+0x2d is set, else linear), advances the clock, and at a path end stops, turns around or wraps. A finished path is freed or kept frozen.
- [Scene frame rate counters](d3-scene-frame-rate-counters.md): Two frame counters kept by d3_UpdateScene. Each counts updates and, once more than 60 ticks (long window) or more than 10 ticks (short window) have passed since its last reset, publishes frames * 1000 / (elapsed * tb_TimerDelay) and restarts.
- [Texture scroll offsets](d3-texture-scroll-offsets.md): Fifteen scroll speeds drive four offset tables. On each update with a new tick, two tables grow by dt * speed and wrap by subtracting 1.0 once above 1.0, and two tables shrink by the same amount and wrap by adding 1.0 once below 0.0. A call with an unchanged tick does nothing.

## Notes

- GOLD d3_UpdateScene (0x0043e4d0, STUB in C) was read natively and has the GOLDTL instruction sequence with relocated addresses. The differences are the names of two callees (d3_VisitSceneObjectsUntilStopped at 0x0043e542 and 0x0043e596, d3_ResetSceneState at 0x0043e662 where GOLDTL calls d3_IncrementScenePass), the next object link at +0x1f0 instead of +0x1f4 and the 0x3e0 context stride. The lock is 0x00633b04.
- GOLDDETL uses the context table at 0xfe8240 and its own counter addresses. Same flow.
