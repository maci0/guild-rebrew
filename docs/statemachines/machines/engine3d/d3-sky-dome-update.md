# Sky dome update and draw

Generated from [`data/engine3d/d3-sky-dome-update.json`](../../data/engine3d/d3-sky-dome-update.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

Per frame sky work: rebuild the dome mesh when it was invalidated, advance the alpha fade and texture scroll of every layer, find the last fully opaque layer and draw from it to the end of the list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-sky-dome-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Sky dome update and draw](../../svg/engine3d/d3-sky-dome-update.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Advance layers" as s1
    state "Draw layers" as s2
    [*] --> s0
    s0 --> s0: invalidate
    s0 --> s0: frame [!has_dome]
    s0 --> s1: frame [dirty && has_layers]
    s0 --> s1: frame [has_layers]
    s0 --> s0: frame
    s1 --> s2: step [vertex_count ＞ 0 && lock ≤ 1]
    s1 --> s0: step
    s2 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | Between frames. The dome mesh and the layer alphas keep their last values. |  |
| Advance layers |  | normal | Elapsed ticks since the last call drive alpha progress and U scroll of every layer. | [Sky layer alpha fade](d3-sky-layer-alpha-fade.md) |
| Draw layers |  | normal | Starts at the last layer with alpha 0xff and neither flag bit 0 nor bit 1, or the first layer. Z buffer and render state 0x88 are off while drawing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | invalidate |  | Idle | The camera projection changed (GOLD), so the dome mesh no longer fits the screen and is flagged for a rebuild on the next frame. | `dirty = 1` |  | `0x0045d693` |
| 1 | Idle | frame | `!has_dome` | Idle | No sky dome was passed, as in interiors: nothing is drawn. | `ret = 0` |  | `d3_UpdateAndRenderSky.c:126` |
| 2 | Idle | frame | `dirty && has_layers` | Advance layers | The dome was invalidated: rebuild its mesh for the current camera, then advance the cloud and weather layers. | `dirty = 0`<br>`ret = 1` | `d3_RebuildSkyDomeMesh` | `d3_UpdateAndRenderSky.c:74` |
| 3 | Idle | frame | `has_layers` | Advance layers | The dome mesh is still valid: only advance the cloud and weather layers. | `ret = 1` |  | `d3_UpdateAndRenderSky.c:81` |
| 4 | Idle | frame |  | Idle | No layers: only the rebuild (when the dome was invalidated) and the tick bookkeeping run. | `dirty = 0`<br>`ret = 1` | `d3_RebuildSkyDomeMesh` | `d3_UpdateAndRenderSky.c:79` |
| 5 | Advance layers | step | `vertex_count > 0 && lock <= 1` | Draw layers | The dome has geometry and the pass is not nested too deep: draw the sky layers back to front. | `drawn++` | `d3_RenderSkyLayer` | `d3_UpdateAndRenderSky.c:103` |
| 6 | Advance layers | step |  | Idle | The dome has no vertices or the call is nested inside another pass: the layers were advanced but are not drawn. |  |  | `d3_UpdateAndRenderSky.c:103` |
| 7 | Draw layers | step |  | Idle | Render state 0x88 back to 1; Z mode restored to W buffer, Z buffer or off from d3_LightingEnabled and d3_WBufferEnabled. |  |  | `d3_UpdateAndRenderSky.c:121` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `invalidate` | GOLD d3_ResetSkyDomeVertices() | Marks the dome mesh for a rebuild. |
| `frame` | d3_UpdateAndRenderSky(dome) | The scene pass reaches its sky stage. |
| `step` | Next stage | Advance to the next stage inside the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_dome` | input | bool | 1 |  | Dome pointer is not null. |
| `dirty` | internal | bool | 0 |  | Dome vertex count is -1. |
| `has_layers` | input | bool | 1 |  | The layer list is not empty. |
| `vertex_count` | input | int | 48 | 0..48 | Dome vertex count after the rebuild. |
| `lock` | input | int | 1 |  | d3_SceneRenderLock. |
| `drawn` | output | int | 0 |  | Frames in which layers were drawn. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateAndRenderSky` | C source | RELOC | GOLDTL `0x00459530` | [`d3_UpdateAndRenderSky.c`](../../../../src/Develop/Units/d3/d3_UpdateAndRenderSky.c) |
| `d3_RenderSky` | C source | RELOC | GOLD `0x0045d4f0` | [`d3_RenderSky.c`](../../../../src/Develop/Units/d3/d3_RenderSky.c) |
| `d3_RenderSkyLayer` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00458e00` | [`d3_RenderSkyLayer.c`](../../../../src/Develop/Units/d3/d3_RenderSkyLayer.c) |
| `d3_ResetSkyDomeVertices` | native disassembly | NEAR_MATCHING | GOLD `0x0045d680` | [`d3_ResetSkyDomeVertices.c`](../../../../src/Develop/Units/d3/d3_ResetSkyDomeVertices.c) |

## Sub-machines

- [Sky layer alpha fade](d3-sky-layer-alpha-fade.md): Each sky layer blends its alpha from a start value to a target value. d3_SetSkyLayerTransition starts or cancels a fade, the per frame sky update advances it and stops it at progress 1.

## Notes

- GOLD d3_RenderSky (0x0045d4f0, RELOC) has the same stages but additionally requires the device (0x00633418) and hardware flag (0x00633450), wraps the layers in d3d_BeginScene and d3d_EndScene and increments d3_SceneRenderLock while drawing.
- The invalidate event was read from GOLD bytes (d3_ResetSkyDomeVertices is NEAR_MATCHING): it writes -1 to the vertex count at +0xaa8 and, when its flag argument is nonzero, refills the 6 by 8 grid of screen positions and yaw angles. No GOLDTL address is listed for that function; the GOLDTL dome keeps its count at +0xc.
- d3_RenderSkyLayer (SIZE_MISMATCH in all editions) was read in the GOLDTL bytes up to the vertex loop: the argument checks at entry, the return of 1 for a layer with alpha 0 at 0x00458e4b, the texture and d3_SetRenderMaterialState calls, and the colour choice at 0x00458e8e. Flag bit 0 of layer+0x26 scales the dome colour bytes +8 to +0xa by the shade byte +0xb (shift right 8); otherwise the vertex colour is the layer alpha (+0x2a) over the dome colour. The vertex fill loop and the draw call were not compared instruction by instruction; they change no state of this machine.
- d3_RebuildSkyDomeMesh is SIZE_MISMATCH and not covered by this machine.
