# World scene and terrain load sequence

Generated from [`data/engine3d/d3-load-scene-and-terrain.json`](../../data/engine3d/d3-load-scene-and-terrain.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Scene context (universe) slot lifecycle](d3-scene-context.md)

d3_LoadSceneAndTerrain replaces the world scene in context 0. It parks on context 1 so context 0 can be disposed, loads the stream, builds the path grid supermap and binds building objects. Each step event is the next statement group of the one call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-load-scene-and-terrain)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![World scene and terrain load sequence](../../svg/engine3d/d3-load-scene-and-terrain.svg)

```mermaid
stateDiagram-v2
    state "Not loading" as s0
    state "Parked on context 1" as s1
    state "Context 0 disposed" as s2
    state "Scene stream loaded into context 0" as s3
    state "Context 1 then 0 selected again" as s4
    state "Path grid supermap built" as s5
    state "Floor detail set, scene objects bound" as s6
    [*] --> s0
    s0 --> s1: load
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not loading |  | initial | No world load is running. |  |
| Parked on context 1 |  | normal | The engine stands on scene context 1 so that the world context 0 is no longer current and can be torn down. |  |
| Context 0 disposed |  | normal | The old world scene in context 0 is gone: objects, terrain and sky are freed. |  |
| Scene stream loaded into context 0 |  | normal | The new town scene was read from the save or map stream into context 0 while the load progress bar was updated. |  |
| Context 1 then 0 selected again |  | normal | Context 1 and then context 0 were selected again so that context 0's freshly loaded state is saved and reloaded cleanly. |  |
| Path grid supermap built |  | normal | The walk path grid for characters was built from the new terrain. |  |
| Floor detail set, scene objects bound |  | normal | Terrain detail follows the options and every building model in the scene is tied to its game building. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not loading | load |  | Parked on context 1 | d3_SelectSceneContext(1, 0). |  | `d3_SelectSceneContext` | `d3_LoadSceneAndTerrain.c:77` |
| 1 | Parked on context 1 | step |  | Context 0 disposed | The previous world scene is destroyed before the new one is read. |  | `d3_DisposeSceneContext` | `d3_LoadSceneAndTerrain.c:78` |
| 2 | Context 0 disposed | step |  | Scene stream loaded into context 0 | d3_LoadScene(0, stream, d2_UpdateSceneLoadProgress). |  | `d3_SelectSceneContext` `d3_LoadScene` | `d3_LoadSceneAndTerrain.c:79` |
| 3 | Scene stream loaded into context 0 | step |  | Context 1 then 0 selected again | Selecting context 1 and back stores the new scene in its slot and reloads it, the same way any later switch will. |  | `d3_SelectSceneContext` | `d3_LoadSceneAndTerrain.c:81` |
| 4 | Context 1 then 0 selected again | step |  | Path grid supermap built | Floor kind 0x40 gives a 0x80 grid, every other kind 0x100. The third argument is 2. | `grid_res = floor_kind == 0x40 ? 0x80 : 0x100` | `d3sm_CreateMap` | `d3_LoadSceneAndTerrain.c:84` |
| 5 | Path grid supermap built | step |  | Floor detail set, scene objects bound | The floor mode bits take d3_FloorDetailStep, objects matching 0x1c0 get d3_BindBuildingSceneObjects and objects matching 0xc0 get d3_ClearSceneObjectActiveFlag. |  | `d3_SelectSceneContext` `d3_TraverseSceneObjects` | `d3_LoadSceneAndTerrain.c:94` |
| 6 | Floor detail set, scene objects bound | step |  | Not loading | The context that was current before the bind phase is selected again. | `ret = 1` | `d3_SelectSceneContext` | `d3_LoadSceneAndTerrain.c:100` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | d3_LoadSceneAndTerrain(stream) | A map or building scene file is opened and its objects and terrain are read. |
| `step` | next phase | The same call continues with its next block; no outside stimulus is involved. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `floor_kind` | input | int | 128 | 64 = 0x40, 128 = 0x80 | First int of the loaded floor. |
| `grid_res` | output | int | 0 |  | Resolution passed to d3sm_CreateMap for tp_ch_PathGrid. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_LoadSceneAndTerrain` | C source | RELOC | GOLDTL `0x005222a0` | [`d3_LoadSceneAndTerrain.c`](../../../../src/Develop/Units/d3/d3_LoadSceneAndTerrain.c) |

## Notes

- GOLD (0x0051d300) has the same order with d3_LoadSceneStream and d3sm_Create, adds d3_SetFloorTextureResolution(0x80) and uses d3_ApplyMatchingSceneBindings plus the callback at 0x51d560 for the two visits.
