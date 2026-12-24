# Model LOD mode

Generated from [`data/engine3d/d3-lod-mode.json`](../../data/engine3d/d3-lod-mode.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md) / [Apply graphics options to the engine](d3-graphics-options-apply.md)

d3_ModelDetailMode selects which model variants the loaders use. It is set from the registry string 'd3io_LODMode' when the engine config is read and from the LOD option when graphics options are applied.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-lod-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 6 | `d3_ModelDetailMode` |

Reviewed: a second reader compared every transition with the code.

![Model LOD mode](../../svg/engine3d/d3-lod-mode.svg)

```mermaid
stateDiagram-v2
    state "0 No LOD selection" as s0
    state "1 d3io_LOD_SWITCH" as s1
    state "2 d3io_LOD_LOW" as s2
    state "4 d3io_LOD_HIGH" as s3
    state "any state" as any_state
    [*] --> s2
    any_state --> s1: registry [reg_mode == 1]
    any_state --> s2: registry [reg_mode == 2]
    any_state --> s3: registry [reg_mode == 4]
    any_state --> s2: options [opt_lod == 0]
    any_state --> s3: options [opt_lod == 1]
    any_state --> s0: options
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 No LOD selection | `0` | normal | Models are loaded without a low detail or switching variant. Set when the LOD option is neither 0 nor 1. None of the readers found matches 0. |  |
| 1 d3io_LOD_SWITCH | `1` | normal | Models are loaded with all detail levels so that the engine can switch by distance (readers test (mode & 0x7f) == 1 in d3_AcquireModel, d3_LoadModel and d3_AttachCachedModelParts). |  |
| 2 d3io_LOD_LOW | `2` | initial | Only the low detail model variants are used (d3_FormatModelVariantName tests (mode & 0x7f) == 2). |  |
| 4 d3io_LOD_HIGH | `4` | normal | Only the high detail model variants are used. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | registry | `reg_mode == 1` | 1 d3io_LOD_SWITCH | The registry asks for distance based switching. | `mode = 1` |  | `d3_ReadRegistryConfig.c:117` |
| 1 | any state | registry | `reg_mode == 2` | 2 d3io_LOD_LOW | The registry asks for low detail models. | `mode = 2` |  | `d3_ReadRegistryConfig.c:120` |
| 2 | any state | registry | `reg_mode == 4` | 4 d3io_LOD_HIGH | The registry asks for high detail models. | `mode = 4` |  | `d3_ReadRegistryConfig.c:123` |
| 3 | any state | options | `opt_lod == 0` | 2 d3io_LOD_LOW | The player chose the low model detail option. If that is a change, the world scene reloads its models. | `reloads += mode != 2`<br>`mode = 2` | `d3_SelectSceneContext` `d3_ReloadSceneResources` | `d3_ApplyGraphicsOptions.c:229` |
| 4 | any state | options | `opt_lod == 1` | 4 d3io_LOD_HIGH | The player chose the high model detail option. If that is a change, the world scene reloads its models. | `reloads += mode != 4`<br>`mode = 4` | `d3_SelectSceneContext` `d3_ReloadSceneResources` | `d3_ApplyGraphicsOptions.c:232` |
| 5 | any state | options |  | 0 No LOD selection | Any other option value leaves the local default 0, which is stored like the others. | `reloads += mode != 0`<br>`mode = 0` | `d3_SelectSceneContext` `d3_ReloadSceneResources` | `d3_ApplyGraphicsOptions.c:234` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `registry` | d3_ReadRegistryConfig reads the key | At engine setup the registry settings are read and may name a LOD mode. |
| `options` | d3_ApplyGraphicsOptions | The graphics options are applied with the player's model detail choice. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `reg_mode` | input | int | 0 | 0 = missing or unknown, 1 = d3io_LOD_SWITCH, 2 = d3io_LOD_LOW, 4 = d3io_LOD_HIGH | Registry string d3io_LODMode. |
| `opt_lod` | input | int | 1 | 0..2 | d3_OptLodHandling. |
| `mode` | internal | int | 2 |  | Current d3_ModelDetailMode value. |
| `reloads` | output | int | 0 |  | Number of scene reloads caused by option changes. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ReadRegistryConfig` | C source | RELOC | GOLDTL `0x0044c940` | [`d3_ReadRegistryConfig.c`](../../../../src/Develop/Units/d3/d3_ReadRegistryConfig.c) |
| `d3_ApplyGraphicsOptions` | C source | RELOC | GOLDTL `0x005e22a0` | [`d3_ApplyGraphicsOptions.c`](../../../../src/Develop/Units/d3/d3_ApplyGraphicsOptions.c) |

## Notes

- The start value 2 comes from main_CreateGameWindowAndDevice.c:317 (seen by grep only; that file is not part of this slice part).
- A missing or unrecognized registry string leaves the mode unchanged. The registry values are only read when 'd3_registry_version' is 3.
- Bit 0x80 of the mode is tested by d3_FormatModelVariantName.c:20; no writer of that bit was found in the files read here.
- d3_ReadRegistryConfig has only a GOLDTL address.
