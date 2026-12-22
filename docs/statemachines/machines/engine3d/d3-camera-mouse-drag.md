# Right button camera drag

Generated from [`data/engine3d/d3-camera-mouse-drag.json`](../../data/engine3d/d3-camera-mouse-drag.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Player camera controller](d3-camera-controller.md)

d3_UpdateCameraFromMouse turns mouse input into camera motion on the town map. Holding the right button captures the cursor and drags the camera over the map; also holding the left button switches to turning the camera, where vertical mouse movement raises and tilts it and horizontal movement turns it. Otherwise the wheel changes the camera height. All of it is ignored while a scripted camera animation runs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-mouse-drag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Right button camera drag](../../svg/engine3d/d3-camera-mouse-drag.svg)

```mermaid
stateDiagram-v2
    state "No drag" as s0
    state "Dragging the map" as s1
    state "Turning the camera" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: frame [animating]
    s0 --> s2: frame [right_drag && left]
    s0 --> s1: frame [right_drag]
    s1 --> s2: frame [right_drag && left]
    s2 --> s1: frame [right_drag && !left]
    s1 --> s0: frame [!right_drag]
    s2 --> s0: frame [!right_drag]
    s0 --> s0: frame
    s1 --> s1: frame
    s2 --> s2: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No drag | `0/0` | initial | The cursor moves freely. Only the mouse wheel affects the camera, by raising or lowering it. |  |
| Dragging the map | `pan 1 / orbit 0` | normal | The right button is held. The cursor is captured and its movement slides the camera over the map, kept inside the scene bounds. |  |
| Turning the camera | `pan 1 / orbit 1` | normal | Right and left buttons are held. Horizontal mouse movement turns the view (yaw), vertical movement and the wheel raise and tilt the camera together; the normal wheel height step is skipped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `animating` | same state | A camera flight is in charge of the camera, so the player's mouse input is dropped for this frame. The drag flags keep their values. | `ret = 0`<br>returns `0` |  | `0x0052c07f` |
| 1 | No drag | frame | `right_drag && left` | Turning the camera | Both buttons went down in the same frame: the cursor is captured and the turn drag starts at once. | `cursor_bypass = 0` |  | `0x0052c154` |
| 2 | No drag | frame | `right_drag` | Dragging the map | The right button was pressed. The cursor position is remembered and the cursor is taken away from the operating system so the drag has no screen limit. | `cursor_bypass = 0` |  | `0x0052c0ec` |
| 3 | Dragging the map | frame | `right_drag && left` | Turning the camera | The left button joins the right button: the drag now turns the camera. |  |  | `0x0052c154` |
| 4 | Turning the camera | frame | `right_drag && !left` | Dragging the map | The left button was released while the right one is still held: back to sliding the map. |  |  | `0x0052c211` |
| 5 | Dragging the map | frame | `!right_drag` | No drag | The right button was released. The mouse limits are restored and the cursor is put back where the drag began. | `cursor_bypass = 1`<br>`ret = 0`<br>returns `0` | `io_SetMouseCursorPos` | `0x0052c2bd` |
| 6 | Turning the camera | frame | `!right_drag` | No drag | Releasing the right button ends the turn drag as well; the orbit flag is cleared at 0x0052c2de. | `cursor_bypass = 1`<br>`ret = 0`<br>returns `0` | `io_SetMouseCursorPos` | `0x0052c2bd` |
| 7 | No drag | frame |  | No drag | No button drag. A turned wheel changes the camera height fraction between 0 and 1 and the new height is saved for the player. The return value is the sticky moved flag adjusted by the wheel counts. |  | `d3_SetCameraHeightFraction` | `0x0052c55f` |
| 8 | Dragging the map | frame |  | Dragging the map | The drag continues: the mouse offset since the last frame, scaled by the scroll speed option times 2/33, is turned into a ground plane move along the camera's heading and clamped 20 cells inside the scene grid at +0xb0 of the scene. A turned wheel also steps the height fraction by 0.1 per notch during the slide (0x0052c4e9 onward, C lines 246 to 267). The moved flag (0x00774760) is raised at 0x0052c976. | `ret = 1` | `d3_SetCameraHeightFraction` `D3DXMatrixTranspose` `d3_WrapYawDelta` `CompareVector3WithinTolerance` `d3_SetNodePosition` `gm_GetEntityTableEntry` | `0x0052c8b3` |
| 9 | Turning the camera | frame |  | Turning the camera | The turn drag continues: the yaw follows the horizontal mouse offset from the anchor (0.0035 radian per pixel), height and pitch fractions follow the vertical offset plus 5 per wheel notch (0.0015 per pixel). The new transform is applied and stored in the local player's record when it differs from the current one. | `ret = 1` | `CompareVector3WithinTolerance` `d3_SetNodePosition` `d3_SetObjectRotation` `gm_GetEntityTableEntry` | `0x0052c44a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_UpdateCameraFromMouse() | Called from d3_UpdateCameraController once per frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `animating` | input | bool | 0 |  | d3_CameraAnimating: a camera flight or preset move is playing. |
| `right_drag` | input | bool | 0 |  | io_MiddleButtonHeld (0x14ce8e8), the right button drag latch. |
| `left` | input | bool | 0 |  | io_LeftButtonHeld. |
| `cursor_bypass` | output | bool | 1 |  | CursorOsBypass: 0 while the game holds the cursor for the drag. |
| `ret` | output | int | 0 |  | Return value: moved flag - wheel up + wheel down + orbit flag. The moved flag 0x00774760 is set by every pan frame and nothing clears it, so after the first pan it stays 1 for the rest of the session. d3_UpdateCameraController ignores the value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCameraFromMouse` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0052c060` | [`d3_UpdateCameraFromMouse.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraFromMouse.c) |

## Notes

- C status SIZE_MISMATCH in all editions (GOLD 0x00526d30, GOLDDETL 0x00514d80). Read from GOLDTL bytes: the early return at 0x0052c07f, pan flag 0x00774774 set at 0x0052c0ec with CursorOsBypass cleared at 0x0052c0f6, orbit flag 0x0077475c set at 0x0052c154 and cleared at 0x0052c211, pan end at 0x0052c2b3 to 0x0052c2de, the height call at 0x0052c55f and the moved flag at 0x0052c976.
- The motion arithmetic from 0x0052c308 to 0x0052c976 was compared with d3_UpdateCameraFromMouse.c:206 to 353 instruction by instruction and agrees, including the constants 5.0 (0x00662a98), 0.0015 (0x00665e04), 0.0035 (0x00665e00), 0.1 (0x00662a3c), 2/33 (0x00665df8) and 20.0 (0x0066430c) and the tolerances 0.1 and 0.001. The both-buttons branch calls d3_SetNodePosition and d3_SetObjectRotation (0x0052c439, 0x0052c44a) and changes yaw, pitch and height; the right-button-only branch calls only d3_SetNodePosition (0x0052c8b3) and slides the camera. The z clamp keeps z at or above the far bound ((cells - 20) * +0x18) and below the near bound (20 * +0x18) as written (0x0052c87b to 0x0052c89f), which is a clamp only when the cell size +0x18 is negative; the value of +0x18 was not read.
- The return value is moved flag - wheel up + wheel down + orbit flag (C line 355).
- The flag read here, 0x14ce8e8 (C name io_MiddleButtonHeld), is the right button drag latch: io_UpdateMouseClickState sets its source (input state index 10, 0x14ce948) while DirectInput button 1 (the right button, swapped with the left when 0x6b5c94 is set) is down for more than 0x0f ticks or has moved more than 3 pixels (0x00411d2a, 0x00411d6b), and io_PopQueuedInputState copies it to 0x14ce8e8 (0x00412709). The middle button (DirectInput button 2) feeds state indices 12 to 15 only.
