# Connect building to the city path map

Generated from [`data/characters/rd-connect-building-to-supermap.json`](../../data/characters/rd-connect-building-to-supermap.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

rd_ConnectBuildingToSupermap draws a path from a new building to the city's walkable network. It builds a temporary path map, finds the building plot (Bauplatz), searches a path from each front corner of the plot, joins the two with a straight line, checks the door and finally paints the path cells into the city texture map. Every failure frees the temporary map and returns 0. Read from the native body.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/rd-connect-building-to-supermap)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Connect building to the city path map](../../svg/characters/rd-connect-building-to-supermap.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Temporary map created" as s1
    state "Plot object and size known" as s2
    state "First corner path found" as s3
    state "Second corner path found, lists merged" as s4
    state "Corners joined by a straight line" as s5
    state "Path painted into the city map" as s6
    [*] --> s0
    s0 --> s0: call [!has_scene]
    s0 --> s0: call [!map_ok]
    s0 --> s1: call
    s1 --> s0: next [!prefix_ok]
    s1 --> s0: next [!plot_found || !size_ok]
    s1 --> s2: next
    s2 --> s0: next [!path_a_ok]
    s2 --> s3: next
    s3 --> s0: next [!path_b_ok]
    s3 --> s4: next
    s4 --> s5: next
    s5 --> s0: next [!door_ok]
    s5 --> s6: next [wide_map]
    s5 --> s6: next
    s6 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | No path construction is running. |  |
| Temporary map created |  | normal | Texture slots are scanned for EINFACHER_WEG and PRUNK_WEG. |  |
| Plot object and size known |  | normal | The building plot and its size on the city map are known. |  |
| First corner path found |  | normal | A path from the first front corner of the plot to the street network exists. |  |
| Second corner path found, lists merged |  | normal | Paths from both front corners exist and are joined into one list. |  |
| Corners joined by a straight line |  | normal | The two corners are connected by a straight strip along the front of the plot. |  |
| Path painted into the city map |  | normal | The path cells are drawn into the city map with the plain path (EINFACHER_WEG) texture slot. The splendid path slot (PRUNK_WEG) is looked up but never painted here. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | call | `!has_scene` | Not running | No city scene is loaded, so no path is built. | `ret = 0` |  | `0x004bd4e0` |
| 1 | Not running | call | `!map_ok` | Not running | The temporary path map could not be created, so no path is built. | `ret = 0` | `d3sm_CreateMap` | `0x004bd502` |
| 2 | Not running | call |  | Temporary map created | Node kinds default to 1 (PRUNK_WEG) and 2 (EINFACHER_WEG) when the texture names are missing. | `ret = 0`<br>`floor_dirty = 0` | `d3sm_CreateMap` `rd_AddUnusedBauplatzToSupermap` | `0x004bd5ca` |
| 3 | Temporary map created | next | `!prefix_ok` | Not running | The name prefix of the building plot is unknown, so no path is built. | `ret = 0` | `lc_GetBauplatzPrefix` `d3sm_Destroy` | `0x004bd5ef` |
| 4 | Temporary map created | next | `!plot_found \|\| !size_ok` | Not running | The plot object or its size was not found in the scene, so no path is built. | `ret = 0` | `d3_VisitSceneObjects` `rd_GetBKSize` `d3sm_Destroy` | `0x004bd685` |
| 5 | Temporary map created | next |  | Plot object and size known | The plot was found and its corners are projected onto the city map. |  | `d3_TransformToObjectSpace` `d3_VisitSceneObjects` `rd_GetBKSize` `rd_ProjectWorldToSupermap` | `0x004bd6d6` |
| 6 | Plot object and size known | next | `!path_a_ok` | Not running | No path leads from the first corner to the streets, so the building stays unconnected. | `ret = 0` | `ai_FindPathFromNearestWalkable` `d3sm_Destroy` | `0x004bd74a` |
| 7 | Plot object and size known | next |  | First corner path found | The found path is copied to the output buffer (0x800 bytes). |  | `ai_FindPathFromNearestWalkable` | `0x004bd737` |
| 8 | First corner path found | next | `!path_b_ok` | Not running | No path leads from the second corner to the streets, so the building stays unconnected. | `ret = 0` | `ai_FindPathFromNearestWalkable` `d3sm_Destroy` | `0x004bda50` |
| 9 | First corner path found | next |  | Second corner path found, lists merged | The shorter path wins when the first one has 5 or more cells; a path of fewer than 5 cells is extended by the second one (0x004bd7f7). |  | `ai_FindPathFromNearestWalkable` | `0x004bd795` |
| 10 | Second corner path found, lists merged | next |  | Corners joined by a straight line | A line is stepped along the longer axis between the two corners. Each cell is appended to the output path and its type in the temporary map set to 6. |  |  | `0x004bd8af` |
| 11 | Corners joined by a straight line | next | `!door_ok` | Not running | The door of the building cannot be reached from the path, so nothing is painted. | `ret = 0` | `d3_FindSceneObject` `d3_TransformPoint` `d3sm_3D2SuperMap` `ai_FindPathFromNearestWalkable` `d3sm_Destroy` | `0x004bda50` |
| 12 | Corners joined by a straight line | next | `wide_map` | Path painted into the city map | One texture cell per path cell is set to the EINFACHER_WEG slot. |  | `d3_FindSceneObject` `d3sm_3D2SuperMap` `ai_FindPathFromNearestWalkable` `d3sm_Destroy` | `0x004bda6c` |
| 13 | Corners joined by a straight line | next |  | Path painted into the city map | On a narrow map each path cell paints its 3 by 3 neighborhood. |  | `d3_FindSceneObject` `d3sm_3D2SuperMap` `ai_FindPathFromNearestWalkable` `d3sm_Destroy` | `0x004bda6c` |
| 14 | Path painted into the city map | next |  | Not running | d3_FloorGeometryDirty is only set when mask 2 of the dword at 0x01043698 is clear. | `ret = 1`<br>`floor_dirty = 1` |  | `0x004bdbc6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | rd_ConnectBuildingToSupermap() | A new building was placed and needs a path to the streets of the city. |
| `next` | next step | The path construction moves on to its next step within the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_scene` | input | bool | 1 |  | rd_SupermapSceneSource is not null. |
| `map_ok` | input | bool | 1 |  | d3sm_CreateMap returned a map. |
| `prefix_ok` | input | bool | 1 |  | lc_GetBauplatzPrefix knows the building type. |
| `plot_found` | input | bool | 1 |  | d3_VisitSceneObjects found the plot object by name and position. |
| `size_ok` | input | bool | 1 |  | rd_GetBKSize returned the plot's box. |
| `path_a_ok` | input | bool | 1 |  | ai_FindPathFromNearestWalkable succeeded from the first corner. |
| `path_b_ok` | input | bool | 1 |  | It succeeded from the second corner. |
| `door_ok` | input | bool | 1 |  | The door dummy maps to a cell and a path from it exists. |
| `wide_map` | input | bool | 1 |  | d2_CityMapWidth is 0x780 or more. |
| `ret` | output | int | 0 |  | Return value. |
| `floor_dirty` | output | bool | 0 |  | d3_FloorGeometryDirty was set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `rd_ConnectBuildingToSupermap` | native disassembly | RELOC | GOLDTL `0x004bd4e0` | [`rd_ConnectBuildingToSupermap.c`](../../../../src/Develop/DieGildeAddOn/game/rd_ConnectBuildingToSupermap.c) |
| `rd_ConnectBuildingToSupermap` | native disassembly | RELOC | GOLDDETL `0x004ab060` | [`rd_ConnectBuildingToSupermap.c`](../../../../src/Develop/DieGildeAddOn/game/rd_ConnectBuildingToSupermap.c) |

## Notes

- Native evidence: GOLDTL 0x004bd4e0, 1792 bytes, decompiler output and call list. The C body agrees on every branch.
- The door object is the child named dummy_TUER; the building object itself is used when it is missing.
- ai_FindPathFromNearestWalkable (0x004bdbe0) was treated as a black box.
- Both the merged output path and the last scratch path (the door path) are painted.
- rd_ConnectBuildingToSupermap: GOLD 0x004bcc20, GOLDDE 0x004bcc20, GOLDTL 0x004bd4e0 and GOLDDETL 0x004ab060. GOLDDETL 0x004ab060 was disassembled and compared with GOLDTL 0x004bd4e0: both are 519 instructions with the same opcodes and operands apart from addresses; the only call targets that differ are unnamed runtime library routines (0x0064d228, 0x0064d470, 0x0066080a against 0x00605618, 0x00605860, 0x00613f56).
