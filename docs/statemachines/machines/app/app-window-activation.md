# Window focus and device recovery

Generated from [`data/app/app-window-activation.json`](../../data/app/app-window-activation.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Main window message dispatch (main_WindowProc)](app-window-messages.md)

Tracks whether the game window has the focus (main_WindowMinimized, 1 while the game is in the background). Losing the focus releases keyboard, mouse and audio, pauses the game timer and pushes the window to the back. Getting it back waits for the Direct3D device, rebuilds device objects if needed, and resumes input, audio and the timer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-window-activation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Window focus and device recovery](../../svg/app/app-window-activation.svg)

```mermaid
stateDiagram-v2
    state "In the foreground" as s0
    state "In the background" as s1
    state "Waiting for the 3D device" as s2
    state "Rebuilding device objects" as s3
    [*] --> s0
    s0 --> s0: activate
    s1 --> s0: activate [!engine_up]
    s1 --> s0: activate [coop == 0 || coop == 1]
    s1 --> s3: activate [coop == 2]
    s1 --> s2: activate
    s2 --> s3: poll [coop == 2]
    s2 --> s2: poll
    s3 --> s0: poll
    s0 --> s1: deactivate [engine_up]
    s0 --> s1: deactivate
    s1 --> s1: deactivate
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| In the foreground | `0` | initial | The player is looking at the game. Input devices are acquired and the game timer runs. |  |
| In the background | `1` | normal | The player switched away. The game holds no input devices or audio drivers and its timer stands still, so game time does not pass. |  |
| Waiting for the 3D device |  | normal | The graphics device is still lost after the switch back. The window procedure sleeps 250 ms at a time until the device reports 0x88760869, meaning it can be reset. |  |
| Rebuilding device objects |  | normal | All device-bound objects (vertex buffers, back buffer, render-to-surface helper, 2D quad buffer) are released, the device is reset, and they are created again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | In the foreground | activate |  | In the foreground | An activation while already in the foreground is ignored. |  |  | `main_WindowProc.c:193` |
| 1 | In the background | activate | `!engine_up` | In the foreground | The engine is not open yet, so there is nothing to recover; only the flag is cleared. |  |  | `main_WindowProc.c:196` |
| 2 | In the background | activate | `coop == 0 \|\| coop == 1` | In the foreground | The 3D device survived the switch. Audio and input are taken back and the game timer runs again. | `timer_paused = 0`<br>`devices_acquired = 1` | `d3_TestCooperativeLevel` `msx_ReacquireAllWaveDrivers` `io_AcquireKeyboard` `io_AcquireMouse` | `main_WindowProc.c:200` |
| 3 | In the background | activate | `coop == 2` | Rebuilding device objects | The device was lost but can be reset right away. |  | `d3_TestCooperativeLevel` | `main_WindowProc.c:208` |
| 4 | In the background | activate |  | Waiting for the 3D device | The device is lost and cannot be reset yet, typically while another fullscreen program still owns the display. |  | `d3_TestCooperativeLevel` `Sleep` | `main_WindowProc.c:212` |
| 5 | Waiting for the 3D device | poll | `coop == 2` | Rebuilding device objects | The device became resettable. |  | `d3_TestCooperativeLevel` | `main_WindowProc.c:214` |
| 6 | Waiting for the 3D device | poll |  | Waiting for the 3D device | Still not resettable; the window procedure keeps blocking. |  | `Sleep` `d3_TestCooperativeLevel` | `main_WindowProc.c:212` |
| 7 | Rebuilding device objects | poll |  | In the foreground | Device objects are rebuilt, then audio, input and the timer resume and the player can go on playing. | `timer_paused = 0`<br>`devices_acquired = 1` | `d3_ReleaseRenderVertexBuffers` `d3_ReleaseBackBuffer` `d2_OnLostRenderToSurface` `d2_ReleaseQuadVertexBufferThunk` `d3_ResetDeviceObjects` `d2_RebuildQuadVertexBuffer` `d2_ResetRenderToSurface` `d3_AcquireBackBuffer` `d3_CreateRenderVertexBuffers` `msx_ReacquireAllWaveDrivers` `io_AcquireKeyboard` `io_AcquireMouse` | `main_WindowProc.c:216` |
| 8 | In the foreground | deactivate | `engine_up` | In the background | The player switched away: input and audio are released, the game timer stops and the window goes behind all others. | `timer_paused = 1`<br>`devices_acquired = 0` | `io_AcquireKeyboard` `io_AcquireMouse` `msx_ReleaseAllDrivers` `SetWindowPos` | `main_WindowProc.c:239` |
| 9 | In the foreground | deactivate |  | In the background | Focus is lost before the engine is open; only the flag is set and the window is moved back. |  | `SetWindowPos` | `main_WindowProc.c:247` |
| 10 | In the background | deactivate |  | In the background | A second deactivation while already in the background is ignored. |  |  | `main_WindowProc.c:234` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `activate` | WM_ACTIVATEAPP with wParam != 0 | Windows reports that the game window became the active application. |
| `deactivate` | WM_ACTIVATEAPP with wParam == 0 | Windows reports that the player switched to another application. |
| `poll` | Sleep(250) elapsed | A quarter second of waiting passed while the game is in the background. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `engine_up` | input | bool | 1 |  | main_WindowActivated. Set to 1 at the end of main_OpenEngine; before that focus changes only flip the flag. |
| `coop` | input | int | 0 | 0 = 0 (device ok), 1 = E_FAIL, 2 = 0x88760869, 3 = any other error | Result of d3_TestCooperativeLevel(). |
| `timer_paused` | output | bool | 0 |  | tb_TimerPaused. |
| `devices_acquired` | output | bool | 1 |  | Keyboard and mouse are acquired. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_WindowProc` | C source | RELOC | GOLDTL `0x00538250` | [`main_WindowProc.c`](../../../../src/Develop/DieGildeAddOn/game/main_WindowProc.c) |

## Notes

- The source macro D3DERR_DEVICELOST_VALUE is 0x88760869. In the Direct3D 8 headers that value is D3DERR_DEVICENOTRESET, which matches the behaviour (wait until the device can be reset).
- The wait loop runs inside the window procedure, so no frames are drawn and no messages are pumped while it waits.
- In the code the reset and the resume happen in the same call as the activation; the poll event on reset-device only lets the simulator show the step.
- main_RunFrameLoop sets d2_SceneOverlayModalCount to 1 on every frame while main_WindowMinimized is set, so nothing is drawn in the background.
- GOLD (main_WindowProc at 0x005317b0, inside the native ledger row 0x00531780) has no Direct3D device check. On reactivation it loops until dd_RestoreAllSurfacesIfActive succeeds, then, while the byte at 0x00633450 is set, until main_ReturnTrue8000 returns true, then flushes the dirty rectangles, locks the drawing surface, redraws all GUI elements and presents the DirectDraw buffer before it resumes audio, keyboard and mouse. Losing the focus works as in GOLDTL.
