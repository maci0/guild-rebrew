# Positional sound source voice

Generated from [`data/engine3d/d3snd-positional-source-voice.json`](../../data/engine3d/d3snd-positional-source-voice.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md)

Each positional sound source (a sound attached to a 3D object, such as a workshop or an animal) owns at most one mixer voice. On every update a source in the active scene gets its volume from the distance to the camera and its pan from the direction. A voice is created when the source becomes audible (volume above 5), stopped when it becomes inaudible or its object is in another scene, and given back unless the source asks to keep it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-positional-source-voice)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 11 | `source->voice` |

Reviewed: a second reader compared every transition with the code.

![Positional sound source voice](../../svg/engine3d/d3snd-positional-source-voice.svg)

```mermaid
stateDiagram-v2
    state "No voice" as s0
    state "Voice active" as s1
    state "Voice stopped, kept" as s2
    [*] --> s0
    s0 --> s1: update [in_scene && audible && prep_ok]
    s1 --> s0: update [!in_scene && !keep]
    s1 --> s2: update [!in_scene]
    s1 --> s0: update [!audible && !keep]
    s1 --> s2: update [!audible]
    s1 --> s1: update [playing]
    s1 --> s1: update [!looping]
    s1 --> s0: update [idle + 1 ＞ 500]
    s1 --> s1: update
    s2 --> s1: update [in_scene && audible && !playing && !looping]
    s2 --> s1: update [in_scene && audible]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No voice |  | initial | The source is silent and holds no mixer voice. |  |
| Voice active |  | normal | The source has a voice that is being steered by distance and direction. |  |
| Voice stopped, kept |  | normal | The source is out of earshot or in another scene, but it keeps its voice because it asked to. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No voice | update | `in_scene && audible && prep_ok` | Voice active | The camera came close enough: a voice is prepared, reserved and started with the source's loop settings. | `idle = 0` | `sb_PrepareVoice` `d3snd_SetVoiceFlag0x10` `sb_SetVoiceVolume` `sb_SetVoiceLoopCount` `d3snd_PlaySource` `d3_UpdateSoundSourcePan` | `d3_UpdateSoundSourceVolume.c:56` |
| 1 | Voice active | update | `!in_scene && !keep` | No voice | The player is in another scene (for example went indoors), so the sound is cut and its voice given back. |  | `sb_StopVoice` `d3snd_SetVoiceFlag0x10` | `d3snd_UpdateSoundSources.c:41` |
| 2 | Voice active | update | `!in_scene` | Voice stopped, kept | The player is in another scene. The sound is cut but the voice stays with the source. |  | `sb_StopVoice` | `d3snd_UpdateSoundSources.c:41` |
| 3 | Voice active | update | `!audible && !keep` | No voice | The camera moved out of earshot, so the sound is stopped and its voice given back. |  | `sb_SetVoiceVolume` `sb_StopVoice` `d3snd_SetVoiceFlag0x10` | `d3_UpdateSoundSourceVolume.c:67` |
| 4 | Voice active | update | `!audible` | Voice stopped, kept | The camera moved out of earshot. The sound is stopped but the voice is kept. |  | `sb_SetVoiceVolume` `sb_StopVoice` | `d3_UpdateSoundSourceVolume.c:67` |
| 5 | Voice active | update | `playing` | Voice active | The sound keeps playing and follows the camera: louder when near, panned to its side. | `idle = 0` | `sb_SetVoiceVolume` `d3_UpdateSoundSourcePan` | `d3_UpdateSoundSourceVolume.c:44` |
| 6 | Voice active | update | `!looping` | Voice active | A one-shot sample has ended while the source is audible, so it is started again. With the replay field set, only the voice's hold flag 8 is cleared instead. | `idle = 1` | `sb_SetVoiceVolume` `d3snd_PlaySource` `d3_UpdateSoundSourcePan` | `d3_UpdateSoundSourceVolume.c:45` |
| 7 | Voice active | update | `idle + 1 > 500` | No voice | A looping source has been silent for more than 500 updates, so its voice is closed. This path is not taken when the source keeps its voice. |  | `d3snd_StopSourceVoice` | `d3snd_UpdateSoundSources.c:55` |
| 8 | Voice active | update |  | Voice active | A looping source is audible but its voice is not playing. The silence is counted. | `idle++` |  | `d3snd_UpdateSoundSources.c:54` |
| 9 | Voice stopped, kept | update | `in_scene && audible && !playing && !looping` | Voice active | The source is audible again and its kept one-shot voice is restarted (with the replay field set only hold flag 8 is cleared instead of calling d3snd_PlaySource). | `idle = 0` | `sb_SetVoiceVolume` `d3snd_PlaySource` | `d3_UpdateSoundSourceVolume.c:45` |
| 10 | Voice stopped, kept | update | `in_scene && audible` | Voice active | The source is audible again. The kept voice gets its volume back. A looping kept voice that was stopped is not restarted by this code (d3_UpdateSoundSourceVolume.c:45 requires playbackControl 0), and the keep flag blocks the idle release, so it stays silent while it holds the voice. |  | `sb_SetVoiceVolume` | `d3_UpdateSoundSourceVolume.c:44` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3snd_UpdateSoundSources() pass | One pass of the game loop over all sources. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_scene` | input | bool | 1 |  | The source's object belongs to d3_ActiveScene. |
| `audible` | input | bool | 0 |  | Computed volume is above 5. |
| `playing` | input | bool | 1 |  | sb_CheckVoicePlaying reports the voice as playing. |
| `keep` | input | bool | 0 |  | source->keepVoice: the voice is never given back. |
| `looping` | input | bool | 0 |  | source->playbackControl is nonzero. |
| `prep_ok` | input | bool | 1 |  | sb_PrepareVoice returned a voice. |
| `idle` | internal | int | 0 | 0.. | source->idleCounter: updates in a row with a voice that is not playing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_UpdateSoundSources` | C source | RELOC | GOLDTL `0x00418e00` | [`d3snd_UpdateSoundSources.c`](../../../../src/Develop/Units/d3/d3snd_UpdateSoundSources.c) |
| `d3_UpdateSoundSourceVolume` | C source | RELOC | GOLDDETL `0x00416e10` | [`d3_UpdateSoundSourceVolume.c`](../../../../src/Develop/Units/d3/d3_UpdateSoundSourceVolume.c) |
| `d3_UpdateSoundSourcePan` | C source | RELOC | GOLDTL `0x00418fb0` | [`d3_UpdateSoundSourcePan.c`](../../../../src/Develop/Units/d3/d3_UpdateSoundSourcePan.c) |

## Notes

- Volume: distance is scaled by 0.0254. Inside the range the result is the mean of a linear and a quadratic falloff of source->volume, otherwise 0.
- Pan = sin(angle between camera forward and direction to the object) * 63.5 + 63.
- Leaving the scene also sets bit 8 in the voice field +0x14 (line 42). The replay path clears the same bit.
- The keep flag blocks the idle release in line 55. In the transition list the guard is simplified: a kept voice stays in the sounding state.
- The else branch at line 59 (idle above 500 with playbackControl 0) can only be reached if the idle counter survives the reset in d3_UpdateSoundSourceVolume line 46. That was not shown to happen.
- d3_UpdateSoundSourceVolume carries only a GOLDDETL address annotation in its file. functions.tsv lists it as RELOC for all three client builds.
- The object scene pointer is read at object+0x20c (Gold: +0x208).
