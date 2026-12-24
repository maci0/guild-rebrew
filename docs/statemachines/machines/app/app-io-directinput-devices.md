# DirectInput device setup and acquisition

Generated from [`data/app/app-io-directinput-devices.json`](../../data/app/app-io-directinput-devices.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Per-frame input polling order](app-io-input-frame-poll.md)

io_InitDirectInputMouse creates the DirectInput object and the mouse and keyboard devices in a fixed order. Any failing step ends the setup with return value 0. Afterwards the devices are released and taken back whenever the game window loses and regains the focus.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-directinput-devices)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 9 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![DirectInput device setup and acquisition](../../svg/app/app-io-directinput-devices.svg)

```mermaid
stateDiagram-v2
    state "Not created" as s0
    state "DirectInput object created" as s1
    state "Mouse device created" as s2
    state "Mouse configured" as s3
    state "Keyboard device created" as s4
    state "Keyboard configured" as s5
    state "Devices acquired" as s6
    state "Devices released" as s7
    state "Setup failed" as s8
    [*] --> s0
    s0 --> s1: step [ok]
    s0 --> s8: step
    s1 --> s2: step [ok]
    s1 --> s8: step
    s2 --> s3: step [ok]
    s2 --> s8: step
    s3 --> s4: step [ok]
    s3 --> s8: step
    s4 --> s5: step [ok]
    s4 --> s8: step
    s5 --> s6: step
    s6 --> s7: focus-lost [activated]
    s6 --> s6: focus-lost
    s7 --> s6: focus-gained
    s6 --> s6: focus-gained
    s7 --> s7: focus-lost
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not created |  | initial | No DirectInput object exists. The game cannot read mouse or keyboard. |  |
| DirectInput object created |  | normal | DirectInput8Create with version 0x800 succeeded (Gold: DirectInputCreateA, version 0x700). |  |
| Mouse device created |  | normal | The system mouse device exists and gets the standard mouse data format. |  |
| Mouse configured |  | normal | Cooperative level, no event notification and a buffer of 0x80 events are set, so up to 128 mouse events can pile up between two frames. |  |
| Keyboard device created |  | normal | The first acquire call ran, the start cursor is put at 200, 200 and the wheel total is zeroed. The system keyboard device exists. |  |
| Keyboard configured |  | normal | Data format, cooperative level and a buffer of 0x80 key events are set. |  |
| Devices acquired |  | normal | The game owns mouse and keyboard and the scan code translation table is built. Input can be polled. |  |
| Devices released |  | normal | The game is in the background and has given the devices back to Windows. |  |
| Setup failed |  | final | A DirectInput call failed. Most failures show a formatted input error naming the call. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not created | step | `ok` | DirectInput object created | The DirectInput interface is available. |  |  | `io_InitDirectInputMouse.c:60` |
| 1 | Not created | step |  | Setup failed | DirectInput could not be created. The message tells apart a beta version, an invalid parameter, a too old version and out of memory. | `result = 0` | `io_FormatInputError` | `io_InitDirectInputMouse.c:62` |
| 2 | DirectInput object created | step | `ok` | Mouse device created | The mouse device was created and its data format set. |  |  | `io_InitDirectInputMouse.c:80` |
| 3 | DirectInput object created | step |  | Setup failed | No mouse device or data format. | `result = 0` | `io_FormatInputError` | `io_InitDirectInputMouse.c:81` |
| 4 | Mouse device created | step | `ok` | Mouse configured | The mouse is configured. A failing cooperative level is only reported; setup continues. |  |  | `io_InitDirectInputMouse.c:107` |
| 5 | Mouse device created | step |  | Setup failed | Event notification or buffer size could not be set. | `result = 0` | `io_FormatInputError` | `io_InitDirectInputMouse.c:108` |
| 6 | Mouse configured | step | `ok` | Keyboard device created | The keyboard device was created. |  | `io_AcquireKeyboard` | `io_InitDirectInputMouse.c:126` |
| 7 | Mouse configured | step |  | Setup failed | The keyboard could not be opened, so the setup fails. io_AcquireKeyboard(1) and the 200, 200 start cursor were already done before the attempt. | `result = 0` | `io_AcquireKeyboard` `io_FormatInputError` | `io_InitDirectInputMouse.c:127` |
| 8 | Keyboard device created | step | `ok` | Keyboard configured | The keyboard is set up for the game: data format, cooperative level and event buffer were accepted. |  |  | `io_InitDirectInputMouse.c:131` |
| 9 | Keyboard device created | step |  | Setup failed | Data format, cooperative level or buffer size failed. The last two fail without a message. | `result = 0` | `io_FormatInputError` | `io_InitDirectInputMouse.c:142` |
| 10 | Keyboard configured | step |  | Devices acquired | Mouse and keyboard now belong to the game and the player's input is read. | `result = 1` | `io_AcquireMouse` `io_BuildKeyTranslateTable` | `io_InitDirectInputMouse.c:153` |
| 11 | Devices acquired | focus-lost | `activated` | Devices released | The player switched to another program: the devices and sound drivers are released, the game timer is paused and the window is moved to the bottom. |  | `io_AcquireKeyboard` `io_AcquireMouse` `msx_ReleaseAllDrivers` `SetWindowPos` | `main_WindowProc.c:240` |
| 12 | Devices acquired | focus-lost |  | Devices acquired | Before main_OpenEngine has set main_WindowActivated, a deactivation only marks the window minimized and moves it to the bottom; the devices stay acquired. |  | `SetWindowPos` | `main_WindowProc.c:238` |
| 13 | Devices released | focus-gained |  | Devices acquired | The player came back. If the 3D device was lost the client waits for it and rebuilds its buffers, then the timer resumes, the sound drivers and both input devices are acquired again. |  | `d3_TestCooperativeLevel` `msx_ReacquireAllWaveDrivers` `io_AcquireKeyboard` `io_AcquireMouse` | `main_WindowProc.c:228` |
| 14 | Devices acquired | focus-gained |  | Devices acquired | Activation while the devices are already held changes nothing. |  |  | `main_WindowProc.c:193` |
| 15 | Devices released | focus-lost |  | Devices released | A repeated deactivation changes nothing. |  |  | `main_WindowProc.c:234` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Next setup call | The next call of the input start-up sequence runs. |
| `focus-lost` | Window deactivated | The player switched to another program, so the game loses the mouse and keyboard devices. |
| `focus-gained` | Window activated | The player returned to the game window and the devices are acquired again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ok` | input | bool | 1 |  | The DirectInput call of the current step succeeded. |
| `flags` | input | int | 0 |  | Third argument, stored as io_MouseAcquireFlags. Mask 2 selects the mouse cooperative level 0xa instead of 5, mask 1 the keyboard level 0x15 instead of 0xa; mask 4 is read later by io_PollMouseInput (follow the Windows cursor). |
| `activated` | input | bool | 1 |  | main_WindowActivated, set to 1 once by main_OpenEngine. Before that, focus changes do not touch the devices. |
| `result` | output | int | -1 |  | Return value of io_InitDirectInputMouse. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_InitDirectInputMouse` | C source | RELOC | GOLDTL `0x00411820` | [`io_InitDirectInputMouse.c`](../../../../src/Develop/DieGildeAddOn/game/io_InitDirectInputMouse.c) |
| `io_AcquireKeyboard` | C source | RELOC | GOLDTL `0x004117c0` | [`io_AcquireKeyboard.c`](../../../../src/Develop/DieGildeAddOn/game/io_AcquireKeyboard.c) |
| `io_AcquireMouse` | C source | RELOC | GOLDTL `0x004117f0` | [`io_AcquireMouse.c`](../../../../src/Develop/DieGildeAddOn/game/io_AcquireMouse.c) |
| `main_WindowProc` | C source | RELOC | GOLDTL `0x00538250` | [`main_WindowProc.c`](../../../../src/Develop/DieGildeAddOn/game/main_WindowProc.c) |

## Notes

- io_InitDirectInputMouse: GOLD 0x00410770, GOLDDE 0x00410770, GOLDTL 0x00411820 and GOLDDETL 0x00410480, 733 bytes in GOLD and GOLDDE, 738 bytes in GOLDTL and GOLDDETL.
- In the reconstructed helpers the names are crossed: io_AcquireKeyboard acquires or unacquires the object stored in io_MouseDevice and io_AcquireMouse the one in io_KeyboardDevice. Both are always called as a pair, so the effect is the same.
- No release of the DirectInput objects is part of these files; shutdown is outside this slice.
- The cooperative level constants are passed as numbers. In the DirectInput headers 5 is exclusive foreground, 0xa is non-exclusive background and 0x15 adds the no-Windows-key bit to exclusive foreground.
