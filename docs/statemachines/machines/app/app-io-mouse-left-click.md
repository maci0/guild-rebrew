# Left button click, double click and drag detector

Generated from [`data/app/app-io-mouse-left-click.json`](../../data/app/app-io-mouse-left-click.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Per-frame input polling order](app-io-input-frame-poll.md)

Turns the raw left button state into what the game reacts to. A release counts as a click only if the button was down for at most 15 ticks and the cursor stayed within 3 pixels of the press point; otherwise the press becomes a drag and its release is swallowed. A second click within 0x28 (40) ticks of the first becomes a double click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-mouse-left-click)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 17 |  |

Reviewed: a second reader compared every transition with the code.

![Left button click, double click and drag detector](../../svg/app/app-io-mouse-left-click.svg)

```mermaid
stateDiagram-v2
    state "Button up, nothing armed" as s0
    state "Down, timing a click" as s1
    state "Dragging" as s2
    state "Clicked once, double click possible" as s3
    state "Down again while armed" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: up [msgbox_pending]
    s0 --> s1: down
    s1 --> s2: tick [now - press_t ＞ 0xf || moved]
    s1 --> s3: up [now - press_t ≤ 0xf && !moved]
    s1 --> s0: up
    s1 --> s1: tick
    s2 --> s0: up
    s2 --> s2: tick
    s3 --> s0: tick [now - arm_t ＞ 0x28]
    s3 --> s3: tick
    s3 --> s4: down
    s4 --> s2: tick [now - press_t ＞ 0xf || moved]
    s4 --> s1: tick [now - arm_t ＞ 0x28]
    s4 --> s4: tick
    s4 --> s0: up [now - arm_t ＜ 0x28 && now - press_t ≤ 0xf && !…]
    s4 --> s3: up [now - press_t ≤ 0xf && !moved]
    s4 --> s0: up
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Button up, nothing armed |  | initial | The left button is up and no earlier click is waiting for a second one. |  |
| Down, timing a click |  | normal | The button is down. If it comes up soon and the mouse did not move, this is a click. |  |
| Dragging |  | normal | The button has been down too long or the mouse moved: the player is dragging, for example to pull a selection box. |  |
| Clicked once, double click possible |  | normal | One click was reported. A second click within 40 ticks turns into a double click. |  |
| Down again while armed |  | normal | The button went down a second time shortly after a click. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | up | `msgbox_pending` | Button up, nothing armed | A message box was just closed with the mouse; the release that follows must not act on what lies under the box. The update also clears the left held field (index 4) and io_MessageBoxClickPending. | `clicked = 0`<br>`dragging = 0`<br>`press_t = 0`<br>`arm_t = -1` |  | `0x00411c15` |
| 1 | Button up, nothing armed | down |  | Down, timing a click | The press point and time are remembered. | `press_t = now`<br>`clicked = 0`<br>`double_click = 0` |  | `0x00411c40` |
| 2 | Down, timing a click | tick | `now - press_t > 0xf \|\| moved` | Dragging | Held longer than 15 ticks or moved more than 3 pixels: no longer a click. | `dragging = 1`<br>`press_t = now`<br>`arm_t = -1` |  | `0x00411beb` |
| 3 | Down, timing a click | up | `now - press_t <= 0xf && !moved` | Clicked once, double click possible | A clean click. It is reported and the double click window opens. | `clicked = 1`<br>`arm_t = now`<br>`press_t = 0` |  | `0x00411ca9` |
| 4 | Down, timing a click | up |  | Button up, nothing armed | The release came too late or too far away; the drag latch is set and cleared in the same update and no click is reported. | `clicked = 0`<br>`dragging = 0`<br>`press_t = 0`<br>`arm_t = -1` |  | `0x00411cbe` |
| 5 | Down, timing a click | tick |  | Down, timing a click | Still within the click limits. |  |  | `0x00411c06` |
| 6 | Dragging | up |  | Button up, nothing armed | The drag ends. Its release is not reported as a click. | `clicked = 0`<br>`dragging = 0`<br>`press_t = 0`<br>`arm_t = -1` |  | `0x00411cbe` |
| 7 | Dragging | tick |  | Dragging | The drag continues; the press timer keeps restarting and has no effect while the latch is set. | `press_t = now` |  | `0x00411c40` |
| 8 | Clicked once, double click possible | tick | `now - arm_t > 0x28` | Button up, nothing armed | Too much time passed; the next click is a single click again. | `arm_t = -1` |  | `0x00411c6d` |
| 9 | Clicked once, double click possible | tick |  | Clicked once, double click possible | Waiting for a possible second click. The click edge itself lasts one update. | `clicked = 0` |  | `0x00411c60` |
| 10 | Clicked once, double click possible | down |  | Down again while armed | The second press of a possible double click. | `press_t = now`<br>`clicked = 0` |  | `0x00411c40` |
| 11 | Down again while armed | tick | `now - press_t > 0xf \|\| moved` | Dragging | The second press turned into a drag, which cancels the double click. | `dragging = 1`<br>`arm_t = -1`<br>`press_t = now` |  | `0x00411beb` |
| 12 | Down again while armed | tick | `now - arm_t > 0x28` | Down, timing a click | The double click window ran out while the button was down. The press time is cleared and restarts at the next update, so this press is treated as a first press. | `arm_t = -1`<br>`press_t = 0` |  | `0x00411c6d` |
| 13 | Down again while armed | tick |  | Down again while armed | Still within both time limits. |  |  | `0x00411c06` |
| 14 | Down again while armed | up | `now - arm_t < 0x28 && now - press_t <= 0xf && !moved` | Button up, nothing armed | Second click in time: a double click is reported instead of a click. | `double_click = 1`<br>`clicked = 0`<br>`arm_t = -1`<br>`press_t = 0` |  | `0x00411c8b` |
| 15 | Down again while armed | up | `now - press_t <= 0xf && !moved` | Clicked once, double click possible | The second release came exactly at the limit of the window, so it counts as a new first click. | `clicked = 1`<br>`arm_t = now`<br>`press_t = 0` |  | `0x00411ca9` |
| 16 | Down again while armed | up |  | Button up, nothing armed | The second press was too long or moved; nothing is reported. | `clicked = 0`<br>`dragging = 0`<br>`press_t = 0`<br>`arm_t = -1` |  | `0x00411cbe` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `down` | Left button goes down | The player presses the left mouse button. |
| `up` | Left button released | The player lets go of the left mouse button. |
| `tick` | Update without button change | A click state update runs while the left button did not change; timers and the drag distance are checked. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `now` | input | int | 0 |  | tb_TimerTicks. |
| `moved` | input | bool | 0 |  | Cursor is more than 3 pixels from the press point in X or Y. |
| `msgbox_pending` | input | bool | 0 |  | io_MessageBoxClickPending (0x6b5c8c): a message box wants the next release swallowed. |
| `press_t` | internal | int | 0 |  | Press time (0x6b5c98), 0 when not timing. |
| `arm_t` | internal | int | -1 |  | Time of the first click (0x6b5cac), -1 when no double click is possible. |
| `clicked` | output | bool | 0 |  | State index 3 after the update: a click is reported (symbol io_LeftButtonClicked). |
| `dragging` | output | bool | 0 |  | State index 5: drag latch (symbol io_LeftButtonDoubleClicked). |
| `double_click` | output | bool | 0 |  | State index 7: double click (symbol io_LeftButtonDragLock). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_UpdateMouseClickState` | native disassembly | RELOC | GOLDTL `0x00411b80` | [`io_UpdateMouseClickState.c`](../../../../src/Develop/DieGildeAddOn/game/io_UpdateMouseClickState.c) |

## Findings

Native code differs from the recovered C source here.

- The Gold branch of the C (REBREW_GOLD, io_UpdateMouseClickState.c:107) clears the press time (0x6310c8) unconditionally after the left button block. Gold native 0x00410ac0 has no such store (0x00410c0a falls through to the right button code), so the press timer survives between calls as modelled here. The GoldTL branch of the C matches native.

## Notes

- Read from the GoldTL bytes at 0x411b80 (the function is SIZE_MISMATCH in all three client editions).
- The repository symbol names for indices 5 and 7 are io_LeftButtonDoubleClicked and io_LeftButtonDragLock. By behaviour index 5 is the drag latch and index 7 the double click; sv_UpdateObjectSelection starts the selection box from index 5.
- The press point (0x6b5ca4, 0x6b5ca8) is shared with the right and middle button detectors, so pressing another button moves the reference point.
- The function does nothing while io_InputSuspended (0x6b5c90) is set.
- A release of the right button after a right drag also clears the left held and left drag fields (0x411d97).
