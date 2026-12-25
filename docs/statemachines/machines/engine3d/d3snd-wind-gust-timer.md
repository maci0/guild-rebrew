# Wind gust timer

Generated from [`data/engine3d/d3snd-wind-gust-timer.json`](../../data/engine3d/d3snd-wind-gust-timer.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md) / [Rain sound intensity tiers](d3snd-rain-sound-tier.md)

A timer inside the rain sound update that plays a single wind gust (Boehe) now and then. The waiting time comes from a per-season table and shrinks while it rains. When the timer runs out a random roll against a per-season probability decides whether a gust is heard, and heavier rain allows the stronger gust samples.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-wind-gust-timer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 | `d3snd_WindGustLastTick` |

Reviewed: a second reader compared every transition with the code.

![Wind gust timer](../../svg/engine3d/d3snd-wind-gust-timer.svg)

```mermaid
stateDiagram-v2
    state "Waiting" as s0
    state "Gust played" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: tick [elapsed + dt + scaled ≥ interval && roll]
    any_state --> s0: tick [elapsed + dt + scaled ≥ interval]
    any_state --> s0: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | No gust is due. The timer runs. |  |
| Gust played |  | normal | The timer ran out and the roll succeeded: one gust sample was started at the season's volume. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `elapsed + dt + scaled >= interval && roll` | Gust played | A gust blows. In dry or light weather it is always the light gust, with more rain a medium one may be picked, and above 650 (scaled) also the strong one. | `elapsed = 0`<br>`gust = scaled > 0x28a ? rnd % 3 : (scaled > 0xfa ? rnd % 2 : 0)` | `rand` `sb_PlayVoice` | `d3snd_UpdateRainSoundTier.c:400` |
| 1 | any state | tick | `elapsed + dt + scaled >= interval` | Waiting | The timer ran out but the roll failed, so it stays quiet and the wait starts again. | `elapsed = 0` | `rand` | `d3snd_UpdateRainSoundTier.c:399` |
| 2 | any state | tick |  | Waiting | It is not yet time for a gust; the wait goes on. | `elapsed = elapsed + dt` |  | `d3snd_UpdateRainSoundTier.c:396` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | rain sound update | One enabled call of d3snd_UpdateRainSoundTier in an unchanged season. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `dt` | input | int | 100 | 0.. | Time added per tick, in the unit gm_GameTicks * 13. |
| `interval` | input | int | 5000 | 0.. | Season entry of the interval table (int after d3snd_WindSoundVol, stride 3 words). |
| `scaled` | input | int | 0 | 0.. | Rain drop count * 8. It is added to the elapsed time, so rain shortens the wait. |
| `roll` | input | bool | 1 |  | probability[season] + rand() / 32767 > 1. |
| `rnd` | input | int | 0 | 0.. | Random number from rand() that picks which gust sample is heard. |
| `elapsed` | internal | int | 0 |  | gm_GameTicks * 13 minus d3snd_WindGustLastTick. |
| `gust` | output | int | -1 | 0 = Boehe_Leicht_s, 1 = Boehe_Mittel_s, 2 = Boehe_Stark_s, -1 = none | Index of the gust sample played last. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_UpdateRainSoundTier` | C source | RELOC | GOLDTL `0x004c0cd0` | [`d3snd_UpdateRainSoundTier.c`](../../../../src/Develop/DieGildeAddOn/game/d3snd_UpdateRainSoundTier.c) |

## Notes

- Volume = volume[season] * 127. Probability, volume and interval are three consecutive words per season around the symbol d3snd_WindSoundVol.
- The three sample names are 50 byte slots in d3snd_WindNames. Boehe is the German word for gust.
