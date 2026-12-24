# Interior ambient voice list

Generated from [`data/engine3d/d3snd-interior-ambient-voices.json`](../../data/engine3d/d3snd-interior-ambient-voices.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md)

Ambient sounds started for a building interior are recorded in d3snd_ActiveAmbientVoices so they can be stopped together. d3snd_PlayAmbientVoice starts a voice with its volume scaled by d3snd_AmbientVolumeScale and records its handle while fewer than 16 are recorded. d3snd_StopAllAmbientVoices, called from d3_CleanupBuildingScene when the player leaves, stops every recorded voice and empties the list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-interior-ambient-voices)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 5 | `d3snd_ActiveAmbientVoiceCount` |

Reviewed: a second reader compared every transition with the code.

![Interior ambient voice list](../../svg/engine3d/d3snd-interior-ambient-voices.svg)

```mermaid
stateDiagram-v2
    state "No ambience" as s0
    state "Ambience recorded" as s1
    [*] --> s0
    s0 --> s1: play
    s1 --> s1: play [count ＜ 16]
    s1 --> s1: play [count ≥ 16]
    s1 --> s0: stop-all
    s0 --> s0: stop-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No ambience |  | initial | No interior ambient sound is recorded. |  |
| Ambience recorded |  | normal | One or more interior ambient sounds are playing and will be stopped on cleanup. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No ambience | play |  | Ambience recorded | The first ambient sound starts and its handle is recorded. | `count++` | `sb_PlayVoice` | `d3snd_PlayAmbientVoice.c:15` |
| 1 | Ambience recorded | play | `count < 16` | Ambience recorded | Another sound starts and is recorded. | `count++` | `sb_PlayVoice` | `d3snd_PlayAmbientVoice.c:15` |
| 2 | Ambience recorded | play | `count >= 16` | Ambience recorded | The list is full: the sound still starts but is not recorded, so cleanup will not stop it. |  | `sb_PlayVoice` | `d3snd_PlayAmbientVoice.c:14` |
| 3 | Ambience recorded | stop-all |  | No ambience | Every recorded sound is stopped and its slot cleared. | `count = 0` | `sb_StopVoice` | `d3snd_StopAllAmbientVoices.c:14` |
| 4 | No ambience | stop-all |  | No ambience | Nothing is recorded, so nothing is stopped. |  |  | `d3snd_StopAllAmbientVoices.c:12` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `play` | d3snd_PlayAmbientVoice(name, volume, pitch) | Interior setup starts an ambient sound, for example the crackling branches (AesteKnacken_s) that d3snd_PlayBuildingAmbient plays from d3_SetupInteriorScene. |
| `stop-all` | d3snd_StopAllAmbientVoices() | d3_CleanupBuildingScene tears the interior down. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 | 0..16 | d3snd_ActiveAmbientVoiceCount: number of recorded ambient voice handles. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_PlayAmbientVoice` | C source | RELOC | GOLDDETL `0x005009d0` | [`d3snd_PlayAmbientVoice.c`](../../../../src/Develop/DieGildeAddOn/game/d3snd_PlayAmbientVoice.c) |
| `d3snd_StopAllAmbientVoices` | C source | RELOC | GOLDDETL `0x00500a70` | [`d3snd_StopAllAmbientVoices.c`](../../../../src/Develop/DieGildeAddOn/game/d3snd_StopAllAmbientVoices.c) |

## Notes

- sb_PlayVoice gets pan 0x3f and 1 as its sixth argument (d3snd_PlayAmbientVoice.c:13); sb_PlayVoice (RELOC) passes the sixth argument to sb_StartVoice as fade_in, so every ambient voice starts at volume 0, sets fade flag 1 and records the fade start tick (sb_StartVoice.c:77-80); its loop count argument is 0. The third argument of d3snd_PlayAmbientVoice, named pitch, reaches sb_StartVoice as the repeat interval: when it is not 0 the sample loop count is set to 1 and the voice stores it as repeat_interval (sb_StartVoice.c:86-89).
- Counterparts (all RELOC): d3snd_PlayAmbientVoice GOLD 0x00512820, GOLDTL 0x00515f60, GOLDDETL 0x005009d0; d3snd_StopAllAmbientVoices GOLD 0x005128c0, GOLDTL 0x00516000, GOLDDETL 0x00500a70.
- A sound started while 16 handles are recorded is not stopped by d3snd_StopAllAmbientVoices.
