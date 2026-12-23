# 3D engine overview

Generated from [`data/engine3d/engine3d-overview.json`](../../data/engine3d/engine3d-overview.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md)

The 3D engine as the game uses it: frame rendering, scene objects, terrain and sky, effects, camera, sound positions, loading and the display device.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/engine3d-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 9 | 16 |  |

![3D engine overview](../../svg/engine3d/engine3d-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Frame and scene rendering" as s1
    state "Scene objects" as s2
    state "Terrain, sky and light" as s3
    state "Effects and battle objects" as s4
    state "Sounds in the 3D world" as s5
    state "Camera and view" as s6
    state "Model, scene and texture files" as s7
    state "Display device and options" as s8
    [*] --> s0
    s0 --> s1: to-map-engine3d-frame
    s1 --> s0: done
    s0 --> s2: to-map-engine3d-objects
    s2 --> s0: done
    s0 --> s3: to-map-engine3d-terrain
    s3 --> s0: done
    s0 --> s4: to-map-engine3d-effects
    s4 --> s0: done
    s0 --> s5: to-map-engine3d-sound
    s5 --> s0: done
    s0 --> s6: to-map-engine3d-camera
    s6 --> s0: done
    s0 --> s7: to-map-engine3d-loading
    s7 --> s0: done
    s0 --> s8: to-map-engine3d-device
    s8 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Frame and scene rendering |  | normal | Frame and scene rendering: the 15 machines of this part of the game and what activates them. The frame loop draws the scene, and the matching machine takes over. | [Frame and scene rendering](map-engine3d-frame.md) |
| Scene objects |  | normal | Scene objects: the 16 machines of this part of the game and what activates them. Game code creates, changes or removes a 3D object, and the matching machine takes over. | [Scene objects](map-engine3d-objects.md) |
| Terrain, sky and light |  | normal | Terrain, sky and light: the 11 machines of this part of the game and what activates them. Time, season or the camera position changes, and the matching machine takes over. | [Terrain, sky and light](map-engine3d-terrain.md) |
| Effects and battle objects |  | normal | Effects and battle objects: the 10 machines of this part of the game and what activates them. Game code starts an effect, and the matching machine takes over. | [Effects and battle objects](map-engine3d-effects.md) |
| Sounds in the 3D world |  | normal | Sounds in the 3D world: the 5 machines of this part of the game and what activates them. The listener or a sound source moves, and the matching machine takes over. | [Sounds in the 3D world](map-engine3d-sound.md) |
| Camera and view |  | normal | Camera and view: the 6 machines of this part of the game and what activates them. The player or a script moves the camera, and the matching machine takes over. | [Camera and view](map-engine3d-camera.md) |
| Model, scene and texture files |  | normal | Model, scene and texture files: the 8 machines of this part of the game and what activates them. A file is read or written, and the matching machine takes over. | [Model, scene and texture files](map-engine3d-loading.md) |
| Display device and options |  | normal | Display device and options: the 11 machines of this part of the game and what activates them. The display device or a graphics option changes, and the matching machine takes over. | [Display device and options](map-engine3d-device.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-map-engine3d-frame |  | Frame and scene rendering | The frame loop draws the scene. |  |  |  |
| 1 | Frame and scene rendering | done |  | Between frames | Frame and scene rendering has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-map-engine3d-objects |  | Scene objects | Game code creates, changes or removes a 3D object. |  |  |  |
| 3 | Scene objects | done |  | Between frames | Scene objects has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-map-engine3d-terrain |  | Terrain, sky and light | Time, season or the camera position changes. |  |  |  |
| 5 | Terrain, sky and light | done |  | Between frames | Terrain, sky and light has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-map-engine3d-effects |  | Effects and battle objects | Game code starts an effect. |  |  |  |
| 7 | Effects and battle objects | done |  | Between frames | Effects and battle objects has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-map-engine3d-sound |  | Sounds in the 3D world | The listener or a sound source moves. |  |  |  |
| 9 | Sounds in the 3D world | done |  | Between frames | Sounds in the 3D world has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-map-engine3d-camera |  | Camera and view | The player or a script moves the camera. |  |  |  |
| 11 | Camera and view | done |  | Between frames | Camera and view has finished its step and control returns to the caller. |  |  |  |
| 12 | Between frames | to-map-engine3d-loading |  | Model, scene and texture files | A file is read or written. |  |  |  |
| 13 | Model, scene and texture files | done |  | Between frames | Model, scene and texture files has finished its step and control returns to the caller. |  |  |  |
| 14 | Between frames | to-map-engine3d-device |  | Display device and options | The display device or a graphics option changes. |  |  |  |
| 15 | Display device and options | done |  | Between frames | Display device and options has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-map-engine3d-frame` | Frame and scene rendering | The frame loop draws the scene: Frame and scene rendering. |
| `to-map-engine3d-objects` | Scene objects | Game code creates, changes or removes a 3D object: Scene objects. |
| `to-map-engine3d-terrain` | Terrain, sky and light | Time, season or the camera position changes: Terrain, sky and light. |
| `to-map-engine3d-effects` | Effects and battle objects | Game code starts an effect: Effects and battle objects. |
| `to-map-engine3d-sound` | Sounds in the 3D world | The listener or a sound source moves: Sounds in the 3D world. |
| `to-map-engine3d-camera` | Camera and view | The player or a script moves the camera: Camera and view. |
| `to-map-engine3d-loading` | Model, scene and texture files | A file is read or written: Model, scene and texture files. |
| `to-map-engine3d-device` | Display device and options | The display device or a graphics option changes: Display device and options. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_BeginScenePass` | C source | RELOC | GOLDTL `0x00437160` | [`d3_BeginScenePass.c`](../../../../src/Develop/Units/d3/d3_BeginScenePass.c) |
| `d3_ReleaseAnim` | C source | RELOC | GOLDTL `0x00434760` | [`d3_ReleaseAnim.c`](../../../../src/Develop/Units/d3/d3_ReleaseAnim.c) |
| `d3_UpdateDaylightPhase` | C source | RELOC | GOLDTL `0x0052a960` | [`d3_UpdateDaylightPhase.c`](../../../../src/Develop/Units/d3/d3_UpdateDaylightPhase.c) |
| `d3_UpdateCannonProjectiles` | C source | RELOC | GOLDTL `0x004efde0` | [`d3_UpdateCannonProjectiles.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonProjectiles.c) |
| `d3snd_UpdateAmbientSources` | native disassembly | NEAR_MATCHING | GOLDTL `0x00419990` | [`d3snd_UpdateAmbientSources.c`](../../../../src/Develop/Units/d3/d3snd_UpdateAmbientSources.c) |
| `StartObjectTransformAnimation` | C source | RELOC | GOLDTL `0x00412d30` | [`StartObjectTransformAnimation.c`](../../../../src/Develop/Units/d3/StartObjectTransformAnimation.c) |
| `d3_DispatchBinaryChunks` | C source | RELOC | GOLDTL `0x0044d7e0` | [`d3_DispatchBinaryChunks.c`](../../../../src/Develop/Units/d3/d3_DispatchBinaryChunks.c) |
| `d3_Init` | C source | RELOC | GOLDTL `0x00439020` | [`d3_Init.c`](../../../../src/Develop/Units/d3/d3_Init.c) |

## Sub-machines

- [Camera and view](map-engine3d-camera.md): Camera and view: the 6 machines of this part of the game and what activates them. The player or a script moves the camera, and the matching machine takes over.
- [Display device and options](map-engine3d-device.md): Display device and options: the 11 machines of this part of the game and what activates them. The display device or a graphics option changes, and the matching machine takes over.
- [Effects and battle objects](map-engine3d-effects.md): Effects and battle objects: the 10 machines of this part of the game and what activates them. Game code starts an effect, and the matching machine takes over.
- [Frame and scene rendering](map-engine3d-frame.md): Frame and scene rendering: the 15 machines of this part of the game and what activates them. The frame loop draws the scene, and the matching machine takes over.
- [Model, scene and texture files](map-engine3d-loading.md): Model, scene and texture files: the 8 machines of this part of the game and what activates them. A file is read or written, and the matching machine takes over.
- [Scene objects](map-engine3d-objects.md): Scene objects: the 16 machines of this part of the game and what activates them. Game code creates, changes or removes a 3D object, and the matching machine takes over.
- [Sounds in the 3D world](map-engine3d-sound.md): Sounds in the 3D world: the 5 machines of this part of the game and what activates them. The listener or a sound source moves, and the matching machine takes over.
- [Terrain, sky and light](map-engine3d-terrain.md): Terrain, sky and light: the 11 machines of this part of the game and what activates them. Time, season or the camera position changes, and the matching machine takes over.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
