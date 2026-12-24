# Load network game dialog

Generated from [`data/ui/ui-d2-load-network-game-dialog.json`](../../data/ui/ui-d2-load-network-game-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal list of network save games from gamedata/network. A left click on a used slot selects it. Inside a running game a confirmation box must be accepted first. The chosen file name is copied to ls_NetworkSavePath and the function returns 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-load-network-game-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Load network game dialog](../../svg/ui/ui-d2-load-network-game-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Slot list" as s1
    state "Confirm replace" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s2: click-slot
    s2 --> s1: [!in_world || confirm_yes]
    s2 --> s1
    s1 --> s3: frame [close_requested]
    s1 --> s1: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Slot list |  | normal | The player sees the list of saved network games and can click one. Form menu\loadgame_new, filled by d2_PopulateSaveSlotList. The frame mask is the saved main_LoopFlags. |  |
| Confirm replace |  | choice | A save was clicked. During a running game the player is asked whether to abandon it. Only asked while gm_InWorldHud is set. |  |
| Closed |  | final | The list is gone. The caller learns whether a save was chosen. d2_DestroyForm, returns result. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Slot list | The player opens the load menu for network games. | `result = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_PositionFormWindows` `d2_CenterForm` `d2_PopulateSaveSlotList` | `d2_RunLoadNetworkGameDialog.c:60` |
| 1 | Slot list | right-click |  | Slot list | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunLoadNetworkGameDialog.c:83` |
| 2 | Slot list | click-slot |  | Confirm replace | The player clicks a save game entry. |  |  | `d2_RunLoadNetworkGameDialog.c:86` |
| 3 | Confirm replace | automatic | `!in_world \|\| confirm_yes` | Slot list | The choice stands: the file name is stored for the loader and the dialog will close with result 1. | `result = 1`<br>`close_requested = 1` | `d2_ConfirmTextIdMessageBox` `strcpy` | `d2_RunLoadNetworkGameDialog.c:96` |
| 4 | Confirm replace | automatic |  | Slot list | The player declined to abandon the running game. Confirmation declined. The list stays open. |  |  | `d2_RunLoadNetworkGameDialog.c:96` |
| 5 | Slot list | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_DestroyForm` | `d2_RunLoadNetworkGameDialog.c:103` |
| 6 | Slot list | frame |  | Slot list | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunLoadNetworkGameDialog.c:82` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunLoadNetworkGameDialog() | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `click-slot` | Left press on a used save slot | io_LeftButtonPressed and the current element, the hovered window or its parent belongs to one of the 16 items. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_world` | input | bool | 0 |  | gm_InWorldHud is nonzero, so loading replaces a running game. |
| `confirm_yes` | input | bool | 1 |  | d2_ConfirmTextIdMessageBox(txt_TextEntries[0x1cc9], 0x101) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `result` | output | int | 0 |  | Return value. 1 when a save was chosen. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunLoadNetworkGameDialog` | C source | RELOC | GOLDTL `0x005e0930` | [`d2_RunLoadNetworkGameDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunLoadNetworkGameDialog.c) |

## Notes

- Addresses: GOLD 0x005d4400, GOLDDE 0x005d42b0, GOLDTL 0x005e0930 and GOLDDETL 0x005c1e90; 520 bytes in GOLD and GOLDDE, 513 bytes in GOLDTL and GOLDDETL. GOLD and GOLDDE use their own window and control table layout (the REBREW_GOLD macros in the C file).
- A left press that hits no slot skips the rest of the frame body with continue.
