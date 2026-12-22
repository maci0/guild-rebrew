# Stream handle slot

Generated from [`data/audio/msx-stream-handle.json`](../../data/audio/msx-stream-handle.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Miles Sound System startup flag](msx-ail-lifecycle.md) / [Wave driver slot](msx-wave-driver.md)

A stream opened on a wave driver is recorded in msx_StreamHandles[driver][slot] and counted in the driver's active_handle_count. Every stream wrapper first checks that the handle is in that table.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/msx-stream-handle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Stream handle slot](../../svg/audio/msx-stream-handle.svg)

```mermaid
stateDiagram-v2
    state "No handle" as s0
    state "Open, not started" as s1
    state "Started" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: start [!ail_up]
    any_state --> any_state: close [!ail_up]
    s0 --> s0: open [!ail_up || !slot_free]
    s0 --> s0: open [!ail_open_ok]
    s0 --> s1: open
    s1 --> s2: start [ail_up]
    s2 --> s2: start [ail_up]
    s0 --> s0: start
    s1 --> s0: close [ail_up]
    s2 --> s0: close [ail_up]
    s0 --> s0: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No handle |  | initial | No file stream exists in this table slot. |  |
| Open, not started |  | normal | A music or ambient file is open on the driver but has not been started. |  |
| Started |  | normal | AIL_start_stream was called. Pause state and playback status live in AIL. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | start | `!ail_up` | same state | With the sound library down, starting fails with -1 and the stream stays as it is. | `ret = -1` |  | `msx_StartStream.c:22` |
| 1 | any state | close | `!ail_up` | same state | With the sound library down, closing fails with -1 and the stream stays in the table. | `ret = -1` |  | `msx_CloseStream.c:26` |
| 2 | No handle | open | `!ail_up \|\| !slot_free` | No handle | The library is down, the driver is unknown or its stream table is full. No stream is opened. | `ret = -1` |  | `msx_OpenStream.c:34` |
| 3 | No handle | open | `!ail_open_ok` | No handle | The sound library could not open the file (missing or unsupported). No stream is opened. | `ret = -1` | `AIL_open_stream` `AIL_last_error` | `msx_OpenStream.c:29` |
| 4 | No handle | open |  | Open, not started | The file is open for streaming and registered with its driver. | `count = 1`<br>`ret = 0` | `AIL_open_stream` | `msx_OpenStream.c:26` |
| 5 | Open, not started | start | `ail_up` | Started | Playback of the stream begins. | `ret = 0` | `AIL_start_stream` | `msx_StartStream.c:15` |
| 6 | Started | start | `ail_up` | Started | Starting a running stream restarts it. | `ret = 0` | `AIL_start_stream` | `msx_StartStream.c:15` |
| 7 | No handle | start |  | No handle | Starting a handle the game does not know fails with -1. | `ret = -1` |  | `msx_StartStream.c:18` |
| 8 | Open, not started | close | `ail_up` | No handle | The stream is closed before it was started and its table slot is freed. | `count = 0`<br>`ret = 0` | `AIL_close_stream` | `msx_CloseStream.c:22` |
| 9 | Started | close | `ail_up` | No handle | The stream is closed and its table slot is freed. The music or ambient sound stops. | `count = 0`<br>`ret = 0` | `AIL_close_stream` | `msx_CloseStream.c:22` |
| 10 | No handle | close |  | No handle | Closing a handle the game does not know fails with -1. | `ret = -1` |  | `msx_CloseStream.c:26` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | msx_OpenStream(driver, file, out) | The game opens a music or ambient file for streaming. |
| `start` | msx_StartStream(handle) | The game starts playback of an open stream. |
| `close` | msx_CloseStream(handle) | Also reached through msx_CloseWaveStreams and msx_CloseAllStreams. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ail_up` | input | bool | 1 |  | msx_Initialized != 0 and the driver is registered. |
| `slot_free` | input | bool | 1 |  | msx_FindFreeStreamSlot found a zero entry. It first requires the driver's active_handle_count, which counts open streams and allocated sample handles together, to be below sample_handle_limit. |
| `ail_open_ok` | input | bool | 1 |  | The sound library could open the music file as a stream. |
| `count` | output | int | 0 |  | active_handle_count contribution of this stream. |
| `ret` | output | int | 0 |  | Result reported to the caller of the last function. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_OpenStream` | C source | RELOC | GOLDTL `0x0042abd0` | [`msx_OpenStream.c`](../../../../src/Develop/Units/Msx/msx_OpenStream.c) |
| `msx_CloseStream` | C source | RELOC | GOLDTL `0x0042ac40` | [`msx_CloseStream.c`](../../../../src/Develop/Units/Msx/msx_CloseStream.c) |
| `msx_StartStream` | C source | RELOC | GOLDTL `0x0042ad60` | [`msx_StartStream.c`](../../../../src/Develop/Units/Msx/msx_StartStream.c) |
| `msx_CloseWaveStreams` | C source | RELOC | GOLDTL `0x0042aca0` | [`msx_CloseWaveStreams.c`](../../../../src/Develop/Units/Msx/msx_CloseWaveStreams.c) |
| `msx_CloseAllStreams` | C source | RELOC | GOLDTL `0x0042ad00` | [`msx_CloseAllStreams.c`](../../../../src/Develop/Units/Msx/msx_CloseAllStreams.c) |

## Notes

- msx_CloseWaveStreams closes every stream of one driver and msx_CloseAllStreams every stream of every driver. Both return -1 when any close fails.
- msx_ReleaseWaveDriver (msx_ReleaseWaveDriver.c:24) frees a driver's whole stream table after AIL_waveOutClose without calling msx_CloseStream, so handles still in the table are dropped without AIL_close_stream. msx_ShutdownDrivers calls msx_CloseAllStreams before releasing the track driver (msx_ShutdownDrivers.c:13), but not before releasing the ambient driver.
