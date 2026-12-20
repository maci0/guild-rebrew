# Per-frame input polling order

Generated from [`data/app/app-io-input-frame-poll.json`](../../data/app/app-io-input-frame-poll.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

Order in which one frame reads input. At the start of the frame the oldest queued mouse snapshot becomes the frame's mouse state and the keyboard buffer is drained. Near the end of the frame the DirectInput mouse buffer is drained event by event; each button or wheel event updates the click detectors, and changed states are queued as snapshots for later frames. So game code always sees one consistent mouse state per frame and no click is lost when several happen within one frame.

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
| 0 | Between polls | frame-start |  | Take queued mouse snapshot | A new frame begins and fixes the mouse state it will work with. |  | `main_PumpWindowMessages` `io_PopQueuedInputState` | `main_RunFrameLoop.c:219` |
| 1 | Take queued mouse snapshot | step |  | Drain keyboard buffer | The keys pressed since the last frame are read next. io_PopQueuedInputState always ends by polling the keyboard, whether or not a mouse snapshot was found. |  | `io_PollKeyboardInput` | `client_state.c:88` |
| 2 | Drain keyboard buffer | step |  | Frame runs | Input for this frame is complete. |  |  | `main_RunFrameLoop.c:220` |
| 3 | Frame runs | step |  | Drain mouse buffer | After drawing, the mouse device is read so the next frame has fresh data. |  | `io_PollMouseInput` | `main_RunFrameLoop.c:474` |
| 4 | Drain mouse buffer | step | `!mouse_device` | Between polls | Without a DirectInput mouse the poll only clears the movement deltas and returns: no clamping, no Windows cursor and no click update. | `frames++` |  | `io_PollMouseInput.c:249` |
| 5 | Drain mouse buffer | step | `more_events` | Drain mouse buffer | Another buffered event is applied. Button and wheel events run the click detectors at once, so each event can produce its own snapshot. |  | `io_SwapMouseButtons` `io_UpdateMouseClickState` | `io_PollMouseInput.c:262` |
| 6 | Drain mouse buffer | step |  | Clamp and follow the Windows cursor | All mouse events since the last frame have been applied; the device buffer is empty. |  |  | `io_PollMouseInput.c:344` |
| 7 | Clamp and follow the Windows cursor | step | `acquire_flags4 && !os_cursor` | Update click detectors | Relative mode: the movement of the Windows cursor is added to the game cursor and the Windows cursor is put back where the game cursor was. |  | `GetCursorPos` `ScreenToClient` `ClientToScreen` `SetCursorPos` `io_UpdateMouseClickState` | `io_PollMouseInput.c:360` |
| 8 | Clamp and follow the Windows cursor | step | `acquire_flags4` | Update click detectors | Absolute mode: the game cursor takes the clamped Windows cursor position. |  | `GetCursorPos` `ScreenToClient` `io_UpdateMouseClickState` | `io_PollMouseInput.c:370` |
| 9 | Clamp and follow the Windows cursor | step |  | Update click detectors | The Windows cursor is not followed: the cursor keeps the clamped DirectInput position. |  | `io_UpdateMouseClickState` | `io_PollMouseInput.c:373` |
| 10 | Update click detectors | step |  | Between polls | The poll is finished. In main_RunFrameLoop the menu mouse position d2_MouseX/Y is then copied from the polled state when the Windows cursor is used. | `frames++` |  | `main_RunFrameLoop.c:475` |
| 11 | Between polls | reset |  | Between polls | A caller wants input to start clean: mouse and keyboard are polled once and the published cursor is overwritten with the polled one, skipping the queue. |  | `io_PollMouseInput` `io_PollKeyboardInput` | `client_state.c:40` |
| 12 | Between polls | immediate-poll |  | Between polls | Alternative poll that reads the instantaneous mouse state (GetDeviceState) instead of buffered events, writes cursor position and the left button held flag straight into the published state, sets CursorOsBypass and moves the Windows cursor there. No caller of it exists in the reconstructed sources. |  | `io_FormatInputError` `ClientToScreen` `SetCursorPos` | `io_PollDirectInputMouse.c:49` |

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
| `io_PopQueuedInputState` | C source | RELOC | GOLDTL `0x00412630` | [`client_state.c`](../../../../src/Develop/DieGildeAddOn/game/client_state.c) |
| `io_PollKeyboardInput` | C source | RELOC | GOLDTL `0x004124b0` | [`io_PollKeyboardInput.c`](../../../../src/Develop/DieGildeAddOn/game/io_PollKeyboardInput.c) |
| `io_PollMouseInput` | C source | RELOC | GOLDTL `0x00411fe0` | [`io_PollMouseInput.c`](../../../../src/Develop/DieGildeAddOn/game/io_PollMouseInput.c) |
| `io_UpdateMouseClickState` | native disassembly | RELOC | GOLDTL `0x00411b80` | [`io_UpdateMouseClickState.c`](../../../../src/Develop/DieGildeAddOn/game/io_UpdateMouseClickState.c) |
| `io_ResetInputToCursor` | C source | RELOC | GOLDTL `0x00412610` | [`client_state.c`](../../../../src/Develop/DieGildeAddOn/game/client_state.c) |
| `io_SetMouseCursorPos` | C source | RELOC | GOLDTL `0x004125c0` | [`client_state.c`](../../../../src/Develop/DieGildeAddOn/game/client_state.c) |
| `io_PollDirectInputMouse` | C source | RELOC | GOLDTL `0x004123a0` | [`io_PollDirectInputMouse.c`](../../../../src/Develop/DieGildeAddOn/game/io_PollDirectInputMouse.c) |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |

## Sub-machines

- [DirectInput device setup and acquisition](app-io-directinput-devices.md): io_InitDirectInputMouse creates the DirectInput object and the mouse and keyboard devices in a fixed order. Any failing step ends the setup with return value 0. Afterwards the devices are released and taken back whenever the game window loses and regains the focus.
- [DirectInput mouse event dispatch](app-io-mouse-event-dispatch.md): io_PollMouseInput reads buffered DirectInput mouse events one at a time and switches on the data offset: 0 and 4 are X and Y movement, 8 is the wheel, 12, 13 and 14 are the three buttons. Before each event the one-shot edge fields of the device-side state are cleared, so every event stands alone.
- [Keyboard poll and key repeat](app-io-keyboard-repeat.md): io_PollKeyboardInput drains the buffered DirectInput keyboard events, keeps a key-down table, and reports at most one key per frame in io_LastKeyScancode. A key that stays down is reported again by the game's own repeat timer: first after 15 timer ticks, then every 6 ticks, measured with tb_TimerTicks.
- [Left button click, double click and drag detector](app-io-mouse-left-click.md): Turns the raw left button state into what the game reacts to. A release counts as a click only if the button was down for at most 15 ticks and the cursor stayed within 3 pixels of the press point; otherwise the press becomes a drag and its release is swallowed. A second click within 0x28 (40) ticks of the first becomes a double click.
- [Queued mouse snapshots](app-io-input-snapshot-queue.md): A table of 32 mouse state records (0x4c bytes each, base 0x14ce980, pending flag at +0x48). io_UpdateMouseClickState appends a copy of the device-side state whenever a button, click, drag or wheel field differs from the last published copy. io_PopQueuedInputState hands the oldest record to the game once per frame. New records go behind the highest pending slot and slot 0 is never written, so at most 31 records wait.
- [Right and middle button click or drag detector](app-io-mouse-secondary-button.md): The right and the middle button share one pattern in io_UpdateMouseClickState. An update while the button is down that finds the press older than 15 ticks or the cursor more than 3 pixels away sets a drag latch. For the right button a release without the latch passes through as a right click and a release after a drag is swallowed. The states use the right button fields.

## Notes

- io_UpdateMouseClickState is SIZE_MISMATCH; its part was read from the GoldTL bytes at 0x411b80. The other functions are RELOC in GoldTL.
- Gold names the pop function io_PollInputSnapshots (0x411440, io_PollInputSnapshots.c). It does the same work on Gold addresses.
- io_SetMouseCursorPos writes one position into the polled state, the device state and the published state and, unless CursorOsBypass is set, moves the Windows cursor too.
- io_PollDirectInputMouse exists only in GoldTL (0x4123a0). It reports DirectInput errors as text ("Access to Input Device Lost", "Device not aquired" and others) and sets g_6772c4 (CursorOsBypass) to 1.
