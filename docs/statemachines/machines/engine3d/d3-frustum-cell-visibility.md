# Scene cell tree frustum walk

Generated from [`data/engine3d/d3-frustum-cell-visibility.json`](../../data/engine3d/d3-frustum-cell-visibility.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene frame render pass order](d3-render-scene-frame.md)

Walks the scene quad tree once per frame. The frustum test byte of each cell selects one of three actions: stamp every object of the cell, descend into the four children, or stop.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-frustum-cell-visibility)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Scene cell tree frustum walk](../../svg/engine3d/d3-frustum-cell-visibility.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Frustum result?" as s1
    [*] --> s0
    s0 --> s1: visit [has_cell]
    s0 --> s0: visit
    s1 --> s0: [bit6]
    s1 --> s0: [low_bits != 0]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No cell is being examined. The walk starts from the root of the scene cell tree once per frame. |  |
| Frustum result? |  | choice | The bounding box of the cell has been tested against the camera view; the result byte picks what to do with the cell. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | visit | `has_cell` | Frustum result? | A real cell: transform its bounding box and test it against the camera view volume. |  | `d3_TransformBoundsCorners` `d3_TestBoxAgainstFrustum` | `d3_UpdateFrustumCellVisibility.c:40` |
| 1 | Idle | visit |  | Idle | An empty branch of the tree: nothing to examine. |  |  | `d3_UpdateFrustumCellVisibility.c:36` |
| 2 | Frustum result? | automatic | `bit6` | Idle | The whole cell lies outside the camera view, so every object linked to it is marked culled for this frame without testing the smaller cells. The tick argument is written to +0xb0 of the model data of every such object. | `stamped++` |  | `d3_UpdateFrustumCellVisibility.c:44` |
| 3 | Frustum result? | automatic | `low_bits != 0` | Idle | Recurse into the non-null children. |  | `d3_UpdateFrustumCellVisibility` | `d3_UpdateFrustumCellVisibility.c:51` |
| 4 | Frustum result? | automatic |  | Idle | Result 0: nothing to do for this cell. |  |  | `d3_UpdateFrustumCellVisibility.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `visit` | d3_UpdateFrustumCellVisibility(cell, camera, tick) | The frame loop, or the walk itself for a child cell, examines one cell of the scene tree. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_cell` | input | bool | 1 |  | Cell pointer is not null. |
| `bit6` | input | bool | 0 |  | Mask 0x40 of the d3_TestBoxAgainstFrustum result byte. |
| `low_bits` | input | int | 0 | 0..63 | The result byte masked with 0x3f. |
| `stamped` | output | int | 0 |  | Cells whose objects were stamped. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateFrustumCellVisibility` | C source | RELOC | GOLDTL `0x00454f80` | [`d3_UpdateFrustumCellVisibility.c`](../../../../src/Develop/Units/d3/d3_UpdateFrustumCellVisibility.c) |

## Notes

- main_RunFrameLoop calls it with d3_SceneCellTree, the active camera and d3_CurrentTick.
- The stamp is read by d3_UpdateSceneObjectLodAndBounds (GOLDTL 0x00438450, SIZE_MISMATCH, read natively): when +0xb0 of the model data equals d3_CurrentTick (compare at 0x004384dd) it ORs 0x40 into the object's frustum result byte +0x163d and returns it without running the object's own frustum test. d3_UpdateFloorVisibility likewise treats bit 0x40 of the same test as not visible, so the stamp marks objects of a cell that is entirely outside the view.
- GOLD 0x00458640 and GOLDDETL 0x0044a830 are RELOC twins.
