# Scripted camera animation

Generated from [`data/engine3d/d3-camera-animation.json`](../../data/engine3d/d3-camera-animation.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Player camera controller](d3-camera-controller.md)

A cutscene or script can take the camera away from the player by attaching an animation to it. d3_CameraAnimating is set while it plays, which blocks mouse control, and d3_UpdateCameraAnimAndSunRays frees the animation and returns control when it has finished.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-animation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Scripted camera animation](../../svg/engine3d/d3-camera-animation.svg)

```mermaid
stateDiagram-v2
    state "Player control" as s0
    state "Animation playing" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: start-anim
    s1 --> s1: start-anim
    s0 --> s1: start-flight [waypoints_found]
    s0 --> s0: start-flight
    s1 --> s1: start-flight
    s1 --> s0: frame [finished]
    s1 --> s1: frame
    s0 --> s0: frame
    any_state --> s0: stop
    any_state --> s0: preset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Player control | `0` | initial | No scripted animation owns the camera. The player can move it. |  |
| Animation playing | `1` | normal | The camera follows a scripted path. Mouse dragging and the wheel are ignored until it ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Player control | start-anim |  | Animation playing | A timed move to a target pose begins. Mask 8 of the animation byte +0x2d is set on the new record (d3_StartCameraAnimation:44); its meaning was not traced. | `animating = 1` | `d3_CreateObjectAnimation` | `d3_StartCameraAnimation:42` |
| 1 | Animation playing | start-anim |  | Animation playing | A new move replaces the one that was playing. | `animating = 1` | `d3_CreateObjectAnimation` | `d3_StartCameraAnimation:42` |
| 2 | Player control | start-flight | `waypoints_found` | Animation playing | A script starts a camera flight through a variable number of named waypoints (one key each), used for cutscenes and establishing shots. | `animating = 1`<br>`ret = 1` | `d3_FindSceneObject` `d3_CreateObjectAnimation` | `d3_StartCameraFlight:179` |
| 3 | Player control | start-flight |  | Player control | A waypoint name does not exist in this scene, so the flight is refused and the script is told. | `ret = 0`<br>returns `0` |  | `d3_StartCameraFlight:137` |
| 4 | Animation playing | start-flight |  | Animation playing | A flight is refused while another camera animation is still playing. | `ret = 0`<br>returns `0` |  | `d3_StartCameraFlight:34` |
| 5 | Animation playing | frame | `finished` | Player control | The animation reached its last key. It is freed and the player gets the camera back. | `animating = 0` | `d3_FreeObjectAnimation` | `d3_UpdateCameraAnimAndSunRays:5` |
| 6 | Animation playing | frame |  | Animation playing | The animation is still running; the flag is refreshed every frame. | `animating = 1` |  | `d3_UpdateCameraAnimAndSunRays:4` |
| 7 | Player control | frame |  | Player control | No animation is registered, so there is nothing to check. |  |  | `d3_UpdateCameraAnimAndSunRays:3` |
| 8 | any state | stop |  | Player control | The animation is cancelled and the player regains control at once. | `animating = 0` | `d3_FreeObjectAnimation` | `d3_RemoveCameraAnim:5` |
| 9 | any state | preset |  | Player control | An edge view change frees any running animation and clears the flag. Its own short move is not registered as the active camera animation, so the mouse is not blocked by it. | `animating = 0` | `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0052b1e3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start-anim` | d3_StartCameraAnimation() | Game code moves the camera to a target pose over time. |
| `start-flight` | d3_StartCameraFlight() | Script commands CameraFlight, NewCameraFlight and CameraFlightEnhanced fly the camera between named waypoints. |
| `frame` | d3_UpdateCameraAnimAndSunRays() | Per frame check of the running animation. |
| `stop` | d3_RemoveCameraAnim() / d3_StopCameraFlight() | The animation is cancelled, for example when a cutscene is skipped. |
| `preset` | Edge view change | d3_UpdateCameraAtScreenEdges replaces any running animation by its own short move. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `waypoints_found` | input | bool | 1 |  | d3_StartCameraFlight found the named waypoint objects in the scene. |
| `finished` | input | bool | 0 |  | Mask 0x20 of byte +0x2d of the animation record: the animation reached its end. |
| `animating` | output | bool | 0 |  | d3_CameraAnimating. |
| `ret` | output | int | 0 |  | Return value of d3_StartCameraFlight. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_StartCameraAnimation` | C source | RELOC | GOLDTL `0x00412900` | [`d3_StartCameraAnimation.c`](../../../../src/Develop/Units/d3/d3_StartCameraAnimation.c) |
| `d3_StartCameraFlight` | C source | RELOC | GOLDTL `0x00414d20` | [`d3_StartCameraFlight.c`](../../../../src/Develop/Units/d3/d3_StartCameraFlight.c) |
| `d3_UpdateCameraAnimAndSunRays` | C source | RELOC | GOLDTL `0x00413380` | [`d3_UpdateCameraAnimAndSunRays.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraAnimAndSunRays.c) |
| `d3_StopCameraFlight` | C source | RELOC | GOLD `0x0040eea0` | [`d3_StopCameraFlight.c`](../../../../src/Develop/Units/d3/d3_StopCameraFlight.c) |
| `d3_RemoveCameraAnim` | C source | RELOC | GOLDTL `0x0040fdb0` | [`d3_RemoveCameraAnim.c`](../../../../src/Develop/Units/d3/d3_RemoveCameraAnim.c) |
| `d3_UpdateCameraAtScreenEdges` | native disassembly | RELOC | GOLDTL `0x0052ae80` | [`d3_UpdateCameraAtScreenEdges.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraAtScreenEdges.c) |

## Notes

- d3_StartCameraFlight (GOLDTL 0x00414d20 is now RELOC; GOLDDETL twin 0x004132d0). The GOLDTL bytes 0x00414d20 to 0x00414faa were read in full and agree with d3_StartCameraFlight: return 0 when already animating (0x00414d41), return 0 when a non-empty waypoint name is not found (0x00414e38), flags byte 1 |= 0x1c and byte 8 |= 0x02, one key per found waypoint whose object has bit 0x40 of +0x214, holding its position (+0x5c) and rotation (+0x90) minus those of the camera (+0x4c, +0x84), each key lasting duration / waypoint count, a terminating key of length 0, then the registration at 0x00414f86 and the flag at 0x00414f93. With no non-empty waypoint name the division at 0x00414e59 divides by 0.
- d3_StopCameraFlight is the GOLD name (0x0040eea0) and d3_RemoveCameraAnim the GOLDTL and GOLDDETL name (0x0040fdb0, 0x0040ebb0) of the same 27 byte function.
- d3_UpdateCameraAnimAndSunRays also updates the sun ray object (SonnenstrahlenObjekt) when it belongs to the active scene (d3_UpdateCameraAnimAndSunRays:11); see d3-sun-rays-window.
