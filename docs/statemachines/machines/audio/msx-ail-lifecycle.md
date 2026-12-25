# Miles Sound System startup flag

Generated from [`data/audio/msx-ail-lifecycle.json`](../../data/audio/msx-ail-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md)

msx_Initialized guards every msx wrapper around the Miles Sound System (AIL). msx_InitAIL sets it to -1 after AIL_startup and msx_ShutdownAIL clears it after closing all streams, samples and wave drivers. The stream, sample and driver wrappers (for example msx_StartStream) return -1 while it is 0; msx_SetMasterVolume does not test it and checks only that the driver is in msx_WaveDrivers.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/msx-ail-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 2 | 6 | `msx_Initialized` |

Reviewed: a second reader compared every transition with the code.

![Miles Sound System startup flag](../../svg/audio/msx-ail-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "0 AIL down" as s0
    state "-1 AIL started" as s1
    [*] --> s0
    s0 --> s1: init
    s1 --> s1: init
    s1 --> s0: shutdown
    s0 --> s0: shutdown
    s0 --> s0: wrapper-call
    s1 --> s1: wrapper-call
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 AIL down | `0` | initial | The Miles sound library is not running. Every sound call of the game fails quietly with -1. |  |
| -1 AIL started | `-1` | normal | The Miles sound library is running. Wave drivers, streams and samples can be opened. | [Wave driver slot](msx-wave-driver.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 AIL down | init |  | -1 AIL started | The sound library is started once at game start. | `ret = 0` | `MSS_auto_cleanup` `AIL_startup` `AIL_last_error` | `msx_InitAIL:9` |
| 1 | -1 AIL started | init |  | -1 AIL started | A second start request is refused because the library already runs. | `ret = -1` |  | `msx_InitAIL:12` |
| 2 | -1 AIL started | shutdown |  | 0 AIL down | All streams, samples and wave drivers are closed and the library is shut down. | `ret = 0` | `msx_CloseAllStreams` `msx_ReleaseAllWaveSamples` `msx_CloseAllWaveDrivers` `AIL_shutdown` | `msx_ShutdownAIL:10` |
| 3 | 0 AIL down | shutdown |  | 0 AIL down | A shutdown without a running library is refused. | `ret = -1` |  | `msx_ShutdownAIL:13` |
| 4 | 0 AIL down | wrapper-call |  | 0 AIL down | Example: msx_StartStream. All handle wrappers share this test. | `ret = -1` |  | `msx_StartStream:14` |
| 5 | -1 AIL started | wrapper-call |  | -1 AIL started | The game uses one of the sound functions while the library is running, and the call is passed on. Returns -1 instead when the handle is not in the game's handle tables. | `ret = 0` |  | `msx_StartStream:7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | msx_InitAIL() | Game start: bring up the sound library. |
| `shutdown` | msx_ShutdownAIL() | Game exit: close everything and stop the sound library. |
| `wrapper-call` | any other msx_ wrapper | Any stream, sample or driver call made by the game. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ret` | output | int | 0 |  | Result reported to the caller: 0 success, -1 failure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_InitAIL` | C source | RELOC | GOLDTL `0x0042a080` | [`msx_InitAIL.c`](../../../../src/Develop/Units/Msx/msx_InitAIL.c) |
| `msx_ShutdownAIL` | C source | RELOC | GOLDTL `0x0042a0b0` | [`msx_ShutdownAIL.c`](../../../../src/Develop/Units/Msx/msx_ShutdownAIL.c) |
| `msx_CloseAllWaveDrivers` | C source | RELOC | GOLDTL `0x0042a350` | [`msx_CloseAllWaveDrivers.c`](../../../../src/Develop/Units/Msx/msx_CloseAllWaveDrivers.c) |
| `msx_CloseAllStreams` | C source | RELOC | GOLDTL `0x0042ad00` | [`msx_CloseAllStreams.c`](../../../../src/Develop/Units/Msx/msx_CloseAllStreams.c) |
| `msx_StartStream` | C source | RELOC | GOLDTL `0x0042ad60` | [`msx_StartStream.c`](../../../../src/Develop/Units/Msx/msx_StartStream.c) |

## Sub-machines

- [Wave driver slot](msx-wave-driver.md): One of the 16 entries of msx_WaveDrivers (0x006b7ed0..0x006b7f0c in GOLDTL). msx_OpenDigOutput allocates the driver record, opens the wave output and allocates the per-driver sample and stream handle tables. msx_ReleaseWaveDriver closes the output and frees all three blocks.

## Notes

- msx_CloseAllWaveDrivers walks all 4 entries of msx_WaveDrivers and returns -1 when any msx_ReleaseWaveDriver fails. msx_CloseAllStreams closes every nonzero entry of msx_StreamHandles for every open driver.
