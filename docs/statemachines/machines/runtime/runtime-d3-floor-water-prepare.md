# Floor tile water build

Generated from [`data/runtime/runtime-d3-floor-water-prepare.json`](../../data/runtime/runtime-d3-floor-water-prepare.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

PrepareFloorWater builds the water layer of one terrain tile. It finds the tile's texture slot named WASSER (water), derives a water mask and a water height map from the tile, groups connected water cells into regions with their own animated texture, and builds the per cell strip and triangle tables that the renderer draws. A tile without water releases everything from an earlier build. The file sits under Units/m_alloc by address, it is 3D terrain code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-d3-floor-water-prepare)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 9 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Floor tile water build](../../svg/runtime/runtime-d3-floor-water-prepare.svg)

```mermaid
stateDiagram-v2
    state "Tile not being built" as s0
    state "Find the water texture slot" as s1
    state "Build the water mask" as s2
    state "Build the water height map" as s3
    state "Label connected water regions" as s4
    state "Rebuild the region table" as s5
    state "Build per cell strips and triangles" as s6
    state "Free the work buffers" as s7
    state "Release water data" as s8
    [*] --> s0
    s0 --> s1: prepare
    s1 --> s7: [!water]
    s1 --> s2
    s2 --> s7: [!mask_has_water]
    s2 --> s3
    s3 --> s4
    s4 --> s5: [regions_changed]
    s4 --> s6
    s5 --> s6
    s6 --> s7
    s7 --> s8: [!water]
    s7 --> s0
    s8 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Tile not being built |  | initial | The water data of the tile is as the last build left it. |  |
| Find the water texture slot |  | choice | When no water slot is cached (+0x8034 is 0xff), the 8 texture names of the tile are copied, upper-cased and searched for WASSER; the first match is cached as the slot. The water flag of each of the 8x8 cells is cleared. |  |
| Build the water mask |  | choice | A byte mask with one entry per height sample records where the water texture covers the tile. |  |
| Build the water height map |  | normal | Water heights are interpolated across each span of water samples so that the surface is smooth between its banks. |  |
| Label connected water regions |  | choice | Connected water samples get a common region number by a fill. Each region is one body of water such as a pond or a river stretch. |  |
| Rebuild the region table |  | normal | The table with one 0x158 byte record per region is reallocated. New regions get the animated water texture and the current game tick as start time. |  |
| Build per cell strips and triangles |  | normal | For each of the 8x8 cells the water strips and the triangles per region are generated for the renderer. |  |
| Free the work buffers |  | choice | The label and mask buffers are freed. Cells without water free their two old tables and release their two Direct3D buffers. |  |
| Release water data |  | normal | The tile has no water any more: the region table and the height map are freed and the region count stays 0. The region textures are not released, because the count the release loop runs over was zeroed at entry. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Tile not being built | prepare |  | Find the water texture slot | The terrain code asks for the water layer of a tile to be rebuilt, for example after the terrain was loaded or changed. | `built = 0`<br>`released = 0`<br>`water = has_water_slot` |  | `0x0043dbc5` |
| 1 | Find the water texture slot | automatic | `!water` | Free the work buffers | The tile has no water texture slot, so there is nothing to build. |  |  | `0x0043dc23` |
| 2 | Find the water texture slot | automatic |  | Build the water mask | The tile has a water slot. A mask of side * side bytes is allocated and filled. |  | `m_alloc` | `0x0043dc3a` |
| 3 | Build the water mask | automatic | `!mask_has_water` | Free the work buffers | The water texture covers no sample of the tile. The slot index is set to 0xff, which marks the tile as dry, and the mask is freed. | `water = 0` | `m_FreeTracked` | `0x0043dc53` |
| 4 | Build the water mask | automatic |  | Build the water height map | Water exists. The height map is allocated if missing and filled by interpolating along rows and columns. |  | `m_alloc` `d3_InterpolateByteSpan` | `0x0043de61` |
| 5 | Build the water height map | automatic |  | Label connected water regions | A label buffer is allocated and every unlabeled water sample starts a fill that numbers its whole region. |  | `m_alloc` `d3_FillWaterRegion` | `0x0043e0da` |
| 6 | Label connected water regions | automatic | `regions_changed` | Rebuild the region table | The region count changed. A new table is allocated, old records are carried over and new ones get the texture EF_WASS_06A_2T_W_AN0. |  | `m_alloc` `m_FreeTracked` `d3_FindTextureByName` `d3_LoadOrReuseTexture` `d3_AddRefTexture` | `0x0043e217` |
| 7 | Label connected water regions | automatic |  | Build per cell strips and triangles | The region count is unchanged and the existing table is kept. |  |  | `0x0043e1f9` |
| 8 | Rebuild the region table | automatic |  | Build per cell strips and triangles | Every body of water on the tile has its record; now its visible surface is built cell by cell. |  |  | `0x0043e375` |
| 9 | Build per cell strips and triangles | automatic |  | Free the work buffers | All 64 cells were processed. Regions that end up without geometry are dropped with the text "PrepareFloorWater: removed region ...". | `built = 1` | `m_alloc` `m_FreeTracked` `d3_MapWaterRangeIndex` | `0x0043e435` |
| 10 | Free the work buffers | automatic | `!water` | Release water data | Work buffers are freed and the tile turns out dry. |  | `m_FreeTracked` | `0x0043ec78` |
| 11 | Free the work buffers | automatic |  | Tile not being built | Work buffers are freed and the tile is flagged for redraw (mask 1 of +0x8036). |  | `m_FreeTracked` | `0x0043ecf1` |
| 12 | Release water data | automatic |  | Tile not being built | The region table and the height map are freed and the tile is flagged for redraw (mask 1 of +0x8036). The d3_ReleaseTexture loop at 0x0043ec89 runs over the region count at +0x8035, which the function cleared at 0x0043db89 and no dry path refills, so it releases nothing and the region textures keep their references. | `released = 1` | `m_FreeTracked` | `0x0043ecf1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `prepare` | PrepareFloorWater(floor) | The terrain code rebuilds a tile, called from the function in d3_IsFloorBlockUniform.c:104. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_water_slot` | input | bool | 1 |  | One of the tile's texture name slots is the water slot. |
| `mask_has_water` | input | bool | 1 |  | At least one sample of the tile is covered by the water texture. |
| `regions_changed` | input | bool | 1 |  | The number of connected water regions differs from the previous build. |
| `water` | internal | bool | 0 |  | The tile still counts as a water tile (slot index below 0xff). |
| `built` | output | bool | 0 |  | Water tables exist for the tile. |
| `released` | output | bool | 0 |  | Old water data of the tile was freed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `PrepareFloorWater` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0043db70` | [`PrepareFloorWater.c`](../../../../src/Develop/Units/m_alloc/PrepareFloorWater.c) |

## Notes

- PrepareFloorWater is SIZE_MISMATCH (4.5 KB). Verified in the native code: the order of the phases and their entry addresses, every allocation and free, the dry tile paths (0x0043dc23, 0x0043dc53) and the final flag write at 0x0043ecf1.
- Unverified remainder: the per sample arithmetic of the mask build (0x0043dc53 to 0x0043de00), the diagonal case switch at 0x0043e07b, the fill routine d3_FillWaterRegion, and the per cell strip and triangle loops from 0x0043e42e to 0x0043ebce. They were read in the C source only, and the C source is not byte exact.
- The label and mask frees at 0x0043ebd8 and 0x0043ebed and the cell cleanup at 0x0043ec0b to 0x0043ec76 are folded into the cleanup state.
- GOLD has its own version at 0x00440360 (PrepareFloorWater.c:826) whose tiles own raw point and polygon arrays instead of strip tables. GOLDDETL: 0x00436740. Neither was compared with the GOLDTL code.
