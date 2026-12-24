# Sounds in the 3D world

Generated from [`data/engine3d/map-engine3d-sound.json`](../../data/engine3d/map-engine3d-sound.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Sounds in the 3D world: the 5 machines of this part of the game and what activates them. The listener or a sound source moves, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-sound)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 6 | 10 |  |

![Sounds in the 3D world](../../svg/engine3d/map-engine3d-sound.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Ambient water sound sources" as s1
    state "Interior ambient voice list" as s2
    state "Positional sound source voice" as s3
    state "Queued voice playback" as s4
    state "Rain sound intensity tiers" as s5
    [*] --> s0
    s0 --> s1: to-d3snd-ambient-water-sources
    s1 --> s0: done
    s0 --> s2: to-d3snd-interior-ambient-voices
    s2 --> s0: done
    s0 --> s3: to-d3snd-positional-source-voice
    s3 --> s0: done
    s0 --> s4: to-d3snd-voice-queue
    s4 --> s0: done
    s0 --> s5: to-d3snd-rain-sound-tier
    s5 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Ambient water sound sources |  | normal | Finds water near the camera and plays up to two looping water sounds. The camera cell and rings of probe points around the camera (radius growing by 39.37 units per ring) are tested for water cells. | [Ambient water sound sources](d3snd-ambient-water-sources.md) |
| Interior ambient voice list |  | normal | Ambient sounds started for a building interior are recorded in d3snd_ActiveAmbientVoices so they can be stopped together. d3snd_PlayAmbientVoice starts a voice with its volume scaled by d3snd_AmbientVolumeScale and records its handle while fewer than 16 are recorded. d3snd_StopAllAmbientVoices, called from d3_CleanupBuildingScene when the player leaves, stops every recorded voice and empties the list. | [Interior ambient voice list](d3snd-interior-ambient-voices.md) |
| Positional sound source voice |  | normal | Each positional sound source (a sound attached to a 3D object, such as a workshop or an animal) owns at most one mixer voice. On every update a source in the active scene gets its volume from the distance to the camera and its pan from the direction. | [Positional sound source voice](d3snd-positional-source-voice.md) |
| Queued voice playback |  | normal | A linked list of voices that are played one after another (d3snd_TrackedVoiceListHead). The head entry waits for its delay, is started, and is removed when it has finished. A sample whose name contains Fanfare fades the music out over 2000 ms when it starts. | [Queued voice playback](d3snd-voice-queue.md) |
| Rain sound intensity tiers |  | normal | Picks the rain loop sounds from the number of drops in the rain effect. | [Rain sound intensity tiers](d3snd-rain-sound-tier.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3snd-ambient-water-sources |  | Ambient water sound sources | The listener or a sound source moves. |  |  |  |
| 1 | Ambient water sound sources | done |  | Between frames | Ambient water sound sources has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3snd-interior-ambient-voices |  | Interior ambient voice list | The listener or a sound source moves. |  |  |  |
| 3 | Interior ambient voice list | done |  | Between frames | Interior ambient voice list has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-d3snd-positional-source-voice |  | Positional sound source voice | The listener or a sound source moves. |  |  |  |
| 5 | Positional sound source voice | done |  | Between frames | Positional sound source voice has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-d3snd-voice-queue |  | Queued voice playback | The listener or a sound source moves. |  |  |  |
| 7 | Queued voice playback | done |  | Between frames | Queued voice playback has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3snd-rain-sound-tier |  | Rain sound intensity tiers | The listener or a sound source moves. |  |  |  |
| 9 | Rain sound intensity tiers | done |  | Between frames | Rain sound intensity tiers has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3snd-ambient-water-sources` | Ambient water sound sources | The listener or a sound source moves: Ambient water sound sources. |
| `to-d3snd-interior-ambient-voices` | Interior ambient voice list | The listener or a sound source moves: Interior ambient voice list. |
| `to-d3snd-positional-source-voice` | Positional sound source voice | The listener or a sound source moves: Positional sound source voice. |
| `to-d3snd-voice-queue` | Queued voice playback | The listener or a sound source moves: Queued voice playback. |
| `to-d3snd-rain-sound-tier` | Rain sound intensity tiers | The listener or a sound source moves: Rain sound intensity tiers. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_UpdateAmbientSources` | native disassembly | RELOC | GOLDTL `0x00419990` | [`d3snd_UpdateAmbientSources.c`](../../../../src/Develop/Units/d3/d3snd_UpdateAmbientSources.c) |
| `d3snd_PlayAmbientVoice` | C source | RELOC | GOLDDETL `0x005009d0` | [`d3snd_PlayAmbientVoice.c`](../../../../src/Develop/DieGildeAddOn/game/d3snd_PlayAmbientVoice.c) |
| `d3snd_UpdateSoundSources` | C source | RELOC | GOLDTL `0x00418e00` | [`d3snd_UpdateSoundSources.c`](../../../../src/Develop/Units/d3/d3snd_UpdateSoundSources.c) |
| `d3snd_UpdateVoiceQueue` | C source | RELOC | GOLDTL `0x004c0b40` | [`d3snd_UpdateVoiceQueue.c`](../../../../src/Develop/DieGildeAddOn/game/d3snd_UpdateVoiceQueue.c) |
| `d3snd_UpdateRainSoundTier` | C source | RELOC | GOLDTL `0x004c0cd0` | [`d3snd_UpdateRainSoundTier.c`](../../../../src/Develop/DieGildeAddOn/game/d3snd_UpdateRainSoundTier.c) |

## Sub-machines

- [Ambient water sound sources](d3snd-ambient-water-sources.md): Finds water near the camera and plays up to two looping water sounds. The camera cell and rings of probe points around the camera (radius growing by 39.37 units per ring) are tested for water cells. Each kind of water (ids 1 to 3) has a sample, a base volume and a hearing range. Up to two different sources get a voice with volume by distance and camera height and pan by direction.
- [Interior ambient voice list](d3snd-interior-ambient-voices.md): Ambient sounds started for a building interior are recorded in d3snd_ActiveAmbientVoices so they can be stopped together. d3snd_PlayAmbientVoice starts a voice with its volume scaled by d3snd_AmbientVolumeScale and records its handle while fewer than 16 are recorded. d3snd_StopAllAmbientVoices, called from d3_CleanupBuildingScene when the player leaves, stops every recorded voice and empties the list.
- [Positional sound source voice](d3snd-positional-source-voice.md): Each positional sound source (a sound attached to a 3D object, such as a workshop or an animal) owns at most one mixer voice. On every update a source in the active scene gets its volume from the distance to the camera and its pan from the direction. A voice is created when the source becomes audible (volume above 5), stopped when it becomes inaudible or its object is in another scene, and given back unless the source asks to keep it.
- [Queued voice playback](d3snd-voice-queue.md): A linked list of voices that are played one after another (d3snd_TrackedVoiceListHead). The head entry waits for its delay, is started, and is removed when it has finished. A sample whose name contains Fanfare fades the music out over 2000 ms when it starts. The music returns when the queue reaches a MausclickLinks entry, which is dropped without being played.
- [Rain sound intensity tiers](d3snd-rain-sound-tier.md): Picks the rain loop sounds from the number of drops in the rain effect. There are three strengths (Leicht, Mittel, Stark: light, medium, heavy), each with a near and a far loop whose volumes are mixed by camera height above the terrain, plus a drip sound (Tropfen) with a repeat interval. Between thresholds two neighbouring strengths are crossfaded. A season change, a missing floor or disabled ambience silences everything.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
