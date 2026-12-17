# Music master volume fade

Generated from [`data/audio/music-master-fade.json`](../../data/audio/music-master-fade.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md)

Scales the music master volume by msx_MasterFadeScale (0.0 to 1.0). FadeMasterVolume arms a linear ramp toward a target scale and msx_UpdateTracks advances it until the duration has passed. msx_MasterFadeTarget is -1.0 while no ramp runs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-master-fade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 2 | 7 | `msx_MasterFadeTarget` |

Reviewed: a second reader compared every transition with the code.

![Music master volume fade](../../svg/audio/music-master-fade.svg)

```mermaid
stateDiagram-v2
    state "Steady" as s0
    state "Fading" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: fade [!driver]
    s1 --> s1: fade [!driver]
    s0 --> s0: fade [duration == 0]
    s1 --> s1: fade [duration == 0]
    any_state --> s1: fade
    s1 --> s1: tick [elapsed ＜ dur]
    s1 --> s0: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Steady | `-1.0` | initial | The overall music loudness stays as it is; no fade is running (msx_MasterFadeTarget is negative). |  |
| Fading | `>= 0.0` | normal | All music is getting louder or quieter step by step. msx_MasterFadeTarget holds the target scale. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Steady | fade | `!driver` | Steady | Ignored without a track driver. A target outside 0.0 to 1.0 is ignored the same way. |  |  | `FadeMasterVolume.c:13` |
| 1 | Fading | fade | `!driver` | Fading | A fade request without an open music driver is ignored while an earlier fade keeps running. |  |  | `FadeMasterVolume.c:13` |
| 2 | Steady | fade | `duration == 0` | Steady | A request with duration 0 changes the overall music loudness at once, with no ramp. | `scale = req` | `SetMasterVolume` | `FadeMasterVolume.c:17` |
| 3 | Fading | fade | `duration == 0` | Fading | The scale jumps, but the armed ramp is not cancelled and overwrites it on the next update. | `scale = req` | `SetMasterVolume` | `FadeMasterVolume.c:17` |
| 4 | any state | fade |  | Fading | A ramp toward the requested loudness is armed. It starts from the current loudness so the change is smooth. | `target = req`<br>`start = scale`<br>`dur = duration` |  | `FadeMasterVolume.c:23` |
| 5 | Fading | tick | `elapsed < dur` | Fading | The ramp is running: the overall music loudness moves a little closer to the requested value. | `scale = start + (target - start) * elapsed / dur` | `SetMasterVolume` | `0x004204c6` |
| 6 | Fading | tick |  | Steady | The ramp time is over. The loudness is set exactly to the requested value and the fade ends. | `scale = target`<br>`target = -1` | `SetMasterVolume` | `0x004204fc` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `fade` | FadeMasterVolume(target, duration) | The game asks to duck or restore the overall music loudness, for example around a cutscene. |
| `tick` | msx_UpdateTracks | The 50 ms music update advances a running master fade. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `driver` | input | bool | 1 |  | The music output device is open, so a volume change can be heard. |
| `req` | input | int | 40 | 0..100 | Requested target scale in percent (the code uses a float 0.0 to 1.0). |
| `duration` | input | int | 2000 | 0.. | Requested length of the fade for all music, in milliseconds. |
| `elapsed` | input | int | 0 | 0.. | gm_GameTicks * 13 - msx_MasterFadeStartTime. |
| `target` | internal | int | -1 |  | msx_MasterFadeTarget in percent. -1 means no ramp. |
| `start` | internal | int | 100 |  | Overall music loudness at the start of the fade, in percent. |
| `dur` | internal | int | 0 |  | Length of the running fade in milliseconds (msx_MasterFadeDuration). |
| `scale` | output | int | 100 |  | Current overall loudness factor for all music, in percent (msx_MasterFadeScale). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `FadeMasterVolume` | C source | RELOC | GOLDTL `0x00420530` | [`FadeMasterVolume.c`](../../../../src/Develop/Units/Msx/FadeMasterVolume.c) |
| `msx_UpdateTracks` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00420210` | [`msx_UpdateTracks.c`](../../../../src/Develop/Units/Msx/msx_UpdateTracks.c) |
| `SetMasterVolume` | C source | RELOC | GOLDTL `0x0041fc80` | [`SetMasterVolume.c`](../../../../src/Develop/Units/Msx/SetMasterVolume.c) |
| `msx_FadeMasterVolumeIfTrackActive` | C source | RELOC | GOLDTL `0x004c2d90` | [`msx_FadeMasterVolumeIfTrackActive.c`](../../../../src/Develop/Units/Msx/msx_FadeMasterVolumeIfTrackActive.c) |

## Notes

- The tick transitions come from GOLDTL 0x00420491 to 0x00420519 because msx_UpdateTracks is SIZE_MISMATCH. The tick does nothing when msx_TrackDriver is 0.
- SetMasterVolume clamps msx_MasterFadeScale to 0.0 and 1.0 and sends vol * scale to the track driver. The ambient driver is not scaled.
- msx_FadeMasterVolumeIfTrackActive forwards to FadeMasterVolume only when tp_msx_CurrentTrack is not null.
- Time is gm_GameTicks * 13, the same millisecond clock the voice code uses.
