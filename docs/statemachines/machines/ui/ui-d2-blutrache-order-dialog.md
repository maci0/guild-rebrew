# Betteln (begging tour) order dialog, action 0xa1

Generated from [`data/ui/ui-d2-blutrache-order-dialog.json`](../../data/ui/ui-d2-blutrache-order-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Two button dialog that sends up to four selected characters of the Zigeuner (travelling people) on a begging tour, packet type 0xa1. It opens from contact_BETTELN (begging) in their camp. The troupe performs at buildings and brings the money home. Without a selected character a message box appears and the dialog stays open. The function name d2_OpenBlutracheDialog (blood feud) does not fit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-blutrache-order-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Betteln (begging tour) order dialog, action 0xa1](../../svg/ui/ui-d2-blutrache-order-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog open" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: confirm [selected_count != 0]
    s1 --> s1: confirm
    s1 --> s1: cancel
    s1 --> s1: right-click
    s1 --> s2: [close_requested]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Dialog open |  | normal | The player sees a scroll with two buttons asking whether the selected characters should go begging. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog open | The player clicked the begging contact point. The HUD switches to the player bar and the two button scroll appears. |  | `d2_InitPlayerBar` `d2_LoadForm` `d2_CreateButtonRow` | `d2_OpenBlutracheDialog:10` |
| 1 | Dialog open | confirm | `selected_count != 0` | Dialog open | The player confirms with at least one character selected. The order for up to four characters is sent to the game server and the dialog closes. | `sent = 1`<br>`close_requested = 1` | `cm_SendCopyEntityData` | `d2_OpenBlutracheDialog:37` |
| 2 | Dialog open | confirm |  | Dialog open | The player confirms without any character selected. A message box says nobody is selected and the dialog stays open so the player can select someone. | `msgbox = 1` | `d2_ShowModalMessageBox` | `d2_OpenBlutracheDialog:50` |
| 3 | Dialog open | cancel |  | Dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenBlutracheDialog:54` |
| 4 | Dialog open | right-click |  | Dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenBlutracheDialog:22` |
| 5 | Dialog open | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` `d2_RestoreHudAfterDialog` `sv_ClearObjectSelection` `d3_EndCameraAndUiMode` | `d2_OpenBlutracheDialog:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenBlutracheDialog(entity) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `confirm` | First button pressed | d2_CurrentElementId is ids[0]. |
| `cancel` | Second button pressed | d2_CurrentElementId is ids[1]. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `selected_count` | input | int | 1 | 0..4 | Entity slots with the selected byte at +0x188 set, capped at 4. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `sent` | output | bool | 0 |  | cm_SendCopyEntityData was called with packet type 0xa1. |
| `msgbox` | output | bool | 0 |  | Message box txt_TextEntries[0x41ea] (no character selected) was shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenBlutracheDialog` | C source | RELOC | GOLDTL `0x005e6650` | [`d2_OpenBlutracheDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenBlutracheDialog.c) |

## Notes

- A right click wins over a button press in the same frame (else-if at d2_OpenBlutracheDialog:25).
