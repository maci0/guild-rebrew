# Message filter dialog

Generated from [`data/ui/ui-d2-message-filter-dialog.json`](../../data/ui/ui-d2-message-filter-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog with nine check boxes for message types 0x605 to 0x60d. A right click or the Escape key closes it and writes every box to d2_ToggleMessageFilterFlag.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-message-filter-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 5 |  |

Not yet reviewed by a second reader.

![Message filter dialog](../../svg/ui/ui-d2-message-filter-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s1: key-escape
    s1 --> s2: frame [close_requested]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Dialog loop |  | normal | The player ticks which of nine message categories should be shown. Form menu\messagefilter, frame mask 0x677c7. Each box starts checked when d2_IsPrivilegeMessageEnabled(id) is 0. |  |
| Closed |  | final | The filter dialog is gone. d2_DestroyForm. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The player opens the message filter from the options. | `applied = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_AddElementToWindow` `d2_SetControlText` `d2_IsPrivilegeMessageEnabled` | `d2_RunMessageFilterDialog.c:32` |
| 1 | Dialog loop | right-click |  | Dialog loop | The player right clicks. The nine check boxes are saved as the new message filter. | `close_requested = 1`<br>`applied = 1` | `d2_ToggleMessageFilterFlag` | `d2_RunMessageFilterDialog.c:48` |
| 2 | Dialog loop | key-escape |  | Dialog loop | The player presses Escape. The nine check boxes are saved as the new message filter. | `close_requested = 1`<br>`applied = 1` | `d2_ToggleMessageFilterFlag` | `d2_RunMessageFilterDialog.c:48` |
| 3 | Dialog loop | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_DestroyForm` | `d2_RunMessageFilterDialog.c:55` |
| 4 | Dialog loop | frame |  | Dialog loop | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunMessageFilterDialog.c:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunMessageFilterDialog() | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `key-escape` | Key scancode 1 | The player presses the Escape key. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. One pass of the modal frame loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `applied` | output | bool | 0 |  | The nine filter flags were written. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunMessageFilterDialog` | C source | RELOC | GOLDTL `0x005e4cd0` | [`d2_RunMessageFilterDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunMessageFilterDialog.c) |

## Notes

- The loop calls main_RunFrameLoop first, so a close request made during the last frame is applied on the next loop pass only if the loop runs again. The apply step sits inside the loop body.
- Only GOLDTL and GOLDDETL addresses exist for this function.
