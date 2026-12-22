# Music drivers and update thread

Generated from [`data/audio/music-driver-lifecycle.json`](../../data/audio/music-driver-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md)

msx_InitDrivers opens the track driver and the ambient driver and starts msx_RunTrackThread. The thread wakes every 23 ms and calls msx_UpdateTracks when more than 1/20 s has passed. msx_ShutdownDrivers sets the stop flag and releases both drivers.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-driver-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 5 | 9 | `msx_ThreadStopFlag, msx_TrackDriver, msx_AmbientDriver` |

Reviewed: a second reader compared every transition with the code.

![Music drivers and update thread](../../svg/audio/music-driver-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Not initialised" as s0
    state "Init failed" as s1
    state "Thread running" as s2
    state "Stop flag set" as s3
    state "Thread ended" as s4
    [*] --> s0
    s0 --> s1: init [!open_ok]
    s0 --> s1: init [!timer_ok]
    s0 --> s2: init
    s2 --> s3: wake [!qpc_ok]
    s2 --> s2: wake [due]
    s2 --> s2: wake
    s2 --> s3: shutdown
    s1 --> s3: shutdown
    s3 --> s4: wake
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not initialised |  | initial | The music system has not been started. No music can play. |  |
| Init failed |  | normal | The music system could not be started (return value -1). The game has no music. |  |
| Thread running |  | normal | Both sound drivers are open and the background thread keeps the music tracks updated about 20 times per second. | [Music track channel (msx_Tracks slot)](music-track-channel.md) |
| Stop flag set |  | normal | Drivers are released. The thread has not yet seen the flag. |  |
| Thread ended |  | final | The thread deleted msx_TrackLock and returned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not initialised | init | `!open_ok` | Init failed | A driver that did open is left open. |  | `msx_OpenDigOutput` | `msx_thread.c:44` |
| 1 | Not initialised | init | `!timer_ok` | Init failed | Only the track driver is released. The ambient driver stays open. | `ambient_driver = 1` | `msx_ReleaseWaveDriver` | `msx_thread.c:48` |
| 2 | Not initialised | init |  | Thread running | Both drivers opened and the high resolution timer works. The music thread is started. | `track_driver = 1`<br>`ambient_driver = 1` | `InitializeCriticalSection` `msx_OpenDigOutput` `QueryPerformanceFrequency` `CreateThread` | `msx_thread.c:51` |
| 3 | Thread running | wake | `!qpc_ok` | Stop flag set | The high resolution timer failed inside the thread. The thread shuts the music system down itself. | `stop = 1`<br>`track_driver = 0`<br>`ambient_driver = 0` | `msx_ShutdownDrivers` | `msx_thread.c:19` |
| 4 | Thread running | wake | `due` | Thread running | More than 50 ms have passed since the last update, so all music tracks are advanced once (fades, queue, end of piece). | `updates++` | `EnterCriticalSection` `msx_UpdateTracks` `LeaveCriticalSection` | `msx_thread.c:24` |
| 5 | Thread running | wake |  | Thread running | Less than 50 ms have passed. The thread only sleeps 23 ms. |  |  | `msx_thread.c:27` |
| 6 | Thread running | shutdown |  | Stop flag set | The game closes the music system: all streams are closed and both drivers released. | `stop = 1`<br>`track_driver = 0`<br>`ambient_driver = 0` | `msx_CloseAllStreams` `msx_ReleaseWaveDriver` | `msx_ShutdownDrivers.c:11` |
| 7 | Init failed | shutdown |  | Stop flag set | Shutdown after a failed start releases whatever driver is still open. | `stop = 1`<br>`track_driver = 0`<br>`ambient_driver = 0` | `msx_CloseAllStreams` `msx_ReleaseWaveDriver` | `msx_ShutdownDrivers.c:11` |
| 8 | Stop flag set | wake |  | Thread ended | The thread notices the stop flag, removes the track lock and ends. |  | `DeleteCriticalSection` | `msx_thread.c:29` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | msx_InitDrivers(channels, bits, rate) | Game start: open the two output drivers with the wanted channel count, sample size and rate. |
| `wake` | thread loop pass | One pass of the while loop, followed by Sleep(0x17). |
| `shutdown` | msx_ShutdownDrivers() | Game exit or a fatal timer error: stop the music system. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open_ok` | input | bool | 1 |  | Both msx_OpenDigOutput calls returned 0. |
| `timer_ok` | input | bool | 1 |  | QueryPerformanceFrequency and CreateThread succeeded. |
| `qpc_ok` | input | bool | 1 |  | QueryPerformanceCounter succeeds inside the thread. |
| `due` | input | bool | 1 |  | counter - msx_LastThreadUpdateTick > msx_PerfCounterFreq / 20. |
| `stop` | internal | bool | 0 |  | The music update thread has been told to end (msx_ThreadStopFlag). |
| `track_driver` | output | bool | 0 |  | The output device for background music is open (msx_TrackDriver). |
| `ambient_driver` | output | bool | 0 |  | The output device for ambient tracks is open (msx_AmbientDriver). |
| `updates` | output | int | 0 |  | How often the music channels were updated (calls of msx_UpdateTracks). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_InitDrivers` | C source | RELOC | GOLDTL `0x0041fad0` | [`msx_thread.c`](../../../../src/Develop/Units/Msx/msx_thread.c) |
| `msx_RunTrackThread` | C source | RELOC | GOLDTL `0x0041fa10` | [`msx_thread.c`](../../../../src/Develop/Units/Msx/msx_thread.c) |
| `msx_ShutdownDrivers` | C source | RELOC | GOLDTL `0x0041fb80` | [`msx_ShutdownDrivers.c`](../../../../src/Develop/Units/Msx/msx_ShutdownDrivers.c) |

## Notes

- msx_ShutdownDrivers calls msx_CloseAllStreams only when the track driver is open.
- msx_ShutdownDrivers does not wait for the thread. The thread may still be inside msx_UpdateTracks while the drivers are released; msx_UpdateTracks returns at once when msx_TrackDriver is 0.
- After a failed init no thread exists, so nothing deletes the critical section.
