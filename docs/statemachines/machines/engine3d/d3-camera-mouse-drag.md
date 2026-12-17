# Middle button camera drag

Generated from [`data/engine3d/d3-camera-mouse-drag.json`](../../data/engine3d/d3-camera-mouse-drag.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Player camera controller](d3-camera-controller.md)

d3_UpdateCameraFromMouse turns mouse input into camera motion on the town map. Holding the middle button captures the cursor and drags the camera over the map; also holding the left button switches to turning the camera. The wheel changes the camera height. All of it is ignored while a scripted camera animation runs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-mouse-drag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 10 |  |

![Middle button camera drag](../../svg/engine3d/d3-camera-mouse-drag.svg)

```mermaid
stateDiagram-v2
    state "No drag" as s0
    state "Dragging the map" as s1
    state "Turning the camera" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: frame [animating]
    s0 --> s2: frame [middle && left]
    s0 --> s1: frame [middle]
    s1 --> s2: frame [middle && left]
    s2 --> s1: frame [middle && !left]
    s1 --> s0: frame [!middle]
    s2 --> s0: frame [!middle]
    s0 --> s0: frame
    s1 --> s1: frame
    s2 --> s2: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No drag | `0/0` | initial | The cursor moves freely. Only the mouse wheel affects the camera, by raising or lowering it. |  |
| Dragging the map | `pan 1 / orbit 0` | normal | The middle button is held. The cursor is captured and its movement slides the camera over the map, kept inside the scene bounds. |  |
| Turning the camera | `pan 1 / orbit 1` | normal | Middle and left buttons are held. Mouse movement turns the view instead of sliding it; the wheel height change is disabled. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `animating` | same state | A camera flight is in charge of the camera, so the player's mouse input is dropped for this frame. The drag flags keep their values. | `ret = 0`<br>returns `0` |  | `0x0052c07f` |
| 1 | No drag | frame | `middle && left` | Turning the camera | Both buttons went down in the same frame: the cursor is captured and the turn drag starts at once. | `cursor_bypass = 0` |  | `0x0052c154` |
| 2 | No drag | frame | `middle` | Dragging the map | The middle button was pressed. The cursor position is remembered and the cursor is taken away from the operating system so the drag has no screen limit. | `cursor_bypass = 0` |  | `0x0052c0ec` |
| 3 | Dragging the map | frame | `middle && left` | Turning the camera | The left button joins the middle button: the drag now turns the camera. |  |  | `0x0052c154` |
| 4 | Turning the camera | frame | `middle && !left` | Dragging the map | The left button was released while the middle one is still held: back to sliding the map. |  |  | `0x0052c211` |
| 5 | Dragging the map | frame | `!middle` | No drag | The middle button was released. The mouse limits are restored and the cursor is put back where the drag began. | `cursor_bypass = 1`<br>`ret = 0`<br>returns `0` | `io_SetMouseCursorPos` | `0x0052c2bd` |
| 6 | Turning the camera | frame | `!middle` | No drag | Releasing the middle button ends the turn drag as well; the orbit flag is cleared at 0x0052c2de. | `cursor_bypass = 1`<br>`ret = 0`<br>returns `0` | `io_SetMouseCursorPos` | `0x0052c2bd` |
| 7 | No drag | frame |  | No drag | No button drag. A turned wheel changes the camera height fraction between 0 and 1 and the new height is saved for the player. | `ret = 1` | `d3_SetCameraHeightFraction` | `0x0052c55f` |
| 8 | Dragging the map | frame |  | Dragging the map | The drag continues: the camera position follows the mouse and the moved flag (0x00774760) is raised at 0x0052c976. | `ret = 1` | `d3_SetNodePosition` | `0x0052c8b3` |
| 9 | Turning the camera | frame |  | Turning the camera | The turn drag continues: the camera rotation follows the mouse. | `ret = 1` | `d3_SetObjectRotation` `d3_WrapYawDelta` | `0x0052c44a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_UpdateCameraFromMouse() | Called from d3_UpdateCameraController once per frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `animating` | input | bool | 0 |  | d3_CameraAnimating: a camera flight or preset move is playing. |
| `middle` | input | bool | 0 |  | io_MiddleButtonHeld. |
| `left` | input | bool | 0 |  | io_LeftButtonHeld. |
| `cursor_bypass` | output | bool | 1 |  | CursorOsBypass: 0 while the game holds the cursor for the drag. |
| `ret` | output | int | 0 |  | Return value: nonzero when the camera moved, the wheel turned or a turn drag is active. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCameraFromMouse` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0052c060` | [`d3_UpdateCameraFromMouse.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraFromMouse.c) |

## Notes

- C status SIZE_MISMATCH in all editions (GOLD 0x00526d30, GOLDDETL 0x00514d80). Read from GOLDTL bytes: the early return at 0x0052c07f, pan flag 0x00774774 set at 0x0052c0ec with CursorOsBypass cleared at 0x0052c0f6, orbit flag 0x0077475c set at 0x0052c154 and cleared at 0x0052c211, pan end at 0x0052c2b3 to 0x0052c2de, the height call at 0x0052c55f and the moved flag at 0x0052c976.
- Unverified remainder: the motion arithmetic between 0x0052c308 and 0x0052c970 (drag scaling, yaw wrap, clamping against the scene bounds at +0xb0 of the scene) was read from the C text only. Which of the two drags slides and which turns is taken from the calls each branch makes (d3_SetNodePosition against d3_SetObjectRotation).
- The return value is moved flag - wheel up + wheel down + orbit flag (C line 355).
