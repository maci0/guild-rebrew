# Particle vertex buffer write cursor

Generated from [`data/engine3d/d3-render-vertex-buffer-cursor.json`](../../data/engine3d/d3-render-vertex-buffer-cursor.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

Ring-style write position in the shared dynamic vertex buffer tp_d3_RenderVertexBuffer that d3_UpdateAndRenderEffect fills with particle point sprites. Each texture group of an effect is locked from the cursor and drawn as a point list; when the remaining particles do not fit, the cursor wraps to 0 and the lock discards the old contents, otherwise it appends without overwriting data the GPU may still read.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-render-vertex-buffer-cursor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `d3_RenderVertexBufferCursor` |

Reviewed: a second reader compared every transition with the code.

![Particle vertex buffer write cursor](../../svg/engine3d/d3-render-vertex-buffer-cursor.svg)

```mermaid
stateDiagram-v2
    state "At start" as s0
    state "Appending" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: create
    s0 --> s1: group
    s1 --> s1: group [rem ＞ capacity - cursor]
    s1 --> s1: group
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| At start | `0` | initial | The cursor is at vertex 0. The next lock discards the buffer contents. |  |
| Appending |  | normal | Earlier groups were written in this buffer pass. The next lock appends behind them. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | create |  | At start | A new buffer is created with capacity times stride bytes (usage 0x248) and the cursor is reset; d3_InitRenderVertexBuffer:22 does the same. | `cursor = 0` |  | `d3_AllocRenderVertexBuffer:11` |
| 1 | At start | group |  | Appending | The group is written from vertex 0 with a discarding lock, drawn as a point list, and the cursor advances (d3_UpdateAndRenderEffect:145). | `lockFlags = 0x2000`<br>`cursor += cnt` |  | `d3_UpdateAndRenderEffect:65` |
| 2 | Appending | group | `rem > capacity - cursor` | Appending | The remaining particles do not fit behind the cursor, so writing wraps to vertex 0 and the lock discards the buffer (0x004528bd). | `cursor = 0`<br>`lockFlags = 0x2000`<br>`cursor += cnt` |  | `d3_UpdateAndRenderEffect:52` |
| 3 | Appending | group |  | Appending | The group is appended at the cursor with a no-overwrite lock and drawn from there. | `lockFlags = 0x1000`<br>`cursor += cnt` |  | `d3_UpdateAndRenderEffect:65` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | Buffer (re)created | d3_InitRenderVertexBuffer at engine init or scene reset, or d3_AllocRenderVertexBuffer after a device reset, creates the buffer. |
| `group` | Draw texture group | d3_UpdateAndRenderEffect reaches the next texture group of a particle effect. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cursor` | internal | int | 0 | 0.. | d3_RenderVertexBufferCursor (GOLDTL 0x6b8718), the first vertex index of the next lock. |
| `capacity` | input | int | 1000 |  | d3_RenderVertexBufferCapacity (GOLDTL 0x67bc4c), vertex count of the buffer. The value 1000 is a simulator placeholder. |
| `rem` | input | int | 100 |  | Particles of the effect not yet drawn, counted from the current texture group to the end (cnt - k). |
| `cnt` | input | int | 100 |  | Number of visible particles of the effect in this frame. |
| `lockFlags` | output | int | 0 | 4096 = D3DLOCK_NOOVERWRITE, 8192 = D3DLOCK_DISCARD | Flags passed to the vertex buffer Lock call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_InitRenderVertexBuffer` | C source | RELOC | GOLDDETL `0x00447b30` | [`d3_InitRenderVertexBuffer.c`](../../../../src/Develop/Units/d3/d3_InitRenderVertexBuffer.c) |
| `d3_AllocRenderVertexBuffer` | C source | RELOC | GOLDTL `0x00452360` | [`d3_AllocRenderVertexBuffer.c`](../../../../src/Develop/Units/d3/d3_AllocRenderVertexBuffer.c) |
| `d3_UpdateAndRenderEffect` | native disassembly | RELOC | GOLDTL `0x00452740` | [`d3_UpdateAndRenderEffect.c`](../../../../src/Develop/Units/d3/d3_UpdateAndRenderEffect.c) |

## Notes

- The cursor advances by cnt, the particle count of the whole effect, after every texture group (d3_UpdateAndRenderEffect:145, native 0x00452b50 adds esi = cnt), not by the number of vertices that group wrote. An effect with several texture groups therefore skips unused space and wraps sooner.
- Native GOLDTL 0x00452740 was read for the cursor logic only (compare at 0x004528bd, reset at 0x004528c3, lock flag at 0x004528eb-0x004528f7, draw at 0x00452b45, advance at 0x00452b52); it matches the C body. The rest of the function body was not compared.
- GOLD d3_UpdateAndRenderEffect (0x00455a80) draws without this vertex buffer and has no cursor; its body is separate.
