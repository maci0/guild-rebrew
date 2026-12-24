# Advanced graphics options dialog

Generated from [`data/ui/ui-d2-advanced-gfx-options-dialog.json`](../../data/ui/ui-d2-advanced-gfx-options-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Options sub dialog with twelve sliders: offset, scale and gamma for three color channels plus one master each. Dragging previews the gamma ramp. OK stores the values and saves the ini file, every exit reapplies the graphics options.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-advanced-gfx-options-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Advanced graphics options dialog](../../svg/ui/ui-d2-advanced-gfx-options-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog open" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s1: escape
    s1 --> s1: ok
    s1 --> s1: cancel
    s1 --> s1: drag
    s1 --> s2: [close_requested && accepted]
    s1 --> s2: [close_requested]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Dialog open |  | normal | The player sees twelve sliders for brightness offset, contrast scale and gamma per color channel, with OK and cancel. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog open | The player opens the advanced graphics page from the options menu. The sliders show the stored values. |  | `d2_LoadForm` `d2_UpdateViewportCenter` `d2_CreateButtonRow` `d2_GetWindowListItem` | `d2_RunAdvancedGfxOptionsDialog:6` |
| 1 | Dialog open | right-click |  | Dialog open | The player right-clicks to dismiss the dialog. The changes are discarded. | `close_requested = 1` |  | `d2_RunAdvancedGfxOptionsDialog:50` |
| 2 | Dialog open | escape |  | Dialog open | The player presses Escape. The changes are discarded and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_RunAdvancedGfxOptionsDialog:50` |
| 3 | Dialog open | ok |  | Dialog open | The player presses OK. The slider values will be kept when the dialog closes. | `accepted = 1`<br>`close_requested = 1` |  | `d2_RunAdvancedGfxOptionsDialog:54` |
| 4 | Dialog open | cancel |  | Dialog open | The player presses the cancel button. The slider changes are discarded and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_RunAdvancedGfxOptionsDialog:58` |
| 5 | Dialog open | drag |  | Dialog open | While the left button is held, every frame recomputes the ramp from all twelve sliders, so the screen colors follow a dragged slider at once. | `preview = 1` | `d2_GetControlValue` `d3_SetGammaParams` | `d2_RunAdvancedGfxOptionsDialog:62` |
| 6 | Dialog open | automatic | `close_requested && accepted` | Closed | The dialog closes after OK. The twelve values are stored, written to the ini file and applied to the display. | `saved = 1` | `io_SaveIniSettings` `d3_ApplyGraphicsOptions` `d2_DestroyForm` | `d2_RunAdvancedGfxOptionsDialog:72` |
| 7 | Dialog open | automatic | `close_requested` | Closed | The dialog closes without OK. The stored graphics options are applied again, which undoes the preview. |  | `d3_ApplyGraphicsOptions` `d2_DestroyForm` | `d2_RunAdvancedGfxOptionsDialog:83` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAdvancedGfxOptionsDialog() | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `escape` | Key scancode 1 | io_LastKeyScancode is 1. |
| `ok` | OK button pressed | The player presses the first button of the button row (text 0x1ca2). |
| `cancel` | Cancel button pressed | The player presses the second button of the button row (text 0x1ca3), which discards the changes. |
| `drag` | Left button held | io_LeftButtonHeld is nonzero. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `accepted` | internal | bool | 0 |  | The player pressed OK, so the slider values are kept on close. |
| `preview` | output | bool | 0 |  | d3_SetGammaParams was called with the slider values. |
| `saved` | output | bool | 0 |  | The twelve values were stored and io_SaveIniSettings ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAdvancedGfxOptionsDialog` | C source | RELOC | GOLDTL `0x005e2660` | [`d2_RunAdvancedGfxOptionsDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAdvancedGfxOptionsDialog.c) |

## Notes

- Preview values: offset = (v + 50) * (master + 50) * 1e-4 - 0.5, scale and gamma = v * master * 1e-4 (d2_RunAdvancedGfxOptionsDialog:64-67). Slider ranges: offset -50 to 50, scale 0 to 200, gamma 50 to 600 per channel; masters 0 to 100 (offset) and 0 to 150 (scale, gamma), all in hundredths (d2_RunAdvancedGfxOptionsDialog:36-48).
