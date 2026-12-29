# Floor geometry dirty bit

Generated from [`data/engine3d/d3-floor-geometry-dirty.json`](../../data/engine3d/d3-floor-geometry-dirty.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Floor chunk LOD step with hysteresis](d3-floor-chunk-lod.md)

Bit 0 of the floor's renderFlags says that the floor's chunk geometry must be rebuilt before it is drawn. Building or resizing the floor, changing its texture layers, preparing water, marking uniform blocks or invalidating the scene render cache sets it; d3fl_ForceRedraw also sets every chunk's previous LOD step to 0xff so the next LOD choice is taken at once. In GOLD, d3fl_Draw rebuilds the chunk LODs while the bit is set and clears it at the end of the pass.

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
| 0 | any state | invalidate-chunks |  | Rebuild pending | Sets the bit and the previous LOD step of all 64 chunks to 0xff (TL floor+0x28f, GOLD floor+0x13f). | `lod_reset = 1` |  | `d3fl_ForceRedraw:7` |
| 1 | any state | geometry-changed |  | Rebuild pending | The floor data changed, so the bit is set and the chunk LOD steps are kept. | `lod_reset = 0` |  | `d3fl_CalcDivision:84` |
| 2 | Rebuild pending | render | `!can_draw` | Rebuild pending | GOLD: without floor textures (byte 0x633450) or without an active camera the draw returns at once and the bit stays set. |  |  | `0x004439f0` |
| 3 | Rebuild pending | render |  | Geometry current | GOLD: the draw rebuilds every chunk's LOD geometry and clears the bit at the end of the pass. | `lod_reset = 0` | `d3fl_DetermineLOD` | `0x00445f79` |
| 4 | Geometry current | render |  | Geometry current | GOLD: the chunk rebuild is skipped. |  |  | `0x00443d2b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `invalidate-chunks` | d3fl_ForceRedraw | Floor textures were reloaded (season change, texture slots, tile cache reset) and all chunks must be rebuilt. |
| `geometry-changed` | build, resize, uniform marks, water, render cache | d3fl_CalcDivision, PrepFloorAlloc, d3fl_Inflate, d3_MarkFloorUniformBlocks, PrepareFloorWater or d3_InvalidateAll changed data the chunk geometry depends on. |
| `render` | d3fl_Draw (GOLD) | The floor is drawn in a frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_draw` | input | bool | 1 |  | GOLD d3fl_Draw gate: the floor texture byte at 0x633450 is set and an active camera exists (0x004439e9-0x004439fd). |
| `lod_reset` | output | bool | 0 |  | The last invalidation also set every chunk's previous LOD step to 0xff (d3fl_ForceRedraw only). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3fl_ForceRedraw` | C source | EXACT | GOLDTL `0x0043bf20` | [`d3_floor.c`](../../../../src/Develop/Units/d3/d3_floor.c) |
| `d3fl_Draw` | native disassembly | RELOC | GOLD `0x004439e0` | [`d3_floor.c`](../../../../src/Develop/Units/d3/d3_floor.c) |
| `d3fl_CalcDivision` | C source | EXACT | GOLDTL `0x0043c2c0` | [`d3_floor.c`](../../../../src/Develop/Units/d3/d3_floor.c) |
| `d3_MarkFloorUniformBlocks` | C source | EXACT | GOLDTL `0x0043c1d0` | [`d3_floor.c`](../../../../src/Develop/Units/d3/d3_floor.c) |
| `PrepFloorAlloc` | C source | RELOC | GOLD `0x00441f50` | [`d3_floor.c`](../../../../src/Develop/Units/d3/d3_floor.c) |
| `d3fl_Inflate` | C source | RELOC | GOLD `0x00441ea0` | [`d3_floor.c`](../../../../src/Develop/Units/d3/d3_floor.c) |
| `d3_InvalidateAll` | C source | EXACT | GOLDTL `0x00438af0` | [`d3_engine.c`](../../../../src/Develop/Units/d3/d3_engine.c) |
| `PrepareFloorWater` | C source | EXACT | GOLD `0x00440360` | [`d3_floor.c`](../../../../src/Develop/Units/d3/d3_floor.c) |
| `d3fl_ReplaceTexture` | C source | EXACT | GOLDDETL `0x00438540` | [`d3_floor.c`](../../../../src/Develop/Units/d3/d3_floor.c) |

## Notes

- GOLD d3fl_Draw writes the three camera-space floor origin components of rstart at 0x00443b45, 0x00443b67 and 0x00443b87.
- Setters: GOLD.d3fl_ForceRedraw:7, d3fl_ForceRedraw:7, d3fl_CalcDivision:84,87 (d3fl_CalcDivision), d3_MarkFloorUniformBlocks:27, PrepFloorAlloc:68, d3fl_Inflate:25, GOLD.d3_InvalidateAll:14, d3_InvalidateAll:14, PrepareFloorWater:525. d3_CreateFloor:62 and d3_LoadFloorPatch:141 mask renderFlags with 0xe1, which keeps bit 0.
- The consumer, d3fl_Draw, was read from GOLD native 0x004439e0 (test at 0x00443d2b, clear and byte [eax+0x1c70],0xfe at 0x00445f79). The recovered lines d3fl_Draw:134,640 show the same.
- GOLDTL keeps renderFlags at floor+0x8036. A scan of every GOLDTL function for that displacement finds only setters (or 1 in d3_InvalidateAll 0x00438b32, d3fl_ForceRedraw 0x0043bf32, d3_MarkFloorUniformBlocks 0x0043c2af, d3fl_CalcDivision 0x0043c62c, PrepareFloorWater 0x0043ecfa, d3_InitFloorGrid 0x0043f7cc), masks that keep bit 0 (and 0xe1 in d3_LoadFloorPatch 0x0043ffe0 and d3_CreateFloor; and 0xeb or 0xe7 in the cutscene, interior and profession-selection code), and readers of bits 1 to 4 only (rd2s 0x0043bc3a reads bits 2 to 4, d3fl_CalcLight 0x0043ef2a tests bit 1). No GOLDTL instruction tests or clears bit 0, so in the TL builds the bit is set and never consumed; the render and clean transitions hold for GOLD only. GOLDDETL shows the same set of accessing functions.
