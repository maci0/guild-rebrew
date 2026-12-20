# City population drift

Generated from [`data/game-rules/city-population.json`](../../data/game-rules/city-population.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Round change update](round-update.md)

The shown city population moves toward a target. In the round update gm_UpdateEconomyStats sets the target from the occupancy statistics and sends target, population and slope to all clients (cm_ExUpdateCityEconomy, gm_UpdateCityEconomyStats); gm_StepCityPopulation moves the population along the slope during the day hours.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/city-population)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 5 | `gm_CityPopulation, gm_TargetCityPopulation` |

Reviewed: a second reader compared every transition with the code.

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
| 0 | No population yet | stats |  | Drifting toward target | First statistics pass: the target is the statistics figure and the city starts at 95 percent of it. | `target = projected`<br>`population = projected * 95 / 100`<br>`slope1000 = (target - population) * 734 / 1000` | `gm_CollectOccupancyStats` `cm_RequestUpdateEconomyStats` | `0x004fb3c9` |
| 1 | Drifting toward target | stats |  | Drifting toward target | Later passes move the target only half way to the new figure, which smooths jumps. The slope is set so the gap closes over about 1363 game minutes; it is not recomputed before the next pass, so the population can overshoot the target. | `target += (projected - target) / 2`<br>`slope1000 = (target - population) * 734 / 1000` | `gm_CollectOccupancyStats` `cm_RequestUpdateEconomyStats` | `0x004fb3e1` |
| 2 | Drifting toward target | tick | `minutes > 0 && target != 0 && hour > 6 && hour < 21` | Drifting toward target | During the day people arrive or leave in proportion to the minutes that passed. | `population += minutes * slope1000 / 1000`<br>`population = max(population, target / 4)` |  | `gm_StepCityPopulation.c:37` |
| 3 | Drifting toward target | tick |  | Drifting toward target | At night, or without a target, the population stands still. When minutes have passed the clock mark is left unchanged, so the night minutes are applied at the first step after 6:59; with no minutes passed the mark is refreshed. |  |  | `gm_StepCityPopulation.c:32` |
| 4 | No population yet | tick |  | No population yet | Without a target there is nothing to move toward. |  |  | `gm_StepCityPopulation.c:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `stats` | gm_UpdateEconomyStats() | The city statistics are recomputed in the round update (gm_RunRoundUpdate) and once at game start (gm_InitStartingEntitiesAndRelations); every client then copies the result through cm_ExUpdateCityEconomy. |
| `tick` | gm_StepCityPopulation() | The game clock advanced. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `projected` | input | int | 1000 | 0..100000 | Population figure (field +0x14) returned by gm_CollectOccupancyStats in gm_UpdateEconomyStats. |
| `minutes` | input | int | 10 | 0..1440 | Game minutes since gm_LastCityPopTime, which is reset by every statistics pass and by every step that moved the population. Minutes at night are not discarded, so the first day step adds them all. |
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

- gm_PostPeriodicCityReport (GoldTL 0x004fbdd0) fills only four message ids (0x1bf5, 0x1bfb, 0x1c01, 0x1c07, at esp+0x28..0x34) but indexes the list with index, index + 2 or index + 4. The middle tier reads uninitialized stack for index 2 and 3, and the top tier reads it for every index, because the slots from esp+0x38 on are the output text buffer that io_FormatTextBuffer fills afterwards. The message id passed to the formatter is then whatever the stack held.
- gm_UpdateEconomyStats (GoldTL 0x004fb390, NEAR_MATCHING) was checked against native code: with population 0 it sets target = stat and population = stat * 0.95, otherwise target += (stat - target) * 0.5. gm_UpdateCityEconomyStats (GoldTL 0x004fb4e0, SIZE_MISMATCH) copies target, population, slope and the clock mark from the command packet.
- gm_UpdateCityStats (GoldTL 0x004fb2c0) has no references in the GoldTL program (rebrew binary xrefs finds none), so its 0.75 start factor and ratio based projection never run.
- The constant 0.0007336182331406322 is the slope factor per game minute.
- Integer arithmetic stands in for the floats of the game.
