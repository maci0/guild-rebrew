# Ambient water sound sources

Generated from [`data/engine3d/d3snd-ambient-water-sources.json`](../../data/engine3d/d3snd-ambient-water-sources.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md)

Finds water near the camera and plays up to two looping water sounds. The camera cell and rings of probe points around the camera (radius growing by 39.37 units per ring) are tested for water cells. Each kind of water (ids 1 to 3) has a sample, a base volume and a hearing range. Up to two different sources get a voice with volume by distance and camera height and pan by direction.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-ambient-water-sources)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 5 | 5 | `d3snd_AmbientVoiceSlotA, d3snd_AmbientVoiceSlotB` |

Reviewed: a second reader compared every transition with the code.

![Ambient water sound sources](../../svg/engine3d/d3snd-ambient-water-sources.svg)

```mermaid
stateDiagram-v2
    state "Voices released" as s0
    state "Probe result" as s1
    state "No water in range" as s2
    state "One water source" as s3
    state "Two water sources" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: update [!gate || scene_changed]
    any_state --> s1: update [on_floor]
    s1 --> s2: [found == 0]
    s1 --> s3: [found == 1]
    s1 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Voices released |  | initial | No water sound exists: both ambient voice slots are stopped, unflagged and cleared. |  |
| Probe result |  | choice | The surroundings of the camera were scanned for water. | [Water probe direction state](d3snd-water-probe-slot.md) |
| No water in range |  | normal | No water is close enough to hear. Both voices are stopped but kept for reuse. |  |
| One water source |  | normal | One body of water is heard. The other voice slot is stopped. | [Ambient voice slot choice](d3snd-ambient-voice-slot.md) |
| Two water sources |  | normal | Two different waters, or the same water in two clearly different directions, are heard at once. | [Water splash one-shot timer](d3snd-water-splash-timer.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `!gate \|\| scene_changed` | Voices released | Ambience is off, there is no outdoor map, or the player changed scene: water sounds are cut and their voices given back. The new scene is remembered. | `voices = 0` | `sb_StopVoice` `d3snd_SetVoiceFlag0x10` | `0x00419bf9` |
| 1 | any state | update | `on_floor` | Probe result | The camera is over the map, so water is searched around it. Camera height above ground (capped at 2000) scales all volumes down to zero. |  | `d3_SampleAverageTerrainHeight` `d3_GetFloorHeight` `d3_GetFloorWaterType` | `0x00419a55` |
| 2 | Probe result | automatic | `found == 0` | No water in range | Nothing to hear: both voices are stopped. | `voices = 0` | `sb_StopVoice` | `0x0041a25c` |
| 3 | Probe result | automatic | `found == 1` | One water source | The single source gets a voice with its volume and pan, and the voice in the other slot is stopped. | `voices = 1` | `d3snd_AcquireAmbientVoice` `sb_SetVoiceVolume` `sb_SetVoicePan` `d3snd_PlaySource` `sb_StopVoice` | `0x0041a170` |
| 4 | Probe result | automatic |  | Two water sources | Each of the two sources gets one of the two voice slots. | `voices = 2` | `d3snd_AcquireAmbientVoice` `sb_SetVoiceVolume` `sb_SetVoicePan` `d3snd_PlaySource` | `0x0041a204` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3snd_UpdateAmbientSources() | Called regularly by the game loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `gate` | input | bool | 1 |  | Floor loaded, probe table allocated, camera present and d3snd_AmbientEnabled set. |
| `scene_changed` | input | bool | 0 |  | d3_ActiveScene differs from the remembered scene d3snd_AmbientLastScene. |
| `on_floor` | input | bool | 1 |  | The camera position maps to a terrain cell (d3_GetFloorHeight). |
| `found` | input | int | 0 | 0..2 | Number of water sources found by the probe, after merging. |
| `voices` | output | int | 0 |  | Number of ambient voices that are driven. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_UpdateAmbientSources` | native disassembly | NEAR_MATCHING | GOLDTL `0x00419990` | [`d3snd_UpdateAmbientSources.c`](../../../../src/Develop/Units/d3/d3snd_UpdateAmbientSources.c) |

## Sub-machines

- [Ambient voice slot choice](d3snd-ambient-voice-slot.md): d3snd_AcquireAmbientVoice hands one of the two ambient voice slots (A and B) to a water sample. The caller passes a hint that says which slot was used by the previous source of the same update, so two sources never share a slot. A slot is taken when it is idle (a new voice is prepared for the sample) or when it already plays the wanted sample.
- [Water probe direction state](d3snd-water-probe-slot.md): The water search looks in d3sndw_SlotCount directions around the camera and walks outward ring by ring. Each direction has a small state that tells whether its probe is still on the map and whether it has just crossed from land into water. Only a direction that has just reached water (state 2) can become a sound source.
- [Water splash one-shot timer](d3snd-water-splash-timer.md): Water ids of 4 and above are not looped. When such a water is found at a shore, a single sound is played at most once per window: only if between 60 and 120 seconds (in the unit gm_GameTicks * 13) have passed since the last one. A longer gap only restarts the timer.

## Notes

- Read from GoldTL 0x00419990 (2307 bytes, C status SIZE_MISMATCH). The gates, the scene test, the slot state writes, the splash timer constants and the final dispatch were checked against the C text and agree.
- When the camera is off the terrain grid the function returns without changing the voices (0x00419a4f). In the simulator that is an update with gate set and on_floor clear: nothing fires.
- Camera standing in water of id 1 to 3: that water becomes source 1 at pan 63 (centre) with zero distance, and all probe slots start in state 3.
- Two sources with the same id whose pans differ by less than 31 are merged into one (0x0041a115).
- With one source the native code runs the single voice block and then also the loop for count entries, so the voice is acquired twice in that call (fallthrough at 0x0041a1e7).
- Volume = (base[id] - base[id] * ring * ring / (range[id] * range[id])) * (2000 - height) * 0.0005. Pan = (mean of the probe sines + 1) * 63. Tables: range at 0x677684, base volume at 0x67769c, sample names at 0x6776b8 (25 byte records).
- Gold (0x004183d0) and GOLDDETL (0x004176d0) were read natively and follow the GOLDTL instruction sequence with relocated addresses and stack offsets. Gold differs only in the offset of the floor cell table (+0x19e0 instead of +0x7da0, at two places) and one stack cleanup of 0x18 instead of 0x10 bytes after a call.
- The float constants were re-read from the GOLDTL constant pool and match the C text: ring step 39.37 (double at 0x00662b58, added at 0x0041a0e5), 0.0005 (0x00662a80, at 0x00419b95, 0x00419f74 and 0x0041a045) and 63 (0x00662b60, at 0x00419f8f and 0x0041a05f).
