# Route settings dialog

Generated from [`data/ui/ui-d2-routing-settings-dialog.json`](../../data/ui/ui-d2-routing-settings-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal settings dialog of a trade route. A five step gauge edits the route's frequency (byte p+0x31, 0 to 4), one button switches the route on or off (byte p+0x33) through a set attribute command, one button clears all route points and one closes. On exit a changed gauge value is sent to the server.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-routing-settings-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Route settings dialog](../../svg/ui/ui-d2-routing-settings-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Commit gauge" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: press-ok
    s1 --> s1: right-click
    s1 --> s1: press-clear
    s1 --> s1: press-toggle
    s1 --> s2: frame [close_requested != 0]
    s1 --> s1: frame
    s2 --> s3: [gauge_changed]
    s2 --> s3
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The route settings dialog is not shown. |  |
| Dialog loop |  | normal | The player edits a trade route: a five step slider, a two way mode switch, a button that clears the route and a button that closes. Form s_681730. Window 1 shows text 0x42e2, window 2 holds the gauge (range 0 to 4, flags 0x82, five step labels), window 3 the three buttons, window 4 the mode text, redrawn every frame. |  |
| Commit gauge |  | choice | The dialog is closing and checks whether the player moved the slider. |  |
| Closed |  | final | The dialog is gone. Changed settings are on their way to the server. d2_DestroyForm and io_ClearInputState. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The form is built with the current slider step and the current mode text of the route. | `close_requested = 0`<br>`route_cleared = 0`<br>`toggle_sent = 0`<br>`gauge_sent = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d2_CreateButtonRow` `d2_SetElementValue` `d2_SetValueGaugeFlags` `d2_SetValueGaugeStepLabels` | `d2_RunRoutingSettingsDialog.c:53` |
| 1 | Dialog loop | press-ok |  | Dialog loop | The player is done with the settings. | `close_requested = 1` |  | `d2_RunRoutingSettingsDialog.c:86` |
| 2 | Dialog loop | right-click |  | Dialog loop | The player leaves the dialog. Slider changes are still committed. | `close_requested = 1` |  | `d2_RunRoutingSettingsDialog.c:86` |
| 3 | Dialog loop | press-clear |  | Dialog loop | All planned stops of the route are thrown away and the route starts again from its first point. The close count 2 ends this dialog and then the enclosing trade route editor loop (d2_RunTradeRouteEditor), so the player lands back outside the route editor. Frees d2_ActiveRouteListHead, clears the eight radio slots, sets d2_RouteRadioSlotCount to 0 and allocates a new first point from p+0x1c and p+2. | `route_cleared = 1`<br>`close_requested = 2` | `rt_FreeRoutePoints` `d2_ClearRoutePointSlot` `d2_ResetRouteRadioGroup` `rt_AllocRoutePoint` `d2_AddRoutePointMarker` `d2_SelectRadioGroup` | `d2_RunRoutingSettingsDialog.c:92` |
| 4 | Dialog loop | press-toggle |  | Dialog loop | The route mode flips between its two values. The change is sent to the server at once. What the two modes mean is not named in the code. | `mode33 = !mode33`<br>`toggle_sent++` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` | `d2_RunRoutingSettingsDialog.c:110` |
| 5 | Dialog loop | frame | `close_requested != 0` | Commit gauge | The dialog was asked to close and goes on to commit the slider. |  |  | `d2_RunRoutingSettingsDialog.c:85` |
| 6 | Dialog loop | frame |  | Dialog loop | Nothing asked for a close, so the dialog stays on screen for another frame. |  |  | `d2_RunRoutingSettingsDialog.c:85` |
| 7 | Commit gauge | automatic | `gauge_changed` | Closed | The player moved the slider, so the new step is sent to the server before the form is destroyed. | `gauge_sent = 1` | `d2_GetControlValue` `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `d2_DestroyForm` `io_ClearInputState` | `d2_RunRoutingSettingsDialog.c:119` |
| 8 | Commit gauge | automatic |  | Closed | The slider is unchanged, so nothing is sent and the form is destroyed. |  | `d2_DestroyForm` `io_ClearInputState` | `d2_RunRoutingSettingsDialog.c:127` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRoutingSettingsDialog(p, arg) | The player opened the settings of a trade route. |
| `press-ok` | Button ids[0] pressed | The player confirms with the first button. |
| `press-clear` | Button ids[1] pressed | The player presses the button that deletes the planned route points. |
| `press-toggle` | Button ids[2] pressed | The player presses the mode switch button. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the general cancel gesture of the 2D UI. |
| `frame` | main_RunFrameLoop returns | One frame of the game ran (input, rendering, network) and control came back to the dialog. Frame mask 0x657c7. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode33` | internal | bool | 0 |  | Byte p+0x33: whether the route is active. Selects the mode text 0x42ec + value and the toggle button label txt_TextEntries[0x42ee + value]. The dialog only sends the inverted value. The record changes when the command is applied. |
| `gauge_changed` | input | bool | 0 |  | d2_GetControlValue(list) differs from the route frequency byte p+0x31 (0 to 4) when the loop ends. |
| `close_requested` | internal | int | 0 | 0..2 | d2_DialogCloseRequested. main_RunFrameLoop treats it as the number of nested frame loops to end, one per call. The clear button writes 2. |
| `route_cleared` | output | bool | 0 |  | The route point list was freed and rebuilt with one point. |
| `toggle_sent` | output | int | 0 |  | Number of set attribute commands sent for p+0x33. |
| `gauge_sent` | output | bool | 0 |  | A set attribute command for p+0x31 was sent on exit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRoutingSettingsDialog` | C source | RELOC | GOLDTL `0x004bf8e0` | [`d2_RunRoutingSettingsDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunRoutingSettingsDialog.c) |

## Notes

- The loop is a while loop: main_RunFrameLoop runs before the first input check.
- GOLD includes d2_gold_gauge_calls.h for the gauge helpers. The control flow in the source is the same for GOLD, GOLDDETL and GOLDTL, all RELOC.
- Byte p+0x31 of the cart is the route's frequency, 0 to 4, and p+0x33 tells whether the route is active. The labels come from txt_TextEntries[0x42e5] to [0x42e9] and [0x42ee] on.
