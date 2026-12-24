# Rain sound intensity tiers

Generated from [`data/engine3d/d3snd-rain-sound-tier.json`](../../data/engine3d/d3snd-rain-sound-tier.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md)

Picks the rain loop sounds from the number of drops in the rain effect. There are three strengths (Leicht, Mittel, Stark: light, medium, heavy), each with a near and a far loop whose volumes are mixed by camera height above the terrain, plus a drip sound (Tropfen) with a repeat interval. Between thresholds two neighbouring strengths are crossfaded. A season change, a missing floor or disabled ambience silences everything.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-rain-sound-tier)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 6 | 7 | `d3snd_Rain*Voice handles` |

Reviewed: a second reader compared every transition with the code.

![Rain sound intensity tiers](../../svg/engine3d/d3snd-rain-sound-tier.svg)

```mermaid
stateDiagram-v2
    state "No rain sound" as s0
    state "Classify drop count" as s1
    state "Light rain" as s2
    state "Light to medium" as s3
    state "Medium to heavy" as s4
    state "Heavy rain" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update
    s1 --> s0: [!enabled || season_changed]
    s1 --> s0: [count == 0]
    s1 --> s5: [count ≥ 999]
    s1 --> s4: [count ≥ 499]
    s1 --> s3: [count ≥ 0x95]
    s1 --> s2
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No rain sound |  | initial | It is not raining, or rain sound is switched off. All seven rain voices are stopped. |  |
| Classify drop count |  | choice | The number of rain drops decides how hard the rain sounds. |  |
| Light rain | `1..148` | normal | Drizzle: only the light loops play, louder the more drops there are. Drips are sparse. |  |
| Light to medium | `149..498` | normal | The light loops fade down while the medium loops fade up as the rain thickens. |  |
| Medium to heavy | `499..998` | normal | The medium loops fade down while the heavy loops fade up. |  |
| Heavy rain | `>=999` | normal | A downpour: only the heavy loops play at full strength and drips are frequent. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update |  | Classify drop count | The rain sound is re-evaluated for the current weather and camera height. |  |  | `d3snd_UpdateRainSoundTier:11` |
| 1 | Classify drop count | automatic | `!enabled \|\| season_changed` | No rain sound | No outdoor map, ambience off, or the season just changed: every rain voice is stopped and the new season is remembered. The wind gust check is skipped too. | `light = 0`<br>`medium = 0`<br>`heavy = 0`<br>`drip_ms = 0` | `gm_GetSeason` `sb_StopVoice` | `d3snd_UpdateRainSoundTier:365` |
| 2 | Classify drop count | automatic | `count == 0` | No rain sound | It stopped raining, so all rain voices are stopped. | `light = 0`<br>`medium = 0`<br>`heavy = 0`<br>`drip_ms = 0` | `sb_StopVoice` | `d3snd_UpdateRainSoundTier:310` |
| 3 | Classify drop count | automatic | `count >= 999` | Heavy rain | Downpour. Near volume = (2600 - height) * 88.9 / 2600, far volume = height * 88.9 / 2600, so the far loop takes over as the camera rises. A drip voice started here repeats every 1000 ms. An already running one keeps its interval. | `light = 0`<br>`medium = 0`<br>`heavy = 1`<br>`drip_ms = drip_ms ? drip_ms : 0x3e8` | `sb_PlayVoice` `sb_SetVoiceVolume` `sb_StopVoice` | `d3snd_UpdateRainSoundTier:22` |
| 4 | Classify drop count | automatic | `count >= 499` | Medium to heavy | Strong rain: the medium rain sounds give way to the heavy ones as more drops fall. Heavy share = count - 499, medium share = 500 minus that, both divided by 1300000 with the height factor. A new drip voice repeats every 2600 ms, a running one is set to 2000 ms. | `light = 0`<br>`medium = 1`<br>`heavy = 1`<br>`drip_ms = drip_ms ? 0x7d0 : 0xa28` | `sb_PlayVoice` `sb_SetVoiceVolume` `sb_StopVoice` | `d3snd_UpdateRainSoundTier:73` |
| 5 | Classify drop count | automatic | `count >= 0x95` | Light to medium | Moderate rain: the light rain sounds give way to the medium ones as more drops fall. Medium share = count - 149, light share = 350 minus that, divided by 910000 with the height factor. Drips repeat every 3000 ms. | `light = 1`<br>`medium = 1`<br>`heavy = 0`<br>`drip_ms = 0xbb8` | `sb_PlayVoice` `sb_SetVoiceVolume` `sb_StopVoice` | `d3snd_UpdateRainSoundTier:159` |
| 6 | Classify drop count | automatic |  | Light rain | Drizzle. Volume grows with the drop count (divided by 387400 with the height factor). Drips repeat every 4000 ms. | `light = 1`<br>`medium = 0`<br>`heavy = 0`<br>`drip_ms = 0xfa0` | `sb_PlayVoice` `sb_SetVoiceVolume` `sb_StopVoice` | `d3snd_UpdateRainSoundTier:252` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3snd_UpdateRainSoundTier() | Called regularly by the game loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `enabled` | input | bool | 1 |  | A floor is loaded (d3_CurrentFloor) and ambient sound is enabled (d3snd_AmbientEnabled). |
| `season_changed` | input | bool | 0 |  | gm_GetSeason differs from the season remembered in d3snd_RainLastSeason. |
| `count` | input | int | 0 | 0.. | Active drop count of the rain effect (first int of d3_RainEffect), 0 without an effect. |
| `light` | output | bool | 0 |  | LeichtNah and LeichtFern loops are playing. |
| `medium` | output | bool | 0 |  | MittelNah and MittelFern loops are playing. |
| `heavy` | output | bool | 0 |  | StarkNah and StarkFern loops are playing. |
| `drip_ms` | output | int | 0 |  | Repeat interval given to the Tropfen drip sound, 0 when it is off. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_UpdateRainSoundTier` | C source | RELOC | GOLDTL `0x004c0cd0` | [`d3snd_UpdateRainSoundTier.c`](../../../../src/Develop/DieGildeAddOn/game/d3snd_UpdateRainSoundTier.c) |

## Sub-machines

- [Wind gust timer](d3snd-wind-gust-timer.md): A timer inside the rain sound update that plays a single wind gust (Boehe) now and then. The waiting time comes from a per-season table and shrinks while it rains. When the timer runs out a random roll against a per-season probability decides whether a gust is heard, and heavier rain allows the stronger gust samples.

## Notes

- Sample names: LeichtNah_l_01, LeichtFern_l_01, MittelNah_l_01, MittelFern_l_01, StarkNah_l_01, StarkFern_l_01, Tropfen_s. Nah means near, Fern means far.
- In the light to medium tier a new drip voice is created with loop argument 1, in all other tiers with 0 (d3snd_UpdateRainSoundTier:232). sb_PlayVoice (RELOC) stores it as the voice loop count, but sb_StartVoice (0x00423670, RELOC) sets the Miles sample loop count to 1 and uses the repeat interval instead whenever the interval is nonzero and voice flag 4 is clear. sb_AllocVoice clears the flags and every drip call passes an interval (1000, 2600, 3000 or 4000 ms), so the argument has no audible effect.
- In the light to medium tier the volume variable used for an existing drip voice is the medium near volume, in the other tiers it is the dominant near volume.
- After the tier work the same call runs the wind gust check, see d3snd-wind-gust-timer.
- The function also copies the current game time into four d3snd_RainLastUpdate* variables on every enabled call (d3snd_UpdateRainSoundTier:15-18). No reader was looked up.
