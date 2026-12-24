# Queued voice playback

Generated from [`data/engine3d/d3snd-voice-queue.json`](../../data/engine3d/d3snd-voice-queue.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md)

A linked list of voices that are played one after another (d3snd_TrackedVoiceListHead). The head entry waits for its delay, is started, and is removed when it has finished. A sample whose name contains Fanfare fades the music out over 2000 ms when it starts. The music returns when the queue reaches a MausclickLinks entry, which is dropped without being played.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-voice-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 12 | `d3snd_TrackedVoiceListHead->started` |

Reviewed: a second reader compared every transition with the code.

![Queued voice playback](../../svg/engine3d/d3snd-voice-queue.svg)

```mermaid
stateDiagram-v2
    state "Queue empty" as s0
    state "Head waiting" as s1
    state "Head playing" as s2
    state "Head finished" as s3
    [*] --> s0
    s0 --> s1: enqueue
    s1 --> s1: enqueue
    s2 --> s2: enqueue
    s1 --> s2: update [!paused && delay_over && has_sample && is_fanfa…]
    s1 --> s2: update [!paused && delay_over && has_sample]
    s1 --> s2: update [!paused && delay_over]
    s2 --> s3: update [!paused && !voice_playing]
    s3 --> s0: [queued == 0]
    s3 --> s1: [fanfare && next_is_click && queued == 1]
    s3 --> s1: [fanfare && next_is_click]
    s3 --> s1
    s1 --> s0: [queued == 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Queue empty |  | initial | Nothing is waiting to be played. |  |
| Head waiting | `started == 0` | normal | The first entry waits for its delay to pass. |  |
| Head playing | `started == 1` | normal | The first entry has been started and is heard. |  |
| Head finished |  | choice | The head sound ended. It is removed and the next entry, if any, becomes the head. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Queue empty | enqueue |  | Head waiting | A sound is queued and becomes the head. The queue writer is not covered by this machine. | `queued = 1` |  | `d3snd_UpdateVoiceQueue:12` |
| 1 | Head waiting | enqueue |  | Head waiting | Another sound is queued behind the waiting head. | `queued++` |  | `d3snd_UpdateVoiceQueue:12` |
| 2 | Head playing | enqueue |  | Head playing | Another sound is queued behind the playing head. | `queued++` |  | `d3snd_UpdateVoiceQueue:12` |
| 3 | Head waiting | update | `!paused && delay_over && has_sample && is_fanfare && !fanfare` | Head playing | A fanfare starts: the music is faded to silence over 2000 ms so the fanfare stands alone. | `fanfare = 1` | `msx_FadeMasterVolumeIfTrackActive` `sb_StartVoice` | `d3snd_UpdateVoiceQueue:20` |
| 4 | Head waiting | update | `!paused && delay_over && has_sample` | Head playing | The delay is over and the head sound starts. |  | `sb_StartVoice` | `d3snd_UpdateVoiceQueue:24` |
| 5 | Head waiting | update | `!paused && delay_over` | Head playing | The head has no usable sample. It is marked as started so that it is removed on a later update. |  |  | `d3snd_UpdateVoiceQueue:29` |
| 6 | Head playing | update | `!paused && !voice_playing` | Head finished | The head sound has finished. Its voice is released and the entry freed. | `queued--` | `d3snd_SetVoiceFlag0x10` `m_FreeTracked` | `d3snd_UpdateVoiceQueue:40` |
| 7 | Head finished | automatic | `queued == 0` | Queue empty | The last waiting sound has been played and nothing follows. |  |  | `d3snd_UpdateVoiceQueue:45` |
| 8 | Head finished | automatic | `fanfare && next_is_click && queued == 1` | Head waiting | The entry after a fanfare is a mouse click marker. It is dropped unplayed and the music fades back in over 2000 ms. Here it was the last entry, the state falls through to empty. | `queued--`<br>`fanfare = 0` | `d3snd_SetVoiceFlag0x10` `m_FreeTracked` `msx_FadeMasterVolumeIfTrackActive` | `d3snd_UpdateVoiceQueue:47` |
| 9 | Head finished | automatic | `fanfare && next_is_click` | Head waiting | The entry after a fanfare is a mouse click marker. It is dropped unplayed and the music fades back in over 2000 ms. | `queued--`<br>`fanfare = 0` | `d3snd_SetVoiceFlag0x10` `m_FreeTracked` `msx_FadeMasterVolumeIfTrackActive` | `d3snd_UpdateVoiceQueue:47` |
| 10 | Head finished | automatic |  | Head waiting | The next entry becomes the head and starts waiting for its own delay. |  |  | `d3snd_UpdateVoiceQueue:43` |
| 11 | Head waiting | automatic | `queued == 0` | Queue empty | Nothing is left in the list. |  |  | `d3snd_UpdateVoiceQueue:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enqueue` | entry appended | Code not covered by this machine appends a voice with a delay to the list. |
| `update` | d3snd_UpdateVoiceQueue() | Called regularly by the game loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `paused` | input | bool | 0 |  | d3snd_VoiceQueuePaused. |
| `delay_over` | input | bool | 1 |  | The head's delay is smaller than the time since the last queue step (gm_GameTicks * 13 minus d3snd_VoiceQueueLastTick). |
| `has_sample` | input | bool | 1 |  | The head has a voice with sample data. |
| `is_fanfare` | input | bool | 0 |  | The head's sample name contains Fanfare. |
| `voice_playing` | input | bool | 1 |  | sb_CheckVoicePlaying for the head voice. |
| `next_is_click` | input | bool | 0 |  | The following entry's sample name contains MausclickLinks. |
| `queued` | internal | int | 0 | 0.. | Entries in the list. |
| `fanfare` | internal | bool | 0 |  | d3snd_FanfareActive: the music is faded out for a fanfare. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_UpdateVoiceQueue` | C source | RELOC | GOLDTL `0x004c0b40` | [`d3snd_UpdateVoiceQueue.c`](../../../../src/Develop/DieGildeAddOn/game/d3snd_UpdateVoiceQueue.c) |

## Notes

- While d3snd_VoiceQueuePaused is set the function returns at once (d3snd_UpdateVoiceQueue:8). It is written by d3snd_SetVoiceQueuePaused, not covered by this machine.
- d3snd_FanfareActive is also cleared by d3snd_StopTrackedVoices (found by grep, not modeled).
- The queue clock is gm_GameTicks * 13 (d3snd_UpdateVoiceQueue:11).
- The callers confirm the MausclickLinks entry as an end marker: he_RunMeisterpruefungPassed (0x00565350, RELOC, he_RunMeisterpruefungPassed:119), he_RunTitleGrantEvent:98,129, d2_ShowTitleAward (0x0055b020, RELOC, d2_ShowTitleAward:142) and d2_HandleTalentLevelDialog (0x00555a80, RELOC, d2_HandleTalentLevelDialog:78) queue MausclickLinks_s_01 with d3snd_QueueSound(-7, ...) as the last entry after a fanfare and the spoken announcement. The queue drops it unplayed, so the sample itself is never heard; nothing in the code says why this sample name was chosen.
- Gold 0x004c02e0 and GOLDDETL 0x004ae660 share the body.
