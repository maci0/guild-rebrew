# Interior supermap presence

Generated from [`data/engine3d/d3-interior-supermap.json`](../../data/engine3d/d3-interior-supermap.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Scene context (universe) slot lifecycle](d3-scene-context.md) / [d3_SelectSceneContext call phases](d3-select-scene-context-steps.md)

The interior supermap (shadow height map used when the selected context has no floor) is created, rebuilt or freed on every non-quiet context switch and after every scene load, depending on whether the scene has a floor. Engine shutdown frees it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-interior-supermap)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 10 | `d3_InteriorSupermap` |

Reviewed: a second reader compared every transition with the code.

![Interior supermap presence](../../svg/engine3d/d3-interior-supermap.svg)

```mermaid
stateDiagram-v2
    state "No supermap" as s0
    state "Supermap allocated" as s1
    [*] --> s0
    s0 --> s1: context-switch [!has_floor]
    s0 --> s0: context-switch
    s1 --> s1: context-switch [!has_floor]
    s1 --> s0: context-switch
    s1 --> s1: init-universe [flags_clear && !has_floor]
    s0 --> s1: scene-load [!has_floor]
    s0 --> s0: scene-load
    s1 --> s1: scene-load [!has_floor]
    s1 --> s0: scene-load
    s1 --> s0: release-cache
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No supermap | `0` | initial | d3_InteriorSupermap is 0. |  |
| Supermap allocated |  | normal | d3_InteriorSupermap points at a map. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No supermap | context-switch | `!has_floor` | Supermap allocated | d3sm_CreateMap(0, -d3_ShadowSupermapDepth, 1), then every object matching mask 0xc0 gets d3_ClearAuxSlotState. |  | `d3sm_CreateMap` `d3_TraverseSceneObjects` | `GOLDTL.d3_SelectSceneContext.c:322` |
| 1 | No supermap | context-switch |  | No supermap | The new scene has terrain and there was no interior shadow map, so nothing is needed. |  |  | `GOLDTL.d3_SelectSceneContext.c:326` |
| 2 | Supermap allocated | context-switch | `!has_floor` | Supermap allocated | Another indoor scene became visible; the existing shadow map is rebuilt for its objects. |  | `d3sm_Rebuild` | `GOLDTL.d3_SelectSceneContext.c:319` |
| 3 | Supermap allocated | context-switch |  | No supermap | The new scene has terrain, which carries its own shadow data, so the interior shadow map is freed. |  | `gv_Free3Fields` | `GOLDTL.d3_SelectSceneContext.c:327` |
| 4 | Supermap allocated | init-universe | `flags_clear && !has_floor` | Supermap allocated | A background scene was made live again and it is an indoor scene, so its shadow map is recomputed. |  | `d3sm_Rebuild` | `d3_InitUniverse.c:33` |
| 5 | No supermap | scene-load | `!has_floor` | Supermap allocated | The loaded scene has no floor. d3sm_CreateMap(0, -d3_ShadowSupermapDepth, 1); no d3_ClearAuxSlotState pass here. |  | `d3sm_CreateMap` | `d3_LoadScene.c:219` |
| 6 | No supermap | scene-load |  | No supermap | The loaded scene has a floor and no map exists. |  |  | `d3_LoadScene.c:222` |
| 7 | Supermap allocated | scene-load | `!has_floor` | Supermap allocated | The loaded scene has no floor; the existing map is rebuilt. |  | `d3sm_Rebuild` | `d3_LoadScene.c:216` |
| 8 | Supermap allocated | scene-load |  | No supermap | The loaded scene has a floor, so the map is freed. |  | `gv_Free3Fields` | `d3_LoadScene.c:223` |
| 9 | Supermap allocated | release-cache |  | No supermap | Engine shutdown releases the shadow cache and frees the map. |  | `gv_Free3Fields` | `d3s_ReleaseCache.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `context-switch` | non-quiet context switch | d3_SelectSceneContext reached the supermap phase. |
| `init-universe` | d3_InitUniverse(flags) | The current scene's released runtime data is rebuilt, which also decides whether the interior needs its walk map. |
| `scene-load` | d3_LoadScene | A scene file was read into the current context. |
| `release-cache` | d3s_ReleaseCache | The shadow cache is released, called by d3_Shutdown. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_floor` | input | bool | 0 |  | d3_CurrentFloor != 0 after the target context is loaded. |
| `flags_clear` | input | bool | 1 |  | d3_UniverseStateFlags ends at 0 in d3_InitUniverse. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SelectSceneContext` | C source | RELOC | GOLDTL `0x004432d0` | [`GOLDTL.d3_SelectSceneContext.c`](../../../../src/Develop/Units/d3/GOLDTL.d3_SelectSceneContext.c) |
| `d3_InitUniverse` | C source | RELOC | GOLDTL `0x0043aa30` | [`d3_InitUniverse.c`](../../../../src/Develop/Units/d3/d3_InitUniverse.c) |
| `d3_LoadScene` | C source | RELOC | GOLDTL `0x00448360` | [`d3_LoadScene.c`](../../../../src/Develop/Units/d3/d3_LoadScene.c) |
| `d3s_ReleaseCache` | C source | RELOC | GOLDTL `0x00456cf0` | [`d3s_ReleaseCache.c`](../../../../src/Develop/Units/d3/d3s_ReleaseCache.c) |

## Notes

- GOLD keeps the same test in d3_RefreshSceneForFlags with g_633df8 and d3sm_Build (d3_RefreshSceneForFlags.c:38).
