# Wave driver slot

Generated from [`data/audio/msx-wave-driver.json`](../../data/audio/msx-wave-driver.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Miles Sound System startup flag](msx-ail-lifecycle.md)

One of the 16 entries of msx_WaveDrivers (0x006b7ed0..0x006b7f0c in GOLDTL). msx_OpenDigOutput allocates the driver record, opens the wave output and allocates the per-driver sample and stream handle tables. msx_ReleaseWaveDriver closes the output and frees all three blocks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/msx-wave-driver)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Wave driver slot](../../svg/audio/msx-wave-driver.svg)

```mermaid
stateDiagram-v2
    state "Slot free" as s0
    state "Record allocated" as s1
    state "Driver open" as s2
    state "Digital handle released" as s3
    [*] --> s0
    s0 --> s0: open [!ail_up || !free_slot]
    s0 --> s1: open
    s1 --> s0: [!wave_ok]
    s1 --> s2: [first_driver]
    s1 --> s2
    s2 --> s0: release [ail_up]
    s3 --> s0: release [ail_up]
    s0 --> s0: release
    s2 --> s3: focus-lost [ail_up]
    s3 --> s2: focus-back [ail_up && reacquired]
    s3 --> s3: focus-back [ail_up]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Slot free |  | initial | This driver slot is unused. msx_WaveDrivers has 16 slots; msx_FindFreeWaveDriver and msx_ReacquireAllWaveDrivers scan all 16. |  |
| Record allocated |  | choice | The driver record with the requested sound format exists and the sound card output is being opened. |  |
| Driver open |  | normal | The sound output device is open and sounds can be played on it. sample_handle_limit copied from msx_SampleHandleLimit, active_handle_count 0, both handle tables zeroed. | [Stream handle slot](msx-stream-handle.md) |
| Digital handle released |  | normal | The game stores no flag for this. Only AIL knows the handle is released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Slot free | open | `!ail_up \|\| !free_slot` | Slot free | The sound library is down or all 16 driver slots are taken. The caller gets no driver. | `ret = -1` |  | `0x0042a1c2` |
| 1 | Slot free | open |  | Record allocated | A record for the new sound output device is created. 0x1c byte record with the wave format: tag 1, channels, rate, block align = bits / 8 * channels. |  | `m_alloc` | `0x0042a14e` |
| 2 | Record allocated | automatic | `!wave_ok` | Slot free | The sound card refused the format. The record is freed and the caller gets no driver. | `ret = -1` | `AIL_waveOutOpen` `m_FreeTracked` | `0x0042a1b4` |
| 3 | Record allocated | automatic | `first_driver` | Driver open | This is the first driver ever opened: the number of simultaneous sounds is read from the sound library's setting and becomes the size of the handle tables. | `limit_set = 1`<br>`ret = 0` | `AIL_get_preference` `msx_SetSampleHandleLimit` `m_alloc` | `0x0042a1e6` |
| 4 | Record allocated | automatic |  | Driver open | A further driver is opened with the handle limit already known. Its empty sample and stream tables are created. | `ret = 0` | `m_alloc` | `0x0042a207` |
| 5 | Driver open | release | `ail_up` | Slot free | The output device is closed and its record and handle tables are freed. | `ret = 0` | `AIL_waveOutClose` `m_FreeTracked` | `msx_ReleaseWaveDriver.c:29` |
| 6 | Digital handle released | release | `ail_up` | Slot free | The output device is closed while its sound card handle was given away. Record and tables are freed. | `ret = 0` | `AIL_waveOutClose` `m_FreeTracked` | `msx_ReleaseWaveDriver.c:29` |
| 7 | Slot free | release |  | Slot free | Releasing a driver that is not registered fails with -1. | `ret = -1` |  | `msx_ReleaseWaveDriver.c:32` |
| 8 | Driver open | focus-lost | `ail_up` | Digital handle released | The game window lost the focus, so the sound output is suspended until the player returns. Returns -1 when AIL reports 0. | `ret = 0` | `AIL_digital_handle_release` | `msx_ReleaseDigitalHandle.c:16` |
| 9 | Digital handle released | focus-back | `ail_up && reacquired` | Driver open | The player is back in the game, so the sound card is taken back. |  | `AIL_digital_handle_reacquire` | `msx_ReacquireWaveDriver.c:13` |
| 10 | Digital handle released | focus-back | `ail_up` | Digital handle released | The sound card is still busy (reacquire returned 0). The function posts the given window message to the game window; main_WindowProc answers WM_PRIVATE_7E7 by calling msx_ReacquireWaveDriver again, so the game retries until it succeeds. |  | `AIL_digital_handle_reacquire` `PostMessageA` | `msx_ReacquireWaveDriver.c:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | msx_OpenDigOutput(out, channels, bits, rate) | The game opens an output device with a given channel count, sample size and rate. |
| `release` | msx_ReleaseWaveDriver(driver) | The game closes one sound output device. |
| `focus-lost` | msx_ReleaseDigitalHandle(driver) | The game window loses focus and gives the sound card back to the system. |
| `focus-back` | msx_ReacquireWaveDriver(driver, window, message) | The game window gets focus again and takes the sound card back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ail_up` | input | bool | 1 |  | The Miles sound library (AIL) has been started (msx_Initialized). |
| `free_slot` | input | bool | 1 |  | msx_FindFreeWaveDriver returned an index. |
| `wave_ok` | input | bool | 1 |  | Windows gave the sound library a wave output device. |
| `first_driver` | input | bool | 1 |  | msx_CountActiveWaveDrivers() == 1 and msx_SampleHandleLimit == 0. |
| `reacquired` | input | bool | 1 |  | AIL_digital_handle_reacquire returned nonzero. The call is only made when the message argument is at least 0x400; the game passes WM_PRIVATE_7E7. |
| `limit_set` | output | bool | 0 |  | msx_SampleHandleLimit was taken from AIL preference 1. |
| `ret` | output | int | 0 |  | Result reported to the caller of the last function. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_OpenDigOutput` | native disassembly | RELOC | GOLDTL `0x0042a120` | [`msx_OpenDigOutput.c`](../../../../src/Develop/Units/Msx/msx_OpenDigOutput.c) |
| `msx_ReleaseWaveDriver` | C source | RELOC | GOLDTL `0x0042a2d0` | [`msx_ReleaseWaveDriver.c`](../../../../src/Develop/Units/Msx/msx_ReleaseWaveDriver.c) |
| `msx_CloseAllWaveDrivers` | C source | RELOC | GOLDTL `0x0042a350` | [`msx_CloseAllWaveDrivers.c`](../../../../src/Develop/Units/Msx/msx_CloseAllWaveDrivers.c) |
| `msx_ReleaseDigitalHandle` | C source | RELOC | GOLDTL `0x0042a390` | [`msx_ReleaseDigitalHandle.c`](../../../../src/Develop/Units/Msx/msx_ReleaseDigitalHandle.c) |
| `msx_ReacquireWaveDriver` | C source | RELOC | GOLDTL `0x0042a410` | [`msx_ReacquireWaveDriver.c`](../../../../src/Develop/Units/Msx/msx_ReacquireWaveDriver.c) |

