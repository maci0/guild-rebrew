# 2D textured quad queue

Generated from [`data/ui/ui-d2-quad-queue.json`](../../data/ui/ui-d2-quad-queue.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

In hardware drawing mode the 2D interface queues clipped textured quads in d2_QueuedQuads (at most 0x400) and draws them in one batch. d2_QueueClippedTexturedQuad appends a quad with a depth taken from d2_DrawDepthIndex, so later quads lie in front; d2_FlushQueuedQuads copies the queue from a start index into the vertex buffer, draws runs that share a texture and cuts the queue back to that index. d2_ResetDrawState sets the depth counter back to 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-quad-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 10 | `d2_QueuedQuadCount` |

Not yet reviewed by a second reader.

![2D textured quad queue](../../svg/ui/ui-d2-quad-queue.svg)

```mermaid
stateDiagram-v2
    state "0 empty" as s0
    state "quads queued" as s1
    state "0x400 full" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: queue [visible]
    s1 --> s1: queue [visible && count ＜ 1023]
    s1 --> s2: queue [visible && count == 1023]
    any_state --> any_state: queue [!visible]
    s2 --> s2: queue
    s1 --> s0: flush [lock_ok && idx == 0]
    s2 --> s0: flush [lock_ok && idx == 0]
    s1 --> s1: flush [lock_ok && idx ＞ 0]
    any_state --> any_state: flush [!lock_ok]
    any_state --> any_state: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 empty | `0` | initial | No quad waits. |  |
| quads queued |  | normal | Some interface images wait to be drawn. |  |
| 0x400 full | `1024` | normal | The queue is full; further images of this frame are dropped until a flush. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 empty | queue | `visible` | quads queued | The clipped image becomes the first queued quad, tinted 200,200,200. | `count++`<br>`depth++` | `d2_BuildQuadVertices` `d2_SetQuadVertexColor` | `d2_BuildQuadVertices.c:141` |
| 1 | quads queued | queue | `visible && count < 1023` | quads queued | Another image is queued in front of the earlier ones. | `count++`<br>`depth++` |  | `d2_BuildQuadVertices.c:141` |
| 2 | quads queued | queue | `visible && count == 1023` | 0x400 full | The 1024th image fills the queue. | `count++`<br>`depth++` |  | `d2_BuildQuadVertices.c:141` |
| 3 | any state | queue | `!visible` | same state | An image outside the clip rectangle is not queued. |  |  | `d2_BuildQuadVertices.c:98` |
| 4 | 0x400 full | queue |  | 0x400 full | The image is dropped because the queue is full. |  |  | `d2_BuildQuadVertices.c:94` |
| 5 | quads queued | flush | `lock_ok && idx == 0` | 0 empty | All queued images are drawn in runs that share a texture and the queue is emptied. | `count = 0` | `d2_BindQuadVertexBuffer` `IDirect3DDevice8::DrawPrimitive` `d2_ResetQuadDeviceState` | `0x0047c76c` |
| 6 | 0x400 full | flush | `lock_ok && idx == 0` | 0 empty | A full queue is drawn and emptied. | `count = 0` |  | `0x0047c76c` |
| 7 | quads queued | flush | `lock_ok && idx > 0` | quads queued | Only the quads from idx on are drawn and removed; the earlier ones stay queued. | `count = idx` |  | `0x0047c76c` |
| 8 | any state | flush | `!lock_ok` | same state | The vertex buffer cannot be locked, so nothing is drawn and the queue keeps its quads. |  |  | `0x0047c5a1` |
| 9 | any state | reset |  | same state | A new frame starts its draw order at the back again. | `depth = 0` | `d2_ResetQuadDeviceState` | `d2_ResetDrawState.c:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `queue` | d2_QueueClippedTexturedQuad() | An interface image is drawn in hardware mode. |
| `flush` | d2_FlushQueuedQuads(idx, target, surface) | The queued images are drawn, to the screen or to a render target surface. |
| `reset` | d2_ResetDrawState() | Start of a new 2D frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | output | int | 0 | 0..1024 | d2_QueuedQuadCount: quads waiting to be drawn. |
| `depth` | output | int | 0 |  | d2_DrawDepthIndex: draw order counter; quad z is 1.0 - depth * 0.001. |
| `visible` | input | bool | 1 |  | The quad overlaps the current clip rectangle. |
| `lock_ok` | input | bool | 1 |  | The vertex buffer Lock call succeeds. |
| `idx` | input | int | 0 |  | Start index passed to d2_FlushQueuedQuads; quads before it stay queued. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_QueueClippedTexturedQuad` | C source | RELOC | GOLDTL `0x0047c1f0` | [`d2_BuildQuadVertices.c`](../../../../src/Develop/Units/d2.v1/d2_BuildQuadVertices.c) |
| `d2_FlushQueuedQuads` | native disassembly | NEAR_MATCHING | GOLDTL `0x0047c560` | [`d2_FlushQueuedQuads.c`](../../../../src/Develop/Units/d2.v1/d2_FlushQueuedQuads.c) |
| `d2_ResetDrawState` | C source | RELOC | GOLDTL `0x0047cdf0` | [`d2_ResetDrawState.c`](../../../../src/Develop/Units/d2.v1/d2_ResetDrawState.c) |

## Notes

- d2_FlushQueuedQuads is NEAR_MATCHING. Native code was checked for the count read at 0x0047c579, the early return without reset when Lock fails (0x0047c5a1), the store of idx into d2_QueuedQuadCount (0x00772604) at 0x0047c76c and the d2_ResetQuadDeviceState call at 0x0047c794.
