# Held right button hover latch

Generated from [`data/ui/ui-d2-hover-latch.json`](../../data/ui/ui-d2-hover-latch.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Holding the right mouse button over a control asks for information about it. The control is latched while the button stays down and the cursor stays within 5 pixels. Tooltips read the latch to decide what to explain.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-hover-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 6 | `d2_HoverLatchedFlag` |

Reviewed: a second reader compared every transition with the code.

![Held right button hover latch](../../svg/ui/ui-d2-hover-latch.svg)

```mermaid
stateDiagram-v2
    state "-1 Nothing latched" as s0
    state "Control latched" as s1
    [*] --> s0
    s0 --> s1: frame [over_control && right_held]
    s0 --> s0: frame
    s1 --> s1: frame [moved && over_control && right_held]
    s1 --> s0: frame [moved]
    s1 --> s0: frame [!right_held]
    s1 --> s1: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 Nothing latched | `-1` | initial | The player is not asking about any control. |  |
| Control latched |  | normal | d2_HoverLatchedFlag holds the control id. The scene tooltip code shows information for it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 Nothing latched | frame | `over_control && right_held` | Control latched | The player holds the right button over a control: it becomes the subject of the tooltip. |  |  | `d2_UpdateMouseHoverAndScroll.c:292` |
| 1 | -1 Nothing latched | frame |  | -1 Nothing latched | The player only moves the mouse or is not over a control. |  |  | `d2_UpdateMouseHoverAndScroll.c:289` |
| 2 | Control latched | frame | `moved && over_control && right_held` | Control latched | The player slid to another spot or control with the button still down, so the latch is taken again there. |  |  | `d2_UpdateMouseHoverAndScroll.c:282` |
| 3 | Control latched | frame | `moved` | -1 Nothing latched | The player moved away from the control or pressed the left button, so the question is dropped. |  |  | `d2_UpdateMouseHoverAndScroll.c:282` |
| 4 | Control latched | frame | `!right_held` | -1 Nothing latched | The player let go of the button. The pending right click is discarded so that reading a tooltip does not also close the dialog. |  | `io_ClearInputButtonFlags` | `d2_UpdateMouseHoverAndScroll.c:300` |
| 5 | Control latched | frame |  | Control latched | The player keeps holding the button and the tooltip stays. |  |  | `d2_UpdateMouseHoverAndScroll.c:297` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateMouseHoverAndScroll() | Mouse input is processed once per frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `over_control` | input | bool | 1 |  | The cursor is over a control. |
| `right_held` | input | bool | 0 |  | The right button is being held (not just clicked). |
| `moved` | input | bool | 0 |  | The cursor left the 5 pixel box around the anchor, changed to another control, or the left button is down. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateMouseHoverAndScroll` | C source | RELOC | GOLDTL `0x00473b10` | [`d2_UpdateMouseHoverAndScroll.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateMouseHoverAndScroll.c) |

## Notes

- io_MiddleButtonHeld is misnamed: io_UpdateMouseClickState sets this flag (input state index 10) when the right button (index 9) stays down for more than 0xf ticks or moves more than 3 pixels.
- d2_HoverStartTime (0x0100f1c8) records when the latch was last dropped. It has two writes in d2_UpdateMouseHoverAndScroll (0x00473b7f, 0x00473beb) and no read anywhere in GoldTL, so it has no effect.
