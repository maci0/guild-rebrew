# Scroll arrows and mouse wheel

Generated from [`data/ui/ui-d2-window-scroll-input.json`](../../data/ui/ui-d2-window-scroll-input.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Turns the two scroll arrow buttons of a list window and the mouse wheel into scroll steps of one line.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-window-scroll-input)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 3 | 8 |  |

![Scroll arrows and mouse wheel](../../svg/ui/ui-d2-window-scroll-input.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for scroll input" as s0
    state "Arrow held" as s1
    state "Wheel turned" as s2
    [*] --> s0
    s0 --> s1: hold-up
    s0 --> s1: hold-down
    s0 --> s2: wheel-up
    s0 --> s2: wheel-down
    s1 --> s0: [!field_active && settled]
    s1 --> s0
    s2 --> s0: [!field_active && wheel_window]
    s2 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for scroll input |  | initial | The window shows its current part of the list. |  |
| Arrow held |  | choice | The held arrow may only queue a step when the previous one is through. |  |
| Wheel turned |  | choice | The wheel needs a scrollable window under the cursor. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for scroll input | hold-up |  | Arrow held | The player holds the first scroll arrow. | `queued = 1` |  | `d2_UpdateMouseHoverAndScroll.c:323` |
| 1 | Waiting for scroll input | hold-down |  | Arrow held | The player holds the second scroll arrow. | `queued = -1` |  | `d2_UpdateMouseHoverAndScroll.c:330` |
| 2 | Waiting for scroll input | wheel-up |  | Wheel turned | The player turns the wheel one way. | `queued = 1` |  | `d2_UpdateMouseHoverAndScroll.c:343` |
| 3 | Waiting for scroll input | wheel-down |  | Wheel turned | The player turns the wheel the other way. | `queued = -1` |  | `d2_UpdateMouseHoverAndScroll.c:340` |
| 4 | Arrow held | automatic | `!field_active && settled` | Waiting for scroll input | The list moves by one step. Holding the button repeats this, which scrolls at a steady pace. |  | `d2_ScrollWindow` | `d2_UpdateMouseHoverAndScroll.c:325` |
| 5 | Arrow held | automatic |  | Waiting for scroll input | The last step is still moving or an input field has the mouse, so nothing is added. | `queued = 0` |  | `d2_UpdateMouseHoverAndScroll.c:325` |
| 6 | Wheel turned | automatic | `!field_active && wheel_window` | Waiting for scroll input | The list under the cursor moves by one step. |  | `d2_ScrollWindow` | `d2_UpdateMouseHoverAndScroll.c:338` |
| 7 | Wheel turned | automatic |  | Waiting for scroll input | No scrollable window is under the cursor or an input field has the mouse. | `queued = 0` |  | `d2_UpdateMouseHoverAndScroll.c:338` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `hold-up` | left button held on child button +0x3bc | The player holds the arrow button the code calls up_btn; it scrolls by plus one step. |
| `hold-down` | left button held on child button +0x3b8 | The player holds the arrow button the code calls down_btn; it scrolls by minus one step. |
| `wheel-up` | io_MouseWheelUp | The wheel flag named up is set; it scrolls by plus one step. |
| `wheel-down` | io_MouseWheelDown | The wheel flag named down is set; it scrolls by minus one step. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `field_active` | input | bool | 0 |  | An input field owns the mouse (tp_d2_SelectedControl is set), which blocks scrolling. |
| `settled` | input | bool | 1 |  | The target window has no scroll running, or the running distance equals one full step. |
| `wheel_window` | input | bool | 1 |  | The cursor is over a window that can be scrolled with the wheel and has a step size. |
| `queued` | output | int | 0 | 0 = none, 1 = toward the end, -1 = toward the start | Direction of the last scroll step given to the window. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateMouseHoverAndScroll` | C source | RELOC | GOLDTL `0x00473b10` | [`d2_UpdateMouseHoverAndScroll.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateMouseHoverAndScroll.c) |

## Notes

- How the step is animated is in ui-window-scroll. Which screen direction plus and minus are was not checked.
