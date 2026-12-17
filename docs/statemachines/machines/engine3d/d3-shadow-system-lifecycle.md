# Shadow system start and stop (Gold)

Generated from [`data/engine3d/d3-shadow-system-lifecycle.json`](../../data/engine3d/d3-shadow-system-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

Gold only: d3_InitShadowSystem allocates the shadow working buffers and the texture cache, d3_ShutdownShadowSystem frees them. The texture size range is clamped to what the device supports.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-shadow-system-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 2 | 2 | `0xfb9218 buffer pointer (Gold)` |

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
| 1 | Ready | shutdown |  | Not initialised | Both buffers and the texture cache are freed, the limits zeroed, and the software shadow mesh destroyed if one exists. | `cells = 0`<br>`has_mesh = 0` | `m_FreeTracked` `d3s_FreeCache` `d3sm_Destroy` | `0x0045aed0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3_InitShadowSystem() | Engine start with the shadow parameters from the settings. |
| `shutdown` | d3_ShutdownShadowSystem() | Engine shutdown (called from d3_Shutdown). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `grid` | input | int | 8 | 0.. | gridSize argument: cells per side of the shadow grid. |
| `cells` | output | int | 0 |  | gridSize * gridSize, stored at 0x633dc4. 0 when the system is down. |
| `has_mesh` | internal | bool | 0 |  | The software shadow mesh object at 0x633df8 exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_InitShadowSystem` | native disassembly | SIZE_MISMATCH | GOLD `0x0045ad70` | [`d3_shadow_textures.c`](../../../../src/Develop/Units/d3/d3_shadow_textures.c) |
| `d3_ShutdownShadowSystem` | native disassembly | NEAR_MATCHING | GOLD `0x0045aed0` | [`d3_shadow_textures.c`](../../../../src/Develop/Units/d3/d3_shadow_textures.c) |

## Notes

- Both functions were read from Europa1400Gold.exe and agree with the C text in d3_shadow_textures.c lines 134 and 189.
- Not verified: the Gold functions d3_BuildShadowLodMesh, d3_BuildShadowGridMesh and d3_SubmitShadowDecal in the same file (C status SIZE_MISMATCH) were not read natively and are not modeled. They build geometry per call and no state variable was seen in their C text.
- Who creates the mesh at 0x633df8 was not looked up.
- The TL builds have no functions with these names in this file.
