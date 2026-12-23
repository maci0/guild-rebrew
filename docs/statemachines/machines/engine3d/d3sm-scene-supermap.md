# Scene path supermap on demand

Generated from [`data/engine3d/d3sm-scene-supermap.json`](../../data/engine3d/d3sm-scene-supermap.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

Each scene context keeps its path supermap pointer at scene+0xb0. d3sm_GetSceneSuperMap (or d3sm_GetObjectSuperMap for the scene of an object) returns it and builds it on first use from the scene's floor with resolution scene+0xb4. A scene whose universe is not loaded is selected and initialised for the build and released again afterwards. A map built for the active scene other than the main universe is copied to the character path grid with ch_BackupGrid.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3sm-scene-supermap)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 5 | `*(int*) (scene + 0xb0)` |

Reviewed: a second reader compared every transition with the code.

![Scene path supermap on demand](../../svg/engine3d/d3sm-scene-supermap.svg)

```mermaid
stateDiagram-v2
    state "No map" as s0
    state "Map built" as s1
    [*] --> s0
    s0 --> s1: get [unloaded && built]
    s0 --> s1: get [!unloaded && built]
    s0 --> s0: get [!built]
    s1 --> s1: get
    s1 --> s0: clear
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No map |  | initial | The scene has no path supermap yet. |  |
| Map built |  | normal | The scene's path supermap exists and is returned directly. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No map | get | `unloaded && built` | Map built | The scene's universe is loaded temporarily (flags with bit 0x2 cleared), the map is built from its floor, copied to the path grid when the scene is an active sub-scene, and the universe is released and the previous context selected again. | `map = 1` | `d3_SelectSceneContext` `d3_InitUniverse` `d3sm_CreateMap` `ch_BackupGrid` `d3_DeinitUniverse` | `d3sm_supermaps.c:72` |
| 1 | No map | get | `!unloaded && built` | Map built | The universe is already loaded: the map is built from the current floor and, for an active sub-scene, copied to the path grid. | `map = 1` | `d3sm_CreateMap` `ch_BackupGrid` | `d3sm_supermaps.c:77` |
| 2 | No map | get | `!built` | No map | d3sm_CreateMap failed; 0 is stored and returned, so the next call tries again. An unloaded universe is still loaded and released around the attempt; ch_BackupGrid is skipped. |  | `d3_SelectSceneContext` `d3_InitUniverse` `d3sm_CreateMap` `d3_DeinitUniverse` | `d3sm_supermaps.c:78` |
| 3 | Map built | get |  | Map built | The stored map is returned without work. |  |  | `d3sm_supermaps.c:67` |
| 4 | Map built | clear |  | No map | Clearing the scene contexts frees every stored supermap and zeroes the pointer (Gold d3sm_Destroy, TL and GOLDDETL gv_Free3Fields). | `map = 0` | `d3sm_Destroy` `gv_Free3Fields` | `0x0050d527` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `get` | d3sm_GetSceneSuperMap(scene) | Path finding or placement code asks for the path map of a scene (or of the scene an object belongs to). |
| `clear` | d3_ClearAllSceneContexts() | All scene contexts are cleared and their supermaps freed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `unloaded` | input | bool | 0 |  | The scene's loaded byte +0x3d5 is 0 and its universe flags (d3_UniverseStateFlags for the active scene, scene+0x3d8 otherwise) are nonzero, so the universe must be initialised before the floor can be read. |
| `active_sub` | input | bool | 0 |  | The scene is the active scene and not the main universe d3_Universes, for example a building interior. |
| `built` | input | bool | 1 |  | d3sm_CreateMap returned a map. |
| `map` | output | bool | 0 |  | scene+0xb0 holds a supermap. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3sm_GetSceneSuperMap` | C source | RELOC | GOLDTL `0x004026f0` | [`d3sm_supermaps.c`](../../../../src/Develop/Units/d3/d3sm_supermaps.c) |
| `d3sm_GetObjectSuperMap` | C source | RELOC | GOLDTL `0x00402610` | [`d3sm_supermaps.c`](../../../../src/Develop/Units/d3/d3sm_supermaps.c) |

## Notes

- d3sm_GetObjectSuperMap is the same logic for the scene at obj+0x88 (d3sm_supermaps.c:16 to 50).
- gm_LoadCityMap writes scene+0xb0 directly after loading a city, with resolution 0x100 (0x80 for a floor of kind 0x40), so the city map does not go through this lazy path.
- Other writers of scene+0xb0 for the active scene: cut_CleanupCutscene.c:60-62 and d2_RunParentProfessionSelection.c:340-342 free the map with gv_Free3Fields and zero it (ready to none outside the clear event); init_LoadGebaeudeScene.c:331-334 and init_LoadObjektScene.c:261-264 free it and rebuild it at once through d3sm_GetSceneSuperMap and d3sm_Rebuild; cut_SetupBattleArena.c:313-315 builds it directly with d3sm_CreateMap when it is 0.
- When the universe flags are exactly 2, flags & ~2 is 0: the scene context is selected and d3_InitUniverse(0) runs, but the release and the reselection of the previous context are skipped (d3sm_supermaps.c:72-85), so that context stays selected. Whether flags 2 occur was not checked.
- The free in Gold d3_ClearAllSceneContexts (0x0050d490) was read from native code only: it walks 0x00fd7c50 in steps of 0x3e0 up to 0x00fe7450, which is scene+0xb0 of every context since d3_Universes is at 0x00fd7ba0, and calls d3sm_Destroy at 0x0050d527.
