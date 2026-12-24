# Music track channel (msx_Tracks slot)

Generated from [`data/audio/music-track-channel.json`](../../data/audio/music-track-channel.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md)

One of the 10 music track slots in msx_Tracks. A slot is started by name, may wait behind the track that is still playing, fades in or out, and is closed when its stream ends or its fade out finishes. The music thread advances it every 50 ms through msx_UpdateTracks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-track-channel)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 5 | 21 | `Chan_14cc460.active, .queued, .fade_mode, .handle` |

Reviewed: a second reader compared every transition with the code.

![Music track channel (msx_Tracks slot)](../../svg/audio/music-track-channel.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Queued behind the active track" as s1
    state "Playing" as s2
    state "Fading in" as s3
    state "Fading out" as s4
    [*] --> s0
    s0 --> s0: start [!open_ok]
    s0 --> s1: start [other_active && !ambient]
    s0 --> s3: start [resume && !ambient]
    s0 --> s2: start
    s1 --> s1: start [other_active]
    s1 --> s3: start [fade_mode == 1]
    s1 --> s2: start
    s1 --> s3: predecessor-closed [fade_mode == 1]
    s1 --> s2: predecessor-closed
    s4 --> s3: start
    s2 --> s4: stop-fade
    s3 --> s4: stop-fade
    s4 --> s4: stop-fade
    s2 --> s0: stop-now
    s3 --> s0: stop-now
    s4 --> s0: stop-now
    s2 --> s0: stream-ended [!ambient]
    s3 --> s0: stream-ended [!ambient]
    s4 --> s0: stream-ended [!ambient]
    s3 --> s2: fade-complete
    s4 --> s0: fade-complete
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The channel is silent. It remembers the last play position, so a later start can resume the piece there. |  |
| Queued behind the active track |  | normal | The new piece is open and paused. It waits until the piece that is still playing has faded out, then takes over. |  |
| Playing |  | normal | The piece is heard at its normal loudness, without a fade. |  |
| Fading in | `1` | normal | The music is audible and getting louder. Used when a piece is resumed in the middle or when a fade out is turned around. | [Music track fade ramp](music-track-fade.md) |
| Fading out | `2` | normal | The music is getting quieter and will stop when it reaches silence. Used when another piece takes over or the game stops the music softly. | [Music track fade ramp](music-track-fade.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start | `!open_ok` | Idle | The music file could not be opened, so the channel stays silent. msx_StartTrack then returns 0 instead of the track. | returns `-1` | `msx_OpenStream` | `msx_StartTrackInternal:29` |
| 1 | Idle | start | `other_active && !ambient` | Queued behind the active track | Another piece is playing: it begins to fade out and the new piece waits for its turn. The active track gets fade_mode 2 and next = this track. | `queued = 1`<br>`handle = 1`<br>`fade_mode = resume` | `msx_OpenStream` `msx_StartTrackFade` | `msx_StartTrackInternal:68` |
| 2 | Idle | start | `resume && !ambient` | Fading in | Stream is positioned at position_ms with volume 0. | `active = 1`<br>`queued = 0`<br>`handle = 1`<br>`fade_mode = 1` | `msx_OpenStream` `msx_PauseStream` | `msx_StartTrackInternal:54` |
| 3 | Idle | start |  | Playing | Fresh start at position 0 with target_volume, or an ambient track resumed at its old position with volume 0 until msx_SetTrackVolume runs. | `active = 1`<br>`queued = 0`<br>`handle = 1`<br>`fade_mode = 0` | `msx_OpenStream` `msx_StartStream` `msx_PauseStream` | `msx_StartTrackInternal:75` |
| 4 | Queued behind the active track | start | `other_active` | Queued behind the active track | The piece is asked for again while it still waits behind the playing one. It keeps waiting and the playing piece keeps fading out. |  | `msx_StartTrackFade` | `msx_StartTrackInternal:68` |
| 5 | Queued behind the active track | start | `fade_mode == 1` | Fading in | The piece waited in the queue but nothing else plays any more, so it starts right away and fades in from its remembered position. | `active = 1`<br>`queued = 0` |  | `msx_StartTrackInternal:75` |
| 6 | Queued behind the active track | start |  | Playing | The piece waited in the queue but nothing else plays any more, so it starts right away at full volume. | `active = 1`<br>`queued = 0` |  | `msx_StartTrackInternal:75` |
| 7 | Queued behind the active track | predecessor-closed | `fade_mode == 1` | Fading in | The previous piece has faded out and was closed. This piece takes over and fades in from the position where it was interrupted earlier. | `active = 1`<br>`queued = 0` | `msx_PauseStream` | `0x004202df` |
| 8 | Queued behind the active track | predecessor-closed |  | Playing | The previous piece has faded out and was closed. This piece takes over from its beginning at full volume. | `active = 1`<br>`queued = 0` | `msx_PauseStream` | `0x004202df` |
| 9 | Fading out | start |  | Fading in | A track that is still fading out is turned around. | `fade_mode = 1` | `msx_StartTrackFade` | `msx_StartTrackInternal:79` |
| 10 | Playing | stop-fade |  | Fading out | The game asks for a soft stop, for example because a new piece was queued. The music starts to fade out. | `fade_mode = 2` | `msx_StartTrackFade` | `msx_StopTrack:7` |
| 11 | Fading in | stop-fade |  | Fading out | A soft stop arrives while the piece is still fading in. The fade turns around from the current loudness. | `fade_mode = 2` | `msx_StartTrackFade` | `msx_StopTrack:7` |
| 12 | Fading out | stop-fade |  | Fading out | The fade restarts from the current volume. |  |  | `msx_StopTrack:7` |
| 13 | Playing | stop-now |  | Idle | Hard stop: the music is cut without a fade and its stream is closed. | `active = 0`<br>`handle = 0` | `msx_PauseStream` `msx_CloseStream` | `msx_StopTrack:11` |
| 14 | Fading in | stop-now |  | Idle | The game stops the piece at once while it was still getting louder. fade_mode is not cleared here. | `active = 0`<br>`handle = 0` | `msx_PauseStream` `msx_CloseStream` | `msx_StopTrack:11` |
| 15 | Fading out | stop-now |  | Idle | Hard stop during a fade out: the rest of the fade is skipped and the stream is closed. | `active = 0`<br>`handle = 0` | `msx_PauseStream` `msx_CloseStream` | `msx_StopTrack:11` |
| 16 | Playing | stream-ended | `!ambient` | Idle | The piece played to its end. The slot is freed and a queued piece, if any, starts. | `active = 0`<br>`handle = 0`<br>`fade_mode = 0` | `msx_GetStreamStatus` `msx_CloseStream` | `0x004202c1` |
| 17 | Fading in | stream-ended | `!ambient` | Idle | The piece reached its end while still fading in. The slot is freed and a queued piece starts. | `active = 0`<br>`handle = 0`<br>`fade_mode = 0` | `msx_GetStreamStatus` `msx_CloseStream` | `0x004202c1` |
| 18 | Fading out | stream-ended | `!ambient` | Idle | The piece reached its end during its fade out. The slot is freed and a queued piece starts. | `active = 0`<br>`handle = 0`<br>`fade_mode = 0` | `msx_GetStreamStatus` `msx_CloseStream` | `0x004202c1` |
| 19 | Fading in | fade-complete |  | Playing | The fade in reached the target loudness. The piece now plays normally. | `fade_mode = 0` | `msx_SetStreamVolume` | `0x00420357` |
| 20 | Fading out | fade-complete |  | Idle | The queued next track, if any, is unpaused and becomes active. | `active = 0`<br>`handle = 0`<br>`fade_mode = 0` | `msx_SetStreamVolume` `msx_CloseStream` | `0x004203e4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | msx_StartTrack / msx_StartAmbientTrack | The game starts a piece of music by file name, or starts it again. |
| `stop-fade` | msx_StopTrack(track, 1) | The game ends the piece with a gentle fade to silence. |
| `stop-now` | msx_StopTrack(track, 0) | Stop at once. msx_StopAmbientTrack always uses this. |
| `predecessor-closed` | msx_UpdateTracks: previous track closed | The track this one waits behind was closed by the update. |
| `stream-ended` | msx_UpdateTracks: stream status not 4 and not 0x10 | The piece has played to its end, so its stream is no longer running. |
| `fade-complete` | msx_UpdateTracks: fade reached its end | See music-track-fade for the volume arithmetic. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open_ok` | input | bool | 1 |  | msx_OpenStream succeeded for the track file. |
| `other_active` | input | bool | 0 |  | msx_FindActiveTrack found another non-ambient track with active != 0. |
| `resume` | input | bool | 0 |  | position_ms is nonzero and, for a non-ambient track, at least 10000 ms remain. The track then continues from position_ms. |
| `ambient` | input | bool | 0 |  | track->is_ambient. Ambient tracks never queue and never fade. |
| `active` | output | bool | 0 |  | The channel is in use: a piece is playing or fading (track->active). |
| `queued` | output | bool | 0 |  | A piece was requested and its stream is opened at the next update (track->queued). |
| `handle` | output | bool | 0 |  | An open music stream belongs to the channel (track->handle). |
| `fade_mode` | output | int | 0 | 0 = none, 1 = fade in, 2 = fade out | Whether the channel is getting louder, getting quieter or steady (track->fade_mode). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_StartTrack` | C source | RELOC | GOLDTL `0x0041fd70` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_StartTrackInternal` | C source | RELOC | GOLDTL `0x0041fe10` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_StopTrack` | C source | RELOC | GOLDTL `0x00420120` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_StartTrackFade` | C source | RELOC | GOLDTL `0x00420700` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_StartAmbientTrack` | C source | RELOC | GOLDTL `0x00420780` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_StopAmbientTrack` | C source | RELOC | GOLDTL `0x00420840` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |
| `msx_UpdateTracks` | native disassembly | RELOC | GOLDTL `0x00420210` | [`msx.c`](../../../../src/Develop/Units/Msx/msx.c) |

## Sub-machines

- [Music track fade ramp](music-track-fade.md): Volume ramp of one music track. fade_mode 1 raises current_volume from 0 to target_volume, fade_mode 2 lowers it to 0 and closes the stream. Each update derives the volume from the stream position, not from wall time.

## Notes

- The transitions of msx_UpdateTracks were read from GOLDTL 0x00420210 and agree branch for branch with the C body.
- An active slot whose handle is 0 is deactivated by the update (0x00420239), and its queued successor is started if that successor has a handle.
- Ambient tracks (is_ambient) are started on msx_AmbientDriver, always loop (loop count 0), close an existing handle before each start and are skipped by the fade and end-of-stream logic at 0x0042028c.
- stop-fade and stop-now do nothing while the track is only queued, because msx_StopTrack tests track->active.
- msx_StartTrack passes restart 0, which sets loop count 1. msx_StartAmbientTrack passes 1, which sets loop count 0.
- When no free slot exists msx_StartTrack writes is_ambient through a null pointer. The code has no check.
- GOLD 0x00423a90 and GOLDDETL 0x0041cd80 carry the same functions.
- Driver checks: msx_StartTrack returns msx_NullTrack without msx_TrackDriver and msx_StartAmbientTrack returns it without msx_AmbientDriver. msx_StartTrackInternal returns 0 and changes nothing when either driver is missing (msx_StartTrackInternal:7), so with only the ambient driver missing a music start leaves the slot idle and msx_StartTrack still returns the track.
