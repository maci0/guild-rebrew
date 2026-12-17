# 3D engine initialized flag

Generated from [`data/engine3d/d3-engine-init.json`](../../data/engine3d/d3-engine-init.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

d3_Init brings the 3D engine up once the device exists and sets d3_Initialized; d3_Shutdown clears it. Rendering and scene update entry points test the flag before doing any work.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-engine-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 4 | `d3_Initialized` |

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
| 0 | Engine not initialized | init |  | Engine initialized | The 0x58 byte config is copied and the window rectangle clamped to the screen, the object, model and animation lists are reset to their sentinels, light buffers for 0x200 lights (at most 8 active) and textures are created, default render states applied and fog switched on. After the flag is set the viewport and field of view are computed and all 64 scene context slots are zeroed. | `ret = 1` | `d3_InitSceneObject` `d3_InitLightBuffers` `d3_InitTextures` `d3_ResetRenderStates` `d3_SetFogEnabled` `d3_SetFloorRenderFlags` `d3_SelectShadowTextureFormat` `InitColorTable` `d3_SetViewport` `d3_InitRenderVertexBuffer` | `d3_Init.c:130` |
| 1 | Engine initialized | init |  | Engine initialized | The function has no guard against a second call; it would reset every list and context again. | `ret = 1` |  | `d3_Init.c:67` |
| 2 | Engine initialized | shutdown |  | Engine not initialized | The flag is cleared first, then every used scene context is selected in turn and its objects are disposed. |  | `d3_SelectSceneContext` `d3_DisposeObject` | `d3_Shutdown.c:183` |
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

## Notes

- Only the head of d3_Shutdown (lines 170-190) was read for this machine; the rest of its teardown is not described here.
- GOLD reads the flag under the name d3_GoldInitialized (d3_RenderDefaultFrame.c:15). No GOLD address is recorded for d3_Init.
