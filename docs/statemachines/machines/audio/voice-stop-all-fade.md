# Stop all voices with fade

Generated from [`data/audio/voice-stop-all-fade.json`](../../data/audio/voice-stop-all-fade.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Sample voice playback](voice-playback.md)

sb_StopAllVoices(duration) with a nonzero duration switches sb_UpdateVoices into a global mode. In that mode the normal per voice handling is skipped. Every playing voice is stopped once the duration has passed, and the mode ends on the first update that finds no playing voice.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/voice-stop-all-fade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 6 | `sb_VoicesFadingOut` |

Reviewed: a second reader compared every transition with the code.

![Stop all voices with fade](../../svg/audio/voice-stop-all-fade.svg)

```mermaid
stateDiagram-v2
    state "0 Normal" as s0
    state "1 All voices fading out" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: stop-all [duration == 0]
    s1 --> s1: stop-all [duration == 0]
    any_state --> s1: stop-all
    s1 --> s0: tick [playing == 0]
    s1 --> s1: tick [elapsed ＜ fade_dur]
    s1 --> s1: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Normal | `0` | initial | Sound effects are handled one by one: own fades, repeats and end callbacks. |  |
| 1 All voices fading out | `1` | normal | A global stop is in progress. Every playing sound is ended after the given time and nothing else is processed for voices. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Normal | stop-all | `duration == 0` | 0 Normal | Every playing voice is ended at once. | `stopped = playing` | `sb_StopVoice` | `sb_StopAllVoices.c:24` |
| 1 | 1 All voices fading out | stop-all | `duration == 0` | 1 All voices fading out | The fading flag is not cleared here. | `stopped = playing` | `sb_StopVoice` | `sb_StopAllVoices.c:24` |
| 2 | any state | stop-all |  | 1 All voices fading out | The game wants silence, so all sounds begin to fade together. fade_start_tick of every playing voice is set to now. | `fade_dur = duration`<br>`stopped = 0` |  | `sb_StopAllVoices.c:31` |
| 3 | 1 All voices fading out | tick | `playing == 0` | 0 Normal | No sound is playing any more. Normal per voice handling resumes. | `stopped = 0` |  | `sb_UpdateVoices.c:126` |
| 4 | 1 All voices fading out | tick | `elapsed < fade_dur` | 1 All voices fading out | The stop time is not over. Each playing sound keeps playing with its loudness recomputed from the elapsed time. | `stopped = 0` | `msx_SetSampleVolume` | `sb_UpdateVoices.c:113` |
| 5 | 1 All voices fading out | tick |  | 1 All voices fading out | The flag stays 1 for this update because a voice was still playing when the loop saw it. | `stopped = playing` | `sb_StopVoice` | `sb_UpdateVoices.c:120` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `stop-all` | sb_StopAllVoices(duration) | The game silences all sound effects, at once or after a delay. |
| `tick` | sb_UpdateVoices() | The regular sound update. During the global stop it recomputes the loudness of each playing voice (which rises, see notes) and ends those whose time is over. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duration` | input | int | 500 | 0.. | Length of the fade for all sounds, in milliseconds, as asked for by the caller. |
| `elapsed` | input | int | 0 | 0.. | Time since the voice began to fade, in milliseconds. |
| `playing` | input | int | 1 | 0..64 | Number of voices with a sample and AIL status 4. |
| `fade_dur` | internal | int | 0 |  | Length of the running fade for all sounds, in milliseconds (sb_StopAllFadeDuration). |
| `stopped` | output | int | 0 |  | Voices stopped by sb_StopVoice(voice, 0) in the last step. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sb_StopAllVoices` | C source | RELOC | GOLDTL `0x00423010` | [`sb_StopAllVoices.c`](../../../../src/Develop/Units/Msx/sb_StopAllVoices.c) |
| `sb_UpdateVoices` | C source | RELOC | GOLDTL `0x00422150` | [`sb_UpdateVoices.c`](../../../../src/Develop/Units/Msx/sb_UpdateVoices.c) |

## Notes

- During the fade the code sets the volume to elapsed / sb_StopAllFadeDuration * vol, which rises from 0 to vol. The body is RELOC matched, so this is what the game does.
- Only voices playing when sb_StopAllVoices is called get fade_start_tick = now. A sound started during the global stop keeps its own older fade_start_tick, so it is usually past the duration and is ended on the next update (sb_UpdateVoices.c:111-120).
- sb_UpdateVoices checks sb_VoicesFadingOut before sb_SampleFadeDuration, so this mode also runs when the normal fade duration is 0.
