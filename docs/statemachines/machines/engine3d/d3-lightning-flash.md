# Lightning flash and thunder

Generated from [`data/engine3d/d3-lightning-flash.json`](../../data/engine3d/d3-lightning-flash.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Daylight phase and scene lighting](d3-daylight-phase.md)

During hours marked as stormy in the hourly table gm_HourlyWeatherSlots.samples.weather_variant_by_hour, d3_UpdateLightningAndThunder rolls for a lightning strike every frame. A strike records the start tick and a length of 8 to 15 ticks and plays the thunder sample DonnerMittel_s. While the flash lasts, d3_UpdateDaylightPhase freezes the normal lighting, but only in a daylit scene context; the roll and the thunder run in every context, interiors included.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-lightning-flash)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Lightning flash and thunder](../../svg/engine3d/d3-lightning-flash.svg)

```mermaid
stateDiagram-v2
    state "No flash" as s0
    state "Flash" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: frame [storm != 0 && (roll300 || (storm == 3 && roll10…]
    s1 --> s0: tick [elapsed + 1 ≥ length]
    s1 --> s1: tick
    s0 --> s0: tick
    s0 --> s0: frame
    s1 --> s1: frame
    any_state --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No flash |  | initial | Normal weather lighting. In a stormy hour every frame has a small chance of a strike. |  |
| Flash |  | normal | The sky and town are lit by lightning and thunder is heard. Lasts 8 to 15 game ticks. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `storm != 0 && (roll300 \|\| (storm == 3 && roll100))` | Flash | Lightning strikes: a 1 in 300 chance per frame in any storm hour, plus 1 in 100 at storm level 3. A strike during a flash restarts it. | `elapsed = 0`<br>`length = 8`<br>`thunder++` | `gm_RandomMod` `sb_PlayVoice` | `d3_UpdateLightningAndThunder:12` |
| 1 | Flash | tick | `elapsed + 1 >= length` | No flash | The flash length has passed. The next daylight update unfreezes the lighting. | `elapsed = length` |  | `d3_UpdateDaylightPhase:46` |
| 2 | Flash | tick |  | Flash | The flash still lights up the sky and the town. | `elapsed++` |  | `d3_UpdateDaylightPhase:46` |
| 3 | No flash | tick |  | No flash | No flash is running, so time passing changes nothing. |  |  | `d3_UpdateDaylightPhase:46` |
| 4 | No flash | frame |  | No flash | Calm hour or no luck on the roll: no strike this frame. |  |  | `d3_UpdateLightningAndThunder:9` |
| 5 | Flash | frame |  | Flash | No new strike; the running flash continues. |  |  | `d3_UpdateLightningAndThunder:9` |
| 6 | any state | reset |  | No flash | New weather is set up and any flash is cancelled. | `length = 0` |  | `src/Develop/DieGildeAddOn/game/gm_UpdateWeatherAndSky.c:150` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_UpdateLightningAndThunder() | Per frame weather pass; it also draws the rain and snow lines. |
| `tick` | Game tick | gm_GameTicks advances. |
| `reset` | gm_UpdateWeatherAndSky() | Weather setup clears flash start and length. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `storm` | input | int | 0 | 0..3 | Entry of gm_HourlyWeatherSlots.samples.weather_variant_by_hour for the current hour: 0 no storm, 3 the heaviest level seen in the code. |
| `roll300` | input | bool | 0 |  | gm_RandomMod(300) returned 0. |
| `roll100` | input | bool | 0 |  | gm_RandomMod(100) returned 0. |
| `elapsed` | internal | int | 0 | 0..100 | Ticks since the flash started. |
| `length` | internal | int | 8 | 0..15 | Flash length gm_HourlyWeatherSlots.samples.lightning_times[1] in ticks. |
| `thunder` | output | int | 0 |  | Thunder samples played. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateLightningAndThunder` | C source | RELOC | GOLDTL `0x00537080` | [`d3_UpdateLightningAndThunder.c`](../../../../src/Develop/Units/d3/d3_UpdateLightningAndThunder.c) |
| `d3_UpdateDaylightPhase` | C source | RELOC | GOLDTL `0x0052a960` | [`d3_UpdateDaylightPhase.c`](../../../../src/Develop/Units/d3/d3_UpdateDaylightPhase.c) |
| `gm_UpdateWeatherAndSky` | C source | RELOC | GOLDTL `0x0052a3a0` | [`gm_UpdateWeatherAndSky.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWeatherAndSky.c) |

## Notes

- The real length is gm_RandomMod(8) + 8; the simulator uses 8.
- The thunder volume is 127 times d3snd_AmbientVolumeScale (d3_UpdateLightningAndThunder:15).
- GOLD 0x005306a0 and GOLDDETL 0x0051ea40 are RELOC twins.
