# Seance price dialog

Generated from [`data/ui/ui-d2-seance-price-dialog.json`](../../data/ui/ui-d2-seance-price-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog (form Locations\Friedhof\Seance) with three seance levels costing 4, 6 and 8 action points and a cancel button. The chosen level and cost are written to the result record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-seance-price-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Seance price dialog](../../svg/ui/ui-d2-seance-price-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Player flag check" as s1
    state "Dialog open" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [flag8]
    s1 --> s2
    s2 --> s2: pick-4 [blocker_ok]
    s2 --> s2: pick-6 [blocker_ok]
    s2 --> s2: pick-8 [blocker_ok]
    s2 --> s2: pick-4
    s2 --> s2: pick-6
    s2 --> s2: pick-8
    s2 --> s2: cancel
    s2 --> s2: right-click
    s2 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Player flag check |  | choice | A player entity flag (mask 8, exact meaning unknown) blocks the seance. The game tests it before showing prices. |  |
| Dialog open |  | normal | The player sees three seance levels with their action point costs of 4, 6 and 8 and a cancel button. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Player flag check | The player asks for a seance at the Friedhof (graveyard). |  |  | `d2_OpenSeanceDialog.c:63` |
| 1 | Player flag check | automatic | `flag8` | Closed | The player's flag mask 8 is set. A green message box explains that no seance is possible and nothing is chosen. |  | `d2_ShowGreenMessageBox` | `d2_OpenSeanceDialog.c:74` |
| 2 | Player flag check | automatic |  | Dialog open | The seance is possible. The price list appears. |  | `d2_LoadForm` `d2_GetWindowListItem` | `d2_OpenSeanceDialog.c:78` |
| 3 | Dialog open | pick-4 | `blocker_ok` | Dialog open | The player picks the cheapest seance and has the 4 action points. Level 1 is recorded for the caller and the dialog closes. | `kind = 1`<br>`cost = 4`<br>`result = 1`<br>`close_requested = 1` | `d2_CheckActionBlocker` | `d2_OpenSeanceDialog.c:100` |
| 4 | Dialog open | pick-6 | `blocker_ok` | Dialog open | The player picks the middle seance and has the 6 action points. Level 2 is recorded for the caller and the dialog closes. | `kind = 2`<br>`cost = 6`<br>`result = 1`<br>`close_requested = 1` | `d2_CheckActionBlocker` | `d2_OpenSeanceDialog.c:103` |
| 5 | Dialog open | pick-8 | `blocker_ok` | Dialog open | The player picks the most expensive seance and has the 8 action points. Level 3 is recorded for the caller and the dialog closes. | `kind = 3`<br>`cost = 8`<br>`result = 1`<br>`close_requested = 1` | `d2_CheckActionBlocker` | `d2_OpenSeanceDialog.c:106` |
| 6 | Dialog open | pick-4 |  | Dialog open | The player has fewer than 4 action points. d2_CheckActionBlocker shows message 0x74, nothing is recorded and the dialog stays open. |  | `d2_CheckActionBlocker` | `d2_OpenSeanceDialog.c:112` |
| 7 | Dialog open | pick-6 |  | Dialog open | The player has fewer than 6 action points. d2_CheckActionBlocker shows message 0x74, nothing is recorded and the dialog stays open. |  | `d2_CheckActionBlocker` | `d2_OpenSeanceDialog.c:112` |
| 8 | Dialog open | pick-8 |  | Dialog open | The player has fewer than 8 action points. d2_CheckActionBlocker shows message 0x74, nothing is recorded and the dialog stays open. |  | `d2_CheckActionBlocker` | `d2_OpenSeanceDialog.c:112` |
| 9 | Dialog open | cancel |  | Dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenSeanceDialog.c:96` |
| 10 | Dialog open | right-click |  | Dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenSeanceDialog.c:92` |
| 11 | Dialog open | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` | `d2_OpenSeanceDialog.c:120` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenSeanceDialog(a1, s, out) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `pick-4` | Button for cost 4 pressed | Player input: button for cost 4 pressed. |
| `pick-6` | Button for cost 6 pressed | Player input: button for cost 6 pressed. |
| `pick-8` | Button for cost 8 pressed | Player input: button for cost 8 pressed. |
| `cancel` | Cancel button pressed | The player presses the button that backs out without ordering anything. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flag8` | input | bool | 0 |  | The local player's entity flags have mask 8 set. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(player, cost) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `kind` | output | int | 0 | 0 = none, 1 = level 1, 2 = level 2, 3 = level 3 | out->kind: the seance level the player picked, read by the caller that starts the seance. |
| `cost` | output | int | 0 |  | out->cost: action points the chosen seance costs, 4, 6 or 8. |
| `result` | output | bool | 0 |  | Return value: 1 when the player picked a seance level, 0 when they backed out. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenSeanceDialog` | C source | RELOC | GOLDTL `0x0058dfb0` | [`d2_OpenSeanceDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenSeanceDialog.c) |
