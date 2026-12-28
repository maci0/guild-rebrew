# Per-frame input polling order

Generated from [`data/app/app-io-input-frame-poll.json`](../../data/app/app-io-input-frame-poll.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

Order in which one frame reads input. At its start the oldest queued mouse snapshot becomes the frame's mouse state and the keyboard buffer is drained. Near its end the DirectInput mouse buffer is drained event by event; each button or wheel event updates the click detectors, and changed states are queued as snapshots for later frames. So game code always sees one consistent mouse state per frame and no click is lost when several happen within one frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-input-frame-poll)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Per-frame input polling order](../../svg/app/app-io-input-frame-poll.svg)

```mermaid
stateDiagram-v2
    state "Between polls" as s0
    state "Take queued mouse snapshot" as s1
    state "Drain keyboard buffer" as s2
    state "Frame runs" as s3
    state "Drain mouse buffer" as s4
    state "Clamp and follow the Windows cursor" as s5
    state "Update click detectors" as s6
    [*] --> s0
    s0 --> s1: frame-start
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s0: step [!mouse_device]
    s4 --> s4: step [more_events]
    s4 --> s5: step
    s5 --> s6: step [acquire_flags4 && !os_cursor]
    s5 --> s6: step [acquire_flags4]
    s5 --> s6: step
    s6 --> s0: step
    s0 --> s0: reset
    s0 --> s0: immediate-poll
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between polls |  | initial | Game code of the current frame reads the published mouse state (io_ActiveCursorX block at 0x14ce8c0) and io_LastKeyScancode. |  |
| Take queued mouse snapshot |  | normal | The one-frame button edges of the last frame are cleared and the oldest queued snapshot, if any, becomes this frame's mouse state. | [Queued mouse snapshots](app-io-input-snapshot-queue.md) |
| Drain keyboard buffer |  | normal | All buffered key events update the key-down table; the last pressed key becomes the key of this frame. | [Keyboard poll and key repeat](app-io-keyboard-repeat.md) |
| Frame runs |  | normal | Simulation, picking and drawing of the frame use the state fixed above. |  |
| Drain mouse buffer |  | normal | Movement, wheel and button events since the last frame are applied to the device-side mouse state at 0x14ce920. | [DirectInput mouse event dispatch](app-io-mouse-event-dispatch.md) |
| Clamp and follow the Windows cursor |  | normal | The cursor is kept inside the allowed screen rectangle. Depending on the cursor mode the game either takes the Windows cursor position or adds the Windows cursor movement and puts the Windows cursor back. |  |
| Update click detectors |  | normal | Clicks, double clicks and drags are derived from the raw button state and a changed state is queued. | [Left button click, double click and drag detector](app-io-mouse-left-click.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between polls | frame-start |  | Take queued mouse snapshot | A new frame begins and fixes the mouse state it will work with. |  | `main_PumpWindowMessages` `ctr_Update` | `main_RunFrameLoop:21` |
| 1 | Take queued mouse snapshot | step |  | Drain keyboard buffer | The keys pressed since the last frame are read next. ctr_Update always ends by polling the keyboard, whether or not a mouse snapshot was found. |  | `ctr_GetKeys` | `ctr_Update:40` |
| 2 | Drain keyboard buffer | step |  | Frame runs | Input for this frame is complete. |  |  | `main_RunFrameLoop:22` |
| 3 | Frame runs | step |  | Drain mouse buffer | After drawing, the mouse device is read so the next frame has fresh data. |  | `ctr_GetMouse` | `main_RunFrameLoop:377` |
| 4 | Drain mouse buffer | step | `!mouse_device` | Between polls | Without a DirectInput mouse the poll only clears the movement deltas and returns: no clamping, no Windows cursor and no click update. | `frames++` |  | `ctr_GetMouse:11` |
| 5 | Drain mouse buffer | step | `more_events` | Drain mouse buffer | Another buffered event is applied. Button and wheel events run the click detectors at once, so each event can produce its own snapshot. |  | `ctr_SwapButtons` `ctr_MouseButtonEvent` | `ctr_GetMouse:24` |
| 6 | Drain mouse buffer | step |  | Clamp and follow the Windows cursor | All mouse events since the last frame have been applied; the device buffer is empty. |  |  | `ctr_GetMouse:110` |
| 7 | Clamp and follow the Windows cursor | step | `acquire_flags4 && !os_cursor` | Update click detectors | Relative mode: the Windows cursor's movement is added to the game cursor and the Windows cursor is put back where the game cursor was. |  | `GetCursorPos` `ScreenToClient` `ClientToScreen` `SetCursorPos` `ctr_MouseButtonEvent` | `ctr_GetMouse:126` |
| 8 | Clamp and follow the Windows cursor | step | `acquire_flags4` | Update click detectors | Absolute mode: the game cursor takes the clamped Windows cursor position. |  | `GetCursorPos` `ScreenToClient` `ctr_MouseButtonEvent` | `ctr_GetMouse:140` |
| 9 | Clamp and follow the Windows cursor | step |  | Update click detectors | The Windows cursor is not followed: the cursor keeps the clamped DirectInput position. |  | `ctr_MouseButtonEvent` | `ctr_GetMouse:144` |
| 10 | Update click detectors | step |  | Between polls | The poll is finished. main_RunFrameLoop then copies the menu mouse position d2_MouseX/Y from the polled state when the Windows cursor is used. | `frames++` |  | `main_RunFrameLoop:378` |
| 11 | Between polls | reset |  | Between polls | A caller wants input to start clean: mouse and keyboard are polled once and the published cursor is overwritten with the polled one, skipping the queue. |  | `ctr_GetMouse` `ctr_GetKeys` | `io_ResetInputToCursor:1` |
| 12 | Between polls | immediate-poll |  | Between polls | Alternative poll that reads the instantaneous mouse state (GetDeviceState) instead of buffered events, writes cursor position and the left button held flag straight into the published state, sets CursorOsBypass and moves the Windows cursor there. The reconstructed sources contain no caller. |  | `Complain` `ClientToScreen` `SetCursorPos` | `io_PollDirectInputMouse:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame-start` | main_RunFrameLoop begins | A new frame begins and the frame loop starts reading the input devices. |
| `step` | Next step | The current polling step is complete and the next one runs. |
| `reset` | io_ResetInputToCursor() | A caller wants input to start clean and calls io_ResetInputToCursor. |
| `immediate-poll` | io_PollDirectInputMouse() | The alternative poll io_PollDirectInputMouse runs, which reads the momentary mouse state instead of buffered events. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `os_cursor` | input | bool | 1 |  | CursorOsBypass. Nonzero means the Windows cursor position is used as the game cursor. |
| `acquire_flags4` | input | bool | 1 |  | io_MouseAcquireFlags mask 4: follow the Windows cursor. |
| `mouse_device` | input | bool | 1 |  | io_MouseDevice is not null (the DirectInput mouse was created). |
| `more_events` | input | bool | 0 |  | GetDeviceData returned another buffered mouse event. |
| `frames` | output | int | 0 |  | Completed polling cycles. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ctr_Update` | C source | EXACT | GOLDTL `0x00412630` | [`controls.c`](../../../../src/Develop/Units/controls/controls.c) |
| `ctr_GetKeys` | C source | EXACT | GOLDTL `0x004124b0` | [`controls.c`](../../../../src/Develop/Units/controls/controls.c) |
| `ctr_GetMouse` | C source | EXACT | GOLDTL `0x00411fe0` | [`controls.c`](../../../../src/Develop/Units/controls/controls.c) |
| `ctr_MouseButtonEvent` | C source | EXACT | GOLDTL `0x00411b80` | [`controls.c`](../../../../src/Develop/Units/controls/controls.c) |
| `io_ResetInputToCursor` | C source | EXACT | GOLDTL `0x00412610` | [`controls.c`](../../../../src/Develop/Units/controls/controls.c) |
| `ctr_SetMouse` | C source | EXACT | GOLDTL `0x004125c0` | [`controls.c`](../../../../src/Develop/Units/controls/controls.c) |
| `io_PollDirectInputMouse` | C source | EXACT | GOLDTL `0x004123a0` | [`controls.c`](../../../../src/Develop/Units/controls/controls.c) |
| `main_RunFrameLoop` | C source | EXACT | GOLDTL `0x005373e0` | [`hud.c`](../../../../src/Develop/DieGildeAddOn/main/hud.c) |

## Sub-machines

- [DirectInput device setup and acquisition](app-io-directinput-devices.md): ctr_Init creates the DirectInput object and the mouse and keyboard devices in a fixed order. Any failing step ends the setup with return value 0. Afterwards the devices are released and taken back whenever the game window loses and regains the focus.
- [DirectInput mouse event dispatch](app-io-mouse-event-dispatch.md): ctr_GetMouse reads buffered DirectInput mouse events one at a time and switches on the data offset: 0 and 4 are X and Y movement, 8 is the wheel, 12, 13 and 14 are the three buttons. Before each event the one-shot edge fields of the device-side state are cleared, so every event stands alone.
- [Keyboard poll and key repeat](app-io-keyboard-repeat.md): ctr_GetKeys drains the buffered DirectInput keyboard events, keeps a key-down table, and reports at most one key per frame in io_LastKeyScancode. The game's own repeat timer reports a held key again: first after 15 timer ticks, then every 6 ticks, measured with tb_TimerTicks.
- [Left button click, double click and drag detector](app-io-mouse-left-click.md): Turns the raw left button state into what the game reacts to. A release counts as a click only if the button was down for at most 15 ticks and the cursor stayed within 3 pixels of the press point; otherwise the press becomes a drag and its release is swallowed. A second click within 0x28 (40) ticks of the first becomes a double click.
- [Queued mouse snapshots](app-io-input-snapshot-queue.md): A table of 32 mouse state records (0x4c bytes each, base 0x14ce980, pending flag at +0x48). ctr_MouseButtonEvent appends a copy of the device-side state whenever a button, click, drag or wheel field differs from the last published copy. ctr_Update hands the oldest record to the game once per frame. New records go behind the highest pending slot and slot 0 is never written, so at most 31 records wait.
- [Right and middle button click or drag detector](app-io-mouse-secondary-button.md): The right and the middle button share one pattern in ctr_MouseButtonEvent. An update while the button is down that finds the press older than 15 ticks or the cursor more than 3 pixels away sets a drag latch. For the right button a release without the latch passes through as a right click and a release after a drag is swallowed. The states use the right button fields.

## Notes

- The part in ctr_MouseButtonEvent was read from the GoldTL bytes at 0x411b80. The other functions are RELOC in GoldTL.
- ctr_Update: GOLD 0x00411440, GOLDDE 0x00411440, GOLDTL 0x00412630 and GOLDDETL 0x00411160.
- ctr_SetMouse writes one position into the polled state, the device state and the published state and, unless CursorOsBypass is set, moves the Windows cursor too.
- io_PollDirectInputMouse exists only in GoldTL (0x4123a0). It reports DirectInput errors as text ("Access to Input Device Lost", "Device not aquired" and others) and sets CursorOsBypass to 1.
