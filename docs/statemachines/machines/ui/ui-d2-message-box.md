# Modal message box

Generated from [`data/ui/ui-d2-message-box.json`](../../data/ui/ui-d2-message-box.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Generic modal message box. The flag word picks the form, the frame mask, an optional progress gauge and an optional timeout. Button action 2 returns 1, button action 1 returns 0, a right click closes with the current result. A global lock stops a second box from opening while one runs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-message-box)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 |  |

Not yet reviewed by a second reader.

![Modal message box](../../svg/ui/ui-d2-message-box.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Lock check" as s1
    state "Box loop" as s2
    state "Closed" as s3
    state "Refused, returns 0" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [locked]
    s1 --> s2
    s2 --> s2: button-yes
    s2 --> s2: button-no
    s2 --> s2: right-click
    s2 --> s2: timeout [flags & 4]
    s2 --> s2: timeout
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Lock check |  | choice | The game makes sure no other message box is already on screen. | [Message box reentry lock](ui-d2-message-box-active-lock.md) |
| Box loop |  | normal | The player sees the message and its buttons. Game input behind it is blocked. All controls of the window except type 0x40 are in one radio group, updated every frame. With flag 0x80 a gauge shows elapsed ticks out of 0x1f4. |  |
| Closed |  | final | The box is gone and the caller receives the answer: 1 for yes or OK, 0 otherwise. Lock cleared, radio group cleared, form destroyed, returns n. |  |
| Refused, returns 0 |  | final | Another message box was already open, so this one was dropped and counts as answered with 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Lock check | Some part of the game wants to show a message or ask a yes or no question. | `result = 0`<br>`layout = 0`<br>`close_requested = 0` |  | `d2_RunMessageBox.c:56` |
| 1 | Lock check | automatic | `locked` | Refused, returns 0 | A message box is already running. The new request is ignored. |  |  | `d2_RunMessageBox.c:59` |
| 2 | Lock check | automatic |  | Box loop | The box opens in the size the caller asked for and takes the lock. | `layout = (flags & 2) ? 2 : (flags & 0x10) ? 3 : (flags & 0x20) ? 4 : 1` | `d2_LoadForm` `io_AppendText` `d2_CenterDialogWindows` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_AddWindowValueGauge` | `d2_RunMessageBox.c:63` |
| 3 | Box loop | button-yes |  | Box loop | The player presses the yes or OK button. | `result = 1`<br>`close_requested = 1` |  | `d2_RunMessageBox.c:114` |
| 4 | Box loop | button-no |  | Box loop | The player presses the no or cancel button. | `result = 0`<br>`close_requested = 1` |  | `d2_RunMessageBox.c:109` |
| 5 | Box loop | right-click |  | Box loop | The player right clicks. The box closes with whatever answer was set so far, normally 0. | `close_requested = 1` |  | `d2_RunMessageBox.c:118` |
| 6 | Box loop | timeout | `flags & 4` | Box loop | A timed box has been up for 0x1f4 game ticks and closes by itself. | `close_requested = 1` |  | `d2_RunMessageBox.c:124` |
| 7 | Box loop | timeout |  | Box loop | Time passes on a box without the timeout flag. It stays open. Without flag 4 the elapsed time only moves the gauge. |  |  | `d2_RunMessageBox.c:123` |
| 8 | Box loop | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_ClearRadioGroup` `d2_DestroyForm` | `d2_RunMessageBox.c:129` |
| 9 | Box loop | frame |  | Box loop | A frame passes. The button highlight is updated and a timed box advances its progress bar. |  | `d2_UpdateRadioGroup` `d2_BringFormToFront` `d2_SetElementValue` | `d2_RunMessageBox.c:102` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunMessageBox(text, flags) | The game calls this function to open the screen. |
| `button-yes` | Button action 2 | The player presses the confirming button. |
| `button-no` | Button action 1 | The player presses the rejecting button. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `timeout` | gm_GameTicks passes start + 0x1f4 | Only acts with flag 4. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. One pass of the modal frame loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `locked` | input | bool | 0 |  | d2_RunMsgBoxActiveLock is already set by an outer call. |
| `flags` | input | int | 0 | 0..255 | Second argument. 2 autosize, 0x10 big, 0x20 very big, 8 wait mask 0x717c6, 0x80 gauge, 4 timeout, 0x40 bring to front each frame. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `layout` | output | int | 0 | 0 = none, 1 = misc\Messagebox, 2 = misc\Messagebox_Autosize, 3 = misc\Messagebox_BIG, 4 = misc\Messagebox_VERY_BIG | Form loaded. |
| `result` | output | int | 0 |  | Return value n. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunMessageBox` | C source | RELOC | GOLDTL `0x00526660` | [`d2_RunMessageBox.c`](../../../../src/Develop/Units/d2.v1/d2_RunMessageBox.c) |

## Sub-machines

- [Message box reentry lock](ui-d2-message-box-active-lock.md): The global d2_RunMsgBoxActiveLock. d2_RunMessageBox sets it after loading its form and clears it when its loop ends. A call made while it is set returns 0 at once.

## Notes

- The frame mask is main_LoopFlags without bits 0x38, or 0x717c6 with flag 8.
- Only GOLDTL and GOLDDETL addresses exist for this function.
