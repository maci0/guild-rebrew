# Friedhof (graveyard) fog order dialog

Generated from [`data/ui/ui-d2-friedhof-fog-dialog.json`](../../data/ui/ui-d2-friedhof-fog-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Orders action 0x90, the cemetery's "fog of horror", from a graveyard: rejects when one is already running, lets the player pick a target building on the city map, then shows two three-step gauges, radius and intensity, whose product sets the cost. The order button sends the packet.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-friedhof-fog-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Friedhof (graveyard) fog order dialog](../../svg/ui/ui-d2-friedhof-fog-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Action already running?" as s1
    state "City map target picker" as s2
    state "Gauge dialog open" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [already_running]
    s1 --> s2
    s2 --> s4: [!target_picked]
    s2 --> s3
    s3 --> s3: order [blocker_ok]
    s3 --> s3: cancel
    s3 --> s3: right-click
    s3 --> s4: [close_requested]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Action already running? |  | choice | The game checks whether this graveyard already has an action 0x90 running. Only one may run per graveyard. |  |
| City map target picker |  | choice | d2_RunCityScrollMapDialog(1, query, title, 0, 0) runs modally. |  |
| Gauge dialog open |  | normal | The player sees two gauges with three steps each and the resulting cost, plus order and cancel buttons. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Action already running? | The player chose the graveyard action. The game first looks for an action of the same kind that is still running. |  |  | `d2_OpenFriedhofFogDialog.c:102` |
| 1 | Action already running? | automatic | `already_running` | Closed | The graveyard already runs this action. A sound plays, a message box tells the player, and no dialog opens. |  | `d3snd_QueueSound` `d2_ShowModalMessageBox` | `d2_OpenFriedhofFogDialog.c:102` |
| 2 | Action already running? | automatic |  | City map target picker | No such action is running. The city map opens so the player can pick the target building. |  | `d2_RunCityScrollMapDialog` | `d2_OpenFriedhofFogDialog.c:155` |
| 3 | City map target picker | automatic | `!target_picked` | Closed | The player left the city map without picking a building. The camera returns to normal and nothing is ordered. |  | `d3_EndCameraAndUiMode` | `d2_OpenFriedhofFogDialog.c:156` |
| 4 | City map target picker | automatic |  | Gauge dialog open | The player picked a target building. The gauge dialog opens and shows the cost for the default gauge settings. | `cost = (gauge2 + 2) * (gauge1 + 2)` | `d2_LoadForm` `d2_AddWindowValueGauge` `d2_GetWindowListItem` | `d2_OpenFriedhofFogDialog.c:160` |
| 5 | Gauge dialog open | order | `blocker_ok` | Gauge dialog open | The player presses the order button and can afford the cost. The order with both gauge values is sent and the dialog closes. | `cost = (gauge2 + 2) * (gauge1 + 2)`<br>`sent = 1`<br>`close_requested = 1` | `cm_SendCopyEntityData` | `d2_OpenFriedhofFogDialog.c:192` |
| 6 | Gauge dialog open | cancel |  | Gauge dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenFriedhofFogDialog.c:212` |
| 7 | Gauge dialog open | right-click |  | Gauge dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenFriedhofFogDialog.c:188` |
| 8 | Gauge dialog open | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_OpenFriedhofFogDialog.c:216` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenFriedhofFogDialog(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `order` | Order button pressed | d2_CurrentElementId is the first list item of window 2. |
| `cancel` | Cancel button pressed | The player presses the button that backs out without ordering anything. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `already_running` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, 0x90, 3, building id) found an action. |
| `target_picked` | input | bool | 1 |  | d2_RunCityScrollMapDialog returned a building record. |
| `gauge1` | input | int | 0 | 0..2 | Radius of the fog, 0 to 2, chosen on the first gauge; sent as +0x5c of the 0x90 request (d2_OpenFriedhofFogDialog.c:204). |
| `gauge2` | input | int | 0 | 0..2 | Intensity of the fog, 0 to 2, chosen on the second gauge; sent as +0x60 of the 0x90 request (d2_OpenFriedhofFogDialog.c:205). |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(player, cost) returned 1. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `cost` | output | int | 0 |  | (gauge2 + 2) * (gauge1 + 2), shown every frame. |
| `sent` | output | bool | 0 |  | The graveyard order (packet 0x90) was sent to the server. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenFriedhofFogDialog` | C source | RELOC | GOLDTL `0x0058dbe0` | [`d2_OpenFriedhofFogDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenFriedhofFogDialog.c) |

## Notes

- The source header comment calls this an arena betting page. The strings and the 0x90 action show a graveyard order: kind 0x90 is the fog of horror; the request carries the target building at +0x58, the radius at +0x5c and the intensity at +0x60.
