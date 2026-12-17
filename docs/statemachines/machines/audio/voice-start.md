# sb_StartVoice start sequence

Generated from [`data/audio/voice-start.json`](../../data/audio/voice-start.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Sample voice playback](voice-playback.md)

sb_StartVoice makes sure the sample payload is loaded, picks the variation, selects the decoder by the entry type, hands the data to the sample handle, applies volume, pan and loop settings and starts the sample. Any failed step returns -1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/voice-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 19 |  |

Reviewed: a second reader compared every transition with the code.

![sb_StartVoice start sequence](../../svg/audio/voice-start.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Ensure payload" as s1
    state "Pick entry" as s2
    state "Select decoder" as s3
    state "Set sample data" as s4
    state "Volume and fade" as s5
    state "Loop setup" as s6
    state "Sample started" as s7
    state "Returned -1" as s8
    state "No driver, returned 0" as s9
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: call [driver]
    any_state --> s9: call
    s1 --> s2: [loaded]
    s1 --> s8: [!bank]
    s1 --> s8: [!load_ok]
    s1 --> s2
    s2 --> s3: [sample_type == 1]
    s2 --> s3: [sample_type == 2 && fixed]
    s2 --> s3: [sample_type == 2]
    s2 --> s8
    s3 --> s4: [entry_type == 1]
    s3 --> s4: [entry_type == 2]
    s3 --> s8
    s4 --> s8: [!data_ok]
    s4 --> s5
    s5 --> s6: [fade_in]
    s5 --> s6
    s6 --> s7: [!fixed && loop_limit != 0]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No start is in progress for the voice. |  |
| Ensure payload |  | choice | The sound data of the sample must be in memory before it can play. |  |
| Pick entry |  | choice | A sample is either one recording or a group of variations, for example several takes of the same spoken line. |  |
| Select decoder |  | choice | The chosen recording is stored as WAV or MP3, and the player needs to know which. |  |
| Set sample data |  | choice | The recording is handed to the playback handle. |  |
| Volume and fade |  | choice | The starting loudness is set: silent for a fade in, the voice's loudness otherwise. Pan is applied. |  |
| Loop setup |  | choice | The voice is set either to repeat by timer or to loop as many times as its loop count says. |  |
| Sample started |  | normal | The sound is now being heard. last_start_tick and the sample's last_play_tick are set to now, flag mask 8 is cleared, msx_StartSample is called. |  |
| Returned -1 |  | normal | The sound could not be started. Nothing is heard. |  |
| No driver, returned 0 |  | normal | Sound is disabled (no sample driver). The call reports success without playing anything. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | call | `driver` | Ensure payload | Sound is available, so the start sequence begins. | `random_variation = 0`<br>`ext = 0`<br>`flag_fade_in = 0`<br>`result = 0` |  | `sb_StartVoice.c:32` |
| 1 | any state | call |  | No driver, returned 0 | The game runs without a sample driver. Nothing is played. | `result = 0` |  | `sb_StartVoice.c:28` |
| 2 | Ensure payload | automatic | `loaded` | Pick entry | The sound data is already in memory. |  |  | `sb_StartVoice.c:43` |
| 3 | Ensure payload | automatic | `!bank` | Returned -1 | The sample belongs to no loaded sample bank, so its data cannot be fetched. | `result = -1` | `sb_FindSampleBank` | `sb_StartVoice.c:38` |
| 4 | Ensure payload | automatic | `!load_ok` | Returned -1 | The result of sb_LoadEntry is returned as is. | `result = -1` | `sb_LoadEntry` | `sb_StartVoice.c:35` |
| 5 | Ensure payload | automatic |  | Pick entry | The sound data was not in memory and is loaded from its sample bank file now. |  | `sb_FindSampleBank` `sb_LoadEntry` | `sb_StartVoice.c:35` |
| 6 | Pick entry | automatic | `sample_type == 1` | Select decoder | The sample is a single recording. That recording is used. |  |  | `sb_StartVoice.c:45` |
| 7 | Pick entry | automatic | `sample_type == 2 && fixed` | Select decoder | The caller fixed which variation to play (prioritised voice). The index comes from the voice's priority field. |  |  | `sb_StartVoice.c:50` |
| 8 | Pick entry | automatic | `sample_type == 2` | Select decoder | One variation of the group is picked at random so repeated sounds do not all sound the same. | `random_variation = 1` | `rand` | `sb_StartVoice.c:53` |
| 9 | Pick entry | automatic |  | Returned -1 | The sample record has an unknown kind. The start is aborted. | `result = -1` |  | `sb_StartVoice.c:58` |
| 10 | Select decoder | automatic | `entry_type == 1` | Set sample data | The recording is a WAV file. | `ext = 1` |  | `sb_StartVoice.c:63` |
| 11 | Select decoder | automatic | `entry_type == 2` | Set sample data | The recording is an MP3 file. | `ext = 2` |  | `sb_StartVoice.c:66` |
| 12 | Select decoder | automatic |  | Returned -1 | The recording has an unknown format. The start is aborted. | `result = -1` |  | `sb_StartVoice.c:69` |
| 13 | Set sample data | automatic | `!data_ok` | Returned -1 | The sound library rejected the data. The start is aborted. | `result = -1` | `msx_SetSampleData` | `sb_StartVoice.c:78` |
| 14 | Set sample data | automatic |  | Volume and fade | The data was accepted. Loudness and pan are set next. |  | `msx_SetSampleData` | `sb_StartVoice.c:81` |
| 15 | Volume and fade | automatic | `fade_in` | Loop setup | The sound begins silently and will swell up. fade_start_tick = now, volume 0. | `flag_fade_in = 1` | `msx_SetSampleVolume` `msx_SetSamplePan` | `sb_StartVoice.c:83` |
| 16 | Volume and fade | automatic |  | Loop setup | No fade in was asked for. The sound will start at the voice's loudness. |  | `msx_SetSampleVolume` `msx_SetSamplePan` | `sb_StartVoice.c:87` |
| 17 | Loop setup | automatic | `!fixed && loop_limit != 0` | Sample started | Sample loop count 1, repeat_start_tick 0. The repeat is done by sb_UpdateVoices. | `repeat_interval = loop_limit` | `msx_SetSampleLoopCount` `msx_StartSample` | `sb_StartVoice.c:93` |
| 18 | Loop setup | automatic |  | Sample started | The sound is given the number of repetitions stored in the voice. Sample loop count = voice->loop_count. | `repeat_interval = 0` | `msx_SetSampleLoopCount` `msx_StartSample` | `sb_StartVoice.c:97` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | sb_StartVoice(voice, fadeIn, loopLimit) | The game plays a sound on a voice it has prepared. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `driver` | input | bool | 1 |  | The output device for sound effects is open (sb_WaveDriver). |
| `loaded` | input | bool | 1 |  | The sound data is already in memory (sample->loaded_payload). |
| `bank` | input | bool | 1 |  | sb_FindSampleBank found the bank of the sample. |
| `load_ok` | input | bool | 1 |  | The sound data could be read from the sample bank when it was not in memory. |
| `sample_type` | input | int | 1 | 1 = single sample, 2 = variation group | Whether the sound is one recording or a group of variations, one of which is drawn. |
| `fixed` | input | bool | 0 |  | playback_flags & 4: use voice->priority as variation index. |
| `entry_type` | input | int | 1 | 1 = .wav, 2 = .mp3 | File format of the chosen recording, which decides the decoder. |
| `data_ok` | input | bool | 1 |  | The sample handle accepted the sound data. |
| `fade_in` | input | bool | 0 |  | The caller wants the sound to swell up instead of starting at full loudness. |
| `loop_limit` | input | int | 0 | 0.. | Loop setting the caller asks for (loopLimit argument). |
| `random_variation` | output | bool | 0 |  | The variation was drawn with rand() % count. |
| `ext` | output | int | 0 | 0 = none, 1 = .wav, 2 = .mp3 | Decoder hint passed to msx_SetSampleData. |
| `flag_fade_in` | output | bool | 0 |  | The voice is marked as fading in (playback flag mask 1). |
| `repeat_interval` | output | int | 0 |  | voice->repeat_interval after the call. |
| `result` | output | int | 0 |  | Value returned to the caller; -1 means the sound does not play. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sb_StartVoice` | C source | RELOC | GOLDTL `0x00423670` | [`sb_StartVoice.c`](../../../../src/Develop/Units/Msx/sb_StartVoice.c) |
| `sb_InitializeVoicePlayback` | native disassembly | SIZE_MISMATCH | GOLD `0x00427110` | [`sb_InitializeVoicePlayback.c`](../../../../src/Develop/Units/Msx/sb_InitializeVoicePlayback.c) |

## Notes

- sb_InitializeVoicePlayback is the GOLD build's copy of this function (GOLD 0x00427110, C status SIZE_MISMATCH, its C body uses goto exits). Disassembled natively, it has exactly the GOLDTL sb_StartVoice instruction sequence (371 bytes) with relocated addresses; GOLD names the callees msx_SetSampleVolumeChecked, msx_SetSamplePanChecked, msx_SetSampleLoopCountChecked and msx_StartSamplePlayback.
