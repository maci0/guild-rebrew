# GOLD floor render mode switch

Generated from [`data/engine3d/d3-floor-render-mode.json`](../../data/engine3d/d3-floor-render-mode.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Floor chunk LOD step with hysteresis](d3-floor-chunk-lod.md)

The low nibble of the floor's chunkRenderModeFlags is the render mode. d3_SetFloorRenderMode rebuilds the floor geometry buffers only when the requested mode differs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-floor-render-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![GOLD floor render mode switch](../../svg/engine3d/d3-floor-render-mode.svg)

```mermaid
stateDiagram-v2
    state "Buffers match mode" as s0
    state "Rebuilding buffers" as s1
    [*] --> s0
    s0 --> s1: set [tag != mode]
    s0 --> s0: set
    s1 --> s0: [relight]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Buffers match mode |  | initial | The terrain vertex buffers were built for the stored detail mode. This is the normal state. |  |
| Rebuilding buffers |  | normal | d3_ReleaseFloorGeometryBuffers, mode nibble replaced, d3_InitFloorGeometryBuffers, optionally d3_RebuildFloorLightMask. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Buffers match mode | set | `tag != mode` | Rebuilding buffers | The detail setting changed: the terrain buffers are thrown away and built again for the new mode. | `mode = tag`<br>`rebuilds++` | `d3_ReleaseFloorGeometryBuffers` `d3_InitFloorGeometryBuffers` | `d3_SetFloorRenderMode.c:17` |
| 1 | Buffers match mode | set |  | Buffers match mode | The same mode is requested again: nothing to rebuild. |  |  | `d3_SetFloorRenderMode.c:14` |
| 2 | Rebuilding buffers | automatic | `relight` | Buffers match mode | The caller wants terrain lighting recomputed for the new buffers. |  | `d3_RebuildFloorLightMask` | `d3_SetFloorRenderMode.c:20` |
| 3 | Rebuilding buffers | automatic |  | Buffers match mode | The caller will relight the terrain itself later. |  |  | `d3_SetFloorRenderMode.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d3_SetFloorRenderMode(floor, tag, flag) | The scene detail option was applied and passes the terrain mode it implies. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tag` | input | int | 1 | 0..15 | Requested mode. |
| `relight` | input | bool | 1 |  | Third argument: rebuild the light mask. |
| `mode` | internal | int | 0 | 0..15 | Stored mode nibble. |
| `rebuilds` | output | int | 0 |  | Buffer rebuilds. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetFloorRenderMode` | C source | RELOC | GOLD `0x00446dc0` | [`d3_SetFloorRenderMode.c`](../../../../src/Develop/Units/d3/d3_SetFloorRenderMode.c) |

## Notes

- d3_UpdateSceneDetailLevel calls it with the detail setting shifted right by one. The mode also sets the minimum chunk LOD step (1 << mode) in d3-floor-chunk-lod-smoothing.
- Only a GOLD address is listed.
