# Music track fade ramp

Generated from [`data/audio/music-track-fade.json`](../../data/audio/music-track-fade.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Music track channel (msx_Tracks slot)](music-track-channel.md)

Volume ramp of one music track. fade_mode 1 raises current_volume from 0 to target_volume, fade_mode 2 lowers it to 0 and closes the stream. Each update derives the volume from the stream position, not from wall time.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-track-fade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 8 | 19 | `Chan_14cc460.fade_mode` |

Reviewed: a second reader compared every transition with the code.

![Music track fade ramp](../../svg/audio/music-track-fade.svg)

```mermaid
stateDiagram-v2
    state "0 No fade" as s0
    state "1 Fade in" as s1
    state "Fade in∶ pick duration" as s2
    state "Fade in∶ new volume" as s3
    state "2 Fade out" as s4
    state "Fade out∶ pick duration" as s5
    state "Fade out∶ new volume" as s6
    state "Stream closed" as s7
    state "any state" as any_state
    [*] --> s0
    any_state --> s7: stream-ended
    s0 --> s1: begin-in
    s0 --> s4: begin-out
    s1 --> s4: begin-out
    s4 --> s1: begin-in
    s4 --> s4: begin-out
    s7 --> s1: resume-start
    s7 --> s0: fresh-start
    s0 --> s0: set-volume
    s1 --> s2: tick
    s2 --> s3: [dur != 0 && dur ＞ elapsed]
    s2 --> s0
    s3 --> s0: [abs(target - cur) ＜ 2]
    s3 --> s1
    s4 --> s5: tick
    s5 --> s6: [dur != 0 && dur ＞ elapsed]
    s5 --> s7
    s6 --> s4: [cur ＞ 2]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 No fade | `0` | initial | The piece plays at its target loudness. Volume changes from the options take effect at once. |  |
| 1 Fade in | `1` | normal | The piece is getting louder with every update until it reaches the target loudness. |  |
| Fade in: pick duration |  | choice | The update works out how long this fade in lasts: the full fade time, or less when the piece was already partly audible. |  |
| Fade in: new volume |  | choice | The update has computed the new loudness for the time played since the fade began and checks whether the target is reached. |  |
| 2 Fade out | `2` | normal | The piece is getting quieter with every update until it is silent. |  |
| Fade out: pick duration |  | choice | The update works out how long this fade out lasts. A piece that was quieter than its target fades out faster. |  |
| Fade out: new volume |  | choice | The update has computed the new loudness and checks whether the piece is quiet enough to be stopped. |  |
| Stream closed |  | normal | The piece has become silent and its stream is closed. fade_mode 0, current_volume 0, handle closed, active 0. The queued next track is started. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | stream-ended |  | Stream closed | The piece stopped playing on its own. Any fade is dropped (fade_mode 0, volume left as it was), the stream is closed, and a queued next piece with an open handle is unpaused. |  | `msx_GetStreamStatus` `msx_CloseStream` `msx_PauseStream` | `0x004202b6` |
| 1 | 0 No fade | begin-in |  | 1 Fade in | What msx_StartTrackFade(track, 1) does on a piece without a fade. The game never takes this edge: its only caller with mode 1 is msx_StartTrackInternal for a track in fade_mode 2 (msx_StartTrackInternal:78). | `start_vol = cur` |  | `msx_StartTrackFade:15` |
| 2 | 0 No fade | begin-out |  | 2 Fade out | A soft stop begins. The loudness at this moment is remembered so the fade length matches it. | `start_vol = cur` |  | `msx_StartTrackFade:15` |
| 3 | 1 Fade in | begin-out |  | 2 Fade out | A soft stop arrives in the middle of a fade in. The fade turns around from the loudness reached so far. | `start_vol = cur` |  | `msx_StartTrackFade:15` |
| 4 | 2 Fade out | begin-in |  | 1 Fade in | The piece is wanted again while it fades out. The fade turns around and the piece becomes louder again. | `start_vol = cur` |  | `msx_StartTrackFade:15` |
| 5 | 2 Fade out | begin-out |  | 2 Fade out | A second soft stop restarts the fade out from the current loudness. | `start_vol = cur` |  | `msx_StartTrackFade:15` |
| 6 | Stream closed | resume-start |  | 1 Fade in | A piece that was interrupted earlier is started again in the middle. It begins silent and fades in so the jump is not heard. | `cur = 0`<br>`start_vol = 0` |  | `msx_StartTrackInternal:54` |
| 7 | Stream closed | fresh-start |  | 0 No fade | A piece is started from its beginning. No fade is needed, it plays at target loudness at once. | `cur = target` |  | `msx_StartTrackInternal:39` |
| 8 | 0 No fade | set-volume |  | 0 No fade | Applied at once only while fade_mode is 0 and the track is active. | `cur = target` | `msx_SetStreamVolume` | `msx_SetTrackVolume:7` |
| 9 | 1 Fade in | tick |  | Fade in: pick duration | The 50 ms music update looks at a piece that is fading in. | `dur = start_vol != 0 ? start_vol * D / target : D` |  | `0x00420314` |
| 10 | Fade in: pick duration | automatic | `dur != 0 && dur > elapsed` | Fade in: new volume | The fade in is still running: the loudness grows in proportion to the time played since the fade began. | `cur = elapsed * target / dur` |  | `0x00420340` |
| 11 | Fade in: pick duration | automatic |  | 0 No fade | The fade time is over (or is zero). The piece jumps to its target loudness and the fade ends. | `cur = target` | `msx_SetStreamVolume` | `0x00420357` |
| 12 | Fade in: new volume | automatic | `abs(target - cur) < 2` | 0 No fade | The loudness is within 2 steps of the target, so the fade in is finished. | `cur = target` | `msx_SetStreamVolume` | `0x00420350` |
| 13 | Fade in: new volume | automatic |  | 1 Fade in | The new loudness is sent to the stream and the fade in continues on the next update. |  | `msx_SetStreamVolume` | `0x00420367` |
| 14 | 2 Fade out | tick |  | Fade out: pick duration | The 50 ms music update looks at a piece that is fading out. | `dur = start_vol * D / target` |  | `0x00420396` |
| 15 | Fade out: pick duration | automatic | `dur != 0 && dur > elapsed` | Fade out: new volume | The fade out is still running: the loudness shrinks in proportion to the time played since the fade began. | `cur = (dur - elapsed) * target / dur` |  | `0x004203b5` |
| 16 | Fade out: pick duration | automatic |  | Stream closed | The fade time is over, or the piece was already silent. The stream is closed and the next queued piece starts. | `cur = 0` | `msx_SetStreamVolume` `msx_CloseStream` `msx_PauseStream` | `0x00420428` |
| 17 | Fade out: new volume | automatic | `cur > 2` | 2 Fade out | The piece is still audible. The new loudness is sent to the stream and the fade out continues. |  | `msx_SetStreamVolume` | `0x004203c4` |
| 18 | Fade out: new volume | automatic |  | Stream closed | The piece is almost silent (2 steps or less). It is muted, closed, and the next queued piece starts. | `cur = 0` | `msx_SetStreamVolume` `msx_CloseStream` `msx_PauseStream` | `0x004203db` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin-in` | msx_StartTrackFade(track, 1) | The game turns a fading piece around so it becomes louder again. |
| `begin-out` | msx_StartTrackFade(track, 2) | The game asks for a soft stop of the piece. |
| `resume-start` | msx_StartTrackInternal resume branch | A track restarted in the middle begins silent and fades in. |
| `fresh-start` | msx_StartTrackInternal fresh branch | A track started at position 0 plays at target volume at once. |
| `set-volume` | msx_SetTrackVolume | The game asks for a new loudness; the track moves toward it. |
| `stream-ended` | msx_UpdateTracks: stream status not 4 or 0x10 | The update finds that the piece's stream stopped playing (AIL status other than 4 or 0x10), for example because it reached its end. |
| `tick` | msx_UpdateTracks | One update of an active non-ambient track. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `D` | input | int | 2000 | 0.. | msx_TrackFadeDuration in ms, set by msx_SetFadeDuration. |
| `target` | input | int | 127 | 1..127 | track->target_volume. Set to 0x7f when the track length is first read. |
| `elapsed` | input | int | 0 | 0.. | position_ms - fade_start_ms, clamped to 0 or more. |
| `start_vol` | internal | int | 0 |  | track->fade_start_volume: the volume when the fade began. |
| `dur` | internal | int | 0 |  | Length of the fade used by this update, in milliseconds. |
| `cur` | output | int | 127 |  | track->current_volume, sent to msx_SetStreamVolume. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_UpdateTracks` | native disassembly | RELOC | GOLDTL `0x00420210` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_StartTrackFade` | C source | RELOC | GOLDTL `0x00420700` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_StartTrackInternal` | C source | RELOC | GOLDTL `0x0041fe10` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_SetTrackVolume` | C source | RELOC | GOLDTL `0x0041fc10` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_SetFadeDuration` | C source | RELOC | GOLDTL `0x00420200` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |

## Notes

- Read from GOLDTL 0x00420210 (msx_UpdateTracks). The native code uses unsigned division.
- A fade in that starts from a nonzero volume shortens the duration to start_vol * D / target, but the ramp still computes elapsed * target / dur, so the volume restarts from 0.
- A fade out from volume 0 has dur 0 and closes the stream on the first update.
- When a fade out ends (0x004203fa, 0x0042044b) the queued next track is unpaused without checking its handle; the stream-end path (0x004202d3) and the no-handle path (0x0042024c) check it.
- msx_StartTrackFade ignores a null track, an inactive track and mode 0.
