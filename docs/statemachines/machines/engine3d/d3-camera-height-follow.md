# Camera height following the terrain

Generated from [`data/engine3d/d3-camera-height-follow.json`](../../data/engine3d/d3-camera-height-follow.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md)

d3_AdjustCameraHeight keeps the camera at its chosen height above the averaged terrain. Each call moves it 1/15 of the remaining difference, at most 10 units, and stops inside a 5 unit dead band.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-height-follow)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 5 | `d3_CameraHeightStep` |

Reviewed: a second reader compared every transition with the code.

![Camera height following the terrain](../../svg/engine3d/d3-camera-height-follow.svg)

```mermaid
stateDiagram-v2
    state "Height settled" as s0
    state "Height adjusting" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: adjust [has_camera && (diff ＞ 5 || diff ＜ -5) && !anima…]
    any_state --> s1: adjust [has_camera && (diff ＞ 5 || diff ＜ -5) && animat…]
    any_state --> s0: adjust [has_camera]
    s0 --> s0: adjust
    s1 --> s1: adjust
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Height settled |  | initial | The camera is within 5 units of the wanted height; d3_CameraHeightStep is 0. |  |
| Height adjusting |  | normal | The camera rises or sinks toward the wanted height, which the player sees as a smooth glide over hills or after zooming. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | adjust | `has_camera && (diff > 5 \|\| diff < -5) && !animating` | Height adjusting | The difference is outside the dead band and no camera flight runs: the camera is moved up or down by the step and the step is stored. | `height_step = diff / 15 > 10 ? 10 : (diff / 15 < -10 ? -10 : diff / 15)` | `d3_SampleAverageTerrainHeight` `d3_SetNodePosition` | `d3_AdjustCameraHeight.c:45` |
| 1 | any state | adjust | `has_camera && (diff > 5 \|\| diff < -5) && animating` | Height adjusting | Outside the dead band while a camera flight runs: the flight keeps control of the position, only the step is recorded. | `height_step = diff / 15 > 10 ? 10 : (diff / 15 < -10 ? -10 : diff / 15)` | `d3_SampleAverageTerrainHeight` | `d3_AdjustCameraHeight.c:61` |
| 2 | any state | adjust | `has_camera` | Height settled | Close enough: the step is zeroed and the camera is left alone. | `height_step = 0` | `d3_SampleAverageTerrainHeight` | `d3_AdjustCameraHeight.c:67` |
| 3 | Height settled | adjust |  | Height settled | Without a camera the function does nothing. |  |  | `d3_AdjustCameraHeight.c:40` |
| 4 | Height adjusting | adjust |  | Height adjusting | Without a camera the function does nothing and the last step value stays. |  |  | `d3_AdjustCameraHeight.c:40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `adjust` | d3_AdjustCameraHeight() | Once per world frame the camera height is compared with the terrain below it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_camera` | input | bool | 1 |  | d3_ActiveCamera is set. |
| `diff` | input | int | 0 | -1000..1000 | Wanted height minus current height: terrain average + min + (max - min) * height fraction - (camera +0x7c + camera y). |
| `animating` | input | bool | 0 |  | d3_ActiveCameraAnimation is nonzero. |
| `height_step` | output | int | 0 | -10..10 | d3_CameraHeightStep (a float in the game). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_AdjustCameraHeight` | C source | RELOC | GOLDTL `0x0052ad70` | [`d3_AdjustCameraHeight.c`](../../../../src/Develop/Units/d3/d3_AdjustCameraHeight.c) |
