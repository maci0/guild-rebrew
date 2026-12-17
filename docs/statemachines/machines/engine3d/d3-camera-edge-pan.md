# Camera edge scrolling and scroll cursor

Generated from [`data/engine3d/d3-camera-edge-pan.json`](../../data/engine3d/d3-camera-edge-pan.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Camera animation ownership](d3-camera-control.md)

d3_PanCameraFromInput runs every world frame. The mouse at a screen edge or corner, or an arrow key, picks a scroll direction, sets the matching scroll cursor (d2_CursorStateId 1 to 8) and accelerates the pan velocity; without input the velocity decays to 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-camera-edge-pan)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 10 | `d2_CursorStateId` |

![Camera edge scrolling and scroll cursor](../../svg/engine3d/d3-camera-edge-pan.svg)

```mermaid
stateDiagram-v2
    state "0 No scroll cursor" as s0
    state "1 Scrolling down" as s1
    state "2 Scrolling up" as s2
    state "3 Scrolling right" as s3
    state "4 Scrolling left" as s4
    state "5 Scrolling up and left" as s5
    state "6 Scrolling up and right" as s6
    state "7 Scrolling down and left" as s7
    state "8 Scrolling down and right" as s8
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: poll [blocked]
    any_state --> s5: poll [zone == 5]
    any_state --> s6: poll [zone == 6]
    any_state --> s8: poll [zone == 8]
    any_state --> s7: poll [zone == 7]
    any_state --> s4: poll [zone == 4]
    any_state --> s3: poll [zone == 3]
    any_state --> s1: poll [zone == 1]
    any_state --> s2: poll [zone == 2]
    any_state --> s0: poll
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 No scroll cursor | `0` | initial | The normal cursor is shown. Remaining pan speed fades out on both axes. |  |
| 1 Scrolling down | `1` | normal | Down arrow cursor; the camera moves toward the viewer. |  |
| 2 Scrolling up | `2` | normal | Up arrow cursor; the camera moves away from the viewer. |  |
| 3 Scrolling right | `3` | normal | Right arrow cursor; the camera moves right. |  |
| 4 Scrolling left | `4` | normal | Left arrow cursor; the camera moves left. |  |
| 5 Scrolling up and left | `5` | normal | Diagonal cursor for the top left corner. |  |
| 6 Scrolling up and right | `6` | normal | Diagonal cursor for the top right corner. |  |
| 7 Scrolling down and left | `7` | normal | Diagonal cursor for the bottom left corner. |  |
| 8 Scrolling down and right | `8` | normal | Diagonal cursor for the bottom right corner. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | poll | `blocked` | 0 No scroll cursor | A camera flight is running: the scroll cursor is reset and the function returns 0 without touching the speed. |  |  | `0x0052b749` |
| 1 | any state | poll | `zone == 5` | 5 Scrolling up and left | The mouse is in the top left corner (within 0x40 pixels of the corner along either edge): speed builds up and left at once. | `vel_y = vel_y == 0 ? 10 : vel_y`<br>`vel_y = vel_y < 50 ? vel_y + step : vel_y`<br>`vel_x = vel_x == 0 ? -10 : vel_x`<br>`vel_x = vel_x > -50 ? vel_x - step : vel_x` |  | `0x0052b87b` |
| 2 | any state | poll | `zone == 6` | 6 Scrolling up and right | Top right corner: speed builds up and right. | `vel_y = vel_y == 0 ? 10 : vel_y`<br>`vel_y = vel_y < 50 ? vel_y + step : vel_y`<br>`vel_x = vel_x == 0 ? 10 : vel_x`<br>`vel_x = vel_x < 50 ? vel_x + step : vel_x` |  | `0x0052b930` |
| 3 | any state | poll | `zone == 8` | 8 Scrolling down and right | Bottom right corner: speed builds down and right. | `vel_y = vel_y == 0 ? -10 : vel_y`<br>`vel_y = vel_y > -50 ? vel_y - step : vel_y`<br>`vel_x = vel_x == 0 ? 10 : vel_x`<br>`vel_x = vel_x < 50 ? vel_x + step : vel_x` |  | `0x0052b9ea` |
| 4 | any state | poll | `zone == 7` | 7 Scrolling down and left | Bottom left corner: speed builds down and left. | `vel_y = vel_y == 0 ? -10 : vel_y`<br>`vel_y = vel_y > -50 ? vel_y - step : vel_y`<br>`vel_x = vel_x == 0 ? -10 : vel_x`<br>`vel_x = vel_x > -50 ? vel_x - step : vel_x` |  | `0x0052baa3` |
| 5 | any state | poll | `zone == 4` | 4 Scrolling left | Mouse on the left edge or left key held: sideways speed starts at 10 and grows to 50, while forward speed fades. | `vel_x = vel_x == 0 ? -10 : vel_x`<br>`vel_x = vel_x > -50 ? vel_x - step : vel_x`<br>`vel_y = vel_y > 0 ? (vel_y - step < 0 ? 0 : vel_y - step) : (vel_y + step > 0 ? 0 : vel_y + step)` |  | `0x0052bc39` |
| 6 | any state | poll | `zone == 3` | 3 Scrolling right | Mouse on the right edge or right key held; forward speed fades. | `vel_x = vel_x == 0 ? 10 : vel_x`<br>`vel_x = vel_x < 50 ? vel_x + step : vel_x`<br>`vel_y = vel_y > 0 ? (vel_y - step < 0 ? 0 : vel_y - step) : (vel_y + step > 0 ? 0 : vel_y + step)` |  | `0x0052bbe9` |
| 7 | any state | poll | `zone == 1` | 1 Scrolling down | Mouse on the bottom edge or down key held; sideways speed fades. | `vel_y = vel_y == 0 ? -10 : vel_y`<br>`vel_y = vel_y > -50 ? vel_y - step : vel_y`<br>`vel_x = vel_x > 0 ? (vel_x - step < 0 ? 0 : vel_x - step) : (vel_x + step > 0 ? 0 : vel_x + step)` |  | `0x0052bb9d` |
| 8 | any state | poll | `zone == 2` | 2 Scrolling up | Mouse on the top edge or up key held; sideways speed fades. | `vel_y = vel_y == 0 ? 10 : vel_y`<br>`vel_y = vel_y < 50 ? vel_y + step : vel_y`<br>`vel_x = vel_x > 0 ? (vel_x - step < 0 ? 0 : vel_x - step) : (vel_x + step > 0 ? 0 : vel_x + step)` |  | `0x0052bb48` |
| 9 | any state | poll |  | 0 No scroll cursor | No scroll input: a cursor id of 1 to 8 is reset to 0 and both speeds move toward 0 by one step. | `vel_x = vel_x > 0 ? (vel_x - step < 0 ? 0 : vel_x - step) : (vel_x + step > 0 ? 0 : vel_x + step)`<br>`vel_y = vel_y > 0 ? (vel_y - step < 0 ? 0 : vel_y - step) : (vel_y + step > 0 ? 0 : vel_y + step)` |  | `0x0052b742` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `poll` | d3_PanCameraFromInput() | Once per world frame the mouse position and arrow keys are checked for scrolling. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `blocked` | input | bool | 0 |  | d3_ActiveCameraAnimation or d3_CameraAnimating is nonzero. |
| `zone` | input | int | 0 | 0 = none, 1 = bottom edge or down key, 2 = top edge or up key, 3 = right edge or right key, 4 = left edge or left key, 5 = top left corner, 6 = top right corner, 7 = bottom left corner, 8 = bottom right corner | Scroll input found this frame, in the code's priority order. |
| `step` | input | int | 5 | 1..20 | Acceleration per frame: 5 times the frame factor, which is 0.4 per elapsed tick and at most 4. |
| `vel_x` | internal | int | 0 | -70..70 | d3_CameraPanVelX, sideways speed (negative is left). |
| `vel_y` | internal | int | 0 | -70..70 | d3_CameraPanVelY, forward speed (positive is up the screen). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_PanCameraFromInput` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0052b720` | [`d3_PanCameraFromInput.c`](../../../../src/Develop/Units/d3/d3_PanCameraFromInput.c) |

## Findings

Native code differs from the recovered C source here.

- Read from GOLDTL 0x0052b720 (SIZE_MISMATCH in all three editions). C and native disagree on damping: the native left and right branches jump to 0x0052bcb6 and damp only the forward speed, up and down jump to 0x0052bc48 and damp only the sideways speed. d3_PanCameraFromInput.c:160 and :170 send left and right to the sideways damping instead. The native reading is used.

## Notes

- The cursor id is reset at 0x0052b742 only when it is 1 to 8, so other cursor shapes survive. The simulator treats every other id as state 0.
- After the speed update the camera moves by speed * step * 1.1 in its own ground plane, scaled by 0.6 + 1.5 * height fraction, halved inside a building interior and quartered in a visited building, and clamped 20 cells inside the terrain border. That float part was read in C only (lines 221 to 290) and is not natively verified.
- The simulator uses integer speeds; the game uses floats and a float step.
