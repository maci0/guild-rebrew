# Rendered frame counter

Generated from [`data/ui/ui-d2-frame-rate-counter.json`](../../data/ui/ui-d2-frame-rate-counter.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

d2_RenderAllElements counts every rendered 2D frame in d2_RenderedFrameCounter (0x77251c). The timer callback d2_FrameTimerCallback copies that count into 0x772520 and starts counting again from 0, so 0x772520 holds the number of frames drawn during the last timer period.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-frame-rate-counter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 2 | 4 | `d2_RenderedFrameCounter` |

Reviewed: a second reader compared every transition with the code.

![Rendered frame counter](../../svg/ui/ui-d2-frame-rate-counter.svg)

```mermaid
stateDiagram-v2
    state "First period" as s0
    state "Counting frames" as s1
    [*] --> s0
    s0 --> s0: frame
    s0 --> s1: tick
    s1 --> s1: frame
    s1 --> s1: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| First period |  | initial | No tick has happened yet, so 0x772520 still holds its initial 0 while frames are counted. |  |
| Counting frames |  | normal | At least one tick has published a count; each rendered frame raises the counter until the next tick takes it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | First period | frame |  | First period | One more frame was drawn. | `count++` |  | `d2_RenderAllElements.c:1004` |
| 1 | First period | tick |  | Counting frames | The first period's count is published and the counter restarts. | `last = count`<br>`count = 0` |  | `d2_FrameTimerCallback.c:9` |
| 2 | Counting frames | frame |  | Counting frames | One more frame was drawn. | `count++` |  | `d2_RenderAllElements.c:1004` |
| 3 | Counting frames | tick |  | Counting frames | The period's count is published and the counter restarts. | `last = count`<br>`count = 0` |  | `d2_FrameTimerCallback.c:9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_RenderAllElements(...) | The 2D layer finished drawing one frame. |
| `tick` | d2_FrameTimerCallback(timerId, msg, user, r1, r2) | A timer fires. The five argument __stdcall signature fits a multimedia timer callback; no timer is ever set up with it: the address 0x00470080 occurs nowhere in the GOLDTL image (no push, mov or data pointer), so in the shipped game this event never fires. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 | 0.. | d2_RenderedFrameCounter (0x77251c), frames drawn since the last timer tick. |
| `last` | output | int | 0 | 0.. | 0x772520, the frame count of the last completed timer period. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_FrameTimerCallback` | C source | RELOC | GOLDTL `0x00470080` | [`d2_FrameTimerCallback.c`](../../../../src/Develop/Units/d2.v1/d2_FrameTimerCallback.c) |
| `d2_RenderAllElements` | C source | SIZE_MISMATCH | GOLDTL `0x0046a110` | [`d2_RenderAllElements.c`](../../../../src/Develop/Units/d2.v1/d2_RenderAllElements.c) |

## Notes

- GOLDTL native has no reader of 0x772520: its only code reference is the store in d2_FrameTimerCallback (0x0047008f); the other byte match (0x006a2e4b) lies inside a format string in .rdata. 0x77251c is touched only by d2_RenderAllElements (increment at 0x0046ab9d..0x0046abb0) and the callback. Since the callback address is never referenced, the counter grows without being read or reset and 0x772520 stays 0; the tick transitions describe dead code.
- The callback reads and clears the counter without a lock while the render thread may increment it; a frame drawn between the read and the clear is lost. No timer is installed in GOLDTL, so the race cannot happen in the shipped game.
