# Raubzug (raid) order dialog

Generated from [`data/ui/ui-d2-raubzug-dialog.json`](../../data/ui/ui-d2-raubzug-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal two button dialog that sends the selected characters on a raid against a building, packet type 0x75. It refuses when an action 0x62, HE_SCHUTZGELD (protection money), on the target has its answer field at 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-raubzug-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Raubzug (raid) order dialog](../../svg/ui/ui-d2-raubzug-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Dialog open" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [!valid_target]
    s1 --> s3: [!action_free]
    s1 --> s2
    s2 --> s2: confirm [selected_count != 0]
    s2 --> s2: confirm
    s2 --> s2: cancel
    s2 --> s2: right-click
    s2 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Prechecks |  | choice | The game checks that the target building exists, has an owner and is not under a protection money deal (action 0x62). |  |
| Dialog open |  | normal | The player sees a scroll with two buttons asking whether the selected characters should start the Raubzug (raid). |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The player chose the raid action on a building. |  |  | `d2_OpenRaubzugDialog.c:56` |
| 1 | Prechecks | automatic | `!valid_target` | Closed | The target does not exist or has no owner, so there is nothing to raid and no dialog appears. |  |  | `d2_OpenRaubzugDialog.c:56` |
| 2 | Prechecks | automatic | `!action_free` | Closed | The building is already under a protection money action (0x62) with the answer field set. A message box says so and no dialog opens. | `msgbox = 1` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_OpenRaubzugDialog.c:59` |
| 3 | Prechecks | automatic |  | Dialog open | The target can be raided. The two button scroll appears. |  | `d2_LoadForm` `d2_GetWindowListItem` | `d2_OpenRaubzugDialog.c:64` |
| 4 | Dialog open | confirm | `selected_count != 0` | Dialog open | The player confirms with characters selected. The raid order is sent, the player loses 1 action point and a worker voice acknowledges. | `sent = 1`<br>`close_requested = 1` | `cm_SendCopyEntityData` `gm_ModifyHealth` `d3snd_PlayWorkerOrderVoice` | `d2_OpenRaubzugDialog.c:93` |
| 5 | Dialog open | confirm |  | Dialog open | The player confirms without any character selected. A message box says nobody is selected and the dialog closes. | `msgbox = 2`<br>`close_requested = 1` | `d2_ShowModalMessageBox` | `d2_OpenRaubzugDialog.c:98` |
| 6 | Dialog open | cancel |  | Dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenRaubzugDialog.c:103` |
| 7 | Dialog open | right-click |  | Dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenRaubzugDialog.c:73` |
| 8 | Dialog open | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` `sv_ClearObjectSelection` | `d2_OpenRaubzugDialog.c:107` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenRaubzugDialog(unused, target) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `confirm` | First button pressed | The player presses the button that confirms the choice. |
| `cancel` | Second button pressed | The player presses the button that backs out without ordering anything. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid_target` | input | bool | 1 |  | The target record exists and its owner slot is not 0xffff. |
| `action_free` | input | bool | 1 |  | he_HasNoActiveAction0x62(target) returned nonzero: no protection money action on the target has its answer field +0xb8 at 1. |
| `selected_count` | input | int | 1 | 0..8 | Entity slots with the selected flag, counted over all 768 slots. The packet has room for 8 ids and the loop has no cap (see notes). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `sent` | output | bool | 0 |  | Packet 0x75 was sent and the player lost 1 action point. |
| `msgbox` | output | int | 0 | 0 = none, 1 = text 0x1a92, target under protection money, 2 = txt_TextEntries[0x1a79], nobody selected | Which message box the player was shown instead of, or after, the order. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenRaubzugDialog` | C source | RELOC | GOLDTL `0x0059da50` | [`d2_OpenRaubzugDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenRaubzugDialog.c) |

## Notes

- The id list of packet 0x75 holds 8 entries, but d2_OpenRaubzugDialog.c:87-92 copies every selected entity without a limit. A ninth selected entity overwrites the target building id (+0x58) and a tenth the interior building id (+0x5c) of the packet.
