# Miles Sound System startup flag

Generated from [`data/audio/msx-ail-lifecycle.json`](../../data/audio/msx-ail-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md)

msx_Initialized guards every msx wrapper around the Miles Sound System (AIL). sfx_Init sets it to -1 after AIL_startup and sfx_Exit clears it after closing all streams, samples and wave drivers. The stream, sample and driver wrappers (for example sfx_StartStream) return -1 while it is 0; sfx_SetMasterVolume does not test it and checks only that the driver is in sfx_pOutputDevs.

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
| 0 | 0 AIL down | init |  | -1 AIL started | The sound library is started once at game start. | `ret = 0` | `MSS_auto_cleanup` `AIL_startup` `AIL_last_error` | `sfx_Init:9` |
| 1 | -1 AIL started | init |  | -1 AIL started | A second start request is refused because the library already runs. | `ret = -1` |  | `sfx_Init:12` |
| 2 | -1 AIL started | shutdown |  | 0 AIL down | All streams, samples and wave drivers are closed and the library is shut down. | `ret = 0` | `sfx_CloseAllStreams` `sfx_DestroyAllSamples` `sfx_CloseAllDigOutputs` `AIL_shutdown` | `sfx_Exit:10` |
| 3 | 0 AIL down | shutdown |  | 0 AIL down | A shutdown without a running library is refused. | `ret = -1` |  | `sfx_Exit:13` |
| 4 | 0 AIL down | wrapper-call |  | 0 AIL down | Example: sfx_StartStream. All handle wrappers share this test. | `ret = -1` |  | `sfx_StartStream:14` |
| 5 | -1 AIL started | wrapper-call |  | -1 AIL started | The game uses a sound function while the library is running, and the call is passed on. Returns -1 instead when the handle is not in the game's handle tables. | `ret = 0` |  | `sfx_StartStream:7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | sfx_Init() | Game start: bring up the sound library. |
| `shutdown` | sfx_Exit() | Game exit: close everything and stop the sound library. |
| `wrapper-call` | any other msx_ wrapper | Any stream, sample or driver call made by the game. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ret` | output | int | 0 |  | Result reported to the caller: 0 success, -1 failure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sfx_Init` | C source | EXACT | GOLDTL `0x0042a080` | [`sfx.c`](../../../../src/Develop/Units/sfx/sfx.c) |
| `sfx_Exit` | C source | EXACT | GOLDTL `0x0042a0b0` | [`sfx.c`](../../../../src/Develop/Units/sfx/sfx.c) |
| `sfx_CloseAllDigOutputs` | C source | EXACT | GOLDTL `0x0042a350` | [`sfx.c`](../../../../src/Develop/Units/sfx/sfx.c) |
| `sfx_CloseAllStreams` | C source | EXACT | GOLDTL `0x0042ad00` | [`sfx.c`](../../../../src/Develop/Units/sfx/sfx.c) |
| `sfx_StartStream` | C source | EXACT | GOLDTL `0x0042ad60` | [`sfx.c`](../../../../src/Develop/Units/sfx/sfx.c) |

## Sub-machines

- [Wave driver slot](msx-wave-driver.md): One of the 16 entries of sfx_pOutputDevs (0x006b7ed0..0x006b7f0c in GOLDTL). sfx_OpenDigOutput allocates the driver record, opens the wave output and allocates the per-driver sample and stream handle tables. sfx_CloseDigOutput closes the output and frees all three blocks.

## Notes

- sfx_CloseAllDigOutputs walks all 4 entries of sfx_pOutputDevs and returns -1 when any sfx_CloseDigOutput fails. sfx_CloseAllStreams closes every nonzero entry of sfx_ppStreams for every open driver.
