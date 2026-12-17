# Scene editor free camera input

Generated from [`data/engine3d/d3-free-camera-input.json`](../../data/engine3d/d3-free-camera-input.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Player camera controller](d3-camera-controller.md)

d3_UpdateFreeCameraInput lets the built-in scene editor move the selected debug node with the mouse. A left drag rotates it, a right drag moves it and the wheel pushes it along its view axis. During a drag the cursor is captured, and it is released when the buttons are up.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-free-camera-input)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Scene editor free camera input](../../svg/engine3d/d3-free-camera-input.svg)

```mermaid
stateDiagram-v2
    state "No drag" as s0
    state "Rotating node" as s1
    state "Moving node" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: frame [!has_node]
    any_state --> s1: frame [left && rotatable]
    any_state --> s2: frame [right]
    any_state --> s0: frame [!left && !right]
    any_state --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No drag |  | initial | No button is held or nothing is selected. The cursor is free and only the wheel can move the node. |  |
| Rotating node |  | normal | Left drag: mouse movement turns the selected camera or model about its own axes. |  |
| Moving node |  | normal | Right drag: mouse movement shifts the selected node in the plane of the view. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `!has_node` | No drag | Nothing is selected in the editor, which is always the case in normal play, so the routine returns 0 at once. CursorOsBypass is not touched, so a drag interrupted by losing the selection leaves the cursor captured. |  |  | `0x00449147` |
| 1 | any state | frame | `left && rotatable` | Rotating node | The left button is held on a node that may be turned. The cursor is captured and the node rotates with the mouse. The frame of the press itself only records the anchor. With both buttons held the right drag is applied in the same frame as well. | `cursor_bypass = 0` | `d2_ToggleMouseClipBounds` `d3_StepObjectBasisTransform` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x0044923f` |
| 2 | any state | frame | `right` | Moving node | The right button is held. The cursor is captured and the node is dragged. | `cursor_bypass = 0` | `d2_ToggleMouseClipBounds` `d3_StepObjectBasisTransform` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00449311` |
| 3 | any state | frame | `!left && !right` | No drag | Both buttons are up: the cursor is released again and put back at its position. A wheel turn or the Tab key still moves the node through d3_StepObjectBasisTransform. | `cursor_bypass = 1` | `d2_ToggleMouseClipBounds` `io_SetMouseCursorPos` | `0x00449455` |
| 4 | any state | frame |  | No drag | Only the left button is held, on a fixed editor camera or a node of another kind: nothing is rotated and the cursor keeps its current capture state. |  |  | `0x0044943b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_UpdateFreeCameraInput() | Per frame call while the editor is active. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_node` | input | bool | 1 |  | d3_DebugSelectedNode is not null. |
| `left` | input | bool | 0 |  | Left button held. |
| `right` | input | bool | 0 |  | Right button held. |
| `rotatable` | input | bool | 1 |  | The node kind is 1 to 4 and the node is not one of the fixed top, front or side editor cameras. |
| `cursor_bypass` | output | bool | 1 |  | CursorOsBypass. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateFreeCameraInput` | native disassembly | NEAR_MATCHING | GOLDTL `0x00449130` | [`d3_UpdateFreeCameraInput.c`](../../../../src/Develop/Units/d3/d3_UpdateFreeCameraInput.c) |
| `d3_StepObjectBasisTransform` | C source | SIZE_MISMATCH | GOLDTL `0x00448cc0` | [`d3_StepObjectBasisTransform.c`](../../../../src/Develop/Units/d3/d3_StepObjectBasisTransform.c) |

## Notes

- C status NEAR_MATCHING; only a GOLDTL address is listed. Read from bytes: the selected node test, CursorOsBypass cleared at 0x0044923f (left drag) and 0x00449311 (right drag) and set at 0x00449455.
- The whole GOLDTL body 0x00449130 to 0x004495f2 was read against d3_UpdateFreeCameraInput.c: the wheel branch (rotate z +100 or -100 from 0x00662cf8, 0x0044948c), the Tab key (adds 0x28 to rotate y), the modifier axis selection and the delta scaling agree. d3_StepObjectBasisTransform (0x00448cc0, SIZE_MISMATCH, 1111 bytes) was scanned: it writes no global (its only absolute operands are reads of 0x006b8484, 0x006b85a0 and float constants) and calls only CompareVector3WithinTolerance, d3_ComposeObserverMatrix, D3DXMatrixTranspose, d3_WrapYawDelta, d3_BuildEulerRotationMatrix, two math helpers at 0x005eb970 and d3_MatrixToEulerAngles, so it keeps no state; its arithmetic was not compared with the C. GOLDTL never calls d3_UpdateFreeCameraInput (no reference or stored pointer to 0x00449130).
- The three fixed cameras are the top, front and side views of the four pane layout in d3-render-scene-cameras.
- After the input, a left click or a right button release calls UpdateSceneLighting(0), and d3_HandleDebugCameraHotkeys runs every frame with a node selected (0x004495ac, 0x004495c2, 0x004495cf).
- d3_UpdateFreeCameraInput (0x00449130) has no call, jump or data reference in GoldTL (byte scan; a computed pointer is not ruled out), so it is probably unused in the shipped game.
