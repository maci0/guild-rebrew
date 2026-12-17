# Middle button drag latch of d3_UpdateMouseDragCamera

Generated from [`data/engine3d/d3-camera-debug-drag.json`](../../data/engine3d/d3-camera-debug-drag.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Player camera controller](d3-camera-controller.md)

d3_UpdateMouseDragCamera is a second mouse camera routine that only exists in GOLDTL. A latch (d3_CameraDragActive) remembers that the middle button went down; while it is held the camera is moved from mouse deltas, with Tab selecting an alternate motion, and the latch drops when the button is released.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-debug-drag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 |  |

![Middle button drag latch of d3_UpdateMouseDragCamera](../../svg/engine3d/d3-camera-debug-drag.svg)

```mermaid
stateDiagram-v2
    state "Not dragging" as s0
    state "Dragging" as s1
    [*] --> s0
    s0 --> s1: frame [middle]
    s1 --> s0: frame [!middle]
    s1 --> s1: frame
    s0 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not dragging | `0` | initial | The middle button is up. The camera is not touched. |  |
| Dragging | `1` | normal | The middle button is held. Mouse movement moves the camera; with the left button it uses the second motion. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not dragging | frame | `middle` | Dragging | The middle button was pressed: the latch is set so the start position is taken only once. | `ret = 1` |  | `0x0052b262` |
| 1 | Dragging | frame | `!middle` | Not dragging | The button was released: the drag ends and the call reports no movement. | `ret = 0`<br>returns `0` |  | `0x0052b3ee` |
| 2 | Dragging | frame |  | Dragging | The drag continues and the camera follows the mouse. | `ret = 1` |  | `0x0052b230` |
| 3 | Not dragging | frame |  | Not dragging | The middle button is up, so the camera stays where it is. | `ret = 0` |  | `0x0052b230` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_UpdateMouseDragCamera() | Per frame call. No caller was found in the reconstructed sources. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `middle` | input | bool | 0 |  | io_MiddleButtonHeld. |
| `ret` | output | int | 0 |  | Return value: 1 when the camera was moved in this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateMouseDragCamera` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0052b230` | [`d3_UpdateMouseDragCamera.c`](../../../../src/Develop/Units/d3/d3_UpdateMouseDragCamera.c) |

## Notes

- C status SIZE_MISMATCH; only a GOLDTL address is listed. Read from bytes: the latch 0x00774740 set at 0x0052b262 and cleared at 0x0052b3ee.
- Unverified remainder: the two motion branches (left held with Tab, and middle only, C lines 44 to 150) including the save of the pose to the player entity were read from the C text only.
- Its relation to d3-camera-mouse-drag is open: both read the middle button, and no call site of this function was found, so it may be an older variant kept in the binary.
