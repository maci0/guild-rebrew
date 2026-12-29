# Game clock and season

Generated from [`data/game-core/gm-game-clock.json`](../../data/game-core/gm-game-clock.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md)

The game clock is a 14-byte block: round counter, hour, minute, second. Adding time carries seconds into minutes, minutes into hours and hours into the round counter. The round counter modulo 4 is the season, and gm_time_Real2Pseudo shows the counter as the year 1400 + n with month 1, 4, 7 or 10.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-game-clock)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 5 | 5 | `gm_CurrentYear % 4` |

Reviewed: a second reader compared every transition with the code.

![Game clock and season](../../svg/game-core/gm-game-clock.svg)

```mermaid
stateDiagram-v2
    state "Season 0 (month 1)" as s0
    state "Season 1 (month 4)" as s1
    state "Season 2 (month 7)" as s2
    state "Season 3 (month 10)" as s3
    state "Carry time units" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s4: add
    s4 --> s0: [day % 4 == 0]
    s4 --> s1: [day % 4 == 1]
    s4 --> s2: [day % 4 == 2]
    s4 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Season 0 (month 1) | `0` | initial | First quarter of the four round cycle. Which quarter is spring is not stated in this file, the packed date shows month 1. |  |
| Season 1 (month 4) | `1` | normal | Second quarter of the cycle, shown as month 4. |  |
| Season 2 (month 7) | `2` | normal | Third quarter of the cycle, shown as month 7. |  |
| Season 3 (month 10) | `3` | normal | Fourth quarter of the cycle, shown as month 10. |  |
| Carry time units |  | choice | The new time has been summed and the season is read off the round counter. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | add |  | Carry time units | Time moves on. Sixty seconds make a minute, sixty minutes an hour, and every 24 hours start the next round, also the next calendar year. | `minute = minute + (s + second) / 60`<br>`second = (s + second) % 60`<br>`hour = hour + (m + minute) / 60`<br>`minute = (m + minute) % 60`<br>`hour = hour + h`<br>`day = day + (hour >= 24 ? hour / 24 : 0)`<br>`hour = hour >= 24 ? hour % 24 : hour`<br>`borrow = hour < 0 ? (0 - 1 - hour) / 24 + 1 : 0`<br>`day = day - borrow`<br>`hour = hour + borrow * 24`<br>`year = day + 0x578` |  | `gm_AddTime:5` |
| 1 | Carry time units | automatic | `day % 4 == 0` | Season 0 (month 1) | The round counter is a multiple of four. |  |  | `gm_time_GetRealSeason:3` |
| 2 | Carry time units | automatic | `day % 4 == 1` | Season 1 (month 4) | The round counter is one past a multiple of four, the second quarter of the cycle. |  |  | `gm_time_GetRealSeason:3` |
| 3 | Carry time units | automatic | `day % 4 == 2` | Season 2 (month 7) | The round counter is two past a multiple of four, the third quarter of the cycle. |  |  | `gm_time_GetRealSeason:3` |
| 4 | Carry time units | automatic |  | Season 3 (month 10) | The round counter is three past a multiple of four, the fourth quarter of the cycle. |  |  | `gm_time_GetRealSeason:3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `add` | gm_AddTime(clock, h, m, s) | Game time passes, or a deadline is computed by adding an offset to a copy of the clock. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `h` | input | int | 0 |  | Hours to add. May be negative. |
| `m` | input | int | 0 |  | Minutes to add. |
| `s` | input | int | 0 |  | Seconds to add. |
| `day` | internal | int | 0 | 0.. | Round counter at +0 (gm_CurrentYear). One unit is one game round. |
| `hour` | internal | int | 0 | 0..23 | Hour of the game day, 0 to 23 (clock offset +4). Reaching 24 starts the next round. |
| `minute` | internal | int | 0 | 0..59 | Minute at +6. |
| `second` | internal | int | 0 | 0..59 | Second at +0xa. |
| `borrow` | internal | int | 0 |  | Whole rounds borrowed when the hour sum is negative. |
| `year` | output | int | 1400 |  | Displayed year from gm_time_Real2Pseudo: round counter + 0x578. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AddTime` | C source | EXACT | GOLDTL `0x00500bb0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `sim_AdvanceGameClock` | C source | EXACT | SERVER `0x100155c0` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `gm_time_GetRealSeason` | C source | EXACT |  | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_time_Real2Pseudo` | C source | EXACT |  | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_DaytimeMinutesBetween` | C source | UNKNOWN |  | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- The clients use gm_AddTime with two while loops (gm_AddTime:12-19). SERVER divides once and loops over the carry (sim_AdvanceGameClock:55-68), SERVERDE uses a loop for the carry and one division for the borrow (sim_AdvanceGameClock:37-46). All three give the same result.
- Seconds and minutes are assumed non-negative by the code: the C remainder of a negative sum stays negative.
- spiel.c compiles gm_time_GetRealSeason and gm_time_Real2Pseudo for all targets, but only the clients have rows for them, all EXACT. gm_time_GetRealSeason (year % 4): GOLD 0x004fe350, GOLDDE 0x004fe350, GOLDTL 0x00500e20 and GOLDDETL 0x004ec530. gm_time_Real2Pseudo (year + 0x578 with month season * 3 + 1): GOLD 0x004fe2c0, GOLDDE 0x004fe2c0, GOLDTL 0x00500d60 and GOLDDETL 0x004ec4a0.
- gm_DaytimeMinutesBetween (gm_DaytimeMinutesBetween:1) counts only the minutes between 06:00 and 23:00 of each round: 360 and 1380 are the clamps and 1020 is one full day. This is the working day used for durations.
- Buildings of prototype 4 to 7 store a copy of the clock block when they are created (gm_AllocGebaeude:427).
