# Daylight phase and scene lighting

Generated from [`data/engine3d/d3-daylight-phase.json`](../../data/engine3d/d3-daylight-phase.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

d3_UpdateDaylightPhase turns the game clock into a position on a 0 to 600 timeline with six thresholds between night, dawn, day, dusk and night. The position selects one of seven lighting presets and a blend fraction toward the next one. Small changes are skipped to save work, and during a lightning flash the normal lighting is frozen so the flash is not overwritten.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-daylight-phase)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Daylight phase and scene lighting](../../svg/engine3d/d3-daylight-phase.svg)

```mermaid
stateDiagram-v2
    state "Following the clock" as s0
    state "Frozen for lightning" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update [lit_context && flash]
    s1 --> s0: update [small_change || cam_anim]
    s1 --> s0: update
    s0 --> s0: update [small_change || cam_anim]
    s0 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Following the clock | `frozen 0` | initial | Scene light and fog follow the time of day and the cloud cover. The player sees the town brighten in the morning and darken at night. | [Daily lamp fade stage](d3-daylight-lamp-stage.md) |
| Frozen for lightning | `frozen 1` | normal | A lightning flash lights the scene. Fog is forced to its flash setting and the daylight blend is paused until the flash is over. | [Lightning flash and thunder](d3-lightning-flash.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `lit_context && flash` | Frozen for lightning | Lightning is flashing over an outdoor scene, so the clock based lighting must not run this frame. |  | `d3_InterpolateSceneFog` | `d3_UpdateDaylightPhase:49` |
| 1 | Frozen for lightning | update | `small_change \|\| cam_anim` | Following the clock | The flash has ended. Fog returns to the cloud based value; the light presets are left alone because the clock barely moved or a camera flight is playing. |  | `d3_InterpolateSceneFog` | `d3_UpdateDaylightPhase:54` |
| 2 | Frozen for lightning | update |  | Following the clock | The flash has ended and the normal daylight is blended back in. | `phase = (timeline / 100) % 7`<br>`blends++` | `d3_InterpolateSceneFog` `d3_BlendSceneLightingPreset` | `d3_UpdateDaylightPhase:88` |
| 3 | Following the clock | update | `small_change \|\| cam_anim` | Following the clock | Nothing visible would change, or a cutscene camera is flying and lighting should stay steady, so only the fog is refreshed. |  | `d3_InterpolateSceneFog` | `d3_UpdateDaylightPhase:59` |
| 4 | Following the clock | update |  | Following the clock | The clock moved far enough: the lighting preset for the current phase is blended with the next one by the phase fraction. | `phase = (timeline / 100) % 7`<br>`blends++` | `d3_BlendSceneLightingPreset` `d3_InterpolateSceneFog` | `d3_UpdateDaylightPhase:88` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateDaylightPhase(now) | Called by the weather and sky update with the current game time. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `timeline` | input | int | 0 | 0..600 | Clock position: 0 before the first threshold, 100 per segment, 200 to 400 for the long midday segment, 600 after the last threshold. The six thresholds depend on the season: in summer 0 to 100 is 5:00 to 7:00 and 600 is 23:00 or later, in winter 0 to 100 is 8:00 to 10:00 and 600 is 19:00 or later. |
| `lit_context` | input | bool | 1 |  | The current scene context uses daylight (field f2c of its context slot is nonzero), as the town map does. |
| `flash` | input | bool | 0 |  | A lightning flash is running: gm_GameTicks is below flash start plus flash length (see d3-lightning-flash). |
| `small_change` | input | bool | 0 |  | Cloud factor within 0.1 of 1, timeline moved by less than 10 and the scene context is unchanged. |
| `cam_anim` | input | bool | 0 |  | d3_ActiveCameraAnimation is set: a camera flight is playing. |
| `phase` | output | int | 0 | 0..6 | d3_DaylightPhaseIndex, the lighting preset in use. |
| `blends` | output | int | 0 |  | Lighting blends applied. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateDaylightPhase` | C source | RELOC | GOLDTL `0x0052a960` | [`d3_UpdateDaylightPhase.c`](../../../../src/Develop/Units/d3/d3_UpdateDaylightPhase.c) |
| `gm_UpdateWeatherAndSky` | C source | RELOC | GOLDTL `0x0052a3a0` | [`gm_UpdateWeatherAndSky.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWeatherAndSky.c) |

## Sub-machines

- [Daily lamp fade stage](d3-daylight-lamp-stage.md): d3_DaylightLampStage counts two one-time actions per weather cycle. The first phase change gives every light-like scene node a random positive rate, and the first phase change at phase 3 or later gives them a random negative rate. The random spread keeps the lamps of a town from all changing in the same frame.
- [Lightning flash and thunder](d3-lightning-flash.md): During hours marked as stormy in the hourly table gm_HourlyWeatherSlots.samples.weather_variant_by_hour, d3_UpdateLightningAndThunder rolls for a lightning strike every frame. A strike records the start tick and a length of 8 to 15 ticks and plays the thunder sample DonnerMittel_s. While the flash lasts, d3_UpdateDaylightPhase freezes the normal lighting, but only in a daylit scene context; the roll and the thunder run in every context, interiors included.
- [Sun rays after rain](d3-sun-rays-window.md): On the town map, between 11 and 17 o'clock, when the hourly weather table had a nonzero strength for the previous hour and has zero for this one, and the minute is past 30, the sun may break through: with a chance of about one in four per frame a Sonnenstrahlen (sun rays) object is created. The hour is remembered and the rays are stopped after half past the following hour.

## Notes

- Timeline thresholds are the six second-of-day values gm_DaylightPhaseSchedule[0..5].v (d3_UpdateDaylightPhase:24-50), read in d3_UpdateDaylightPhase (0x0052a983 to 0x0052aa27). Each 10 byte record also holds the hour and the minute. The client images start them at 4:00, 6:00, 12:00, 16:00, 18:00 and 19:00. gm_UpdateDaylightSchedule replaces them from gm_DaylightScheduleTable at each player turn (gm_BeginPlayerTurn) and after main_RunGameLoop loads a network savegame: spring 6:30, 8:30, 10:30, 17:30, 19:30, 21:30; summer 5:00, 7:00, 9:00, 19:00, 21:00, 23:00; autumn 7:00, 9:00, 11:00, 17:00, 19:00, 21:00; winter 8:00, 10:00, 11:30, 16:00, 17:00, 19:00.
- The blend is flagged as a hard change when the cloud factor moved by more than 0.2, the timeline jumped by 100 or more, or the scene context changed (d3_UpdateDaylightPhase:62-67).
- The cloud cover value is the current alpha of d3_CloudSkyLayer divided by 255 (d3_UpdateDaylightPhase:43); see d3-sky-layer-alpha-fade.
- gm_UpdateWeatherAndSky sets d3_LastDaylightTimelinePos to -100 before calling, which forces a full update (gm_UpdateWeatherAndSky:159).
- GOLD 0x00525b10 and GOLDDETL 0x00513b70 are RELOC twins; GOLD uses its own scene visit helper.
