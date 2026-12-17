# City population drift

Generated from [`data/game-rules/city-population.json`](../../data/game-rules/city-population.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Round change update](round-update.md)

The shown city population moves toward a target. gm_UpdateCityStats (and its Gold add on twin gm_UpdateEconomyStats in the round update) sets the target from the city statistics; gm_StepCityPopulation moves the population along a slope during the day hours.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/city-population)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 5 | `gm_CityPopulation, gm_TargetCityPopulation` |

Not yet reviewed by a second reader.

![City population drift](../../svg/game-rules/city-population.svg)

```mermaid
stateDiagram-v2
    state "No population yet" as s0
    state "Drifting toward target" as s1
    [*] --> s0
    s0 --> s1: stats
    s1 --> s1: stats
    s1 --> s1: tick [minutes ＞ 0 && target != 0 && hour ＞ 6 && hour …]
    s1 --> s1: tick
    s0 --> s0: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No population yet | `gm_CityPopulation == 0` | initial | A new city: no population figure has been computed. |  |
| Drifting toward target |  | normal | The population follows the target. It changes only between 7:00 and 20:59 and never falls below a quarter of the target. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No population yet | stats |  | Drifting toward target | First statistics pass: the target is the projection and the city starts at three quarters of it, so it visibly grows in the first year. | `target = projected`<br>`population = projected * 3 / 4`<br>`slope1000 = (target - population) * 734 / 1000` |  | `gm_UpdateCityStats.c:36` |
| 1 | Drifting toward target | stats |  | Drifting toward target | Later passes move the target only half way to the new projection, which smooths jumps. The slope is set so the gap closes over about 1363 game minutes. | `target += (projected - target) / 2`<br>`slope1000 = (target - population) * 734 / 1000` |  | `gm_UpdateCityStats.c:42` |
| 2 | Drifting toward target | tick | `minutes > 0 && target != 0 && hour > 6 && hour < 21` | Drifting toward target | During the day people arrive or leave in proportion to the minutes that passed. | `population += minutes * slope1000 / 1000`<br>`population = max(population, target / 4)` |  | `gm_StepCityPopulation.c:37` |
| 3 | Drifting toward target | tick |  | Drifting toward target | At night, or when no time has passed, the population stands still. |  |  | `gm_StepCityPopulation.c:32` |
| 4 | No population yet | tick |  | No population yet | Without a target there is nothing to move toward. |  |  | `gm_StepCityPopulation.c:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `stats` | gm_UpdateCityStats() | The city statistics are recomputed, once per round. |
| `tick` | gm_StepCityPopulation() | The game clock advanced. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `projected` | input | int | 1000 | 0..100000 | (1 + change ratio from gm_GetCityStatsSummary) * previous population. |
| `minutes` | input | int | 10 | 0..1440 | Game minutes since the last population step. |
| `hour` | input | int | 12 | 0..23 | Hour of the game clock. |
| `population` | output | int | 0 |  | gm_CityPopulation, the number shown to the player. |
| `target` | internal | int | 0 |  | gm_TargetCityPopulation. |
| `slope1000` | internal | int | 0 |  | gm_CityPopulationSlope times 1000 game minutes: (target - population) * 0.7336. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateCityStats` | C source | RELOC | GOLDTL `0x004fb2c0` | [`gm_UpdateCityStats.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateCityStats.c) |
| `gm_StepCityPopulation` | C source | RELOC | GOLDTL `0x004fc180` | [`gm_StepCityPopulation.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StepCityPopulation.c) |
| `gm_UpdateEconomyStats` | native disassembly | NEAR_MATCHING | GOLDTL `0x004fb390` | [`gm_UpdateEconomyStats.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateEconomyStats.c) |
| `gm_UpdateCityEconomyStats` | native disassembly | NEAR_MATCHING | GOLDTL `0x004fb4e0` | [`gm_UpdateCityEconomyStats.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateCityEconomyStats.c) |

## Notes

- gm_UpdateEconomyStats (GoldTL 0x004fb390, NEAR_MATCHING) and gm_UpdateCityEconomyStats (GoldTL 0x004fb4e0, SIZE_MISMATCH) were checked against native code: with population 0 they set target = stat and population = stat * 0.95, otherwise target += (stat - target) * 0.5. They write the same globals (GoldTL 0x00773d4c and 0x00773d50). The 0.95 start factor differs from the 0.75 in gm_UpdateCityStats.
- The constant 0.0007336182331406322 is the slope factor per game minute.
- Integer arithmetic stands in for the floats of the game.
