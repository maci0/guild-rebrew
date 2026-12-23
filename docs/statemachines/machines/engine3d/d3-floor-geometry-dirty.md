# Floor geometry dirty bit

Generated from [`data/engine3d/d3-floor-geometry-dirty.json`](../../data/engine3d/d3-floor-geometry-dirty.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Floor chunk LOD step with hysteresis](d3-floor-chunk-lod.md)

Bit 0 of the floor's renderFlags says that the floor's chunk geometry must be rebuilt before it is drawn. Building or resizing the floor, changing its texture layers, preparing water, marking uniform blocks or invalidating the scene render cache sets it; d3_InvalidateFloorChunks also sets every chunk's previous LOD step to 0xff so the next LOD choice is taken at once. In GOLD, d3_RenderFloor rebuilds the chunk LODs while the bit is set and clears it at the end of the pass.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-floor-geometry-dirty)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 5 | `floor->renderFlags & 1 (GOLD floor+0x1c70)` |

Reviewed: a second reader compared every transition with the code.

![Floor geometry dirty bit](../../svg/engine3d/d3-floor-geometry-dirty.svg)

```mermaid
stateDiagram-v2
    state "Geometry current" as s0
    state "Rebuild pending" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: invalidate-chunks
    any_state --> s1: geometry-changed
    s1 --> s1: render [!can_draw]
    s1 --> s0: render
    s0 --> s0: render
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Geometry current |  | initial | The chunk geometry matches the floor data. |  |
| Rebuild pending | `0x01` | normal | The next floor draw rebuilds the chunk LODs. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | invalidate-chunks |  | Rebuild pending | Sets the bit and the previous LOD step of all 64 chunks to 0xff (TL floor+0x28f, GOLD floor+0x13f). | `lod_reset = 1` |  | `d3_InvalidateFloorChunks.c:31` |
| 1 | any state | geometry-changed |  | Rebuild pending | The floor data changed, so the bit is set and the chunk LOD steps are kept. | `lod_reset = 0` |  | `d3_IsFloorBlockUniform.c:151` |
| 2 | Rebuild pending | render | `!can_draw` | Rebuild pending | GOLD: without floor textures (byte 0x633450) or without an active camera the draw returns at once and the bit stays set. |  |  | `0x004439f0` |
| 3 | Rebuild pending | render |  | Geometry current | GOLD: the draw rebuilds every chunk's LOD geometry and clears the bit at the end of the pass. | `lod_reset = 0` | `d3_UpdateFloorChunkLods` | `0x00445f79` |
| 4 | Geometry current | render |  | Geometry current | GOLD: the chunk rebuild is skipped. |  |  | `0x00443d2b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `invalidate-chunks` | d3_InvalidateFloorChunks | Floor textures were reloaded (season change, texture slots, tile cache reset) and all chunks must be rebuilt. |
| `geometry-changed` | build, resize, uniform marks, water, render cache | d3_BuildFloorGeometry, d3_InitializeFloorGrid, d3_InitFloorGeometryBuffers, d3_MarkFloorUniformBlocks, PrepareFloorWater or d3_InvalidateSceneRenderCache changed data the chunk geometry depends on. |
| `render` | d3_RenderFloor (GOLD) | The floor is drawn in a frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_draw` | input | bool | 1 |  | GOLD d3_RenderFloor gate: the floor texture byte at 0x633450 is set and an active camera exists (0x004439e9-0x004439fd). |
| `lod_reset` | output | bool | 0 |  | The last invalidation also set every chunk's previous LOD step to 0xff (d3_InvalidateFloorChunks only). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_InvalidateFloorChunks` | C source | EXACT | GOLDTL `0x0043bf20` | [`d3_InvalidateFloorChunks.c`](../../../../src/Develop/Units/d3/d3_InvalidateFloorChunks.c) |
| `d3_RenderFloor` | native disassembly | SIZE_MISMATCH | GOLD `0x004439e0` | [`d3_RenderFloor.c`](../../../../src/Develop/Units/d3/d3_RenderFloor.c) |
| `d3_BuildFloorGeometry` | C source | SIZE_MISMATCH | GOLDTL `0x0043c2c0` | [`d3_IsFloorBlockUniform.c`](../../../../src/Develop/Units/d3/d3_IsFloorBlockUniform.c) |
| `d3_MarkFloorUniformBlocks` | C source | RELOC | GOLDTL `0x0043c1d0` | [`d3_MarkFloorUniformBlocks.c`](../../../../src/Develop/Units/d3/d3_MarkFloorUniformBlocks.c) |
| `d3_InitializeFloorGrid` | C source | SIZE_MISMATCH | GOLD `0x00441f50` | [`d3_InitializeFloorGrid.c`](../../../../src/Develop/Units/d3/d3_InitializeFloorGrid.c) |
| `d3_InitFloorGeometryBuffers` | C source | RELOC | GOLD `0x00441ea0` | [`d3_InitFloorGeometryBuffers.c`](../../../../src/Develop/Units/d3/d3_InitFloorGeometryBuffers.c) |
| `d3_InvalidateSceneRenderCache` | C source | RELOC | GOLDTL `0x00438af0` | [`d3_InvalidateSceneRenderCache.c`](../../../../src/Develop/Units/d3/d3_InvalidateSceneRenderCache.c) |
| `PrepareFloorWater` | C source | SIZE_MISMATCH | GOLD `0x00440360` | [`PrepareFloorWater.c`](../../../../src/Develop/Units/d3/PrepareFloorWater.c) |
| `d3_ReloadFloorTextureSlot` | C source | RELOC | GOLDDETL `0x00438540` | [`d3_ReloadFloorTextureSlot.c`](../../../../src/Develop/Units/d3/d3_ReloadFloorTextureSlot.c) |

## Notes

- Setters: d3_InvalidateFloorChunks.c:13 and :31, d3_IsFloorBlockUniform.c:151 and :154 (d3_BuildFloorGeometry), d3_MarkFloorUniformBlocks.c:30, d3_InitializeFloorGrid.c:86, d3_InitFloorGeometryBuffers.c:38, d3_InvalidateSceneRenderCache.c:23 and :49, PrepareFloorWater.c:970 and :1436. d3_CreateFloor.c:71 and d3_floor_grid.c:313 mask renderFlags with 0xe1, which keeps bit 0.
- d3_RenderFloor is a STUB; the consumer was read from GOLD native 0x004439e0 (test at 0x00443d2b, clear and byte [eax+0x1c70],0xfe at 0x00445f79). The recovered lines d3_RenderFloor.c:108 and :229 show the same.
- GOLDTL keeps renderFlags at floor+0x8036. A scan of every GOLDTL function for that displacement finds only setters (or 1 in d3_InvalidateSceneRenderCache 0x00438b32, d3_InvalidateFloorChunks 0x0043bf32, d3_MarkFloorUniformBlocks 0x0043c2af, d3_BuildFloorGeometry 0x0043c62c, PrepareFloorWater 0x0043ecfa, d3_InitFloorGrid 0x0043f7cc), masks that keep bit 0 (and 0xe1 in d3_LoadFloorPatch 0x0043ffe0 and d3_CreateFloor; and 0xeb or 0xe7 in the cutscene, interior and profession-selection code), and readers of bits 1 to 4 only (d3_SelectFloorChunkLod 0x0043bc3a reads bits 2 to 4, d3_UpdateFloorLighting 0x0043ef2a tests bit 1). No GOLDTL instruction tests or clears bit 0, so in the TL builds the bit is set and never consumed; the render and clean transitions hold for GOLD only. GOLDDETL shows the same set of accessing functions.
