# Gold render option cache

Generated from [`data/engine3d/d3d-gold-render-options.json`](../../data/engine3d/d3d-gold-render-options.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

Gold only. d3d_ApplyRenderOptions sends a 12 byte render option block (option bits, fill mode at +4, largest mip filter at +8) to the Direct3D device. The byte at 0x00633433 says whether the device already holds a full set: the first call after device creation sets every render and texture stage state and marks the byte, later calls only send the options that differ from the copy cached at 0x00fe7670. Both paths then copy the new block into that cache.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3d-gold-render-options)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `*(unsigned char*) 0x00633433` |

Reviewed: a second reader compared every transition with the code.

![Gold render option cache](../../svg/engine3d/d3d-gold-render-options.svg)

```mermaid
stateDiagram-v2
    state "0 Not set" as s0
    state "1 Full set sent" as s1
    [*] --> s0
    s0 --> s1: apply
    s1 --> s1: apply [differs]
    s1 --> s1: apply [!differs]
    s1 --> s0: create-device
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not set | `0` | initial | The device has not received render options yet, so nothing in the cache can be trusted. |  |
| 1 Full set sent | `1` | normal | The device state matches the cached block, so only changes need to be sent. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not set | apply |  | 1 Full set sent | The first call sends depth mode, blending, filtering, mip level, dithering, specular and fog states in full, then marks the device as set and caches the block. | `full_set = 1` | `IDirect3DDevice::SetRenderState` `IDirect3DDevice::SetTextureStageState` | `0x00436d9b` |
| 1 | 1 Full set sent | apply | `differs` | 1 Full set sent | Only the options that changed since the cached block are sent; the depth mode is sent every time. The new block replaces the cache. |  | `IDirect3DDevice::SetRenderState` `IDirect3DDevice::SetTextureStageState` | `0x00436564` |
| 2 | 1 Full set sent | apply | `!differs` | 1 Full set sent | Nothing changed except the depth mode, which is resent; the cache is rewritten with the same bytes. |  |  | `0x0043689d` |
| 3 | 1 Full set sent | create-device |  | 0 Not set | A new device starts without state, so the next apply sends the full set again. | `full_set = 0` |  | `0x004364d1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `apply` | d3d_ApplyRenderOptions(options) | The renderer applies the options of the next draw batch. |
| `create-device` | d3d_CreateRenderDevice() | A new render device is created, for example after a display mode change. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `differs` | input | bool | 0 |  | At least one option of the new block differs from the cached block at 0x00fe7670. |
| `full_set` | output | bool | 0 |  | The byte at 0x00633433: 1 once the device has received the full option set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3d_ApplyRenderOptions` | native disassembly | RELOC | GOLD `0x00436560` | [`d3_d3d.c`](../../../../src/Develop/Units/d3/d3_d3d.c) |
| `d3d_CreateRenderDevice` | native disassembly | RELOC | GOLD `0x00436160` | [`d3_d3d.c`](../../../../src/Develop/Units/d3/d3_d3d.c) |

## Notes

- In d3d_ApplyRenderOptions the read of 0x00633433 at 0x00436564, the store of 1 at 0x00436d9b and the 12 byte copy to 0x00fe7670 at 0x0043689d were checked in native; the per-option order of the C body (d3d_ApplyRenderOptions:5-366) was compared with native: the 38 device calls appear in the same order with the same method (SetRenderState +0x58, SetTextureStageState +0xa0, the one +0x60 call with 4, 0), the same state ids and values, and the same logged line numbers 0x203 to 0x269.
- The same file holds d3d_SetViewportProjection (GOLD 0x00436de0), which keeps its own cache of the viewport rectangle at 0x005f9430 and of the near and far clip at 0x005f9440; d3d_CreateRenderDevice resets both to -1 (d3d_CreateRenderDevice:19,21) so the next call always reaches the device.
- d3d_DrawTriangleList (GOLD 0x00436510) in the same file draws an indexed triangle list and keeps no state.
- d3_Init passes d3_DefaultRenderStateFlags (GOLD and GOLDDE 0x005fb5b4) as the first block: option bits 350 (0x15e), fill mode 3, largest mip filter 2. main_CreateGameWindowAndDevice first sets bit 0 and clears bits 1 and 2 of the second byte, which leaves 0x15e unchanged.
