# Message box dialog

Generated from [`data/ui/ui-message-box.json`](../../data/ui/ui-message-box.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal message box. The flags pick one of five forms, an optional 500 tick timeout, an optional gauge of the elapsed ticks, and a wider frame loop mode. All buttons of the form go into a radio group. The loop ends on a button, Escape, a right click or the timeout, and the call returns the selected button index plus 1 for a confirm and 0 otherwise. A lock byte makes nested calls return 0 at once.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-message-box)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 19 | `d2_MessageBoxActiveLock` |

Reviewed: a second reader compared every transition with the code.

![Message box dialog](../../svg/ui/ui-message-box.svg)

```mermaid
stateDiagram-v2
    state "0 No message box" as s0
    state "Pick form" as s1
    state "1 Open, frame loop" as s2
    state "Close requested" as s3
    [*] --> s0
    s2 --> s2: show
    s3 --> s3: show
    s0 --> s1: show
    s1 --> s2: [flags & 2]
    s1 --> s2: [flags & 0x10]
    s1 --> s2: [flags & 0x20]
    s1 --> s2: [flags & 0x100]
    s1 --> s2
    s2 --> s3: frame [action == 2 && overBox]
    s2 --> s3: frame [action == 1 && overBox]
    s2 --> s3: frame [(flags & 4) && elapsed ＞ 500]
    s2 --> s2: frame
    s2 --> s3: key-escape
    s2 --> s3: right-click
    s3 --> s3: frame [action == 2 && overBox]
    s3 --> s3: frame [action == 1 && overBox]
    s3 --> s3: key-escape
    s3 --> s0: loop-end
    s2 --> s0: loop-end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 No message box | `0` | initial | No message box is open and the lock byte is 0. |  |
| Pick form |  | choice | Choose the form from the flag bits, first match wins. |  |
| 1 Open, frame loop | `1` | normal | Each pass first runs d2_UpdateRadioGroup on the button group. |  |
| Close requested |  | normal | d2_DialogCloseRequested is 1. The loop body can still run until main_RunFrameLoop returns 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 1 Open, frame loop | show |  | 1 Open, frame loop | Nested call while a box is open: returns 0 without showing anything. | `result = 0` |  | `d2_ShowMessageBox:17` |
| 1 | Close requested | show |  | Close requested | Nested call during the close: returns 0. | `result = 0` |  | `d2_ShowMessageBox:17` |
| 2 | 0 No message box | show |  | Pick form | Record the start tick, clear the result and pass the lock test. | `result = 0`<br>`gauge = 0` |  | `d2_ShowMessageBox:14` |
| 3 | Pick form | automatic | `flags & 2` | 1 Open, frame loop | Flag 0x02: load misc\Messagebox_Autosize. | `form = 2`<br>`locked = 1`<br>`gauge = (flags & 0x80) != 0` | `d2_LoadForm` `io_AppendText` `d2_CenterDialogWindows` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_AddWindowValueGauge` | `d2_ShowMessageBox:22` |
| 4 | Pick form | automatic | `flags & 0x10` | 1 Open, frame loop | Flag 0x10: load misc\Messagebox_BIG. | `form = 3`<br>`locked = 1`<br>`gauge = (flags & 0x80) != 0` | `d2_LoadForm` `io_AppendText` `d2_CenterDialogWindows` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_AddWindowValueGauge` | `d2_ShowMessageBox:25` |
| 5 | Pick form | automatic | `flags & 0x20` | 1 Open, frame loop | Flag 0x20: load misc\Messagebox_VERY_BIG. | `form = 4`<br>`locked = 1`<br>`gauge = (flags & 0x80) != 0` | `d2_LoadForm` `io_AppendText` `d2_CenterDialogWindows` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_AddWindowValueGauge` | `d2_ShowMessageBox:28` |
| 6 | Pick form | automatic | `flags & 0x100` | 1 Open, frame loop | Flag 0x100: load misc\Messagebox_NONE_PERGA and select it with d2_SetForm(h, 1). | `form = 5`<br>`locked = 1`<br>`gauge = (flags & 0x80) != 0` | `d2_LoadForm` `d2_SetForm` `io_AppendText` `d2_CenterDialogWindows` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_AddWindowValueGauge` | `d2_ShowMessageBox:31` |
| 7 | Pick form | automatic |  | 1 Open, frame loop | Default form. In every branch: the text is appended, the windows are centered, every control of the form that is not of kind 0x40 (window) joins a new radio group, and entry 0 is selected. | `form = 1`<br>`locked = 1`<br>`gauge = (flags & 0x80) != 0` | `d2_LoadForm` `io_AppendText` `d2_CenterDialogWindows` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_AddWindowValueGauge` | `d2_ShowMessageBox:35` |
| 8 | 1 Open, frame loop | frame | `action == 2 && overBox` | Close requested | Confirm: the result is the selected button index plus 1. | `result = selIndex + 1`<br>`closeRequested = 1` | `d2_UpdateRadioGroup` `d2_BringFormToFront` `d2_SetElementValue` | `d2_ShowMessageBox:91` |
| 9 | 1 Open, frame loop | frame | `action == 1 && overBox` | Close requested | Cancel button over the box: result 0 and close. | `result = 0`<br>`closeRequested = 1` | `d2_UpdateRadioGroup` `d2_BringFormToFront` `d2_SetElementValue` | `d2_ShowMessageBox:95` |
| 10 | 1 Open, frame loop | frame | `(flags & 4) && elapsed > 500` | Close requested | Timeout. The result keeps its value (0 unless a confirm came first). | `closeRequested = 1` | `d2_UpdateRadioGroup` `d2_SetElementValue` | `d2_ShowMessageBox:109` |
| 11 | 1 Open, frame loop | frame |  | 1 Open, frame loop | Nothing decided. With flag 0x40 the form is raised each frame. With flag 0x80 the gauge shows the elapsed ticks out of 500. |  | `d2_UpdateRadioGroup` `d2_BringFormToFront` `d2_SetElementValue` | `d2_ShowMessageBox:82` |
| 12 | 1 Open, frame loop | key-escape |  | Close requested | The player presses Escape (last scancode 1) to dismiss the message box. The result is 0 and the box closes. The test is skipped in a frame that has a confirm over the box. | `result = 0`<br>`closeRequested = 1` |  | `d2_ShowMessageBox:94` |
| 13 | 1 Open, frame loop | right-click |  | Close requested | A right button release closes without changing the result. | `closeRequested = 1` |  | `d2_ShowMessageBox:99` |
| 14 | Close requested | frame | `action == 2 && overBox` | Close requested | A confirm on a later pass still overwrites the result. | `result = selIndex + 1` |  | `d2_ShowMessageBox:91` |
| 15 | Close requested | frame | `action == 1 && overBox` | Close requested | A cancel on a later pass sets the result back to 0. | `result = 0` |  | `d2_ShowMessageBox:94` |
| 16 | Close requested | key-escape |  | Close requested | Escape on a later pass also sets the result back to 0. | `result = 0` |  | `d2_ShowMessageBox:94` |
| 17 | Close requested | loop-end |  | 0 No message box | The loop ended: clear the lock, clear the radio group and destroy the form. | `locked = 0`<br>`form = 0`<br>`gauge = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` | `d2_ShowMessageBox:112` |
| 18 | 1 Open, frame loop | loop-end |  | 0 No message box | The frame loop can also end for reasons outside this function. | `locked = 0`<br>`form = 0`<br>`gauge = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` | `d2_ShowMessageBox:112` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | d2_ShowMessageBox(text, flags) | Game code has a message or question for the player. |
| `frame` | main_RunFrameLoop returns nonzero | One pass of the loop body. Set action, overBox, selIndex and elapsed first. |
| `key-escape` | Escape (scancode 1) | The player dismisses the message with Escape. |
| `right-click` | io_RightButtonReleased | The player dismisses the message with the right mouse button. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop of the box has handled the close request. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 0 |  | Second argument. 0x02 autosize form, 0x10 big form, 0x20 very big form, 0x100 form without parchment, 0x04 close after 500 ticks, 0x08 frame loop mode 0x717c6, 0x40 keep the form in front, 0x80 show a gauge that fills with the elapsed ticks up to 500 (independent of 0x04). |
| `action` | input | int | 0 | 0 = none, 1 = 1 cancel, 2 = 2 confirm | d2_DialogButtonAction after the frame. |
| `overBox` | input | bool | 1 |  | d2_HoveredWindow equals the message box window id. |
| `selIndex` | input | int | 0 | 0..31 | Selected index of the radio group (d2_RadioGroupItems[list].n). |
| `elapsed` | input | int | 0 |  | gm_GameTicks minus the tick count at entry. |
| `locked` | internal | bool | 0 |  | d2_MessageBoxActiveLock. |
| `form` | output | int | 0 | 0 = none, 1 = misc\Messagebox, 2 = misc\Messagebox_Autosize, 3 = misc\Messagebox_BIG, 4 = misc\Messagebox_VERY_BIG, 5 = misc\Messagebox_NONE_PERGA | Form loaded for this call. |
| `gauge` | output | bool | 0 |  | The elapsed time gauge (0..500, resource 0x83) exists. |
| `closeRequested` | output | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `result` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowMessageBox` | C source | RELOC | GOLDTL `0x004e6eb0` | [`d2_group.c`](../../../../src/Develop/Units/d2.v1/d2_group.c) |

## Notes

- The frame loop mode is main_LoopFlags with bits 0x38 cleared, or 0x717c6 when flag 0x08 is set.
- Which button writes d2_DialogButtonAction 1 or 2 is decided by the button's flag bit 0x10 in d2_UpdateRadioGroup (Enter) and by the click handling in the frame loop.
- d2_ShowMessageBox: GOLD 0x004e5470, GOLDDE 0x004e5470, GOLDTL 0x004e6eb0 and GOLDDETL 0x004d3650.
