# Apply graphics options to the engine

Generated from [`data/engine3d/d3-graphics-options-apply.json`](../../data/engine3d/d3-graphics-options-apply.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

d3_ApplyGraphicsOptions pushes the option screen settings into the engine: shadow detail, model LOD mode, texture scale, fog density, character mirror flag, low poly characters, camera limits, floor mipmapping, highlight mode and gamma. Each step event is the next block of the one call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-graphics-options-apply)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Apply graphics options to the engine](../../svg/engine3d/d3-graphics-options-apply.svg)

```mermaid
stateDiagram-v2
    state "Options not being applied" as s0
    state "Shadow detail mapped" as s1
    state "Model LOD mode applied" as s2
    state "Render quality and fog set" as s3
    state "Character detail applied" as s4
    state "Camera limits and floor mipmapping set" as s5
    state "Unused objects released, highlight set" as s6
    [*] --> s0
    s0 --> s1: apply
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Options not being applied |  | initial | The engine runs with the settings of the last apply. |  |
| Shadow detail mapped |  | normal | The shadow option became a shadow texture size and the default character mirror flag. |  |
| Model LOD mode applied |  | normal | The model detail option was turned into the engine LOD mode; a change forces the world scene to reload its models. | [Model LOD mode](d3-lod-mode.md) |
| Render quality and fog set |  | normal | Floor mipmapping, texture scale and shadow size were sent to the renderer and outdoor fog distance follows the fog slider. |  |
| Character detail applied |  | normal | World characters got the mirror flag and the low poly stand-in mode from the character detail option. | [Low poly character mode](ch-low-poly-mode.md) |
| Camera limits and floor mipmapping set |  | normal | Minimum and maximum camera height presets follow the camera limit option. |  |
| Unused objects released, highlight set |  | normal | Context 0 was purged of unused scene objects and the hover highlight mode matches the detail option. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Options not being applied | apply |  | Shadow detail mapped | Shadow detail 0 means no shadows, 1 means 0x20 pixel shadow textures, 2 means 0x40 pixel ones. Levels 0 and 1 also set the default mirror flag for characters; level 2 clears it. | `shadow_size = opt_shadow == 0 ? 0 : (opt_shadow == 2 ? 0x40 : 0x20)`<br>`mirror = opt_shadow != 2` | `d3_UpdateSceneDetailLevel` | `d3_ApplyGraphicsOptions.c:212` |
| 1 | Shadow detail mapped | step |  | Model LOD mode applied | LOD option 0 selects mode 2 (low detail models), option 1 mode 4 (high detail), anything else 0. When the mode changes, context 0 is selected and d3_ReloadSceneResources(0x40, 3, 0) swaps the models. | `reloaded = (opt_lod == 0 ? 2 : (opt_lod == 1 ? 4 : 0)) != lod_mode`<br>`lod_mode = opt_lod == 0 ? 2 : (opt_lod == 1 ? 4 : 0)` | `d3_SelectSceneContext` `d3_ReloadSceneResources` | `d3_ApplyGraphicsOptions.c:228` |
| 2 | Model LOD mode applied | step |  | Render quality and fog set | The renderer gets floor mipmapping, texture reduction (2 minus the texture scale option) and the shadow size. Outside buildings the fog distance scale becomes 1 minus fog density percent. | `fog_set = !in_building` | `d3_ConfigureSceneRenderQuality` | `d3_ApplyGraphicsOptions.c:241` |
| 3 | Render quality and fog set | step |  | Character detail applied | All 768 character slots that live in the world scene get the mirror flag, then the low poly mode is set from the character detail option. |  | `ch_SetLowPolyMode` | `d3_ApplyGraphicsOptions.c:245` |
| 4 | Character detail applied | step |  | Camera limits and floor mipmapping set | Camera height presets are copied for the chosen limit option; in the world view the camera height is re-evaluated. Floor mipmapping is switched only if it differs. | `height_reevaluated = in_world_hud` | `d3_SetCameraHeightFraction` `d3_SetFloorMipmapping` | `d3_ApplyGraphicsOptions.c:251` |
| 5 | Camera limits and floor mipmapping set | step |  | Unused objects released, highlight set | In context 0 unused scene objects are released and object highlighting is enabled only with graphic details on. | `highlight = gfx_details` | `d3_SelectSceneContext` `d3_ReleaseUnusedSceneObjects` `d3_SetHighlightMode` | `d3_ApplyGraphicsOptions.c:259` |
| 6 | Unused objects released, highlight set | step |  | Options not being applied | Brightness, contrast and gamma are computed per color channel from the master and channel sliders and sent to the device. |  | `d3_SetGammaParams` | `d3_ApplyGraphicsOptions.c:269` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `apply` | d3_ApplyGraphicsOptions() | The player confirmed the graphics options screen, or saved options are applied after loading. |
| `step` | next block | The same call continues with its next block; no outside stimulus is involved. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opt_shadow` | input | int | 2 | 0..2 | d3_OptShadowDetail. |
| `opt_lod` | input | int | 1 | 0..2 | d3_OptLodHandling. |
| `lod_mode` | internal | int | 2 | 0 = none, 2 = low, 4 = high | d3_ModelDetailMode, the engine's model detail mode before and after the call. |
| `in_building` | input | bool | 0 |  | d2_VisitedBuilding or d2_InteriorBuilding is set. |
| `in_world_hud` | input | bool | 1 |  | gm_InWorldHud. |
| `gfx_details` | input | bool | 1 |  | Low byte of d3_GfxDetails is nonzero. |
| `shadow_size` | output | int | 0 |  | Shadow texture size passed to d3_ConfigureSceneRenderQuality (0 switches shadows off). |
| `mirror` | output | bool | 0 |  | ch_DefaultMirrorFlag. |
| `reloaded` | output | bool | 0 |  | Scene resources were reloaded because the LOD mode changed. |
| `highlight` | output | bool | 0 |  | Argument of d3_SetHighlightMode. |
| `fog_set` | output | bool | 0 |  | d3_FogDistanceScale was recomputed from the fog slider in this call; it is left alone while the player is inside a building. |
| `height_reevaluated` | output | bool | 0 |  | d3_SetCameraHeightFraction was called in this call, which happens only in the world view. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ApplyGraphicsOptions` | C source | RELOC | GOLDTL `0x005e22a0` | [`d3_ApplyGraphicsOptions.c`](../../../../src/Develop/Units/d3/d3_ApplyGraphicsOptions.c) |

## Sub-machines

- [Low poly character mode](ch-low-poly-mode.md): ch_SetLowPolyMode applies the character detail option to every character slot and stores ch_LowPolyMode = 2 - option. Characters either get a low poly stand-in model for distant views or lose it. A cutscene forces 0 while it runs and puts the previous value back afterwards.
- [Model LOD mode](d3-lod-mode.md): d3_ModelDetailMode selects which model variants the loaders use. It is set from the registry string 'd3io_LODMode' when the engine config is read and from the LOD option when graphics options are applied.

## Notes

- No GOLD address is recorded for this function.
