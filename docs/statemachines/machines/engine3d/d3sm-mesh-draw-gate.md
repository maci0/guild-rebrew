# Software height viewport: mesh and triangle gates

Generated from [`data/engine3d/d3sm-mesh-draw-gate.json`](../../data/engine3d/d3sm-mesh-draw-gate.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

d3sm_DrawMeshTriangles draws one mesh into a small software depth image (the d3sm viewport, used for shadow and height maps). A mesh is skipped when the viewport's pass flags hit the object's exclusion bits. Each triangle is then drawn normally, drawn widened when it is nearly vertical, or skipped when it faces away or has a corner outside the image.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3sm-mesh-draw-gate)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 9 | `none (control flow)` |

Reviewed: a second reader compared every transition with the code.

![Software height viewport: mesh and triangle gates](../../svg/engine3d/d3sm-mesh-draw-gate.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not drawing" as s0
    state "Mesh accepted" as s1
    state "Triangle test" as s2
    [*] --> s0
    s0 --> s1: draw-mesh [has_data && (!excluded || always)]
    s0 --> s0: draw-mesh
    s1 --> s2: triangle
    s2 --> s1: [steep && !no_widen && on_image]
    s2 --> s1: [steep && !no_widen]
    s2 --> s1: [!front]
    s2 --> s1: [on_image]
    s2 --> s1
    s1 --> s0: draw-mesh
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not drawing |  | initial | No mesh is being processed, or the mesh was skipped. |  |
| Mesh accepted |  | normal | The vertices were transformed into image space and the triangles are walked. |  |
| Triangle test |  | choice | Orientation and position of one triangle are tested. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not drawing | draw-mesh | `has_data && (!excluded \|\| always)` | Mesh accepted | The mesh takes part in this pass. A temporary point buffer of 0x50 bytes per vertex is allocated. | `drawn = 0` | `m_alloc` | `0x0045aa12` |
| 1 | Not drawing | draw-mesh |  | Not drawing | No mesh data, or the object is excluded from this pass. The function returns 1 without drawing. |  |  | `0x0045aa0e` |
| 2 | Mesh accepted | triangle |  | Triangle test | The triangle's plane is computed. |  | `d3_CalculateTriangleNormal` | `0x0045ac8e` |
| 3 | Triangle test | automatic | `steep && !no_widen && on_image` | Mesh accepted | A wall like face would cover almost no pixels. One corner is pushed against the normal and the other two along it by 0.875 pixels, so the face leaves a visible strip. | `drawn++` | `d3_RasterizeHeightTriangle` | `0x0045aca2` |
| 4 | Triangle test | automatic | `steep && !no_widen` | Mesh accepted | A steep triangle with a corner outside the image is dropped. |  |  | `0x0045adf7` |
| 5 | Triangle test | automatic | `!front` | Mesh accepted | The triangle faces away from the viewport and is culled. |  |  | `0x0045acf4` |
| 6 | Triangle test | automatic | `on_image` | Mesh accepted | A normal front facing triangle is drawn with its corners clamped to the image. | `drawn++` | `d3_RasterizeHeightTriangle` | `0x0045b05f` |
| 7 | Triangle test | automatic |  | Mesh accepted | A triangle with a corner outside the image is dropped whole. There is no clipping. |  |  | `0x0045adf7` |
| 8 | Mesh accepted | draw-mesh |  | Not drawing | All triangles are done and the point buffer is freed. In the simulator, fire draw-mesh again to end the mesh. |  | `m_FreeTracked` | `0x0045b1b6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `draw-mesh` | d3sm_DrawMeshTriangles(object, viewport) | One mesh is submitted. |
| `triangle` | next triangle | The loop reaches one triangle of the mesh. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_data` | input | bool | 1 |  | The object has a mesh and a matrix. |
| `excluded` | input | bool | 0 |  | viewport.flags & (object.flags & 3) is nonzero: the object is excluded from this pass. |
| `always` | input | bool | 0 |  | Object flag mask 4 (byte +0x216): draw in an excluded pass anyway. |
| `steep` | input | bool | 0 |  | The triangle normal's Y part is below 0.05 in size: a nearly vertical face. |
| `no_widen` | input | bool | 0 |  | Object flag mask 0x10: steep faces are not widened. |
| `front` | input | bool | 1 |  | The signed screen area is negative: the triangle faces the viewport. |
| `on_image` | input | bool | 1 |  | All three corners lie inside 0 to width on both axes. |
| `drawn` | output | int | 0 | 0.. | Triangles sent to the rasterizer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3sm_DrawMeshTriangles` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0045a9d0` | [`d3sm_DrawMeshTriangles.c`](../../../../src/Develop/Units/d3/d3sm_DrawMeshTriangles.c) |

## Notes

- Read from GoldTL 0x0045a9d0 (C status SIZE_MISMATCH). Checked natively: the null returns at 0x0045a9e6 and 0x0045a9f4, the exclusion test, the steep test with constant 0.05 and flag 0x10, the back face test and the twelve corner tests ending at 0x0045adf7. The vertex projection adds 0.875 (0x00662e5c) to both image coordinates (0x0045ab88, 0x0045ab9b) and the widening at 0x0045ae05 to 0x0045b05f picks the corner by the neighbour table at 0x00662c7c, moves it by -0.875 times the normal and the other two by +0.875 times it, then clamps all three to 0 .. width - 1, as in the C text.
- Both image axes are tested against viewport.width, also in the C text (lines 185 to 216).
- The flag byte passed to the rasterizer packs: not excluded, object flag 8, object flag 4.
- steps = clamp((int)(50 / viewport.ext[0] + 0.5) / 4, 1, 4) (computed at 0x0045aa30 to 0x0045aa9e) is the last argument of d3_RasterizeHeightTriangle, which stores it in d3_RasterHeightParam (0x01040620, store at 0x0045631c). d3_RasterizeTriangleSpans (0x00455d30) passes it to the span callback: d3_RasterizeHeightSpanAndMarkGrid and d3_FillDiamondAreaIfHeight (both EXACT) use it as the radius of the diamond of grid cells they mark around each covered pixel; d3_RasterizeFlatHeightSpan ignores it.
- GOLDDETL 0x0044fa90 (same C status) has the GOLDTL instruction sequence with only relocated addresses changed.
