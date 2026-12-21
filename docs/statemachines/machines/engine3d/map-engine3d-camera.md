# Camera and view

Generated from [`data/engine3d/map-engine3d-camera.json`](../../data/engine3d/map-engine3d-camera.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Camera and view: the 6 machines of this part of the game and what activates them. The player or a script moves the camera, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-camera)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 7 | 12 |  |

![Camera and view](../../svg/engine3d/map-engine3d-camera.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Camera animation ownership" as s1
    state "Camera height following the terrain" as s2
    state "Debug render hotkeys" as s3
    state "Player camera controller" as s4
    state "Scene context slot lifecycle" as s5
    state "World and building view setup" as s6
    [*] --> s0
    s0 --> s1: to-d3-camera-control
    s1 --> s0: done
    s0 --> s2: to-d3-camera-height-follow
    s2 --> s0: done
    s0 --> s3: to-d3-debug-camera-hotkeys
    s3 --> s0: done
    s0 --> s4: to-d3-camera-controller
    s4 --> s0: done
    s0 --> s5: to-d3-scene-context
    s5 --> s0: done
    s0 --> s6: to-d3-scene-view-context
    s6 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Camera animation ownership |  | normal | The world camera is either under player control or flying along a scripted transform animation. d3_ActiveCameraAnimation and d3_CameraAnimating mark the flight; edge scrolling and new flights are refused while it runs. d3_EndCameraAndUiMode ends a camera focus mode and sends the camera back to its stored place. | [Camera animation ownership](d3-camera-control.md) |
| Camera height following the terrain |  | normal | d3_AdjustCameraHeight keeps the camera at its chosen height above the averaged terrain. Each call moves it 1/15 of the remaining difference, at most 10 units, and stops inside a 5 unit dead band. | [Camera height following the terrain](d3-camera-height-follow.md) |
| Debug render hotkeys |  | normal | d3_HandleDebugCameraHotkeys reacts once per key press (the last scancode is remembered) and toggles developer render switches: textures, fog, shadows, a quality bit and a debug node selection. | [Debug render hotkeys](d3-debug-camera-hotkeys.md) |
| Player camera controller |  | normal | d3_UpdateCameraController is the per frame entry for player control of the town map camera. | [Player camera controller](d3-camera-controller.md) |
| Scene context slot lifecycle |  | normal | Tracks one of the 64 scene context slots in d3_Universes. A slot is created on first selection, becomes the current context, is parked when another slot is selected and is emptied again by d3_DisposeSceneContext. | [Scene context (universe) slot lifecycle](d3-scene-context.md) |
| World and building view setup |  | normal | The 3D view is prepared either for the town map or for a building. d3_ResetWorldSceneState sets up the town: player camera pose, all free characters visible, season textures, exterior lighting, floor fog clamp on. d3_UpdateBuildingView sets up a building or one of its rooms: lighting defaults, season, fog clamp off, furniture slot visibility, and only the characters that belong to the building are shown. | [World and building view setup](d3-scene-view-context.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3-camera-control |  | Camera animation ownership | The player or a script moves the camera. |  |  |  |
| 1 | Camera animation ownership | done |  | Between frames | Camera animation ownership has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3-camera-height-follow |  | Camera height following the terrain | The player or a script moves the camera. |  |  |  |
| 3 | Camera height following the terrain | done |  | Between frames | Camera height following the terrain has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-d3-debug-camera-hotkeys |  | Debug render hotkeys | The player or a script moves the camera. |  |  |  |
| 5 | Debug render hotkeys | done |  | Between frames | Debug render hotkeys has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-d3-camera-controller |  | Player camera controller | The player or a script moves the camera. |  |  |  |
| 7 | Player camera controller | done |  | Between frames | Player camera controller has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3-scene-context |  | Scene context slot lifecycle | The player or a script moves the camera. |  |  |  |
| 9 | Scene context slot lifecycle | done |  | Between frames | Scene context slot lifecycle has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-d3-scene-view-context |  | World and building view setup | The player or a script moves the camera. |  |  |  |
| 11 | World and building view setup | done |  | Between frames | World and building view setup has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3-camera-control` | Camera animation ownership | The player or a script moves the camera: Camera animation ownership. |
| `to-d3-camera-height-follow` | Camera height following the terrain | The player or a script moves the camera: Camera height following the terrain. |
| `to-d3-debug-camera-hotkeys` | Debug render hotkeys | The player or a script moves the camera: Debug render hotkeys. |
| `to-d3-camera-controller` | Player camera controller | The player or a script moves the camera: Player camera controller. |
| `to-d3-scene-context` | Scene context slot lifecycle | The player or a script moves the camera: Scene context (universe) slot lifecycle. |
| `to-d3-scene-view-context` | World and building view setup | The player or a script moves the camera: World and building view setup. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `StartObjectTransformAnimation` | C source | RELOC | GOLDTL `0x00412d30` | [`StartObjectTransformAnimation.c`](../../../../src/Develop/Units/d3/StartObjectTransformAnimation.c) |
| `d3_AdjustCameraHeight` | C source | RELOC | GOLDTL `0x0052ad70` | [`d3_AdjustCameraHeight.c`](../../../../src/Develop/Units/d3/d3_AdjustCameraHeight.c) |
| `d3_HandleDebugCameraHotkeys` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00448b10` | [`d3_HandleDebugCameraHotkeys.c`](../../../../src/Develop/Units/d3/d3_HandleDebugCameraHotkeys.c) |
| `d3_UpdateCameraController` | C source | RELOC | GOLDTL `0x0052c9b0` | [`d3_UpdateCameraController.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraController.c) |
| `d3_SelectSceneContext` | C source | RELOC | GOLDTL `0x004432d0` | [`GOLDTL.d3_SelectSceneContext.c`](../../../../src/Develop/Units/d3/GOLDTL.d3_SelectSceneContext.c) |
| `d3_ResetWorldSceneState` | C source | RELOC | GOLDTL `0x00516f60` | [`d3_ResetWorldSceneState.c`](../../../../src/Develop/Units/d3/d3_ResetWorldSceneState.c) |

## Sub-machines

- [Camera animation ownership](d3-camera-control.md): The world camera is either under player control or flying along a scripted transform animation. d3_ActiveCameraAnimation and d3_CameraAnimating mark the flight; edge scrolling and new flights are refused while it runs. d3_EndCameraAndUiMode ends a camera focus mode and sends the camera back to its stored place.
- [Camera height following the terrain](d3-camera-height-follow.md): d3_AdjustCameraHeight keeps the camera at its chosen height above the averaged terrain. Each call moves it 1/15 of the remaining difference, at most 10 units, and stops inside a 5 unit dead band.
- [Debug render hotkeys](d3-debug-camera-hotkeys.md): d3_HandleDebugCameraHotkeys reacts once per key press (the last scancode is remembered) and toggles developer render switches: textures, fog, shadows, a quality bit and a debug node selection.
- [Player camera controller](d3-camera-controller.md): d3_UpdateCameraController is the per frame entry for player control of the town map camera. With a camera present and the game timer running it reads keyboard panning, mouse dragging and the height adjustment and stores the camera pose on the local player's entity. While the timer is paused or no camera exists it drops the pan flag and gives the mouse cursor back.
- [Scene context (universe) slot lifecycle](d3-scene-context.md): Tracks one of the 64 scene context slots in d3_Universes. A slot is created on first selection, becomes the current context, is parked when another slot is selected and is emptied again by d3_DisposeSceneContext. Every transition is one call of the listed function.
- [World and building view setup](d3-scene-view-context.md): The 3D view is prepared either for the town map or for a building. d3_ResetWorldSceneState sets up the town: player camera pose, all free characters visible, season textures, exterior lighting, floor fog clamp on. d3_UpdateBuildingView sets up a building or one of its rooms: lighting defaults, season, fog clamp off, furniture slot visibility, and only the characters that belong to the building are shown.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
