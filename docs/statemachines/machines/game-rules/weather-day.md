# Daily weather roll

Generated from [`data/game-rules/weather-day.json`](../../data/game-rules/weather-day.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

Once per game day gm_UpdateWeatherAndSky rolls the weather for the active town: the season decides between rain weather and snow, 24 hourly strengths are drawn from the weather chance of the town, and the rain, snow and sky effects are rebuilt to match.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/weather-day)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 9 | `gm_HourlyWeatherSlots.snow_mode` |

Reviewed: a second reader compared every transition with the code.

![Daily weather roll](../../svg/game-rules/weather-day.svg)

```mermaid
stateDiagram-v2
    state "0 Rain weather" as s0
    state "1 Snow" as s1
    state "2 Snow with rain" as s2
    state "Roll the day" as s3
    [*] --> s0
    s0 --> s3: new-day
    s1 --> s3: new-day
    s2 --> s3: new-day
    s3 --> s2: [season == 3 && roll ＜ chance / 2]
    s3 --> s1: [season == 3]
    s3 --> s0
    s0 --> s0: reapply
    s1 --> s1: reapply
    s2 --> s2: reapply
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Rain weather | `0` | initial | Spring, summer or autumn. Precipitation falls as rain; hours with strength 999 or more also get one of three variants. |  |
| 1 Snow | `1` | normal | A winter day with snow only. The rain effect is removed. |  |
| 2 Snow with rain | `2` | normal | A winter day where the rain effect runs together with the snow effect (sleet). |  |
| Roll the day |  | choice | The season and a random roll pick the precipitation mode of the new day. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Rain weather | new-day |  | Roll the day | A new day begins after a day without snow, and its weather is rolled. |  |  | `gm_UpdateWeatherAndSky.c:98` |
| 1 | 1 Snow | new-day |  | Roll the day | A new day begins after a day of snow, and its weather is rolled. |  |  | `gm_UpdateWeatherAndSky.c:98` |
| 2 | 2 Snow with rain | new-day |  | Roll the day | A new day begins after a day of snow mixed with rain, and its weather is rolled. |  |  | `gm_UpdateWeatherAndSky.c:98` |
| 3 | Roll the day | automatic | `season == 3 && roll < chance / 2` | 2 Snow with rain | Winter, and the roll falls under half the weather chance of the town: snow mixed with rain. | `rain_effect = 1`<br>`snow_effect = 1` | `d3_CreateRain` `d3_CreateSnowEffect` `gm_InitWeatherWave` | `gm_UpdateWeatherAndSky.c:100` |
| 4 | Roll the day | automatic | `season == 3` | 1 Snow | Winter otherwise: plain snow. | `rain_effect = 0`<br>`snow_effect = 1` | `d3_DestroyRain` `d3_CreateSnowEffect` `gm_InitWeatherWave` | `gm_UpdateWeatherAndSky.c:160` |
| 5 | Roll the day | automatic |  | 0 Rain weather | Any other season: no snow. The rain effect exists all day and is driven by the hourly strengths. | `rain_effect = 1`<br>`snow_effect = 0` | `d3_DestroySnowEffect` `d3_CreateRain` `gm_InitWeatherWave` | `gm_UpdateWeatherAndSky.c:103` |
| 6 | 0 Rain weather | reapply |  | 0 Rain weather | The stored day is applied again: effects, the three sky layers and the lighting of every loaded scene are rebuilt. | `rain_effect = 1`<br>`snow_effect = 0` | `d3_CreateRain` `d3_ApplySceneLightingPreset` `d3_UpdateDaylightPhase` | `gm_UpdateWeatherAndSky.c:175` |
| 7 | 1 Snow | reapply |  | 1 Snow | The stored snow day is applied again. | `rain_effect = 0`<br>`snow_effect = 1` | `d3_CreateSnowEffect` `d3_ApplySceneLightingPreset` `d3_UpdateDaylightPhase` | `gm_UpdateWeatherAndSky.c:160` |
| 8 | 2 Snow with rain | reapply |  | 2 Snow with rain | The stored mixed day is applied again. | `rain_effect = 1`<br>`snow_effect = 1` | `d3_CreateRain` `d3_CreateSnowEffect` `d3_ApplySceneLightingPreset` `d3_UpdateDaylightPhase` | `gm_UpdateWeatherAndSky.c:166` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `new-day` | gm_UpdateWeatherAndSky(now, 1) | The day change system message (cm_ExSysMessage case 0) after seeding the random generator from the message: a new weather day is rolled. |
| `reapply` | gm_UpdateWeatherAndSky(now, 0) | main_RunGameLoop when gm_ClientModeFlags has mask 2 (game loop start after a new game or load): effects are rebuilt from the stored roll. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `season` | input | int | 0 | 0..3 | gm_QuerySeason(now). Only 3 is tested here; it is winter (snow, no ambient animals). |
| `chance` | input | int | 30 | 0..100 | gm_TownWeatherChance: weather chance of the active town for this season, from the town table at +0x108. |
| `roll` | input | int | 50 | 0..99 | gm_RandomMod(100) for the snow mode. |
| `rain_effect` | output | bool | 0 |  | d3_RainEffect exists. |
| `snow_effect` | output | bool | 0 |  | d3_SnowEffect exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateWeatherAndSky` | C source | RELOC | GOLDTL `0x0052a3a0` | [`gm_UpdateWeatherAndSky.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWeatherAndSky.c) |
| `gm_InitWeatherWave` | C source | RELOC | GOLDTL `0x005e8870` | [`gm_InitWeatherWave.c`](../../../../src/Develop/DieGildeAddOn/game/gm_InitWeatherWave.c) |
| `gm_UpdateWeatherWave` | C source | RELOC | GOLDTL `0x005e8b10` | [`gm_UpdateWeatherWave.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWeatherWave.c) |

## Notes

- Hourly strength: each hour has the weather chance (in percent) to get rand(chance * 10); values above 700 become 999 or 1000, above 500 become 499 or 500, above 250 become 149 or 150, the rest 0. The effect objects are created with the maximum of the 24 values.
- Every call also rebuilds the sky: layers Sky_Schoen_01, Sky_Schoen_02 and sky_dunkel_01, lightning timers cleared, daylight phase recomputed.
- gm_InitWeatherWave fills a 24 hour table of wind like parameters (amplitude, frequency, shift) with ranges per season, and gm_UpdateWeatherWave reads the row of the current hour each frame into three particle globals. Both are table fills and reads without a state variable, so they are covered here.
- The day change system message (cm_ExSysMessage case 0, command.c:10386-10390) carries the day and a random seed: each machine calls srv_SeedRandom with that seed and then rolls the day itself, so all machines of a network game get the same weather without the roll being sent.