## Sub-machines

- [Sample handle slot](msx-sample-handle.md): A sample handle allocated on a wave driver is recorded in msx_SampleHandles[driver][slot]. The start, stop, resume and end wrappers only forward to AIL when the handle is in that table. Whether the sample plays is AIL state, read back with msx_GetSampleStatus (4 means playing).
- [Stream handle slot](msx-stream-handle.md): A stream opened on a wave driver is recorded in msx_StreamHandles[driver][slot] and counted in the driver's active_handle_count. Every stream wrapper first checks that the handle is in that table.

## Notes

- msx_OpenDigOutput was NEAR_MATCHING when this was read, so the open path was read from GOLDTL 0x0042a120. The C body follows the same branches.
- Release does not close streams or samples still registered for the driver. Their table blocks are freed.
- msx_SetSampleHandleLimit refuses a change when more than one driver is open.
- msx_OpenDigOutput was NEAR_MATCHING when this was read. Checked in the native code: init test 0x0042a134, free index test 0x0042a13c and 0x0042a145, record allocation 0x0042a14e, AIL_waveOutOpen 0x0042a1a7, failure free 0x0042a1b4 with return -1 at 0x0042a1c9, the first driver test 0x0042a1ca to 0x0042a1e6, the two table allocations 0x0042a207 and 0x0042a22b and the return at 0x0042a2c6.
- The record is a PCM wave format: tag 1, channels, rate, bytes per second, block align, bits per sample (msx_OpenDigOutput.c:29 to msx_OpenDigOutput.c:36).
- The two table allocations (0x0042a207, 0x0042a22b) are not checked for failure: the native code stores the results and zero fills both blocks right away with rep stos (0x0042a24a, 0x0042a284). m_alloc returns 0 when the allocator is not set up or the size is 0; with a limit of 0 the fills write nothing and the tables stay null.
- Preference number 1 is DIG_MIXER_CHANNELS in the public Miles headers. The binary itself does not name it.
- Slot count checked in GOLDTL: msx_FindFreeWaveDriver 0x0042b100 loops while the index is below 0x10 over 0x006b7ed0, and msx_ReacquireAllWaveDrivers 0x0042a460 steps a pointer by 4 up to 0x006b7f10, so the table has 16 entries; msx.h declares msx_WaveDrivers[16].
