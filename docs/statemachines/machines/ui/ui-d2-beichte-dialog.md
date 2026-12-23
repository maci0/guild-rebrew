# Beichte (confession) dialog

Generated from [`data/ui/ui-d2-beichte-dialog.json`](../../data/ui/ui-d2-beichte-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Beichtstuhl (confessional) hotspot menu](ui-d2-beichtstuhl-menu.md)

Modal confession dialog in the church. With open Straftaten (crimes) the player picks a penance amount and confirms, which costs action points, clears crimes and closes. Without crimes only a text is shown until right click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-beichte-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Beichte (confession) dialog](../../svg/ui/ui-d2-beichte-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Check owner and crimes" as s1
    state "Open with penance slider" as s2
    state "Open, nothing to confess" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!has_owner]
    s1 --> s2: [straftaten != 0]
    s1 --> s3
    s2 --> s2: confess [blocker_ok]
    s2 --> s2: confess
    s2 --> s2: cancel
    s2 --> s2: right-click
    s3 --> s3: right-click
    s2 --> s4: [close_requested]
    s3 --> s4: [close_requested]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Check owner and crimes |  | choice | The game decides which confession dialog to show: none when the church has no owner, the penance version when the player has open Straftaten (crimes). |  |
| Open with penance slider |  | normal | flag is 1. Slider btnB plus confess and cancel buttons. |  |
| Open, nothing to confess |  | normal | flag is 0. Text 0x1980 only, buttons are ignored. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Check owner and crimes | The player clicks the confessional in a church. Before anything is drawn the game looks at the church owner and the player's crime count. |  |  | `d2_OpenBeichteDialog.c:50` |
| 1 | Check owner and crimes | automatic | `!has_owner` | Closed | The church has no owner, so nobody can hear the confession and no dialog appears. |  |  | `d2_OpenBeichteDialog.c:50` |
| 2 | Check owner and crimes | automatic | `straftaten != 0` | Open with penance slider | The player has open crimes. The dialog appears with a penance slider plus confess and cancel buttons. |  | `d2_LoadForm` `d2_GetWindowListItem` | `d2_OpenBeichteDialog.c:61` |
| 3 | Check owner and crimes | automatic |  | Open, nothing to confess | The player has no crimes. The dialog only shows a text saying there is nothing to confess. |  |  | `d2_OpenBeichteDialog.c:69` |
| 4 | Open with penance slider | confess | `blocker_ok` | Open with penance slider | The player confesses and passes the action blocker check for the chosen penance. Action points are spent, half the penance value in crimes is cleared, and a foreign church owner gains 1 action point and is notified. | `confessed = 1`<br>`close_requested = 1` | `d2_GetControlValue` `d2_CheckActionBlocker` `gm_ModifyHealth` `he_NotifyConfession` `gs_ClearTargetStraftaten` `d2_ShowModalMessageBox` | `d2_OpenBeichteDialog.c:77` |
| 5 | Open with penance slider | confess |  | Open with penance slider | The player has fewer action points (+0x194) than the chosen penance. d2_CheckActionBlocker shows message 0x74 and the dialog stays open; nothing is spent or cleared. |  | `d2_GetControlValue` `d2_CheckActionBlocker` | `d2_OpenBeichteDialog.c:80` |
| 6 | Open with penance slider | cancel |  | Open with penance slider | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenBeichteDialog.c:100` |
| 7 | Open with penance slider | right-click |  | Open with penance slider | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenBeichteDialog.c:73` |
| 8 | Open, nothing to confess | right-click |  | Open, nothing to confess | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenBeichteDialog.c:73` |
| 9 | Open with penance slider | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_OpenBeichteDialog.c:104` |
| 10 | Open, nothing to confess | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_OpenBeichteDialog.c:104` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenBeichteDialog(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `confess` | Confess button pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId is btnA. |
| `cancel` | Cancel button pressed | d2_CurrentElementId is btnC. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_owner` | input | bool | 1 |  | The building owner slot at +0x27 is not 0xffff. |
| `straftaten` | input | int | 1 | 0.. | gm_CountStraftatenForEntity for the local player. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(player, penance value) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `confessed` | output | bool | 0 |  | Action points were spent and Straftaten were cleared. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenBeichteDialog` | C source | RELOC | GOLDTL `0x005abfd0` | [`d2_OpenBeichteDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenBeichteDialog.c) |
