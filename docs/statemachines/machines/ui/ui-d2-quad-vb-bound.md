# 2D quad vertex buffer binding

Generated from [`data/ui/ui-d2-quad-vb-bound.json`](../../data/ui/ui-d2-quad-vb-bound.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

d2_QuadVertexBufferBound remembers whether the 2D quad vertex buffer and its vertex format (0x144) are set on the Direct3D device, so the 2D quad drawing calls set them only once per batch. d2_ResetQuadDeviceState unbinds the stream and texture when a batch ends or the draw state is reset.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-quad-vb-bound)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `d2_QuadVertexBufferBound` |

Reviewed: a second reader compared every transition with the code.

![2D quad vertex buffer binding](../../svg/ui/ui-d2-quad-vb-bound.svg)

```mermaid
stateDiagram-v2
    state "0 unbound" as s0
    state "1 bound" as s1
    [*] --> s0
    s0 --> s1: bind
    s1 --> s1: bind
    s1 --> s0: reset
    s0 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 unbound | `0` | initial | The device does not hold the 2D quad buffer. |  |
| 1 bound | `1` | normal | The 2D quad buffer and format are set on the device; further quads draw without setting them again. Entry: `bound = 1`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 unbound | bind |  | 1 bound | The first 2D quad of a batch binds the buffer and the vertex format. |  | `IDirect3DDevice8::SetStreamSource` `IDirect3DDevice8::SetVertexShader` | `d2_BindQuadVertexBuffer.c:21` |
| 1 | 1 bound | bind |  | 1 bound | Already bound, nothing is sent to the device. |  |  | `d2_BindQuadVertexBuffer.c:14` |
| 2 | 1 bound | reset |  | 0 unbound | Stream 0 and texture stage 0 are cleared so the 3D renderer starts from a clean device. | `bound = 0` | `IDirect3DDevice8::SetStreamSource` `IDirect3DDevice8::SetTexture` | `d2_ResetQuadDeviceState.c:21` |
| 3 | 0 unbound | reset |  | 0 unbound | Nothing is bound, nothing to clear. |  |  | `d2_ResetQuadDeviceState.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `bind` | d2_BindQuadVertexBuffer() | A 2D quad is about to be drawn (d2_DrawSurfaceQuad, d2_DrawTexturedQuad, d2_FlushQueuedQuads). |
| `reset` | d2_ResetQuadDeviceState() | The queued quads were flushed or d2_ResetDrawState runs, so the device is handed back to the 3D renderer. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bound` | output | bool | 0 |  | 1 while stream 0 points at tp_d2_QuadVertexBuffer (stride 0x1c) and the vertex shader is FVF 0x144. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_BindQuadVertexBuffer` | C source | RELOC | GOLDTL `0x0047c4e0` | [`d2_BindQuadVertexBuffer.c`](../../../../src/Develop/Units/d2.v1/d2_BindQuadVertexBuffer.c) |
| `d2_ResetQuadDeviceState` | C source | RELOC | GOLDTL `0x0047c520` | [`d2_ResetQuadDeviceState.c`](../../../../src/Develop/Units/d2.v1/d2_ResetQuadDeviceState.c) |
