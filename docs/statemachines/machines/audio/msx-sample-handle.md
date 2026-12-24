# Sample handle slot

Generated from [`data/audio/msx-sample-handle.json`](../../data/audio/msx-sample-handle.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Miles Sound System startup flag](msx-ail-lifecycle.md) / [Wave driver slot](msx-wave-driver.md)

A sample handle allocated on a wave driver is recorded in msx_SampleHandles[driver][slot]. The start, stop, resume and end wrappers only forward to AIL when the handle is in that table. Whether the sample plays is AIL state, read back with msx_GetSampleStatus (4 means playing).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/msx-sample-handle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![Sample handle slot](../../svg/audio/msx-sample-handle.svg)

```mermaid
stateDiagram-v2
    state "Not allocated" as s0
    state "Allocated, not playing" as s1
    state "Playing (status 4)" as s2
    state "Stopped, can resume" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: start [!ail_up]
    any_state --> any_state: stop [!ail_up]
    any_state --> any_state: resume [!ail_up]
    any_state --> any_state: end [!ail_up]
    any_state --> any_state: release [!ail_up]
    s0 --> s1: allocate [ail_up && alloc_ok]
    s0 --> s0: allocate
    s1 --> s2: start [ail_up]
    s2 --> s2: start [ail_up]
    s3 --> s2: start [ail_up]
    s2 --> s3: stop [ail_up]
    s3 --> s2: resume [ail_up]
    s2 --> s1: end [ail_up]
    s3 --> s1: end [ail_up]
    s2 --> s1: sample-done
    s1 --> s0: release [ail_up]
    s2 --> s0: release [ail_up]
    s3 --> s0: release [ail_up]
    s0 --> s0: start
    s0 --> s0: end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not allocated |  | initial | No sample handle exists in this table slot. |  |
| Allocated, not playing |  | normal | A sample handle is reserved for a voice. It is silent and can be given sound data and started. |  |
| Playing (status 4) | `4` | normal | The sound effect or speech sample is audible. |  |
| Stopped, can resume |  | normal | The sample is paused in the middle and can continue from there. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | start | `!ail_up` | same state | With the sound library down, every wrapper (start, stop, resume, end, release) returns -1 without touching the sample. Shown for start; the other events behave the same. | `ret = -1` |  | `msx_StartSample.c:22` |
| 1 | any state | stop | `!ail_up` | same state | With the sound library down, stopping fails with -1. | `ret = -1` |  | `msx_StopSample.c:19` |
| 2 | any state | resume | `!ail_up` | same state | With the sound library down, resuming fails with -1. | `ret = -1` |  | `msx_ResumeSample.c:22` |
| 3 | any state | end | `!ail_up` | same state | With the sound library down, ending fails with -1. | `ret = -1` |  | `msx_EndSample.c:24` |
| 4 | any state | release | `!ail_up` | same state | With the sound library down, the handle is not released and -1 is returned. | `ret = -1` |  | `msx_ReleaseSampleHandle.c:23` |
| 5 | Not allocated | allocate | `ail_up && alloc_ok` | Allocated, not playing | A playback handle is reserved and registered with its driver. | `ret = 0` | `AIL_allocate_sample_handle` | `msx_sample_handles.c:64` |
| 6 | Not allocated | allocate |  | Not allocated | No handle could be reserved: library down, table full or the sound library has none left. | `ret = -1` |  | `msx_sample_handles.c:68` |
| 7 | Allocated, not playing | start | `ail_up` | Playing (status 4) | The sample starts playing from its beginning. | `ret = 0` | `AIL_start_sample` | `msx_StartSample.c:15` |
| 8 | Playing (status 4) | start | `ail_up` | Playing (status 4) | The sound is asked for again while it plays, so it starts over from the beginning. | `ret = 0` | `AIL_start_sample` | `msx_StartSample.c:15` |
| 9 | Stopped, can resume | start | `ail_up` | Playing (status 4) | A paused sample is started again from its beginning. | `ret = 0` | `AIL_start_sample` | `msx_StartSample.c:15` |
| 10 | Playing (status 4) | stop | `ail_up` | Stopped, can resume | The sample is paused where it is. | `ret = 0` | `AIL_stop_sample` | `msx_StopSample.c:12` |
| 11 | Stopped, can resume | resume | `ail_up` | Playing (status 4) | The paused sample continues. | `ret = 0` | `AIL_resume_sample` | `msx_ResumeSample.c:15` |
| 12 | Playing (status 4) | end | `ail_up` | Allocated, not playing | The sample is cut off. The handle stays reserved for the next sound. | `ret = 0` | `AIL_end_sample` | `msx_EndSample.c:17` |
| 13 | Stopped, can resume | end | `ail_up` | Allocated, not playing | A paused sample is discarded. The handle stays reserved. | `ret = 0` | `AIL_end_sample` | `msx_EndSample.c:17` |
| 14 | Playing (status 4) | sample-done |  | Allocated, not playing | AIL behaviour, not game code. The game sees it as a status other than 4. |  |  | `sb_UpdateVoices.c:43` |
| 15 | Allocated, not playing | release | `ail_up` | Not allocated | The unused handle is given back. | `ret = 0` | `AIL_release_sample_handle` | `msx_ReleaseSampleHandle.c:20` |
| 16 | Playing (status 4) | release | `ail_up` | Not allocated | The handle is given back while its sample plays. The sound stops. | `ret = 0` | `AIL_release_sample_handle` | `msx_ReleaseSampleHandle.c:20` |
| 17 | Stopped, can resume | release | `ail_up` | Not allocated | The handle of a paused sample is given back. | `ret = 0` | `AIL_release_sample_handle` | `msx_ReleaseSampleHandle.c:20` |
| 18 | Not allocated | start |  | Not allocated | Starting a handle the game does not know fails with -1. | `ret = -1` |  | `msx_StartSample.c:18` |
| 19 | Not allocated | end |  | Not allocated | Ending a handle the game does not know fails with -1. | `ret = -1` |  | `msx_EndSample.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `allocate` | msx_AllocateSampleHandle(driver, out) | The voice pool reserves a playback handle on the sample driver. |
| `start` | msx_StartSample(handle) | The game plays the sound from its beginning. |
| `stop` | msx_StopSample(handle) | The game pauses the sound so that it can go on later. |
| `resume` | msx_ResumeSample(handle) | The game continues a sound that was paused. |
| `end` | msx_EndSample(handle) | The game cuts the sound off for good. |
| `sample-done` | AIL: sample played to its end | The sound has played to its end by itself. |
| `release` | msx_ReleaseSampleHandle(handle) | Give the playback handle back to the sound library. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ail_up` | input | bool | 1 |  | The Miles sound library (AIL) has been started (msx_Initialized). |
| `alloc_ok` | input | bool | 1 |  | A free slot exists and AIL_allocate_sample_handle returned a handle. |
| `ret` | output | int | 0 |  | Result reported to the caller of the last function. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_AllocateSampleHandle` | C source | RELOC | GOLDTL `0x0042a510` | [`msx_sample_handles.c`](../../../../src/Develop/Units/Msx/msx_sample_handles.c) |
| `msx_ReleaseSampleHandle` | C source | RELOC | GOLDTL `0x0042a6a0` | [`msx_ReleaseSampleHandle.c`](../../../../src/Develop/Units/Msx/msx_ReleaseSampleHandle.c) |
| `msx_StartSample` | C source | RELOC | GOLDTL `0x0042a7f0` | [`msx_StartSample.c`](../../../../src/Develop/Units/Msx/msx_StartSample.c) |
| `msx_EndSample` | C source | RELOC | GOLDTL `0x0042a880` | [`msx_EndSample.c`](../../../../src/Develop/Units/Msx/msx_EndSample.c) |
| `msx_StopSample` | C source | RELOC | GOLDTL `0x0042a820` | [`msx_StopSample.c`](../../../../src/Develop/Units/Msx/msx_StopSample.c) |
| `msx_ResumeSample` | C source | RELOC | GOLDTL `0x0042a850` | [`msx_ResumeSample.c`](../../../../src/Develop/Units/Msx/msx_ResumeSample.c) |
| `msx_StartSamplePlayback` | C source | RELOC | GOLD `0x0042bd30` | [`msx_StartSamplePlayback.c`](../../../../src/Develop/Units/Msx/msx_StartSamplePlayback.c) |

