# Debug object mouse drag

Generated from [`data/engine3d/d3-debug-object-drag.json`](../../data/engine3d/d3-debug-object-drag.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

Developer tool: with a debug node selected (d3_DebugSelectedNode), holding the left mouse button rotates it and holding the right button moves it, relative to the debug camera chosen by d3_DebugLightAxisMode. Each button has a drag flag. The first held frame only records the cursor, later frames apply the cursor delta. Releasing a button ends the drag and recomputes the scene lighting.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-debug-object-drag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 10 | `d3_DebugObjLeftDragActive, d3_DebugObjRightDragActive` |

Reviewed: a second reader compared every transition with the code.

![Debug object mouse drag](../../svg/engine3d/d3-debug-object-drag.svg)

```mermaid
stateDiagram-v2
    state "No drag" as s0
    state "Left drag∶ rotate" as s1
    state "Right drag∶ move" as s2
    state "Both drags" as s3
    state "Release check" as s4
    [*] --> s0
    s0 --> s4: frame [selected && left_held && right_held]
    s0 --> s4: frame [selected && left_held]
    s0 --> s4: frame [selected && right_held]
    s1 --> s4: frame [selected]
    s2 --> s4: frame [selected]
    s3 --> s4: frame [selected]
    s4 --> s0: [(!left || left_up) && (!right || right_up)]
    s4 --> s2: [right && (!left || left_up)]
    s4 --> s1: [left && (!right || right_up)]
    s4 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No drag |  | initial | No mouse button drag is in progress. |  |
| Left drag: rotate | `left == 1` | normal | The left button is held. Cursor movement turns the selected node. |  |
| Right drag: move | `right == 1` | normal | The right button is held. Cursor movement shifts the selected node. |  |
| Both drags | `left == 1 && right == 1` | normal | Both buttons are held, so the node is turned and shifted at once. |  |
| Release check |  | choice | After the transform step the releases are processed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No drag | frame | `selected && left_held && right_held` | Release check | Both buttons went down. The cursor position is recorded as the drag origin and nothing moves yet. | `left = 1`<br>`right = 1` |  | `0x004496e8` |
| 1 | No drag | frame | `selected && left_held` | Release check | The left button went down. The cursor position is recorded as the drag origin. | `left = 1` |  | `0x004496e8` |
| 2 | No drag | frame | `selected && right_held` | Release check | The right button went down. The cursor position is recorded as the drag origin. | `right = 1` |  | `0x004497ea` |
| 3 | Left drag: rotate | frame | `selected` | Release check | While the left button is still held, the cursor delta, scaled to pi per screen width or height, rotates the node; a frame with the flag set but the button up applies nothing. The three fixed view cameras and nodes without the field +0x218 cannot be rotated. | `right = right_held ? 1 : right` | `d3_StepObjectBasisTransform` `d3_SetObjectRotation` | `d3_HandleDebugObjectInput:51` |
| 4 | Right drag: move | frame | `selected` | Release check | While the right button is still held, the cursor delta moves the node; a frame with the flag set but the button up applies nothing. Faster mouse movement is amplified up to three times. | `left = left_held ? 1 : left` | `d3_StepObjectBasisTransform` `d3_SetNodePosition` | `d3_HandleDebugObjectInput:81` |
| 5 | Both drags | frame | `selected` | Release check | Rotation and movement are applied in one transform step. |  | `d3_StepObjectBasisTransform` `d3_SetNodePosition` `d3_SetObjectRotation` | `d3_HandleDebugObjectInput:166` |
| 6 | Release check | automatic | `(!left \|\| left_up) && (!right \|\| right_up)` | No drag | Every active drag ended. The lighting is recomputed once per released button so the moved node is lit correctly. | `left = 0`<br>`right = 0` | `UpdateSceneLighting` `d3_HandleDebugCameraHotkeys` | `0x00449a3b` |
| 7 | Release check | automatic | `right && (!left \|\| left_up)` | Right drag: move | Only the right drag continues. If the left button was released the lighting is recomputed. | `left = 0` | `UpdateSceneLighting` `d3_HandleDebugCameraHotkeys` | `0x00449a3b` |
| 8 | Release check | automatic | `left && (!right \|\| right_up)` | Left drag: rotate | Only the left drag continues. If the right button was released the lighting is recomputed. | `right = 0` | `UpdateSceneLighting` `d3_HandleDebugCameraHotkeys` | `0x00449a63` |
| 9 | Release check | automatic |  | Both drags | Both buttons are still down. |  | `d3_HandleDebugCameraHotkeys` | `d3_HandleDebugObjectInput:187` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_HandleDebugObjectInput() | One input frame of the debug tools. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `selected` | input | bool | 1 |  | d3_DebugSelectedNode is not 0. |
| `left_held` | input | bool | 0 |  | io_LeftButtonHeld. |
| `right_held` | input | bool | 0 |  | io_RightButtonHeld. |
| `left_up` | input | bool | 0 |  | io_LeftButtonClicked: the left button was released in this frame. |
| `right_up` | input | bool | 0 |  | io_RightButtonReleased. |
| `left` | internal | bool | 0 |  | d3_DebugObjLeftDragActive (GoldTL 0x6b85b8). |
| `right` | internal | bool | 0 |  | d3_DebugObjRightDragActive (GoldTL 0x6b85bc). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_HandleDebugObjectInput` | native disassembly | RELOC | GOLDTL `0x00449630` | [`d3_debug_object_input.c`](../../../../src/Develop/Units/d3/d3_debug_object_input.c) |
| `d3_SelectDebugLightAxis` | C source | RELOC | GOLDTL `0x00449600` | [`d3_debug_object_input.c`](../../../../src/Develop/Units/d3/d3_debug_object_input.c) |

## Notes

- Read from GoldTL 0x00449630 in full: the four flag writes, both UpdateSceneLighting(1) calls and the transform math agree with d3_HandleDebugObjectInput: rotation delta = cursor delta / screen size * pi (0x006628fc), move scale = min(3.0, (|delta| + 1) * 30 / screen size) times 256 horizontally and -256 vertically (0x00662d00, 0x00662cfc), and the same axis selection by Shift (0x014cf72a) and Control (0x014cf71d). GOLDTL never calls this function (no reference or stored pointer to 0x00449630 in the image).
- A drag flag is cleared only by the release event of its button, not by the button no longer being held.
- Modifier keys choose the axes: for most nodes Shift maps horizontal rotation to the Y axis and Control to the X axis, both with the vertical move on Z. The camera d3_MegaCamera uses its own mapping (d3_HandleDebugObjectInput:113-128).
- d3_DebugMouseAxisXEnabled and d3_DebugMouseAxisYEnabled can lock one cursor axis.
- d3_SelectDebugLightAxis maps mode 1, 2, 3 to the top, front and side view cameras and anything else to d3_MegaCamera.
- Without a selected node the function returns 0 before any of this and also skips the camera hotkeys.
- Only GOLDTL has rows for d3_HandleDebugObjectInput (0x00449630) and d3_SelectDebugLightAxis (0x00449600).
