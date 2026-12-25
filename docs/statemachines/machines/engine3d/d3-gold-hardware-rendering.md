# Gold hardware rendering switch

Generated from [`data/engine3d/d3-gold-hardware-rendering.json`](../../data/engine3d/d3-gold-hardware-rendering.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

Gold only. The byte at 0x00633450 says whether the scene is drawn through the Direct3D device (1) or by the software path (0). d3_SetHardwareRendering turns it on only when a render device exists (d3_HardwareAvailable) and the caller asks for it. When the value changes after engine init, the scene render cache is dropped, all textures are reloaded and the scene is relit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-hardware-rendering)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `*(unsigned char*) 0x00633450` |

Reviewed: a second reader compared every transition with the code.

![Gold hardware rendering switch](../../svg/engine3d/d3-gold-hardware-rendering.svg)

```mermaid
stateDiagram-v2
    state "0 Software" as s0
    state "1 Hardware" as s1
    [*] --> s0
    s0 --> s1: set [device && enabled]
    s1 --> s1: set [device && enabled]
    s1 --> s0: set [!(device && enabled)]
    s0 --> s0: set [!(device && enabled)]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Software | `0` | initial | The scene is drawn without the Direct3D device paths that check this byte. |  |
| 1 Hardware | `1` | normal | The scene is drawn through the Direct3D device. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Software | set | `device && enabled` | 1 Hardware | Hardware rendering is switched on. Object aux slots are cleaned when the engine is up, the floor tile cache and the active sky's dome vertices are reset, and because the value changed the scene cache, textures and lighting are rebuilt when the engine is initialised. | `hw = 1` | `d3_TraverseSceneObjects(d3_CleanupObjectAuxSlots)` `d3_ResetFloorTileCache` `d3_ResetSkyDomeVertices` `d3_InvalidateSceneRenderCache` `d3_ReloadAllTextures` `UpdateSceneLighting` | `d3_SetHardwareRendering.c:28` |
| 1 | 1 Hardware | set | `device && enabled` | 1 Hardware | A repeated request still cleans the aux slots and resets the floor tile and sky dome caches, but textures are not reloaded because the value did not change. |  | `d3_TraverseSceneObjects(d3_CleanupObjectAuxSlots)` `d3_ResetFloorTileCache` `d3_ResetSkyDomeVertices` | `d3_SetHardwareRendering.c:26` |
| 2 | 1 Hardware | set | `!(device && enabled)` | 0 Software | Hardware rendering is switched off, or no device exists. When the engine is initialised the scene cache, textures and lighting are rebuilt for the software path. | `hw = 0` | `d3_InvalidateSceneRenderCache` `d3_ReloadAllTextures` `UpdateSceneLighting` | `d3_SetHardwareRendering.c:38` |
| 3 | 0 Software | set | `!(device && enabled)` | 0 Software | Software rendering stays on; nothing is rebuilt. |  |  | `d3_SetHardwareRendering.c:40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d3_SetHardwareRendering(enabled) | A caller asks for hardware or software rendering. The only caller found in source is the character debug dialog (call at 0x0043c0ae in d2_RunCharacterDebugDialog). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `enabled` | input | bool | 0 |  | Argument of d3_SetHardwareRendering: the caller wants hardware rendering. |
| `device` | input | bool | 0 |  | d3_HardwareAvailable: a Direct3D render device exists. d3_Shutdown releases the device only when this byte is set. |
| `initialized` | input | bool | 0 |  | d3_Initialized: the 3D engine has finished its init, so scene objects, textures and lighting exist. |
| `hw` | output | bool | 0 |  | The byte at 0x00633450. Read as the hardware rendering switch by the light flicker, object lighting, floor tile texture and sky dome code. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetHardwareRendering` | C source | RELOC | GOLD `0x0043bb70` | [`d3_SetHardwareRendering.c`](../../../../src/Develop/Units/d3/d3_SetHardwareRendering.c) |

## Notes

- The rebuild at d3_SetHardwareRendering.c:40 to 42 runs only when d3_Initialized is set; before init a change only stores the byte.
- 0x00633450 lies past the raw data of GOLD's .data section (raw bytes end at 0x00631000), so it is zero at load and the machine starts in software. The only writers are d3_SetHardwareRendering (0x0043bb93 stores 1, 0x0043bbd0 stores 0). Its caller at 0x0043c0ae is the GOLD engine init (GOLD 0x0043bc20, C in d3_Init.c; the inventory names that address d2_RunCharacterDebugDialog), which passes the device byte d3_HardwareAvailable after d3d_SelectRenderDevice and d3d_CreateRenderDevice and before it sets d3_Initialized (0x0043c0c7). So GOLD draws through Direct3D whenever a render device was created, and the init call triggers no rebuild.
