# DirectInput mouse event dispatch

Generated from [`data/app/app-io-mouse-event-dispatch.json`](../../data/app/app-io-mouse-event-dispatch.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Per-frame input polling order](app-io-input-frame-poll.md)

io_PollMouseInput reads buffered DirectInput mouse events one at a time and switches on the data offset: 0 and 4 are X and Y movement, 8 is the wheel, 12, 13 and 14 are the three buttons. Before each event the one-shot edge fields of the device-side state are cleared, so every event stands alone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-mouse-event-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![DirectInput mouse event dispatch](../../svg/app/app-io-mouse-event-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Fetch next event" as s0
    state "X movement" as s1
    state "Y movement" as s2
    state "Wheel" as s3
    state "Button 0 (left)" as s4
    state "Button 1 (right)" as s5
    state "Button 2 (middle)" as s6
    state "Other offset" as s7
    state "Buffer empty" as s8
    [*] --> s0
    s0 --> s1: event [ofs == 0]
    s0 --> s2: event [ofs == 4]
    s0 --> s3: event [ofs == 8]
    s0 --> s4: event [ofs == 12]
    s0 --> s5: event [ofs == 13]
    s0 --> s6: event [ofs == 14]
    s0 --> s7: event
    s1 --> s0: handled
    s2 --> s0: handled
    s3 --> s0: handled
    s4 --> s0: handled
    s5 --> s0: handled
    s6 --> s0: handled
    s7 --> s0: handled
    s0 --> s8: buffer-empty
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Fetch next event |  | initial | The edge fields (released and pressed of all three buttons, the left double-click field 7, wheel up and down) are zeroed, then one event is requested from the mouse device. |  |
| X movement | `0` | normal | The cursor moves horizontally by the scaled delta. |  |
| Y movement | `4` | normal | The cursor moves vertically by the scaled delta. |  |
| Wheel | `8` | normal | The wheel turned. A positive value sets the flag at index 17, a negative one the flag at index 16. Which consumers read them is outside this function. |  |
| Button 0 (left) | `12` | normal | Left button changed. Down sets held and, unless the right-drag latch is set, the pressed edge. Up sets the released edge. |  |
| Button 1 (right) | `13` | normal | Right button changed. Down sets held and pressed, up sets released. |  |
| Button 2 (middle) | `14` | normal | Middle button changed. Down sets held and pressed, up sets released. |  |
| Other offset |  | normal | Events for other device objects are skipped. |  |
| Buffer empty |  | final | All events are applied; clamping and the final click-state update follow. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Fetch next event | event | `ofs == 0` | X movement | Horizontal mouse movement arrived. | `events++` |  | `io_PollMouseInput.c:469` |
| 1 | Fetch next event | event | `ofs == 4` | Y movement | Vertical mouse movement arrived. | `events++` |  | `io_PollMouseInput.c:474` |
| 2 | Fetch next event | event | `ofs == 8` | Wheel | The wheel was turned; the click state is updated so the wheel flags get queued. | `events++` | `io_UpdateMouseClickState` | `io_PollMouseInput.c:479` |
| 3 | Fetch next event | event | `ofs == 12` | Button 0 (left) | The left button went down or up. | `events++` | `io_SwapMouseButtons` `io_UpdateMouseClickState` | `io_PollMouseInput.c:492` |
| 4 | Fetch next event | event | `ofs == 13` | Button 1 (right) | The right button went down or up. | `events++` | `io_SwapMouseButtons` `io_UpdateMouseClickState` | `io_PollMouseInput.c:510` |
| 5 | Fetch next event | event | `ofs == 14` | Button 2 (middle) | The middle button went down or up. | `events++` | `io_SwapMouseButtons` `io_UpdateMouseClickState` | `io_PollMouseInput.c:526` |
| 6 | Fetch next event | event |  | Other offset | An event the game has no use for. | `events++` |  | `io_PollMouseInput.c:468` |
| 7 | X movement | handled |  | Fetch next event | Position updated; movement does not run the click detectors. |  |  | `io_PollMouseInput.c:473` |
| 8 | Y movement | handled |  | Fetch next event | Position updated; movement does not run the click detectors. |  |  | `io_PollMouseInput.c:478` |
| 9 | Wheel | handled |  | Fetch next event | Wheel total and wheel flags updated. |  |  | `io_PollMouseInput.c:491` |
| 10 | Button 0 (left) | handled |  | Fetch next event | With the swap flag set the left and right fields are exchanged before the click detectors run. |  |  | `io_PollMouseInput.c:509` |
| 11 | Button 1 (right) | handled |  | Fetch next event | With the swap flag set the left and right fields are exchanged before the click detectors run. |  |  | `io_PollMouseInput.c:525` |
| 12 | Button 2 (middle) | handled |  | Fetch next event | The middle button fields are updated; the swap does not touch them. |  |  | `io_PollMouseInput.c:541` |
| 13 | Other offset | handled |  | Fetch next event | The event changed nothing and the next one is read. |  |  | `io_PollMouseInput.c:542` |
| 14 | Fetch next event | buffer-empty |  | Buffer empty | GetDeviceData failed or returned no event, which ends the loop. |  |  | `io_PollMouseInput.c:466` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `event` | GetDeviceData returned an event | DirectInput delivered one buffered mouse event: a movement on one axis or a button change. |
| `handled` | Case done | The event was applied to the mouse state. |
| `buffer-empty` | No more events | All buffered mouse events of this poll were processed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ofs` | input | int | 12 | 0 = X axis, 4 = Y axis, 8 = wheel, 12 = button 0, 13 = button 1, 14 = button 2 | Offset field of the DirectInput event: it names the axis or button the event is about. |
| `down` | input | bool | 1 |  | Bit 0x80 of ev.dwData for button events. |
| `delta` | input | int | 1 |  | ev.dwData for axis events, scaled by the mouse speed value at 0x6772b8 divided by 256. |
| `swap` | input | bool | 0 |  | io_SwapMouseButtonsFlag: left-handed mouse. |
| `events` | output | int | 0 |  | Events handled in this poll. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_PollMouseInput` | C source | RELOC | GOLDTL `0x00411fe0` | [`io_PollMouseInput.c`](../../../../src/Develop/DieGildeAddOn/game/io_PollMouseInput.c) |
| `io_SwapMouseButtons` | C source | RELOC | GOLDTL `0x00411f90` | [`io_SwapMouseButtons.c`](../../../../src/Develop/DieGildeAddOn/game/io_SwapMouseButtons.c) |

## Notes

- RELOC in all three client editions (GoldTL 0x411fe0, GoldDETL 0x410c40, Gold 0x410f20). Gold uses its own globals and a mouse sensitivity level instead of the scale at 0x6772b8.
- The function returns at once when io_MouseDevice is null.
- Field indices refer to the 19-int state at io_ActiveInputState (0x14ce920): 3 left released, 4 left held, 6 left pressed, 8 right released, 9 right held, 11 right pressed, 12 middle released, 13 middle held, 15 middle pressed, 16 and 17 wheel.
- io_SwapMouseButtons exchanges fields 3 with 8 and 6 with 11 when io_SwapMouseButtonsFlag is set. The held fields 4 and 9 are not exchanged in that function.
