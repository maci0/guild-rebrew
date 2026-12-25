# Sample voice playback

Generated from [`data/audio/voice-playback.json`](../../data/audio/voice-playback.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md)

One SOUND_VOICE of the sample bank voice pool (0x30 bytes, sb_Voices). A voice is taken from the pool, started with or without a fade in, and ends by itself, by a fade out or by an immediate stop. sb_UpdateVoices drives the fades, the timed repeat and the end callback.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/voice-playback)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 8 | 36 | `SOUND_VOICE.playback_flags and msx_GetSampleStatus(sample_handle)` |

Reviewed: a second reader compared every transition with the code.

![Sample voice playback](../../svg/audio/voice-playback.svg)

```mermaid
stateDiagram-v2
    state "In pool" as s0
    state "Allocated" as s1
    state "Playing" as s2
    state "Fading in" as s3
    state "Fading out" as s4
    state "Waiting to repeat" as s5
    state "Halted by reset" as s6
    state "Ended" as s7
    [*] --> s0
    s0 --> s1: alloc
    s7 --> s1: alloc
    s5 --> s1: alloc
    s1 --> s1: start [!start_ok]
    s1 --> s3: start [fade_in]
    s1 --> s2: start
    s2 --> s4: stop-fade
    s3 --> s4: stop-fade
    s2 --> s7: stop-now
    s3 --> s7: stop-now
    s4 --> s7: stop-now
    s2 --> s7: stop-all
    s3 --> s7: stop-all
    s4 --> s7: stop-all
    s3 --> s2: tick [fade_over]
    s3 --> s3: tick
    s4 --> s7: tick [fade_over]
    s4 --> s4: tick
    s2 --> s5: sample-done [repeat_interval != 0 && loop_count != 1 && (fla…]
    s2 --> s0: sample-done
    s3 --> s5: sample-done [repeat_interval != 0 && loop_count != 1 && (fla…]
    s3 --> s0: sample-done
    s4 --> s0: sample-done
    s7 --> s7: tick [has_callback]
    s5 --> s2: tick [interval_over && start_ok]
    s5 --> s5: tick
    s2 --> s6: reset
    s3 --> s6: reset
    s4 --> s6: reset
    s1 --> s1: reset
    s6 --> s2: resume [loaded]
    s6 --> s2: resume [start_ok]
    s2 --> s2: set-volume [new_vol ≥ 0 && new_vol ≤ 0x7f && new_vol != v…]
    s1 --> s1: set-volume [new_vol ≥ 0 && new_vol ≤ 0x7f && new_vol != v…]
    s1 --> s1: set-callback
    s2 --> s2: set-callback
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| In pool |  | initial | Not playing. sb_AllocVoice may hand the voice out when mask 0x10 is clear; it prefers the voice with the oldest last_start_tick. |  |
| Allocated |  | normal | flags 0, repeat_interval 0, loop_count 1, sample handle initialised. |  |
| Playing | `4` | normal | The sound is heard at its set loudness, without a fade. |  |
| Fading in |  | normal | The sound is swelling up from silence to its set loudness. Mask 1 set. Volume = elapsed / sb_SampleFadeDuration * vol. |  |
| Fading out |  | normal | The sound is dying away and will end when it is silent. Mask 2 set. Volume = (duration - elapsed) / duration * vol. When mask 1 is still set the fade in formula keeps being used until the duration is over. |  |
| Waiting to repeat |  | normal | Sample finished, repeat_interval is set and no stop bit is set. | [Voice timed repeat](voice-repeat-timer.md) |
| Halted by reset |  | normal | AIL_stop_sample was called. vol 0x7f, pan 0x3f, last_start_tick 0. |  |
| Ended | `8` | normal | Mask 8 set by an explicit stop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | In pool | alloc |  | Allocated | The game needs a voice for a new sound and takes this unused one. All settings are reset. | `flags = 0`<br>`repeat_interval = 0`<br>`loop_count = 1` | `msx_InitSample` | `sb_AllocVoice.c:40` |
| 1 | Ended | alloc |  | Allocated | A voice that was stopped earlier is reused for a new sound. | `flags = 0`<br>`repeat_interval = 0`<br>`loop_count = 1` | `msx_InitSample` | `sb_AllocVoice.c:40` |
| 2 | Waiting to repeat | alloc |  | Allocated | A voice that waits for its repeat is not playing, so the pool may reuse it. | `flags = 0`<br>`repeat_interval = 0`<br>`loop_count = 1` | `msx_InitSample` | `sb_AllocVoice.c:40` |
| 3 | Allocated | start | `!start_ok` | Allocated | The sample could not be loaded or prepared. No sound is heard and the caller gets -1. | returns `-1` |  | `sb_StartVoice.c:46` |
| 4 | Allocated | start | `fade_in` | Fading in | The sound starts silent and rises to its loudness over the sample fade time. | `flags = (flags \| 1) & ~8`<br>`repeat_interval = (flags & 4) == 0 ? interval : 0` | `msx_SetSampleData` `msx_SetSampleVolume` `msx_StartSample` | `sb_StartVoice.c:91` |
| 5 | Allocated | start |  | Playing | The sound starts at its set loudness. | `flags = flags & ~8`<br>`repeat_interval = (flags & 4) == 0 ? interval : 0` | `msx_SetSampleData` `msx_SetSampleVolume` `msx_StartSample` | `sb_StartVoice.c:111` |
| 6 | Playing | stop-fade |  | Fading out | The game asks the sound to fade away, for example an ambience loop when the player leaves. | `flags \|= 2` |  | `sb_StopVoice.c:15` |
| 7 | Fading in | stop-fade |  | Fading out | A fade out is requested while the sound is still fading in. It ends when the fade time is over. | `flags \|= 2` |  | `sb_StopVoice.c:15` |
| 8 | Playing | stop-now |  | Ended | The sound is cut off at once. | `flags \|= 8` | `msx_EndSample` | `sb_StopVoice.c:20` |
| 9 | Fading in | stop-now |  | Ended | The sound is cut off while it was still fading in. The fade bits of the voice are not cleared here. | `flags \|= 8` | `msx_EndSample` | `sb_StopVoice.c:20` |
| 10 | Fading out | stop-now |  | Ended | The rest of the fade out is skipped and the sound is cut off. | `flags \|= 8` | `msx_EndSample` | `sb_StopVoice.c:20` |
| 11 | Playing | stop-all |  | Ended | All sounds are silenced: this playing voice is cut off. | `flags \|= 8` | `sb_StopVoice` | `sb_StopAllVoices.c:24` |
| 12 | Fading in | stop-all |  | Ended | All sounds are silenced: this voice is cut off during its fade in. | `flags \|= 8` | `sb_StopVoice` | `sb_StopAllVoices.c:24` |
| 13 | Fading out | stop-all |  | Ended | All sounds are silenced: this voice is cut off during its fade out. | `flags \|= 8` | `sb_StopVoice` | `sb_StopAllVoices.c:24` |
| 14 | Fading in | tick | `fade_over` | Playing | The fade in time is over. The sound now plays at its full set loudness. | `flags &= ~3` | `msx_SetSampleVolume` | `sb_UpdateVoices.c:71` |
| 15 | Fading in | tick |  | Fading in | The fade in continues: the loudness is raised in proportion to the time since the start. |  | `msx_SetSampleVolume` | `sb_UpdateVoices.c:48` |
| 16 | Fading out | tick | `fade_over` | Ended | The fade out time is over. The sound is ended and the voice can be reused. | `flags = (flags \| 8) & ~3` | `msx_EndSample` | `sb_UpdateVoices.c:64` |
| 17 | Fading out | tick |  | Fading out | The fade out continues: the loudness is lowered in proportion to the time since the stop request. |  | `msx_SetSampleVolume` | `sb_UpdateVoices.c:55` |
| 18 | Playing | sample-done | `repeat_interval != 0 && loop_count != 1 && (flags & 0xe) == 0` | Waiting to repeat | The sample finished and the voice has a repeat interval, so it waits to play again. Used for sounds that recur at intervals. |  |  | `sb_UpdateVoices.c:77` |
| 19 | Playing | sample-done |  | In pool | On the next update the callback, if set, is called once and cleared. | `has_callback = 0` |  | `sb_UpdateVoices.c:94` |
| 20 | Fading in | sample-done | `repeat_interval != 0 && loop_count != 1 && (flags & 0xe) == 0` | Waiting to repeat | A repeating sound that ends during its fade in also waits for its repeat: mask 1 is not part of the 0xe test. The fade in bit stays set and is cleared on the first update after the restart. |  |  | `sb_UpdateVoices.c:77` |
| 21 | Fading in | sample-done |  | In pool | The sample finished while fading in. The end callback is called and the voice returns to the pool. | `has_callback = 0` |  | `sb_UpdateVoices.c:94` |
| 22 | Fading out | sample-done |  | In pool | The sample finished before its fade out was over. The end callback is called and the voice returns to the pool. | `has_callback = 0` |  | `sb_UpdateVoices.c:94` |
| 23 | Ended | tick | `has_callback` | Ended | A voice stopped by the game is not playing, and mask 8 blocks the repeat, so the next update still calls its end callback once and clears it. | `has_callback = 0` |  | `sb_UpdateVoices.c:94` |
| 24 | Waiting to repeat | tick | `interval_over && start_ok` | Playing | The repeat interval has passed. The sample plays again and one repeat is used up. | `loop_count = loop_count != 0 ? loop_count - 1 : 0` | `sb_StartVoice` | `sb_UpdateVoices.c:87` |
| 25 | Waiting to repeat | tick |  | Waiting to repeat | The repeat interval is still running. The voice stays silent. |  |  | `sb_UpdateVoices.c:82` |
| 26 | Playing | reset |  | Halted by reset | The voice is halted in the middle of its sample and its loudness and pan go back to the defaults. | `vol = 127` | `msx_StopSample` | `sb_ResetVoice.c:9` |
| 27 | Fading in | reset |  | Halted by reset | The voice is halted during its fade in and its loudness and pan go back to the defaults. | `vol = 127` | `msx_StopSample` | `sb_ResetVoice.c:9` |
| 28 | Fading out | reset |  | Halted by reset | The voice is halted during its fade out and its loudness and pan go back to the defaults. | `vol = 127` | `msx_StopSample` | `sb_ResetVoice.c:9` |
| 29 | Allocated | reset |  | Allocated | Reset of a voice that is not playing only restores default loudness and pan. | `vol = 127` | `msx_StopSample` | `sb_ResetVoice.c:11` |
| 30 | Halted by reset | resume | `loaded` | Playing | The halted sound continues from where it stopped. |  | `msx_ResumeSample` | `sb_ResumeOrStartVoice.c:19` |
| 31 | Halted by reset | resume | `start_ok` | Playing | The payload was unloaded in the meantime, so the voice is started again from the beginning. | `flags = flags & ~8`<br>`repeat_interval = 0` | `sb_StartVoice` | `sb_ResumeOrStartVoice.c:16` |
| 32 | Playing | set-volume | `new_vol >= 0 && new_vol <= 0x7f && new_vol != vol` | Playing | Out of range or unchanged values are ignored. sb_SetVoicePan follows the same rule for pan. | `vol = new_vol` | `msx_SetSampleVolume` | `sb_SetVoiceVolume.c:20` |
| 33 | Allocated | set-volume | `new_vol >= 0 && new_vol <= 0x7f && new_vol != vol` | Allocated | The loudness of a prepared voice is set before it starts. | `vol = new_vol` | `msx_SetSampleVolume` | `sb_SetVoiceVolume.c:20` |
| 34 | Allocated | set-callback |  | Allocated | A finish callback is registered before the sound starts. | `has_callback = 1` |  | `sb_SetVoiceCallback.c:8` |
| 35 | Playing | set-callback |  | Playing | A finish callback is registered for a sound that already plays. | `has_callback = 1` |  | `sb_SetVoiceCallback.c:8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | sb_AllocVoice() | The game takes a free voice from the pool to play a sound. |
| `start` | sb_StartVoice(voice, fadeIn, loopLimit) | Play the voice's sample, optionally with a fade in and a repeat interval. |
| `stop-fade` | sb_StopVoice(voice, 1) | The game lets the sound fade out and then end. |
| `stop-now` | sb_StopVoice(voice, 0) | The game cuts the sound off at once, without a fade. |
| `tick` | sb_UpdateVoices() | Runs only when sb_WaveDriver is set, sb_VoicesFadingOut is 0 and sb_SampleFadeDuration is not 0. |
| `sample-done` | AIL: status is no longer 4 | The sample finished playing by itself. |
| `reset` | sb_ResetVoice(voice) | Halt the voice and restore default loudness and pan. |
| `resume` | sb_ResumeOrStartVoice(voice) | The game continues a voice that was halted. |
| `set-volume` | sb_SetVoiceVolume(voice, volume) | The game changes the loudness of the voice. |
| `set-callback` | sb_SetVoiceCallback(voice, fn) | Register a function to be told when the sound has finished. |
| `stop-all` | sb_StopAllVoices(0) | Silence every sound effect at once, for example on a scene change. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_ok` | input | bool | 1 |  | sb_StartVoice returns 0 (see voice-start). |
| `fade_in` | input | bool | 0 |  | The caller wants the sound to start quietly and swell up. |
| `interval` | input | int | 0 | 0.. | loopLimit argument of sb_StartVoice: the repeat interval in ms. |
| `fade_over` | input | bool | 0 |  | now - fade_start_tick >= sb_SampleFadeDuration. |
| `interval_over` | input | bool | 0 |  | repeat_start_tick + repeat_interval < now. |
| `loaded` | input | bool | 1 |  | The sound data is in memory and can be played at once. |
| `new_vol` | input | int | 127 | -1..128 | Loudness the game asks for, 0 (silent) to 127 (full). |
| `flags` | output | int | 0 |  | SOUND_VOICE.playback_flags. Mask 1 fade in, mask 2 fade out, mask 4 fixed variation index taken from priority, mask 8 ended by the game, mask 0x10 keep (voice is not reused and its timestamps are refreshed). |
| `repeat_interval` | output | int | 0 |  | Time after which the sound is played again (voice->repeat_interval). |
| `loop_count` | output | int | 1 |  | Loop setting handed to the sample (voice->loop_count). |
| `has_callback` | output | bool | 0 |  | A game function is called when the sound ends (voice->callback). |
| `vol` | output | int | 127 | 0..127 | Loudness of this voice, from 0 (silent) to 127 (full). A reset returns it to 127. |
| `playing_query` | output | int | 0 |  | Result of sb_CheckVoicePlaying: -1 while AIL reports status 4, else 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sb_AllocVoice` | C source | RELOC | GOLDTL `0x004229b0` | [`sb_AllocVoice.c`](../../../../src/Develop/Units/Msx/sb_AllocVoice.c) |
| `sb_StartVoice` | C source | RELOC | GOLDTL `0x00423670` | [`sb_StartVoice.c`](../../../../src/Develop/Units/Msx/sb_StartVoice.c) |
| `sb_StopVoice` | C source | RELOC | GOLDTL `0x004237f0` | [`sb_StopVoice.c`](../../../../src/Develop/Units/Msx/sb_StopVoice.c) |
| `sb_UpdateVoices` | C source | RELOC | GOLDTL `0x00422150` | [`sb_UpdateVoices.c`](../../../../src/Develop/Units/Msx/sb_UpdateVoices.c) |
| `sb_ResetVoice` | C source | RELOC | GOLDTL `0x004224f0` | [`sb_ResetVoice.c`](../../../../src/Develop/Units/Msx/sb_ResetVoice.c) |
| `sb_ResumeOrStartVoice` | C source | RELOC | GOLDTL `0x00423550` | [`sb_ResumeOrStartVoice.c`](../../../../src/Develop/Units/Msx/sb_ResumeOrStartVoice.c) |
| `sb_CheckVoicePlaying` | C source | RELOC | GOLDTL `0x00423460` | [`sb_CheckVoicePlaying.c`](../../../../src/Develop/Units/Msx/sb_CheckVoicePlaying.c) |
| `sb_SetVoiceVolume` | C source | RELOC | GOLDTL `0x00423890` | [`sb_SetVoiceVolume.c`](../../../../src/Develop/Units/Msx/sb_SetVoiceVolume.c) |
| `sb_SetVoicePan` | C source | RELOC | GOLDTL `0x00423850` | [`sb_SetVoicePan.c`](../../../../src/Develop/Units/Msx/sb_SetVoicePan.c) |
| `sb_SetVoiceLoopCount` | C source | RELOC | GOLDTL `0x004238f0` | [`sb_SetVoiceLoopCount.c`](../../../../src/Develop/Units/Msx/sb_SetVoiceLoopCount.c) |
| `sb_SetVoiceCallback` | C source | RELOC | GOLDTL `0x00423590` | [`sb_SetVoiceCallback.c`](../../../../src/Develop/Units/Msx/sb_SetVoiceCallback.c) |
| `sb_StopAllVoices` | C source | RELOC | GOLDTL `0x00423010` | [`sb_StopAllVoices.c`](../../../../src/Develop/Units/Msx/sb_StopAllVoices.c) |

