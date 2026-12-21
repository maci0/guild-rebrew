# Universe state flags (released scene buffers)

Generated from [`data/engine3d/d3-universe-state-flags.json`](../../data/engine3d/d3-universe-state-flags.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Scene context (universe) slot lifecycle](d3-scene-context.md)

d3_UniverseStateFlags records which runtime buffers of the current context are marked released: bit 1 for inflated object banks, bit 2 for floor geometry. The deinit call stores its argument, the init call clears the bits it was given. Only GOLD acts on bit 1; GOLDTL and GOLDDETL store it without touching objects.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-universe-state-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 5 | 7 | `d3_UniverseStateFlags` |

Reviewed: a second reader compared every transition with the code.

![Universe state flags (released scene buffers)](../../svg/engine3d/d3-universe-state-flags.svg)

```mermaid
stateDiagram-v2
    state "0 Everything live" as s0
    state "1 Object banks released" as s1
    state "2 Floor buffers released" as s2
    state "3 Objects and floor released" as s3
    state "Store new value" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s4: deinit
    any_state --> s4: init
    any_state --> s0: clear
    s4 --> s0: [f == 0]
    s4 --> s1: [f == 1]
    s4 --> s2: [f == 2]
    s4 --> s3: [f == 3]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Everything live | `0` | initial | The current scene is fully usable: object render banks and floor geometry are in memory. |  |
| 1 Object banks released | `1` | normal | Object banks are marked released. In GOLD the per-object render banks were freed and must be inflated again before drawing; GOLDTL and GOLDDETL free nothing for this bit (they only release the terrain surfaces when a floor exists, whatever the argument). |  |
| 2 Floor buffers released | `2` | normal | The floor (terrain) geometry is marked released. GOLD freed the floor geometry buffers; GOLDTL and GOLDDETL call d3_UniverseCleanupNoop and release the terrain surfaces. |  |
| 3 Objects and floor released | `3` | normal | Both groups are marked released, the state of a scene that is parked in the background. What was really freed depends on the edition (see s1 and s2). |  |
| Store new value |  | choice | Transient point where the freshly computed flag value picks one of the four flag states. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | deinit |  | Store new value | GOLDTL and GOLDDETL: with a floor, bit 2 calls d3_UniverseCleanupNoop and d3_ReleaseTerrainSurfaces always runs. GOLD: bit 2 with a floor calls d3_ReleaseFloorGeometryBuffers, bit 1 visits all nodes (mask 0x1ff) with d3_FreeObjectInflatedBanks (d3_SetSceneVisitFlags.c:25-31). The argument is stored unmasked. | `f = arg` | `d3_UniverseCleanupNoop` `d3_ReleaseTerrainSurfaces` `d3_ReleaseFloorGeometryBuffers` `d3_VisitSceneNodes` `d3_FreeObjectInflatedBanks` | `d3_DeinitUniverse.c:45` |
| 1 | any state | init |  | Store new value | GOLDTL and GOLDDETL: with a floor d3_RebuildFloorMeshes runs and bit 2 adds d3_UniverseFloorInitNoop. GOLD: bit 2 with a floor calls d3_InitFloorGeometryBuffers, bit 1 visits all nodes with d3_InflateObject (d3_RefreshSceneForFlags.c:28-36). If the result is 0, a supermap exists and there is no floor, the supermap is rebuilt (d3sm_Rebuild in GOLDTL and GOLDDETL, d3sm_Build in GOLD, d3_RefreshSceneForFlags.c:38-39). | `f = ~arg & 3` | `d3_RebuildFloorMeshes` `d3_UniverseFloorInitNoop` `d3sm_Rebuild` `d3_InitFloorGeometryBuffers` `d3_VisitSceneNodes` `d3_InflateObject` `d3sm_Build` | `d3_InitUniverse.c:32` |
| 2 | any state | clear |  | 0 Everything live | Also d3_DisposeSceneContext.c:74. | `f = 0` |  | `d3_ClearSceneState.c:137` |
| 3 | Store new value | automatic | `f == 0` | 0 Everything live | Nothing is released any more; the scene can be drawn. |  |  | `d3_InitUniverse.c:32` |
| 4 | Store new value | automatic | `f == 1` | 1 Object banks released | Only the object render banks are marked released. |  |  | `d3_DeinitUniverse.c:45` |
| 5 | Store new value | automatic | `f == 2` | 2 Floor buffers released | Only the floor geometry is marked released. |  |  | `d3_DeinitUniverse.c:45` |
| 6 | Store new value | automatic | `f == 3` | 3 Objects and floor released | Objects and floor are both marked released. |  |  | `d3_DeinitUniverse.c:45` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `deinit` | d3_DeinitUniverse(arg) / GOLD d3_SetSceneVisitFlags(arg) | A scene that is not shown is told to release runtime buffers to save memory; the argument names which groups. |
| `init` | d3_InitUniverse(arg) / GOLD d3_RefreshSceneForFlags(arg) | A scene is about to be used again and the named buffer groups are rebuilt. |
| `clear` | scene cleared | d3_ClearSceneState or d3_DisposeSceneContext zero the flags. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `arg` | input | int | 3 | 0..3 | flags argument of the call. |
| `f` | internal | int | 0 | 0..3 | Value written to d3_UniverseStateFlags. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_DeinitUniverse` | C source | RELOC | GOLDTL `0x0043a9c0` | [`d3_DeinitUniverse.c`](../../../../src/Develop/Units/d3/d3_DeinitUniverse.c) |
| `d3_InitUniverse` | C source | RELOC | GOLDTL `0x0043aa30` | [`d3_InitUniverse.c`](../../../../src/Develop/Units/d3/d3_InitUniverse.c) |
| `d3_SetSceneVisitFlags` | C source | RELOC | GOLD `0x0043db30` | [`d3_SetSceneVisitFlags.c`](../../../../src/Develop/Units/d3/d3_SetSceneVisitFlags.c) |
| `d3_RefreshSceneForFlags` | C source | RELOC | GOLD `0x0043deb0` | [`d3_RefreshSceneForFlags.c`](../../../../src/Develop/Units/d3/d3_RefreshSceneForFlags.c) |
| `d3_ClearSceneState` | C source | RELOC | GOLDTL `0x00442e30` | [`d3_ClearSceneState.c`](../../../../src/Develop/Units/d3/d3_ClearSceneState.c) |
| `d3_DisposeSceneContext` | C source | RELOC | GOLDTL `0x004437a0` | [`d3_DisposeSceneContext.c`](../../../../src/Develop/Units/d3/d3_DisposeSceneContext.c) |

## Notes

- The value is saved per context at slot +0x3d8 and restored by d3_SelectSceneContext (GOLDTL.d3_SelectSceneContext.c:97 and :213).
- Both calls format a debug line ('du ...' and 'iu ...') into a local buffer that is never printed.
- d3_InflateObject (GOLD 0x0043dbc0, NEAR_MATCHING) is only referenced as a callee. Its body was not used as evidence.
