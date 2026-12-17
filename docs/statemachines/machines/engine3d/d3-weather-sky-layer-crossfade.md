# Weather sky layer crossfade

Generated from [`data/engine3d/d3-weather-sky-layer-crossfade.json`](../../data/engine3d/d3-weather-sky-layer-crossfade.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Hourly weather and sky blend](d3-weather-sky-blend.md)

The sky has a base cloud layer (d3_SkyLayers) and a weather layer on top (d3_WeatherSkyLayer). The weather layer's alpha byte decides which one receives the next texture. At alpha 0 the hidden weather layer gets a new texture and fades in to 0xff over 1500. At alpha 0xff the hidden base layer gets a new texture and the weather layer fades out to 0. While a fade is under way no texture is swapped.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-weather-sky-layer-crossfade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 4 | `d3_WeatherSkyLayer[0x2a]` |

Reviewed: a second reader compared every transition with the code.

![Weather sky layer crossfade](../../svg/engine3d/d3-weather-sky-layer-crossfade.svg)

```mermaid
stateDiagram-v2
    state "Base layer shown" as s0
    state "Weather layer fading in" as s1
    state "Weather layer shown" as s2
    state "Weather layer fading out" as s3
    [*] --> s0
    s0 --> s1: update [sky_active]
    s1 --> s2: fade-done
    s2 --> s3: update [sky_active]
    s3 --> s0: fade-done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Base layer shown | `0x00` | initial | Only the base cloud layer is visible. Weather layer alpha byte (layer+0x2a, Gold +0x26) is 0. |  |
| Weather layer fading in |  | normal | The new cloud picture on the weather layer is becoming visible over the old one. | [Sky layer alpha fade](d3-sky-layer-alpha-fade.md) |
| Weather layer shown | `0xff` | normal | The weather layer fully covers the base layer. |  |
| Weather layer fading out |  | normal | The weather layer is becoming transparent and reveals the new picture on the base layer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Base layer shown | update | `sky_active` | Weather layer fading in | A cloud picture matching the weather strength is put on the hidden weather layer and faded in. The new texture goes to the weather layer. Three ints of the table entry (+0x40, +0x44, +0x48) are copied to layer fields 0, 6 and 5. | `tex_class = lim < 0x32 ? 0 : (lim < 0x96 ? 1 : 2)`<br>`target = 0xff` | `gm_RandomMod` `strcmpi` `d3_SetSkyLayerTexture` `d3_SetSkyLayerTransition` | `d3_UpdateWeatherAndSkyBlend.c:122` |
| 1 | Weather layer fading in | fade-done |  | Weather layer shown | The fade is complete. The weather layer hides the base layer, which is now free for the next picture. |  |  | `d3_UpdateWeatherAndSkyBlend.c:150` |
| 2 | Weather layer shown | update | `sky_active` | Weather layer fading out | A cloud picture matching the weather strength is put on the hidden base layer and the weather layer is faded away. The new texture goes to the base layer d3_SkyLayers. | `tex_class = lim < 0x32 ? 0 : (lim < 0x96 ? 1 : 2)`<br>`target = 0` | `gm_RandomMod` `strcmpi` `d3_SetSkyLayerTexture` `d3_SetSkyLayerTransition` | `d3_UpdateWeatherAndSkyBlend.c:150` |
| 3 | Weather layer fading out | fade-done |  | Base layer shown | The fade is complete. Only the base layer is visible and the weather layer is free for the next picture. |  |  | `d3_UpdateWeatherAndSkyBlend.c:122` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateWeatherAndSkyBlend() | The hourly weather update asks for a cloud picture that fits the weather strength. |
| `fade-done` | weather layer alpha reached its target | The alpha is stepped by the sky renderer, see d3-sky-layer-alpha-fade. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `lim` | input | int | 120 | 0.. | Weather intensity from d3-weather-sky-blend. |
| `sky_active` | input | bool | 1 |  | d3_ActiveSky is set, so a sky is shown. Without one the update returns before any picture is chosen. |
| `tex_class` | output | int | 0 | 0 = lim < 0x32: 4 names, 1 = lim < 0x96: 3 names, 2 = else: 2 names | Texture table used for the swap. |
| `target` | output | int | 0 |  | Alpha target given to d3_SetSkyLayerTransition. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateWeatherAndSkyBlend` | C source | NEAR_MATCHING | GOLD `0x005301d0` | [`d3_UpdateWeatherAndSkyBlend.c`](../../../../src/Develop/Units/d3/d3_UpdateWeatherAndSkyBlend.c) |

## Notes

- The table index is gm_RandomMod(n). If the picked name equals the layer's current texture name the index is incremented without a range check, so the last entry can step one record past its table.
- Table bases (0x4c byte records): GoldTL 0x6a2600, 0x6a2730, 0x6a2818. Gold 0x6238b0, 0x6239e0, 0x623ac8. GOLDDETL 0x64cb38, 0x64cc68, 0x64cd50.
- The alpha byte offset is 0x2a in GoldTL and GOLDDETL and 0x26 in Gold.
- Same evidence limits as d3-weather-sky-blend: RELOC for Gold, NEAR_MATCHING for the add-on builds.
