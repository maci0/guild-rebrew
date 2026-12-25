# Voice timed repeat

Generated from [`data/audio/voice-repeat-timer.json`](../../data/audio/voice-repeat-timer.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Sample voice playback](voice-playback.md)

A voice started with a nonzero loopLimit plays its sample once and is started again repeat_interval ms after the update first saw it finished. repeat_start_tick is 0 until that first update.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/voice-repeat-timer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 | `SOUND_VOICE.repeat_start_tick` |

Reviewed: a second reader compared every transition with the code.

![Voice timed repeat](../../svg/audio/voice-repeat-timer.svg)

```mermaid
stateDiagram-v2
    state "Sample playing" as s0
    state "Interval running" as s1
    state "Repeat off" as s2
    [*] --> s0
    s0 --> s2: sample-done-tick [blocked]
    s0 --> s1: sample-done-tick
    s1 --> s2: sample-done-tick [blocked]
    s1 --> s0: sample-done-tick [start_tick + interval ＜ now]
    s1 --> s1: sample-done-tick
    s2 --> s0: started
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Sample playing |  | initial | The repeated sound is being heard; the waiting time has not begun. repeat_start_tick was set to 0 by sb_StartVoice. |  |
| Interval running |  | normal | The sound has ended and the waiting time until the next repeat runs. repeat_start_tick holds the time of the first update after the sample ended. |  |
| Repeat off |  | normal | The callback branch of sb_UpdateVoices runs instead. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Sample playing | sample-done-tick | `blocked` | Repeat off | The sound finished and must not repeat (single play, stopped or fixed variation). The end callback runs instead. |  |  | `sb_UpdateVoices.c:94` |
| 1 | Sample playing | sample-done-tick |  | Interval running | The sound finished and is set to repeat. The waiting time starts now. | `start_tick = now` |  | `sb_UpdateVoices.c:91` |
| 2 | Interval running | sample-done-tick | `blocked` | Repeat off | The voice was stopped while it waited for its repeat. The repeat is cancelled. |  |  | `sb_UpdateVoices.c:94` |
| 3 | Interval running | sample-done-tick | `start_tick + interval < now` | Sample playing | The waiting time is over and the sound is played again. sb_StartVoice(voice, 0, repeat_interval) clears repeat_start_tick and sets the sample loop count to 1. | `loop_count = loop_count != 0 ? loop_count - 1 : 0`<br>`start_tick = 0`<br>`restarts++` | `sb_StartVoice` | `sb_UpdateVoices.c:87` |
| 4 | Interval running | sample-done-tick |  | Interval running | The waiting time between two plays is not over yet. |  |  | `sb_UpdateVoices.c:82` |
| 5 | Repeat off | started |  | Sample playing | A new start of the voice arms the repeat logic again. | `start_tick = 0` |  | `sb_StartVoice.c:100` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `sample-done-tick` | sb_UpdateVoices: status is not 4 | A sound update finds that the sample is no longer playing. |
| `started` | sb_StartVoice finished | The voice was started again by the game. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `interval` | input | int | 1000 | 1.. | Time between two plays of the sound, in milliseconds (voice->repeat_interval). |
| `now` | input | int | 0 | 0.. | Current game clock: gm_GameTicks times 13, in milliseconds. |
| `blocked` | input | bool | 0 |  | loop_count == 1 or one of the flag masks 2, 4, 8 is set. |
| `start_tick` | internal | int | 0 |  | Clock value at which the waiting time began (voice->repeat_start_tick). |
| `loop_count` | output | int | 0 |  | voice->loop_count. 0 repeats without limit. |
| `restarts` | output | int | 0 |  | How often the sound has been played again by the timer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sb_UpdateVoices` | C source | RELOC | GOLDTL `0x00422150` | [`sb_UpdateVoices.c`](../../../../src/Develop/Units/Msx/sb_UpdateVoices.c) |
| `sb_StartVoice` | C source | RELOC | GOLDTL `0x00423670` | [`sb_StartVoice.c`](../../../../src/Develop/Units/Msx/sb_StartVoice.c) |

## Notes

- loop_count counts down to 1, at which point the repeat stops. A loop_count of 0 is never decremented and repeats forever.
- If the restart fails (sb_StartVoice returns -1 before line 92), repeat_start_tick keeps its old value, so every later update retries and decrements loop_count again until it reaches 1 (sb_UpdateVoices.c:82-87).
- A voice with flag mask 4 gets repeat_interval 0 from sb_StartVoice, so it never repeats this way.
- The comparison is unsigned in the code.
