# Right and middle button click or drag detector

Generated from [`data/app/app-io-mouse-secondary-button.json`](../../data/app/app-io-mouse-secondary-button.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Per-frame input polling order](app-io-input-frame-poll.md)

The right and the middle button share one pattern in io_UpdateMouseClickState. An update while the button is down that finds the press older than 15 ticks or the cursor more than 3 pixels away sets a drag latch. For the right button a release without the latch passes through as a right click and a release after a drag is swallowed. The states use the right button fields.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-mouse-secondary-button)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Right and middle button click or drag detector](../../svg/app/app-io-mouse-secondary-button.svg)

```mermaid
stateDiagram-v2
    state "Button up" as s0
    state "Down, timing a click" as s1
    state "Drag latch set" as s2
    [*] --> s0
    s0 --> s1: down
    s1 --> s2: tick [now - t0 ＞ 0xf || moved]
    s1 --> s1: tick
    s1 --> s0: up
    s2 --> s2: tick
    s2 --> s0: up
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Button up |  | initial | The button is not pressed. |  |
| Down, timing a click |  | normal | The button is down and may still become a right click, which the game uses to cancel a selection or close a dialog. |  |
| Drag latch set |  | normal | The button is being held. What a right drag does to the camera is decided outside this function; hover and picking are switched off in the frame loop while the latch is set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Button up | down |  | Down, timing a click | The press point and time are remembered. | `t0 = now`<br>`released = 0` |  | `io_UpdateMouseClickState.c:97` |
| 1 | Down, timing a click | tick | `now - t0 > 0xf \|\| moved` | Drag latch set | Held too long or moved: this is a drag, not a click. | `drag = 1`<br>`t0 = 0` |  | `io_UpdateMouseClickState.c:104` |
| 2 | Down, timing a click | tick |  | Down, timing a click | Still within the click limits. |  |  | `io_UpdateMouseClickState.c:101` |
| 3 | Down, timing a click | up |  | Button up | Without the drag latch the release is reported as a right click. Time and distance are not checked on the release itself (the held flag is already clear), so only an earlier update while the button was down can turn a press into a drag. | `released = 1`<br>`t0 = 0` |  | `io_UpdateMouseClickState.c:121` |
| 4 | Drag latch set | tick |  | Drag latch set | The player still holds the button; the drag goes on. |  |  | `io_UpdateMouseClickState.c:101` |
| 5 | Drag latch set | up |  | Button up | The drag ends. The release is swallowed, and the left held and left drag fields are cleared with it. | `released = 0`<br>`drag = 0`<br>`t0 = 0` |  | `io_UpdateMouseClickState.c:116` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `down` | Button goes down | The player presses the right or middle mouse button. |
| `up` | Button released | The player lets go of the right or middle mouse button. |
| `tick` | Update without button change | A click state update runs while the button did not change; the drag distance is checked. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `now` | input | int | 0 |  | tb_TimerTicks. |
| `moved` | input | bool | 0 |  | Cursor is more than 3 pixels from the press point. |
| `t0` | internal | int | 0 |  | Press time (right 0x6b5c9c, middle 0x6b5ca0). |
| `released` | output | bool | 0 |  | State index 8: right release reported (symbol io_RightButtonReleased). |
| `drag` | output | bool | 0 |  | State index 10: right drag latch (symbol io_MiddleButtonHeld). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_UpdateMouseClickState` | C source | RELOC | GOLDTL `0x00411b80` | [`io_UpdateMouseClickState.c`](../../../../src/Develop/DieGildeAddOn/game/io_UpdateMouseClickState.c) |

## Notes

- Read from the GoldTL bytes at 0x411cd0 to 0x411da9 (right) and 0x411da9 to 0x411e7e (middle).
- io_PollMouseInput sets the held and released fields before each call and calls this function for wheel and button events and once after the event loop, not for cursor movement events, so a press that moves and is released within one poll still counts as a click.
- Middle button differences: fields 12 (released), 13 (held), 14 (drag), timer 0x6b5ca0. Its release field is always cleared by this function (0x411e61), with or without a drag, so the game never sees a middle click edge from here.
- While the latch is set and the button stays down the timer restarts on each update without further effect.
- The repository symbol for index 10 is io_MiddleButtonHeld although the field is written from the right button. main_RunFrameLoop tests it to skip hover handling.
- The press point globals are shared with the left button detector.
