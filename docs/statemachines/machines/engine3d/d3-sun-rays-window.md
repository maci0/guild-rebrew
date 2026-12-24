# Sun rays after rain

Generated from [`data/engine3d/d3-sun-rays-window.json`](../../data/engine3d/d3-sun-rays-window.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Daylight phase and scene lighting](d3-daylight-phase.md)

On the town map, between 11 and 17 o'clock, when the hourly weather table had a nonzero strength for the previous hour and has zero for this one, and the minute is past 30, the sun may break through: with a chance of about one in four per frame a Sonnenstrahlen (sun rays) object is created. The hour is remembered and the rays are stopped after half past the following hour.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-sun-rays-window)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Sun rays after rain](../../svg/engine3d/d3-sun-rays-window.svg)

```mermaid
stateDiagram-v2
    state "No window" as s0
    state "Clearing hour remembered" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: frame [town && clearing && lucky && !rays]
    any_state --> s1: frame [town && clearing]
    s1 --> s0: frame [town && later]
    s1 --> s1: frame
    s0 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No window | `-1` | initial | d3_LastStormHour is -1: no clearing hour is remembered. |  |
| Clearing hour remembered | `hour` | normal | The rain or snow of the previous hour has ended. Sun rays may already be shining through the clouds. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `town && clearing && lucky && !rays` | Clearing hour remembered | The weather is clearing and the roll succeeded: the player sees sun rays appear over the town. | `rays = 1` | `CreateSonnenstrahlen` | `d3_UpdateLightningAndThunder:26` |
| 1 | any state | frame | `town && clearing` | Clearing hour remembered | The weather is clearing but no rays were created this frame (roll failed or they exist already). The hour is remembered anyway. |  |  | `d3_UpdateLightningAndThunder:28` |
| 2 | Clearing hour remembered | frame | `town && later` | No window | An hour has passed since the clearing and the window is closed. When a rays object exists, StopSonnenstrahlen(obj, 1) only starts its fade-out; the object stays and is faded by d3_UpdateSunRays (see d3-sun-rays-fade), so rays stays set here. |  | `StopSonnenstrahlen` | `d3_UpdateLightningAndThunder:33` |
| 3 | Clearing hour remembered | frame |  | Clearing hour remembered | Still inside the window, or the player is looking at another scene: nothing changes. |  |  | `d3_UpdateLightningAndThunder:30` |
| 4 | No window | frame |  | No window | No clearing weather, or not on the town map. |  |  | `d3_UpdateLightningAndThunder:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_UpdateLightningAndThunder() | Per frame weather pass. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `town` | input | bool | 1 |  | d3_CurrentContextIndex is 0, the town map. |
| `clearing` | input | bool | 0 |  | Hour is 11 to 17, gm_HourlyWeatherSlots.samples.weather_effect_strength_by_hour is nonzero for the previous hour and zero for this hour, and the minute is above 30. |
| `lucky` | input | bool | 0 |  | gm_RandomMod(0x80) returned more than 0x60. |
| `later` | input | bool | 0 |  | The hour is greater than the remembered hour and the minute is above 30. |
| `rays` | output | bool | 0 |  | SonnenstrahlenObjekt exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateLightningAndThunder` | C source | RELOC | GOLDTL `0x00537080` | [`d3_UpdateLightningAndThunder.c`](../../../../src/Develop/Units/d3/d3_UpdateLightningAndThunder.c) |
| `d3_UpdateCameraAnimAndSunRays` | C source | RELOC | GOLDTL `0x00413380` | [`d3_UpdateCameraAnimAndSunRays.c`](../../../../src/Develop/Units/d3/d3_UpdateCameraAnimAndSunRays.c) |

## Notes

- The strength table is read here for any season, so the ended weather can be rain or snow.
- While the object exists and belongs to the active scene, d3_UpdateCameraAnimAndSunRays calls d3_UpdateSunRays for it every frame (d3_UpdateCameraAnimAndSunRays:11).
- StopSonnenstrahlen sets SonnenstrahlenAktiv to -1 with a start tick and phase 1 and does not destroy the object (StopSonnenstrahlen:1-6); d3-sun-rays-fade covers the fade and the release.
