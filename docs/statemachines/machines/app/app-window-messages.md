# Main window message dispatch (main_WindowProc)

Generated from [`data/app/app-window-messages.json`](../../data/app/app-window-messages.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

The window procedure of the game window. It handles close, paint, background erase, application activation, the mouse wheel message, power requests and a private audio message itself and passes everything else to DefWindowProcA. Mouse and keyboard input do not come through here; they are read from DirectInput.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-window-messages)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 9 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Main window message dispatch (main_WindowProc)](../../svg/app/app-window-messages.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for a message" as s0
    state "Close or destroy" as s1
    state "Paint" as s2
    state "Message 0x14" as s3
    state "Application activated or deactivated" as s4
    state "Message 0x20a" as s5
    state "Power request" as s6
    state "Private message 0x7e7" as s7
    state "DefWindowProcA" as s8
    [*] --> s0
    s0 --> s1: message [msg == 2 || msg == 0x10]
    s0 --> s2: message [msg == 0x0f]
    s0 --> s3: message [msg == 0x14]
    s0 --> s4: message [msg == 0x1c]
    s0 --> s5: message [msg == 0x20a]
    s0 --> s6: message [msg == 0x218 && wparam == 0]
    s0 --> s7: message [msg == 0x7e7]
    s0 --> s8: message
    s1 --> s0: handled
    s2 --> s0: handled
    s3 --> s0: handled
    s4 --> s0: handled
    s5 --> s0: handled
    s6 --> s0: handled
    s7 --> s0: handled
    s8 --> s0: handled
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a message |  | initial | The window procedure is not running. |  |
| Close or destroy | `0x02, 0x10` | normal | The player closed the window. PostQuitMessage(0) makes the message pump see WM_QUIT. |  |
| Paint | `0x0f` | normal | Windows asks for a repaint. The game draws by itself every frame, so the request is only marked as done. |  |
| Message 0x14 | `0x14` | normal | Background erase request. The request is marked done and the 2D screen surface is cleared instead. The source macro calls this value WM_GETMINMAXINFO_VALUE; in the Windows headers 0x14 is WM_ERASEBKGND. |  |
| Application activated or deactivated | `0x1c` | normal | The player switched to or away from the game (Alt+Tab, minimize). | [Window focus and device recovery](app-window-activation.md) |
| Message 0x20a | `0x20a` | normal | Mouse wheel message. It is swallowed because the wheel is read from DirectInput. The source macro is WM_MOUSEHWHEEL_VALUE; in the Windows headers 0x20a is WM_MOUSEWHEEL. |  |
| Power request | `0x218` | normal | Windows asks whether the PC may suspend. The game answers no. |  |
| Private message 0x7e7 | `0x7e7` | normal | Posted by the audio code when a wave output driver has to be reacquired; wParam names the driver. |  |
| DefWindowProcA |  | normal | Every other message gets the standard Windows handling. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a message | message | `msg == 2 \|\| msg == 0x10` | Close or destroy | The window is being closed, so the program is asked to end. | `ret = 0` | `PostQuitMessage` | `main_WindowProc.c:171` |
| 1 | Waiting for a message | message | `msg == 0x0f` | Paint | A repaint request is acknowledged without drawing. | `ret = 0` | `ValidateRect` | `main_WindowProc.c:174` |
| 2 | Waiting for a message | message | `msg == 0x14` | Message 0x14 | The background is not erased by Windows; the game clears its own surface if it exists. | `ret = 1` | `ValidateRect` `d2_ClearSurface` | `main_WindowProc.c:177` |
| 3 | Waiting for a message | message | `msg == 0x1c` | Application activated or deactivated | Focus changed; devices, audio and the game timer follow the new focus state. | `ret = 0` |  | `main_WindowProc.c:182` |
| 4 | Waiting for a message | message | `msg == 0x20a` | Message 0x20a | The wheel message is consumed so Windows does not process it. | `ret = 1` | `ValidateRect` | `main_WindowProc.c:245` |
| 5 | Waiting for a message | message | `msg == 0x218 && wparam == 0` | Power request | A suspend query is refused. 0x424D5144 is BROADCAST_QUERY_DENY. | `ret = 0x424d5144` |  | `main_WindowProc.c:248` |
| 6 | Waiting for a message | message | `msg == 0x7e7` | Private message 0x7e7 | One audio driver is taken back after another program released it. | `ret = 0` | `msx_ReacquireWaveDriver` | `main_WindowProc.c:254` |
| 7 | Waiting for a message | message |  | DefWindowProcA | Unhandled messages, and power messages other than the suspend query, go to Windows. |  | `DefWindowProcA` | `main_WindowProc.c:252` |
| 8 | Close or destroy | handled |  | Waiting for a message | The program is on its way to end, and Windows is told the message was handled (0). |  |  | `main_WindowProc.c:172` |
| 9 | Paint | handled |  | Waiting for a message | Nothing had to be redrawn, and Windows is told the message was handled (0). |  |  | `main_WindowProc.c:175` |
| 10 | Message 0x14 | handled |  | Waiting for a message | Windows is told that the background is already erased (1), so it does not paint over the game picture. |  |  | `main_WindowProc.c:181` |
| 11 | Application activated or deactivated | handled |  | Waiting for a message | The game has adapted to gaining or losing the focus, and Windows is told the message was handled (0). |  |  | `main_WindowProc.c:227` |
| 12 | Message 0x20a | handled |  | Waiting for a message | The wheel message is used up and Windows is told so (1). |  |  | `main_WindowProc.c:246` |
| 13 | Power request | handled |  | Waiting for a message | The PC is kept from suspending while the game runs: Windows gets the deny value. |  |  | `main_WindowProc.c:249` |
| 14 | Private message 0x7e7 | handled |  | Waiting for a message | The sound driver has been dealt with, and Windows is told the message was handled (0). |  |  | `main_WindowProc.c:255` |
| 15 | DefWindowProcA | handled |  | Waiting for a message | Windows has handled the message itself; the result of DefWindowProcA is passed on. |  |  | `main_WindowProc.c:252` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `message` | Window message arrives | Windows delivers a message to the main game window. |
| `handled` | Handler returns | The handler for the message finished and control returns to Windows. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `msg` | input | int | 28 | 2 = WM_DESTROY, 15 = WM_PAINT (0x0f), 16 = WM_CLOSE (0x10), 20 = 0x14, 28 = WM_ACTIVATEAPP (0x1c), 522 = 0x20a, 536 = WM_POWERBROADCAST (0x218), 2023 = private 0x7e7 | Windows message number passed to the window procedure. |
| `wparam` | input | int | 1 |  | First message parameter; its meaning depends on the message. |
| `ret` | output | int | 0 |  | Value returned to Windows, when the code sets one. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_WindowProc` | C source | RELOC | GOLDTL `0x00538250` | [`main_WindowProc.c`](../../../../src/Develop/DieGildeAddOn/game/main_WindowProc.c) |

## Sub-machines

- [Window focus and device recovery](app-window-activation.md): Tracks whether the game window has the focus (main_WindowMinimized, 1 while the game is in the background). Losing the focus releases keyboard, mouse and audio, pauses the game timer and pushes the window to the back. Getting it back waits for the Direct3D device, rebuilds device objects if needed, and resumes input, audio and the timer.

## Notes

- GoldTL 0x538250 and GoldDETL 0x51fb20 are RELOC. The file has no Gold address; GOLD has the function at 0x005317b0, inside the native ledger row 0x00531780, with the same message switch. Its WM_ERASEBKGND (0x14) copies the back surface to the screen when both surfaces exist instead of clearing a surface, and its WM_ACTIVATEAPP restores DirectDraw surfaces instead of resetting the Direct3D device (see app-window-activation).
- Message names for 0x14 and 0x20a follow the standard Windows headers; the source macros use other names and the binary compares the numbers only.