## Sub-machines

- [sb_StartVoice start sequence](voice-start.md): sb_StartVoice makes sure the sample payload is loaded, picks the variation, selects the decoder by the entry type, hands the data to the sample handle, applies volume, pan and loop settings and starts the sample. Any failed step returns -1.
- [Stop all voices with fade](voice-stop-all-fade.md): sb_StopAllVoices(duration) with a nonzero duration switches sb_UpdateVoices into a global mode. In that mode the normal per voice handling is skipped. Every playing voice is stopped once the duration has passed, and the mode ends on the first update that finds no playing voice.
- [Voice timed repeat](voice-repeat-timer.md): A voice started with a nonzero loopLimit plays its sample once and is started again repeat_interval ms after the update first saw it finished. repeat_start_tick is 0 until that first update.

## Notes

- Every function returns early when sb_WaveDriver is 0. sb_AllocVoice then returns the shared sb_DummyVoice and sb_CheckVoicePlaying returns 1.
- sb_UpdateVoices returns before the per voice loop when sb_SampleFadeDuration is 0, so repeats and end callbacks also stop in that case.
- No writer of flag mask 0x10 was found under src/Develop. sb_PreparePrioritizedVoice and sb_PlayPrioritizedVoice set mask 4.
- playing_query is declared for sb_CheckVoicePlaying, which only reads the AIL status. The simulator does not update it.
- sb_SetVoiceLoopCount stores loop_count and forwards it to msx_SetSampleLoopCount without a range check.
- sb_AllocVoice takes any voice whose AIL status is not 4 and whose mask 0x10 is clear, so a halted voice (after sb_ResetVoice) or an allocated voice that was never started can also be handed out again (sb_AllocVoice.c:25).
- A halted voice is not status 4 either, so sb_UpdateVoices treats it like a finished one: its repeat runs when the repeat test passes, otherwise its callback is called (sb_UpdateVoices.c:77-96). The halted state does not model that.
- sb_StopAllVoices with a nonzero duration is modelled in voice-stop-all-fade.