## Sub-machines

- [Sample bank preview sample](sbs-preview-sample.md): The sample bank functions play one sample file at a time for preview. sbs_ActivePreviewSample holds a sample handle allocated on first use and kept until sb_ShutdownAudio; sbs_PreviewSampleData holds the loaded file bytes, replaced on every play. A set name plays a random member of the set.

## Notes

- The playing and stopped states are AIL's. The game keeps only the handle table.
- msx_StartSamplePlayback is the GOLD build's twin of msx_StartSample (it calls msx_FindSampleHandleIndex). msx_StartSamplePlayback: GOLD 0x0042bd30 and GOLDDE 0x0042bd30. msx_StartSample: GOLDTL 0x0042a7f0 and GOLDDETL 0x00425020.
- msx_ReleaseWaveDriverSamples (GOLDTL 0x0042a700, RELOC) and msx_ReleaseAllWaveSamples (0x0042a760, RELOC) walk the handle table of one driver or of every open driver up to its sample_handle_limit and call msx_ReleaseSampleHandle for each nonzero entry, so every recorded handle takes the release transition. msx_ReleaseWaveDriver (msx_ReleaseWaveDriver.c:20) instead frees the driver's whole handle table after AIL_waveOutClose without calling AIL_release_sample_handle per handle. They return -1 when the system is not initialised, the driver is unknown, or any single release returned -1, otherwise 0.
