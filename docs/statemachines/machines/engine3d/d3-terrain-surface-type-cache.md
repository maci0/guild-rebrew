# Terrain surface type cache

Generated from [`data/engine3d/d3-terrain-surface-type-cache.json`](../../data/engine3d/d3-terrain-surface-type-cache.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

The surface type of a floor cell, which the supermap build (d3sm_BuildFromTerrain, GOLD d3_ResampleTerrainSupermap) stores per supermap cell, comes from the texture layer of the cell. The eight-entry table mapping layers to the 15 surface names is built from the floor's texture names and remembered together with the floor pointer in d3_CachedTerrainMap; it is rebuilt only when a different floor is queried.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-terrain-surface-type-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `d3_CachedTerrainMap` |

Reviewed: a second reader compared every transition with the code.

![Terrain surface type cache](../../svg/engine3d/d3-terrain-surface-type-cache.svg)

```mermaid
stateDiagram-v2
    state "No table" as s0
    state "Table for one floor" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: query [blocked]
    s0 --> s1: query
    s1 --> s1: query [same_floor]
    s1 --> s1: query
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No table |  | initial | No floor has been queried yet (d3_CachedTerrainMap is 0). |  |
| Table for one floor |  | normal | d3_TerrainLayerSurfaceTypes holds the surface type of each of the eight texture layers of the cached floor. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | query | `blocked` | same state | Cells flagged 0x80 have no surface type. | returns `0` |  | `d3sm_GetCellMaterial.c:14` |
| 1 | No table | query |  | Table for one floor | Each layer gets type 1, or the index of the first surface name found in its upper-cased texture name; the floor is remembered. |  | `_strupr` `strstr` | `d3sm_GetCellMaterial.c:17` |
| 2 | Table for one floor | query | `same_floor` | Table for one floor | The cached table answers directly. | returns `layer type` |  | `d3sm_GetCellMaterial.c:32` |
| 3 | Table for one floor | query |  | Table for one floor | A different floor was queried, so the table is rebuilt from its texture names and that floor is remembered. |  | `_strupr` `strstr` | `d3sm_GetCellMaterial.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `query` | d3sm_GetCellMaterial(x, y, floor) | The supermap build asks for the surface type of a floor cell. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `same_floor` | input | bool | 0 |  | The queried floor pointer equals d3_CachedTerrainMap. |
| `blocked` | input | bool | 0 |  | The cell's layer byte has bit 0x80 set; the cell reports surface 0 without consulting the table. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3sm_GetCellMaterial` | C source | RELOC | GOLDTL `0x0045a2e0` | [`d3sm_GetCellMaterial.c`](../../../../src/Develop/Units/d3/d3sm_GetCellMaterial.c) |
| `d3_GetTerrainSurfaceType` | C source | RELOC | GOLD `0x0045db30` | [`d3_GetTerrainSurfaceType.c`](../../../../src/Develop/Units/d3/d3_GetTerrainSurfaceType.c) |

## Notes

- Nothing resets d3_CachedTerrainMap. When a floor's texture names change in place (season textures) or a new floor is allocated at the address of a freed one, the old table stays in use.
- _strupr upper-cases the floor's stored texture names in place while the table is built.
- GOLD d3_GetTerrainSurfaceType (lines 22 to 35) is the same with the names at floor+0x1a64 instead of 0x7e24.
