# Kanone camera mouse drag latch

Generated from [`data/ui/ui-d2-kanone-camera-drag.json`](../../data/ui/ui-d2-kanone-camera-drag.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md) / [Kanone (cannon) aiming screen](ui-d2-kanone-ui.md)

Mouse drag latch of the Kanone (cannon) aiming camera. Holding the left button inside the play area latches an anchor and then turns the camera by the cursor delta. Without a drag the camera is steered by the arrow keys and the screen edges.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kanone-camera-drag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 8 | `state->f_88` |

Reviewed: a second reader compared every transition with the code.

![Kanone camera mouse drag latch](../../svg/ui/ui-d2-kanone-camera-drag.svg)

```mermaid
stateDiagram-v2
    state "0 No drag" as s0
    state "1 Dragging" as s1
    [*] --> s0
    s0 --> s0: frame [locked]
    s0 --> s1: frame [left_held && in_band]
    s0 --> s0: frame [left_held]
    s0 --> s0: frame
    s1 --> s1: frame [locked]
    s1 --> s1: frame [left_held && in_band]
    s1 --> s0: frame [left_held]
    s1 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 No drag | `0` | initial | Arrow keys or the cursor within 5 pixels of an edge (10 on the right) accelerate the pitch speed +0x58 and yaw speed +0x54. |  |
| 1 Dragging | `1` | normal | Pitch +0x10 changes by -dy / 120 and yaw +0x14 by -dx / 90 per frame. The anchor +0x80, +0x84 follows the cursor. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 No drag | frame | `locked` | 0 No drag | Camera locked (+0x7c nonzero): the function returns without any update. | `mode = 3` |  | `0x005875d3` |
| 1 | 0 No drag | frame | `left_held && in_band` | 1 Dragging | The player takes hold of the view with the left mouse button and can now turn the cannon by moving the mouse. Stores the cursor in +0x80 and +0x84 and zeroes the speeds +0x54, +0x58, +0x5c, +0x60. | `mode = 1` |  | `0x005876a2` |
| 2 | 0 No drag | frame | `left_held` | 0 No drag | Button held outside the band: the latch is written 0 and steering is skipped. | `mode = 3` |  | `0x00587671` |
| 3 | 0 No drag | frame |  | 0 No drag | No drag: steer with the arrow keys and the screen edges. | `mode = 0` |  | `0x00587731` |
| 4 | 1 Dragging | frame | `locked` | 1 Dragging | Camera locked (+0x7c nonzero): the function returns without any update. | `mode = 3` |  | `0x005875d3` |
| 5 | 1 Dragging | frame | `left_held && in_band` | 1 Dragging | Turn the camera by the cursor delta since the last frame. | `mode = 2` |  | `0x005876d8` |
| 6 | 1 Dragging | frame | `left_held` | 0 No drag | Button held but the cursor left the band: the latch is cleared and steering is skipped. | `mode = 3` |  | `0x00587671` |
| 7 | 1 Dragging | frame |  | 0 No drag | The player lets go of the mouse button and the view no longer follows the mouse. | `mode = 3` |  | `0x005876c8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateKanoneCamera(state, dt) | One call from the d2_RunKanoneUI frame loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `locked` | input | bool | 0 |  | Field +0x7c of the cannon state is nonzero: a shot was released less than 0x54 game ticks ago. The function returns at once. |
| `left_held` | input | bool | 0 |  | io_LeftButtonHeld (0x14ce8d0). |
| `in_band` | input | bool | 1 |  | Cursor y is from 0x50 to screen height - 0x50. |
| `mode` | output | int | 0 | 0 = key and edge steering, 1 = anchor latched, 2 = drag turn, 3 = no steering | What this frame did. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateKanoneCamera` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005875c0` | [`d2_UpdateKanoneCamera.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateKanoneCamera.c) |

## Notes

- The C body is SIZE_MISMATCH on all three client editions. The latch logic was read from the GOLDTL bytes at 0x0058765b to 0x0058772c and agrees with the C.
- A latch value other than 0 or 1 falls through to key and edge steering (0x005876d6). No such value is written here.
- After every unlocked frame the pitch is clamped to -pi/12 .. pi/4 (floats at 0x665f18 and 0x665f14, values read from the binary) and the pitch speed is zeroed when the clamp applied. Yaw is wrapped with fmod 2 pi.
- Field +0x7c is the shot flag: d2_CheckKanoneFireInput (RELOC in all editions) sets it to 1 and stamps +0x78 with the frame tick +0x6c when a shot is released, and d3_UpdateCannonAimCamera clears both at 0x00587db4 and 0x00587db7 once +0x78 + 0x54 <= +0x6c. +0x6c is gm_GameTicks copied each frame (d2_RunKanoneUI.c:323), so steering and the view ramp stay frozen for 0x54 game ticks (14 ms each, about 1.2 s) after each shot.
