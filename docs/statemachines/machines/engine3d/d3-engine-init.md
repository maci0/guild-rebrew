# 3D engine initialized flag

Generated from [`data/engine3d/d3-engine-init.json`](../../data/engine3d/d3-engine-init.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

d3_Init brings the 3D engine up once the device exists and sets d3_Initialized; d3_Shutdown clears it. Rendering and scene update entry points test the flag before doing any work.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-engine-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 4 | `d3_Initialized` |

Reviewed: a second reader compared every transition with the code.

![3D engine initialized flag](../../svg/engine3d/d3-engine-init.svg)

```mermaid
stateDiagram-v2
    state "Engine not initialized" as s0
    state "Engine initialized" as s1
    [*] --> s0
    s0 --> s1: init
    s1 --> s1: init
    s1 --> s0: shutdown
    s0 --> s0: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Engine not initialized | `0` | initial | No scene can be drawn or updated; render entry points return early. |  |
| Engine initialized | `1` | normal | Lists, lights, textures, render states and the viewport are set up and scene context 0 is current and empty. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Engine not initialized | init |  | Engine initialized | The 0x58 byte config is copied and the window rectangle clamped to the screen, the object, model and animation lists are reset to their sentinels, light buffers for 0x200 lights (at most 8 active) and textures are created, default render states applied and fog switched on. After the flag is set the viewport and field of view are computed and all 64 scene context slots are zeroed. | `ret = 1` | `d3_InitSceneObject` `d3_InitLightBuffers` `d3_InitTextures` `d3_ResetRenderStates` `d3_SetFogEnabled` `d3_SetFloorRenderFlags` `d3_SelectShadowTextureFormat` `InitColorTable` `d3_SetViewport` `d3_InitRenderVertexBuffer` | `d3_Init.c:139` |
| 1 | Engine initialized | init |  | Engine initialized | The function has no guard against a second call; it would reset every list and context again. | `ret = 1` |  | `d3_Init.c:55` |
| 2 | Engine initialized | shutdown |  | Engine not initialized | The flag is cleared first. Every other used scene context is selected in turn and its objects, mesh objects, floor, sky and +0x3c8 block are freed; then the original context is selected again and treated the same way, the render vertex buffer is released, every cached model (through its release callback) and animation is freed, the render node pool, sky system, texture cache, render textures and light buffers are released. |  | `d3_SelectSceneContext` `d3_DisposeObject` `d3_FreeMeshObject` `d3_ReleaseRenderDeviceContext` `d3_FreeSkyDome` `m_FreeTracked` `d3_ReleaseRenderVertexBuffer` `d3_ReleaseAGFMesh` `d3_ReleaseAnim` `m_pool_free_all` `d3_DestroySkySystem` `d3s_ReleaseCache` `d3_ReleaseAllRenderTextures` `d3_ResetLightBuffers` | `d3_Shutdown.c:183` |
| 3 | Engine not initialized | shutdown |  | Engine not initialized | Shutting down an engine that is not up does nothing. |  |  | `d3_Shutdown.c:179` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3_Init(cfg) | Program start: the device exists and the 3D engine is brought up with the window configuration. |
| `shutdown` | d3_Shutdown() | Program end or a device change: the 3D engine is taken down. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ret` | output | int | 0 |  | Return value of d3_Init. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_Init` | C source | RELOC | GOLDTL `0x00439020` | [`d3_Init.c`](../../../../src/Develop/Units/d3/d3_Init.c) |
| `d3_Shutdown` | C source | RELOC | GOLDTL `0x00439490` | [`d3_Shutdown.c`](../../../../src/Develop/Units/d3/d3_Shutdown.c) |
| `d3_Init` | native disassembly | RELOC | GOLD `0x0043bc20` | [`GOLD.d3_Init.c`](../../../../src/Develop/Units/d3/GOLD.d3_Init.c) |

## Notes

- d3_Shutdown (GOLDTL, d3_Shutdown.c:174-241) was read in full; d3_ShutdownNoop and d3_ShutdownFinalNoop do nothing.
- GOLD reads the flag under the name d3_GoldInitialized (d3_RenderDefaultFrame.c:13).
- GOLD 0x0043bc20 (1564 bytes) is the GOLD engine start; its C body is GOLD.d3_Init.c (SIZE_MISMATCH). main_InitGraphicsAndUi calls it at 0x00532042 with the graphics config, the game window and the instance handle and calls d3_CreateSceneCameras when it returns nonzero, as GOLDTL main_CreateGameWindowAndDevice does with d3_Init at 0x00538b5b. It sets the byte at 0x00633451 to 1, the flag that GOLD d3_Shutdown (0x0043c240, the next function) tests and clears, and returns 1. Besides the calls d3_Init also makes (d3_InitSceneObject twice, InitColorTable, texture and viewport setup) it selects the DirectDraw driver and render device, allocates d3:PolyList1 and d3:PolyList2, builds the sine table, the floor tile renderer, the shadow system and the shadow_fake object. Just before it sets d3_Initialized it calls d3_SetHardwareRendering with the byte at 0x0063345c, which holds the result of d3d_SelectRenderDevice when a Direct3D device was chosen and 0 otherwise (GOLD.d3_Init.c:146-147, :234).
