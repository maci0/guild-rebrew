# Sound and music overview

Generated from [`data/audio/audio-overview.json`](../../data/audio/audio-overview.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md)

Music tracks, the music scheduler, the master fade, the sample voices and the start and stop of the Miles Sound System.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/audio-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 8 | 14 |  |

![Sound and music overview](../../svg/audio/audio-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Sound running" as s0
    state "Background music scheduler" as s1
    state "Miles Sound System startup flag" as s2
    state "Music drivers and update thread" as s3
    state "Music master volume fade" as s4
    state "Music track channel" as s5
    state "Sample voice playback" as s6
    state "Sound effect sample bank" as s7
    [*] --> s0
    s0 --> s1: to-music-scheduler
    s1 --> s0: done
    s0 --> s2: to-msx-ail-lifecycle
    s2 --> s0: done
    s0 --> s3: to-music-driver-lifecycle
    s3 --> s0: done
    s0 --> s4: to-music-master-fade
    s4 --> s0: done
    s0 --> s5: to-music-track-channel
    s5 --> s0: done
    s0 --> s6: to-voice-playback
    s6 --> s0: done
    s0 --> s7: to-sb-sample-bank
    s7 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Sound running |  | initial | Music and sound play without a change of state. |  |
| Background music scheduler |  | normal | Chooses the background music while the world HUD is shown. main_RunFrameLoop calls msx_StopOutdoorTrackOnSeason every frame while msx_MusicEnabled is set and frame flag mask 0x40000 is given. | [Background music scheduler](music-scheduler.md) |
| Miles Sound System startup flag |  | normal | msx_Initialized guards every msx wrapper around the Miles Sound System (AIL). msx_InitAIL sets it to -1 after AIL_startup and msx_ShutdownAIL clears it after closing all streams, samples and wave drivers. | [Miles Sound System startup flag](msx-ail-lifecycle.md) |
| Music drivers and update thread |  | normal | msx_InitDrivers opens the track driver and the ambient driver and starts msx_RunTrackThread. The thread wakes every 23 ms and calls msx_UpdateTracks when more than 1/20 s has passed. msx_ShutdownDrivers sets the stop flag and releases both drivers. | [Music drivers and update thread](music-driver-lifecycle.md) |
| Music master volume fade |  | normal | Scales the music master volume by msx_MasterFadeScale (0.0 to 1.0). FadeMasterVolume arms a linear ramp toward a target scale and msx_UpdateTracks advances it until the duration has passed. msx_MasterFadeTarget is -1.0 while no ramp runs. | [Music master volume fade](music-master-fade.md) |
| Music track channel |  | normal | One of the 10 music track slots in msx_Tracks. A slot is started by name, may wait behind the track that is still playing, fades in or out, and is closed when its stream ends or its fade out finishes. | [Music track channel (msx_Tracks slot)](music-track-channel.md) |
| Sample voice playback |  | normal | One SOUND_VOICE of the sample bank voice pool (0x30 bytes, sb_Voices). | [Sample voice playback](voice-playback.md) |
| Sound effect sample bank |  | normal | One sample bank (.sbf file) in the list at sb_BankListHead. sb_LoadSampleBank reads the bank header and its sample slots once and counts further loads of the same path as references; sb_ReleaseSampleBank drops one reference and frees the bank with the last one. | [Sound effect sample bank](sb-sample-bank.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Sound running | to-music-scheduler |  | Background music scheduler | The view or the season changes and other music is wanted. |  |  |  |
| 1 | Background music scheduler | done |  | Sound running | Background music scheduler has finished its step and control returns to the caller. |  |  |  |
| 2 | Sound running | to-msx-ail-lifecycle |  | Miles Sound System startup flag | The program starts or ends the sound library. |  |  |  |
| 3 | Miles Sound System startup flag | done |  | Sound running | Miles Sound System startup flag has finished its step and control returns to the caller. |  |  |  |
| 4 | Sound running | to-music-driver-lifecycle |  | Music drivers and update thread | The sound options or the program start open the music drivers. |  |  |  |
| 5 | Music drivers and update thread | done |  | Sound running | Music drivers and update thread has finished its step and control returns to the caller. |  |  |  |
| 6 | Sound running | to-music-master-fade |  | Music master volume fade | The whole music has to fade in or out. |  |  |  |
| 7 | Music master volume fade | done |  | Sound running | Music master volume fade has finished its step and control returns to the caller. |  |  |  |
| 8 | Sound running | to-music-track-channel |  | Music track channel | A music track is started, queued, faded or stopped. |  |  |  |
| 9 | Music track channel | done |  | Sound running | Music track channel has finished its step and control returns to the caller. |  |  |  |
| 10 | Sound running | to-voice-playback |  | Sample voice playback | A sound effect or a spoken line is played. |  |  |  |
| 11 | Sample voice playback | done |  | Sound running | Sample voice playback has finished its step and control returns to the caller. |  |  |  |
| 12 | Sound running | to-sb-sample-bank |  | Sound effect sample bank | A voice or sound bank is loaded, used or released. |  |  |  |
| 13 | Sound effect sample bank | done |  | Sound running | Sound effect sample bank has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-music-scheduler` | Background music scheduler | The view or the season changes and other music is wanted: Background music scheduler. |
| `to-msx-ail-lifecycle` | Miles Sound System startup flag | The program starts or ends the sound library: Miles Sound System startup flag. |
| `to-music-driver-lifecycle` | Music drivers and update thread | The sound options or the program start open the music drivers: Music drivers and update thread. |
| `to-music-master-fade` | Music master volume fade | The whole music has to fade in or out: Music master volume fade. |
| `to-music-track-channel` | Music track channel | A music track is started, queued, faded or stopped: Music track channel (msx_Tracks slot). |
| `to-voice-playback` | Sample voice playback | A sound effect or a spoken line is played: Sample voice playback. |
| `to-sb-sample-bank` | Sound effect sample bank | A voice or sound bank is loaded, used or released: Sound effect sample bank. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_StopOutdoorTrackOnSeason` | C source | RELOC | GOLDTL `0x004c2860` | [`msx_StopOutdoorTrackOnSeason.c`](../../../../src/Develop/Units/Msx/msx_StopOutdoorTrackOnSeason.c) |
| `msx_InitAIL` | C source | RELOC | GOLDTL `0x0042a080` | [`msx_InitAIL.c`](../../../../src/Develop/Units/Msx/msx_InitAIL.c) |
| `msx_InitDrivers` | C source | RELOC | GOLDTL `0x0041fad0` | [`msx_thread.c`](../../../../src/Develop/Units/Msx/msx_thread.c) |
| `FadeMasterVolume` | C source | RELOC | GOLDTL `0x00420530` | [`FadeMasterVolume.c`](../../../../src/Develop/Units/Msx/FadeMasterVolume.c) |
| `msx_StartTrack` | C source | RELOC | GOLDTL `0x0041fd70` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `sb_AllocVoice` | C source | RELOC | GOLDTL `0x004229b0` | [`sb_AllocVoice.c`](../../../../src/Develop/Units/Msx/sb_AllocVoice.c) |
| `sb_LoadSampleBank` | C source | RELOC | GOLDTL `0x00422dc0` | [`sb_LoadSampleBank.c`](../../../../src/Develop/Units/m_alloc/sb_LoadSampleBank.c) |

## Sub-machines

- [Background music scheduler](music-scheduler.md): Chooses the background music while the world HUD is shown. main_RunFrameLoop calls msx_StopOutdoorTrackOnSeason every frame while msx_MusicEnabled is set and frame flag mask 0x40000 is given. It stops the outdoor track when the season changes, starts a pause when a track ends, starts a location or outdoor track when the pause is over, and may interrupt the running track when the player moves to another building.
- [Miles Sound System startup flag](msx-ail-lifecycle.md): msx_Initialized guards every msx wrapper around the Miles Sound System (AIL). msx_InitAIL sets it to -1 after AIL_startup and msx_ShutdownAIL clears it after closing all streams, samples and wave drivers. The stream, sample and driver wrappers (for example msx_StartStream) return -1 while it is 0; msx_SetMasterVolume does not test it and checks only that the driver is in msx_WaveDrivers.
- [Music drivers and update thread](music-driver-lifecycle.md): msx_InitDrivers opens the track driver and the ambient driver and starts msx_RunTrackThread. The thread wakes every 23 ms and calls msx_UpdateTracks when more than 1/20 s has passed. msx_ShutdownDrivers sets the stop flag and releases both drivers.
- [Music master volume fade](music-master-fade.md): Scales the music master volume by msx_MasterFadeScale (0.0 to 1.0). FadeMasterVolume arms a linear ramp toward a target scale and msx_UpdateTracks advances it until the duration has passed. msx_MasterFadeTarget is -1.0 while no ramp runs.
- [Music track channel (msx_Tracks slot)](music-track-channel.md): One of the 10 music track slots in msx_Tracks. A slot is started by name, may wait behind the track that is still playing, fades in or out, and is closed when its stream ends or its fade out finishes. The music thread advances it every 50 ms through msx_UpdateTracks.
- [Sample voice playback](voice-playback.md): One SOUND_VOICE of the sample bank voice pool (0x30 bytes, sb_Voices). A voice is taken from the pool, started with or without a fade in, and ends by itself, by a fade out or by an immediate stop. sb_UpdateVoices drives the fades, the timed repeat and the end callback.
- [Sound effect sample bank](sb-sample-bank.md): One sample bank (.sbf file) in the list at sb_BankListHead. sb_LoadSampleBank reads the bank header and its sample slots once and counts further loads of the same path as references; sb_ReleaseSampleBank drops one reference and frees the bank with the last one. The sound data of each sample is read on demand by sb_LoadEntry and evicted oldest first by sb_EnsureSampleMemory when sb_MaxSampleMemory would be exceeded.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
