# Sample bank preview sample

Generated from [`data/audio/sbs-preview-sample.json`](../../data/audio/sbs-preview-sample.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Miles Sound System startup flag](msx-ail-lifecycle.md) / [Wave driver slot](msx-wave-driver.md) / [Sample handle slot](msx-sample-handle.md)

The sample bank functions play one sample file at a time for preview. sbs_ActivePreviewSample holds a sample handle allocated on first use and kept until sb_ShutdownAudio; sbs_PreviewSampleData holds the loaded file bytes, replaced on every play. A set name plays a random member of the set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/sbs-preview-sample)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 12 | `sbs_ActivePreviewSample, sbs_PreviewSampleData` |

Reviewed: a second reader compared every transition with the code.

![Sample bank preview sample](../../svg/audio/sbs-preview-sample.svg)

```mermaid
stateDiagram-v2
    state "No handle" as s0
    state "Handle, idle" as s1
    state "Playing" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: play [is_file && !alloc_ok]
    s0 --> s2: play [is_file && load_ok]
    s0 --> s1: play [is_file && !load_ok]
    s1 --> s2: play [is_file && load_ok]
    s2 --> s2: play [is_file && load_ok]
    s1 --> s1: play [is_file && !load_ok]
    s2 --> s1: play [is_file && !load_ok]
    any_state --> any_state: play [!is_file]
    s2 --> s1: finish
    s2 --> s1: stop
    s1 --> s0: shutdown
    s2 --> s0: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No handle |  | initial | No preview sample handle has been allocated yet, or audio was shut down. |  |
| Handle, idle |  | normal | The handle exists but plays nothing. Loaded bytes may still be held. |  |
| Playing |  | normal | The preview sample is audible. Entry: `playing = 1`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No handle | play | `is_file && !alloc_ok` | No handle | No sample handle is free on the wave driver, so nothing plays. | `ret = -1` |  | `sbs_PlaySample.c:34` |
| 1 | No handle | play | `is_file && load_ok` | Playing | The first preview allocates the handle, loads the file and starts it. | `ret = 0` | `msx_AllocateSampleHandle` `msx_InitSample` `sbs_GetFileSize` `m_alloc` `fopen` `fread` `sbs_GetAudioFormat` `msx_SetSampleData` `msx_StartSample` | `sbs_PlaySample.c:68` |
| 2 | No handle | play | `is_file && !load_ok` | Handle, idle | The handle is kept but the file could not be loaded; the loaded bytes are freed. | `ret = -1` | `msx_AllocateSampleHandle` `msx_InitSample` | `sbs_PlaySample.c:73` |
| 3 | Handle, idle | play | `is_file && load_ok` | Playing | The old bytes are freed and the new file is loaded and started on the same handle. | `ret = 0` | `msx_InitSample` `m_FreeTracked` `m_alloc` `fopen` `fread` `sbs_GetAudioFormat` `msx_SetSampleData` `msx_StartSample` | `sbs_PlaySample.c:68` |
| 4 | Playing | play | `is_file && load_ok` | Playing | A new preview cuts off the running one: msx_InitSample resets the handle before the new file starts. | `ret = 0` | `msx_InitSample` `m_FreeTracked` `m_alloc` `fopen` `fread` `sbs_GetAudioFormat` `msx_SetSampleData` `msx_StartSample` | `sbs_PlaySample.c:38` |
| 5 | Handle, idle | play | `is_file && !load_ok` | Handle, idle | The file could not be loaded; nothing plays. | `ret = -1` |  | `sbs_PlaySample.c:87` |
| 6 | Playing | play | `is_file && !load_ok` | Handle, idle | The running preview is reset before the load fails, so it falls silent. | `ret = -1`<br>`playing = 0` |  | `sbs_PlaySample.c:38` |
| 7 | any state | play | `!is_file` | same state | A set name picks a random member with rand() modulo the set size and plays it by a recursive call, which then takes one of the file paths. A missing set returns -1. When the member walk runs past the end of the list the call returns 0 without playing anything (sbs_PlaySample.c:106). A set with no entries divides by zero in rand() % size. |  | `sbs_CountSetEntries` `rand` `sbs_FindSet` `sbs_PlaySample` | `sbs_PlaySample.c:92` |
| 8 | Playing | finish |  | Handle, idle | The sample ends on its own; the status poll stops reporting 4. | `playing = 0` |  | `sbs_IsSamplePlaying.c:10` |
| 9 | Playing | stop |  | Handle, idle | The preview is stopped; the handle and bytes stay. | `playing = 0` | `msx_StopSample` | `msx_StopActiveSample.c:7` |
| 10 | Handle, idle | shutdown |  | No handle | Audio shutdown releases the preview handle and frees the loaded bytes. |  | `sbs_DestroySB` `msx_ReleaseSampleHandle` `m_FreeTracked` `d3snd_Shutdown` | `sb_ShutdownAudio.c:10` |
| 11 | Playing | shutdown |  | No handle | Audio shutdown releases the handle of a sample that is still playing. | `playing = 0` | `sbs_DestroySB` `msx_ReleaseSampleHandle` `m_FreeTracked` `d3snd_Shutdown` | `sb_ShutdownAudio.c:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `play` | sbs_PlaySample(name, lang) | Preview one sample file, or a random sample of the named set. |
| `finish` | sample ends | The Miles library reaches the end of the sample. |
| `stop` | msx_StopActiveSample() | Stop the preview sample. |
| `shutdown` | sb_ShutdownAudio() | Sound shutdown: release the handle and the loaded bytes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_file` | input | bool | 1 |  | The name contains a '.', so it is a file name. Otherwise it names a sample set and one member is picked with rand(). |
| `alloc_ok` | input | bool | 1 |  | msx_AllocateSampleHandle returns a handle on sb_WaveDriver. |
| `load_ok` | input | bool | 1 |  | The file (with the language placeholder replaced) has a nonzero size, memory is available, the file reads in full and msx_SetSampleData accepts it as .wav or .mp3. |
| `playing` | output | bool | 0 |  | sbs_IsSamplePlaying: the handle exists and msx_GetSampleStatus reports 4 (playing). |
| `ret` | output | int | 0 |  | Return value of sbs_PlaySample: 0 started, -1 failed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sbs_PlaySample` | C source | RELOC | GOLDTL `0x00425550` | [`sbs_PlaySample.c`](../../../../src/Develop/Units/Msx/sbs_PlaySample.c) |
| `sbs_IsSamplePlaying` | C source | RELOC | GOLDTL `0x00425520` | [`sbs_IsSamplePlaying.c`](../../../../src/Develop/Units/Msx/sbs_IsSamplePlaying.c) |
| `msx_StopActiveSample` | C source | RELOC | GOLDTL `0x004257f0` | [`msx_StopActiveSample.c`](../../../../src/Develop/Units/Msx/msx_StopActiveSample.c) |
| `sb_ShutdownAudio` | C source | RELOC | GOLDTL `0x00425880` | [`sb_ShutdownAudio.c`](../../../../src/Develop/Units/Msx/sb_ShutdownAudio.c) |

## Notes

- No game code outside the sbs_ and sb_ functions calls sbs_PlaySample or sbs_IsSamplePlaying; they look like sample bank editor entry points.
- The language placeholder str_pct_lang in the path is replaced by the second argument before the file is opened.
