# Textured face batches (GOLD)

Generated from [`data/engine3d/d3-gold-face-batch-render.json`](../../data/engine3d/d3-gold-face-batch-render.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

GOLD draws the sorted faces of a frame in batches. Faces with the same texture are collected in one vertex buffer. A new texture or a full buffer sends the batch to Direct3D.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-face-batch-render)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 11 | `local texture pointer [ebp-0x18] and vertex count [ebp-0x10]` |

Reviewed: a second reader compared every transition with the code.

![Textured face batches (GOLD)](../../svg/engine3d/d3-gold-face-batch-render.svg)

```mermaid
stateDiagram-v2
    state "No scene open" as s0
    state "Collect faces" as s1
    state "Texture changes" as s2
    state "Write the face" as s3
    state "Check buffer space" as s4
    [*] --> s0
    s0 --> s1: flush
    s1 --> s3: face [faces ＞ 0 && same_texture]
    s1 --> s2: face [faces ＞ 0]
    s1 --> s0: face
    s2 --> s3: [has_texture && new_surface && !textures_off]
    s2 --> s3: [has_texture]
    s2 --> s3
    s3 --> s4: [clipped]
    s3 --> s4
    s4 --> s1: [verts ≥ limit]
    s4 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No scene open |  | initial | Nothing is drawn. Objects of the next frame add their faces to the list. |  |
| Collect faces |  | normal | A Direct3D scene is open and faces with one texture pile up in the vertex buffer. |  |
| Texture changes |  | choice | The old batch is out. The renderer prepares the look of the next group of faces. |  |
| Write the face |  | choice | The corners are written with colour, depth and scrolled texture position. |  |
| Check buffer space |  | choice | The renderer looks if another face still fits. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No scene open | flush |  | Collect faces | The frame is ready to be drawn. Depth scale and counters are set and the Direct3D scene is opened. | `faces = queued`<br>`verts = 0`<br>`binds = 0`<br>`draws = 0` | `d3_RadixSortRenderEntries` `d3d_BeginScene` `d3d_GetVertexBufferStorage` | `0x0043a844` |
| 1 | Collect faces | face | `faces > 0 && same_texture` | Write the face | The face looks like the one before and joins the open batch. | `faces--` |  | `0x0043a8a8` |
| 2 | Collect faces | face | `faces > 0` | Texture changes | The face needs another texture, so everything collected so far is drawn. | `faces--`<br>`draws++`<br>`verts = 0` | `d3d_DrawTriangleList` `d3d_GetVertexBufferStorage` | `0x0043a8b7` |
| 3 | Collect faces | face |  | No scene open | The last face is done. The rest of the buffer is drawn and the scene is closed. | `draws++`<br>`verts = 0` | `d3d_DrawTriangleList` `d3d_EndScene` | `0x0043b060` |
| 4 | Texture changes | automatic | `has_texture && new_surface && !textures_off` | Write the face | A new picture is bound, its memory size is added to the frame total and transparency is set from the texture flags. | `binds++` | `SetTexture` `d3d_SetBlendAndAlphaState` | `0x0043a920` |
| 5 | Texture changes | automatic | `has_texture` | Write the face | The same picture stays bound and only transparency is set again. |  | `d3d_SetBlendAndAlphaState` | `0x0043a9a4` |
| 6 | Texture changes | automatic |  | Write the face | The face has no texture. The texture position offsets become 0. The bound picture and the transparency stay as they were. |  |  | `0x0043aa06` |
| 7 | Write the face | automatic | `clipped` | Check buffer space | The face crosses the edge of the view. It is cut and written as a fan of triangles that all start at the first corner. | `verts += 3 * pieces` | `d3_ClipVertexList` | `0x0043acb4` |
| 8 | Write the face | automatic |  | Check buffer space | The face is fully visible and its three corners are copied. | `verts += 3` |  | `0x0043aa51` |
| 9 | Check buffer space | automatic | `verts >= limit` | Collect faces | The buffer is nearly full. The batch is drawn and a fresh buffer opened with the same texture. | `draws++`<br>`verts = 0` | `d3d_DrawTriangleList` `d3d_GetVertexBufferStorage` | `0x0043b00a` |
| 10 | Check buffer space | automatic |  | Collect faces | There is room for more faces. |  |  | `0x0043b03e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `flush` | d3_FlushRenderQueues() with hardware drawing | The scene is sorted and the frame must reach the graphics card. |
| `face` | next face in the sorted list | The loop takes the next face, or finds that none is left. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `queued` | input | int | 4 | 0..64 | Faces waiting in the sorted render list, 0x00fc2dcc. |
| `same_texture` | input | bool | 0 |  | The next face uses the same texture record as the one before. An untextured first face counts as the same. |
| `has_texture` | input | bool | 1 |  | The next face has a texture record. |
| `new_surface` | input | bool | 1 |  | The texture record holds another Direct3D texture than the one bound last. |
| `textures_off` | input | bool | 0 |  | Byte 0x0063345d: texture binding is switched off. |
| `clipped` | input | bool | 0 |  | A corner of the face lies outside the view or the object asks for clipping. |
| `pieces` | input | int | 2 | 0..8 | Triangles left after clipping. 0 when the face is fully outside. |
| `limit` | input | int | 384 | 3..1024 | Vertex buffer size minus 128. The batch is drawn when it reaches this count. |
| `faces` | internal | int | 0 |  | Faces not yet handled in this frame. |
| `verts` | internal | int | 0 |  | Vertices collected in the open batch, three per triangle. |
| `binds` | output | int | 0 |  | Texture changes in this frame, counter 0x00fe75b4. |
| `draws` | output | int | 0 |  | Batches handed to d3d_DrawTriangleList. A batch with fewer than 3 vertices is dropped there. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_RenderSortedTrianglesHW` | C source | SIZE_MISMATCH | GOLD `0x0043a7d0` | [`d3_RenderSortedTrianglesHW.c`](../../../../src/Develop/Units/d3/d3_RenderSortedTrianglesHW.c) |
| `d3_FlushRenderQueues` | C source | RELOC | GOLD `0x0043b600` | [`d3_FlushRenderQueues.c`](../../../../src/Develop/Units/d3/d3_FlushRenderQueues.c) |

## Notes

- Software drawing takes GOLD 0x0043b080 instead. It walks the same list from the end, calls a rasteriser per face through the table at 0x00fe75e0 and keeps no batch.
- Single triangles of a clipped face are dropped again when they face away from the camera (0x0043afce).
- Bit 0 of the texture flags at +0x68 makes the renderer take texture positions from the vertex (+0x20) instead of the face.
- Texture scrolling adds table values from 0x00fb9120 and 0x00fb90a0, indexed by the texture bytes +0x69 and +0x6a, to the positions.
