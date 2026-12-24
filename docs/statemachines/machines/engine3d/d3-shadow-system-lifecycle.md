# Shadow system start and stop (Gold)

Generated from [`data/engine3d/d3-shadow-system-lifecycle.json`](../../data/engine3d/d3-shadow-system-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

Gold only: d3_InitShadowSystem allocates the shadow working buffers and the texture cache, d3_ShutdownShadowSystem frees them. The texture size range is clamped to what the device supports.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-shadow-system-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 2 | 2 | `0xfb9218 buffer pointer (Gold)` |

Reviewed: a second reader compared every transition with the code.

![Shadow system start and stop (Gold)](../../svg/engine3d/d3-shadow-system-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Not initialised" as s0
    state "Ready" as s1
    [*] --> s0
    s0 --> s1: init
    s1 --> s0: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not initialised |  | initial | No shadow buffers exist. Size limits and grid counts are 0. |  |
| Ready |  | normal | Buffers and texture cache exist. Shadows can be built and drawn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not initialised | init |  | Ready | The maximum shadow texture size is capped by the device limit at 0xfe7998 and the minimum by the maximum. A buffer of 48 bytes per grid cell and one of 600 bytes per 16 cells are allocated, colour factors reset to 1 and the texture cache created. | `cells = grid * grid` | `m_alloc` `d3s_CreateCache` | `0x0045ad70` |
| 1 | Ready | shutdown |  | Not initialised | Both buffers and the texture cache are freed, the limits zeroed, and the software shadow mesh destroyed if one exists. | `cells = 0`<br>`has_mesh = 0` | `m_FreeTracked` `d3s_FreeCache` `d3sm_Destroy` | `d3_ShutdownShadowSystem:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3_InitShadowSystem() | Engine start. The only call (Gold 0x0043bfc0, inside the function inventoried as d2_RunCharacterDebugDialog, right after d3_InitFloorTileRenderer) passes minSize from 0x00fe7420 and constants for the rest: maxSize 0x80, cache count 0x40, cache age 0x20, gridSize 0x40, gridParam 0x20; flag comes from register ebx. |
| `shutdown` | d3_ShutdownShadowSystem() | Engine shutdown (called from d3_Shutdown). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `grid` | input | int | 64 | 0.. | gridSize argument: cells per side of the shadow grid. The only caller passes 0x40. |
| `cells` | output | int | 0 |  | gridSize * gridSize, stored at 0x633dc4. 0 when the system is down. |
| `has_mesh` | internal | bool | 0 |  | The software shadow mesh object at 0x633df8 exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_InitShadowSystem` | native disassembly | RELOC | GOLD `0x0045ad70` | [`d3_shadow_textures.c`](../../../../src/Develop/Units/d3/d3_shadow_textures.c) |
| `d3_ShutdownShadowSystem` | C source | RELOC | GOLD `0x0045aed0` | [`d3_shadow_textures.c`](../../../../src/Develop/Units/d3/d3_shadow_textures.c) |

## Notes

- Both functions were read from Europa1400Gold.exe and agree with the C text of d3_InitShadowSystem and d3_ShutdownShadowSystem.
- The Gold functions d3_BuildShadowLodMesh (0x0045af40), d3_BuildShadowGridMesh (0x0045b500) and d3_SubmitShadowDecal (0x0045b8c0, which calls the other two) were read natively for global writes. The only globals they store are the fill counters of the two working buffers allocated by d3_InitShadowSystem: 0x00fb9220 for the position buffer at 0x00fb9258 (0x0045b214, 0x0045b632, 0x0045bca5) and 0x00fb925c for the UV buffer at 0x00fb9218 (0x0045b3ee, 0x0045b79a). Init, shutdown and d3_InvalidateSceneRenderCache reset both to 0, so they do not change the lifecycle state and are not modeled.
- The supermap at 0x633df8 is created with d3sm_CreateMap(0, -(0x633dcc), 1) by d3_LoadScene (GOLD 0x0044be60, RELOC, d3_LoadScene:170) and by d3_SelectSceneContext (GOLD call at 0x00447d75) when the scene has no floor; when a floor is present both destroy it with d3sm_Destroy and clear the pointer, otherwise an existing one is rebuilt with d3sm_Rebuild.
- The TL builds have no functions with these names in this file.
