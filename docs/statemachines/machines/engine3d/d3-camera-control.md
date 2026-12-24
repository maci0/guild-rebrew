# Camera animation ownership

Generated from [`data/engine3d/d3-camera-control.json`](../../data/engine3d/d3-camera-control.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md)

The world camera is either under player control or flying along a scripted transform animation. d3_ActiveCameraAnimation and d3_CameraAnimating mark the flight; edge scrolling and new flights are refused while it runs. d3_EndCameraAndUiMode ends a camera focus mode and sends the camera back to its stored place.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-control)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 11 | `d3_ActiveCameraAnimation, d3_CameraAnimating` |

Reviewed: a second reader compared every transition with the code.

![Camera animation ownership](../../svg/engine3d/d3-camera-control.svg)

```mermaid
stateDiagram-v2
    state "Player controls the camera" as s0
    state "Camera flight running" as s1
    state "Decide whether to fly back" as s2
    [*] --> s0
    s0 --> s1: transform-anim
    s1 --> s1: transform-anim
    s0 --> s1: level-key [key_ok && tilted]
    s0 --> s0: level-key [key_ok && !tilted]
    s0 --> s0: level-key
    s1 --> s1: level-key
    s1 --> s0: end-ui-mode [at_target]
    s1 --> s2: end-ui-mode
    s0 --> s2: end-ui-mode
    s2 --> s1: [nested ? ui_owner ∶ !at_stored]
    s2 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Player controls the camera |  | initial | No camera flight is active. Edge scrolling, arrow keys and height following move the camera. | [Camera edge scrolling and scroll cursor](d3-camera-edge-pan.md) |
| Camera flight running |  | normal | The camera follows a two keyframe spline track to a target position and rotation. The player cannot scroll, and a second flight request for the camera is refused. |  |
| Decide whether to fly back |  | choice | A focus mode ended without the camera being exactly at its stored place; the loop nesting decides whether a return flight starts. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Player controls the camera | transform-anim |  | Camera flight running | A flight to the given position and rotation starts: a track with a zero first keyframe and the target as second, spline, last pass and running bits set. Both camera flags are set because the object is the active camera. |  | `d3_CreateObjectAnimation` | `StartObjectTransformAnimation:30` |
| 1 | Camera flight running | transform-anim |  | Camera flight running | A flight is already running for the camera, so the new request returns 0 and changes nothing. |  |  | `StartObjectTransformAnimation:7` |
| 2 | Player controls the camera | level-key | `key_ok && tilted` | Camera flight running | The player pressed '1' in the world view: the camera keeps its position and flies to a rotation whose +0x88 component is 0 (duration argument 0x1e, flag argument 0x28). The tutorial is told about input 0x16. |  | `d2_DispatchTutorialInput` `d3_AnimateObjectTransform` `d3_AnimateObjectToTransform` `d3_CreateObjectAnimation` | `d3_HandleCameraLevelKey:14` |
| 3 | Player controls the camera | level-key | `key_ok && !tilted` | Player controls the camera | The player pressed '1' but the camera is already level: the tutorial is still told about input 0x16, the camera does not move. |  | `d2_DispatchTutorialInput` | `d3_HandleCameraLevelKey:7` |
| 4 | Player controls the camera | level-key |  | Player controls the camera | Another key, no camera or a different screen: nothing happens. |  |  | `d3_HandleCameraLevelKey:5` |
| 5 | Camera flight running | level-key |  | Camera flight running | The key handler does not test the flight flags itself: on '1' it still tells the tutorial about input 0x16, but d3_AnimateObjectToTransform refuses a new move of the active camera while a flight runs and returns 0, so the running flight goes on. |  | `d2_DispatchTutorialInput` `d3_AnimateObjectTransform` `d3_AnimateObjectToTransform` | `d3_AnimateObjectToTransform:22` |
| 6 | Camera flight running | end-ui-mode | `at_target` | Player controls the camera | The running flight was already heading for the stored place, so it is cut short: the track is freed, the camera is put exactly on the stored position and target rotation, and a selected item is deselected. |  | `d3_FreeObjectAnimation` `d3_SetNodePosition` `d3_SetObjectRotation` `sv_ResetSelectionState` | `d3_EndCameraAndUiMode:8` |
| 7 | Camera flight running | end-ui-mode |  | Decide whether to fly back | A flight to some other place is cancelled where it is and both flags are cleared. |  | `d3_FreeObjectAnimation` | `d3_EndCameraAndUiMode:18` |
| 8 | Player controls the camera | end-ui-mode |  | Decide whether to fly back | No flight was running; the function goes on to check whether the camera has to return. |  |  | `d3_EndCameraAndUiMode:22` |
| 9 | Decide whether to fly back | automatic | `nested ? ui_owner : !at_stored` | Camera flight running | The camera flies back to the stored transform over d3_CameraAnimDuration. The scene object the camera was focused on gets its callback at +0x18c with code 3 and is forgotten, and a selected item is deselected. Inside a nested dialog loop this happens only when that loop owns the camera focus. |  | `d3_AnimateCameraToStoredTransform` `d3_AnimateObjectToTransform` `d3_CreateObjectAnimation` `sv_ResetSelectionState` | `d3_EndCameraAndUiMode:24` |
| 10 | Decide whether to fly back | automatic |  | Player controls the camera | The camera is already at its stored place, or a nested loop that does not own the focus is closing. Only a selected item is deselected. |  | `sv_ResetSelectionState` | `d3_EndCameraAndUiMode:52` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `transform-anim` | StartObjectTransformAnimation(active camera, ...) | Game code asks for a camera flight to a position and rotation, for example to focus a building or person. |
| `level-key` | d3_HandleCameraLevelKey() | The per-frame key check of the world view runs. |
| `end-ui-mode` | d3_EndCameraAndUiMode() | A dialog or focus mode that moved the camera closes and gives the camera back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `at_target` | input | bool | 0 |  | d3_CameraTargetPos equals d3_SavedCameraPos within 0.1. |
| `nested` | input | bool | 0 |  | main_FrameLoopDepth is above main_BaseFrameLoopDepth: a dialog or menu loop runs on top of the world loop. |
| `ui_owner` | input | bool | 1 |  | d2_CameraUiFrameLoopDepth is at or above the current loop depth minus the pending dialog close. |
| `at_stored` | input | bool | 0 |  | Camera position and rotation already equal the stored transform within 0.1. |
| `key_ok` | input | bool | 1 |  | Last key scancode is '1', a camera exists and the world HUD loop is the active frame handler. |
| `tilted` | input | bool | 1 |  | The camera rotation component at +0x88 differs from 0 by more than 0.1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `StartObjectTransformAnimation` | C source | RELOC | GOLDTL `0x00412d30` | [`StartObjectTransformAnimation.c`](../../../../src/Develop/Units/d3/StartObjectTransformAnimation.c) |
| `d3_EndCameraAndUiMode` | C source | RELOC | GOLDTL `0x00532ef0` | [`d3_EndCameraAndUiMode.c`](../../../../src/Develop/Units/d3/d3_EndCameraAndUiMode.c) |
| `d3_HandleCameraLevelKey` | C source | RELOC | GOLDTL `0x0059a2a0` | [`d3_HandleCameraLevelKey.c`](../../../../src/Develop/Units/d3/d3_HandleCameraLevelKey.c) |
| `d3_AnimateCameraToStoredTransform` | C source | RELOC | GOLDTL `0x0052d820` | [`d3_AnimateCameraToStoredTransform.c`](../../../../src/Develop/Units/d3/d3_AnimateCameraToStoredTransform.c) |
| `d3_AnimateObjectTransform` | C source | RELOC | GOLDTL `0x00412cf0` | [`d3_AnimateObjectTransform.c`](../../../../src/Develop/Units/d3/d3_AnimateObjectTransform.c) |
| `d3_AnimateObjectToTransform` | C source | RELOC | GOLDTL `0x00412b10` | [`d3_AnimateObjectToTransform.c`](../../../../src/Develop/Units/d3/d3_AnimateObjectToTransform.c) |

## Sub-machines

- [Camera edge scrolling and scroll cursor](d3-camera-edge-pan.md): d3_PanCameraFromInput runs every world frame. The mouse at a screen edge or corner, or an arrow key, picks a scroll direction, sets the matching scroll cursor (d2_CursorStateId 1 to 8) and accelerates the pan velocity; without input the velocity decays to 0.

## Notes

- d3_AnimateObjectTransform and d3_AnimateCameraToStoredTransform both forward to d3_AnimateObjectToTransform (GOLDTL 0x00412b10, RELOC). It does not call StartObjectTransformAnimation but has the same steps: it returns 0 when d3_CameraAnimating is set and the object is the active camera (d3_AnimateObjectToTransform:22), turns the object at once to the wrapped target rotation when flag 8 is given (d3_AnimateObjectToTransform:76), records the camera target in d3_CameraTargetPos and g_14ce890, creates the two keyframe track, and for the active camera sets d3_CameraAnimating, d3_ActiveCameraAnimation and bit 0x08 of byte +0x2d of the track (d3_AnimateObjectToTransform:105-107).
- The normal end of a flight is in d3_UpdateCameraAnimAndSunRays (frees the track and clears both flags once track byte +0x2d has mask 0x20), modelled in d3-camera-animation together with d3_StartCameraFlight, d3_StopCameraFlight and d3_RemoveCameraAnim. Other code also clears both flags and is not modelled here: d3_FocusCameraOnEntity, d3_SnapCameraToEntity, d3_AnimateCameraToObject, d3_UpdateCameraAtScreenEdges, d2_UpdateBuildingCameraAndUi, cut_CleanupCutscene, ch_AnimateCameraView, gm_ShutdownGameRuntime and d2_RunParentProfessionSelection (found by grep).
- main_RunFrameLoop:328,361 also test d3_ActiveCameraAnimation before handling world clicks (seen by grep only).
