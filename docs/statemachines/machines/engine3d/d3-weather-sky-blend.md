# Hourly weather and sky blend

Generated from [`data/engine3d/d3-weather-sky-blend.json`](../../data/engine3d/d3-weather-sky-blend.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

d3_UpdateWeatherAndSkyBlend applies the weather slot of the current game hour. It starts count transitions for snow and rain, takes the largest slot value of the previous, current and next hour as the intensity, feeds wind to both effects, swaps the sky cloud texture by intensity class, and sets the cloud layer strength and the scroll speeds.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-weather-sky-blend)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Hourly weather and sky blend](../../svg/engine3d/d3-weather-sky-blend.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Rain count" as s1
    state "Sky present" as s2
    state "Cloud texture swap" as s3
    [*] --> s0
    s0 --> s1: update
    s1 --> s2: [!rain]
    s1 --> s2: [snow && (slot_cur & 1)]
    s1 --> s2: [snow]
    s1 --> s2
    s2 --> s0: [!sky]
    s2 --> s3
    s3 --> s0: [lim == 0]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | Weather visuals follow their last targets until the next call. |  |
| Rain count |  | choice | Decides how heavy the rain should become for this hour. | [Rain effect option list](d3-rain-effect-options.md) |
| Sky present |  | choice | Wind was sent to rain and snow. Interiors have no sky, so the cloud work may be skipped. |  |
| Cloud texture swap |  | choice | The cloud picture is exchanged to match the weather strength. | [Weather sky layer crossfade](d3-weather-sky-layer-crossfade.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | update |  | Rain count | The weather value of the current game hour is looked up and the snowfall is steered towards it. Hour = low word of gm_GameTimeHour. Snow gets opcode 1 (count transition) to the current slot. | `lim = max(slot_prev, max(slot_cur, slot_next))`<br>`snow_count = snow ? slot_cur : snow_count` | `d3_SetSnowEffectOptions` | `d3_UpdateWeatherAndSkyBlend.c:46` |
| 1 | Rain count | automatic | `!rain` | Sky present | There is no rain effect in this scene. |  |  | `d3_UpdateWeatherAndSkyBlend.c:50` |
| 2 | Rain count | automatic | `snow && (slot_cur & 1)` | Sky present | Snow season with an odd weather value: a light rain of one fifth of the value falls with the snow (sleet). | `rain_count = slot_cur / 5` | `d3_SetRainEffectOptions` | `d3_UpdateWeatherAndSkyBlend.c:53` |
| 3 | Rain count | automatic | `snow` | Sky present | Snow season with an even weather value: it only snows, rain is faded to nothing. | `rain_count = 0` | `d3_SetRainEffectOptions` | `d3_UpdateWeatherAndSkyBlend.c:56` |
| 4 | Rain count | automatic |  | Sky present | No snow effect: the weather value of the hour becomes the rain strength. | `rain_count = slot_cur` | `d3_SetRainEffectOptions` | `d3_UpdateWeatherAndSkyBlend.c:60` |
| 5 | Sky present | automatic | `!sky` | Idle | Indoors there is no sky, so only rain and snow were updated. Before this test each existing effect gets opcode 2 with wind = -c[hour] * lim and -d[hour] * lim, times 2.0 for snow and 0.5 for rain; both exits of this choice share those calls. |  | `d3_SetSnowEffectOptions` `d3_SetRainEffectOptions` | `d3_UpdateWeatherAndSkyBlend.c:92` |
| 6 | Sky present | automatic |  | Cloud texture swap | A sky exists, so clouds are updated. |  | `d3_SetSnowEffectOptions` `d3_SetRainEffectOptions` | `d3_UpdateWeatherAndSkyBlend.c:95` |
| 7 | Cloud texture swap | automatic | `lim == 0` | Idle | Clear weather: the dark cloud layer is faded away slowly. | `cloud_alpha = 0`<br>`cloud_time = 2500` | `d3_SetSkyLayerScrollSpeed` `d3_SetSkyLayerTransition` | `d3_UpdateWeatherAndSkyBlend.c:156` |
| 8 | Cloud texture swap | automatic |  | Idle | Bad weather: the dark cloud layer becomes more opaque the stronger the weather is. | `cloud_alpha = (lim << 6) / 1000 + 0x60`<br>`cloud_time = 1000` | `d3_SetSkyLayerScrollSpeed` `d3_SetSkyLayerTransition` | `d3_UpdateWeatherAndSkyBlend.c:159` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateWeatherAndSkyBlend() | Called when the weather of the current game hour has to be shown. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `snow` | input | bool | 0 |  | gm_HourlyWeatherSlots.snow_effect (snow effect handle) is set. |
| `rain` | input | bool | 1 |  | gm_HourlyWeatherSlots.rain_effect (rain effect handle) is set. |
| `sky` | input | bool | 1 |  | d3_ActiveSky is set. |
| `slot_prev` | input | int | 0 | 0.. | Weather slot of hour - 1. |
| `slot_cur` | input | int | 120 | 0.. | Weather slot of the current hour. |
| `slot_next` | input | int | 0 | 0.. | Weather slot of hour + 1. |
| `lim` | internal | int | 0 |  | Largest of the three slots. |
| `rain_count` | output | int | 0 |  | Count target sent to the rain effect (1000 tick transition). |
| `snow_count` | output | int | 0 |  | Count target sent to the snow effect (1000 tick transition). |
| `cloud_alpha` | output | int | 0 |  | Target of the cloud layer transition. |
| `cloud_time` | output | int | 0 |  | Duration argument of the cloud layer transition. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateWeatherAndSkyBlend` | C source | RELOC | GOLD `0x005301d0` | [`d3_UpdateWeatherAndSkyBlend.c`](../../../../src/Develop/Units/d3/d3_UpdateWeatherAndSkyBlend.c) |

## Sub-machines

- [Rain effect option list](d3-rain-effect-options.md): d3_SetRainEffectOptions reads optionCount entries from its variable arguments. Opcode 0 sets the drop count at once, 1 starts a count transition, 2 starts a wind and size transition. Negative and larger opcodes are skipped without consuming operands. Opcodes 0 and 1 first grow the drop list when the requested count reaches the capacity.
- [Weather sky layer crossfade](d3-weather-sky-layer-crossfade.md): The sky has a base cloud layer (d3_SkyLayers) and a weather layer on top (d3_WeatherSkyLayer). The weather layer's alpha byte decides which one receives the next texture. At alpha 0 the hidden weather layer gets a new texture and fades in to 0xff over 1500. At alpha 0xff the hidden base layer gets a new texture and the weather layer fades out to 0. While a fade is under way no texture is swapped.

## Notes

- Evidence is the C body, which is RELOC for Gold 0x005301d0. GoldTL 0x00536bb0 and GOLDDETL 0x0051e570 compile the same text.
- Scroll speed f = sqrt(c*c + d*d) * (lim + 150) / 8: base layer 0.75 * f, weather layer f, cloud layer 1.5 * f.
- The meaning of the two float tables wave_sine_samples and wave_cosine_samples of gm_HourlyWeatherSlots (wind components per hour) is inferred from their use as rain and snow drift.
