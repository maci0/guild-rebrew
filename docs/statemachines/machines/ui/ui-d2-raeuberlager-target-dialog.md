# Raeuberlager (robber camp) Schutzgeld order dialog

Generated from [`data/ui/ui-d2-raeuberlager-target-dialog.json`](../../data/ui/ui-d2-raeuberlager-target-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

The player sends a man from the robber camp to demand Schutzgeld (protection money) from a building. Modal confirm dialog (form LOCATIONS\RAEUBERLAGER\STANDARD) that starts action 0x62, HE_SCHUTZGELD. Four prechecks can end it early, three of them with a message box. In the loop the first list item sends the action packet and closes, the second item or a right click closes without sending.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-raeuberlager-target-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Raeuberlager (robber camp) Schutzgeld order dialog](../../svg/ui/ui-d2-raeuberlager-target-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!has_object]
    s1 --> s4: [already_targeted]
    s1 --> s4: [!any_slot_flag]
    s1 --> s4: [!action_free]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: click-item1
    s2 --> s2: click-item2
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| Prechecks |  | choice | Before the dialog opens the game checks that the order makes sense. Each failed check tells the player why in a message box. |  |
| Dialog loop |  | normal | The dialog is on screen and waits for the player's choice. Frame mask 0x677c7. Text 0x1a8b fills the list, d2_DialogButtonAction starts at -1. |  |
| Closed |  | final | The screen is gone and control returns to the caller. d2_DestroyForm. The function always returns 0. |  |
| Rejected |  | final | The dialog never appeared because a precondition failed. No form was loaded. Returns 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The player picked a building to demand Schutzgeld (protection money) from, action 0x62. The source comment calls it the Jahrmarkt (fair) dialog, which does not fit. | `msgbox = 0`<br>`sent = 0`<br>`close_requested = 0` |  | `d2_RunRaeuberlagerTargetDialog.c:75` |
| 1 | Prechecks | automatic | `!has_object` | Rejected | No target object was passed, so there is nothing to ask. |  |  | `d2_RunRaeuberlagerTargetDialog.c:76` |
| 2 | Prechecks | automatic | `already_targeted` | Rejected | Somebody already demands protection money from this building. The player is told so (text 0x1a91) and nothing opens. | `msgbox = 1` | `he_StartHandlungSearch` `he_fn_Handlung` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunRaeuberlagerTargetDialog.c:82` |
| 3 | Prechecks | automatic | `!any_slot_flag` | Rejected | No entity record carries the selection byte +0x188, so no man of the camp is picked to carry out the order. A fixed message (txt_TextEntries[0x1a79]) is shown. | `msgbox = 2` | `d2_ShowModalMessageBox` | `d2_RunRaeuberlagerTargetDialog.c:93` |
| 4 | Prechecks | automatic | `!action_free` | Rejected | Meant for a target that already pays protection money (a running action 0x62 with answer field +0xb8 at 1, text 0x1a89). The branch cannot fire: he_HasNoActiveAction0x62 runs the same search as the first check, and any action 0x62 whose +0xb0 is this target already ended the function there with text 0x1a91. | `msgbox = 3` | `he_HasNoActiveAction0x62` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunRaeuberlagerTargetDialog.c:98` |
| 5 | Prechecks | automatic |  | Dialog loop | All checks passed. The player sees a two entry dialog: demand the money, or cancel. |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `d2_RunRaeuberlagerTargetDialog.c:101` |
| 6 | Dialog loop | right-click |  | Dialog loop | The player backs out with the right mouse button. Nothing is sent. | `close_requested = 1` |  | `d2_RunRaeuberlagerTargetDialog.c:111` |
| 7 | Dialog loop | click-item1 |  | Dialog loop | The player confirms. A worker voice acknowledges the order and the action request goes to the game. Packet: type 0x62, sender entity id of the local player, building id from d2_VisitedBuilding or d2_InteriorBuilding, time gm_GameTime, byte +0x36 = 2, target object+1, selected building id or -1, and the first context character whose byte +0x188 is set. | `sent = 1`<br>`close_requested = 1` | `d3snd_PlayWorkerOrderVoice` `cm_SendCopyEntityData` `sv_ClearObjectSelection` | `d2_RunRaeuberlagerTargetDialog.c:117` |
| 8 | Dialog loop | click-item2 |  | Dialog loop | The player picks the second entry, which cancels. Nothing is sent. | `close_requested = 1` |  | `d2_RunRaeuberlagerTargetDialog.c:153` |
| 9 | Dialog loop | frame | `close_requested` | Closed | The dialog was confirmed or cancelled, so the form is removed. |  | `d2_DestroyForm` | `d2_RunRaeuberlagerTargetDialog.c:155` |
| 10 | Dialog loop | frame |  | Dialog loop | Nothing was decided this frame. The dialog stays up. |  |  | `d2_RunRaeuberlagerTargetDialog.c:155` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRaeuberlagerTargetDialog(unusedFlags, object) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's usual way to back out of a dialog. |
| `click-item1` | First list item pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId is item1. |
| `click-item2` | Second list item pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId is item2. |
| `frame` | main_RunFrameLoop returns | One frame of the modal loop has been drawn and its input collected. Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_object` | input | bool | 1 |  | The object argument is not null. |
| `already_targeted` | input | bool | 0 |  | A running action of type 0x62 has field +0xb0 equal to object+1 (the target id). |
| `any_slot_flag` | input | bool | 1 |  | At least one of the 0x300 entity records has a nonzero byte at unk_17c[12], which is entity byte +0x188, the selection mark the building dialogs set on picked workers. |
| `action_free` | input | bool | 1 |  | he_HasNoActiveAction0x62(object) is nonzero: no action 0x62 on this building has its answer field +0xb8 at 1. Always true when reached, because the first check already rejected every action 0x62 on this target. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `msgbox` | output | int | 0 | 0 = none, 1 = text 0x1a91, 2 = txt_TextEntries[0x1a79] text, 3 = text 0x1a89 | Message box shown by a failed precheck. |
| `sent` | output | bool | 0 |  | The type 0x62 packet was sent with cm_SendCopyEntityData. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRaeuberlagerTargetDialog` | C source | RELOC | GOLDTL `0x0059d380` | [`d2_RunRaeuberlagerTargetDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunRaeuberlagerTargetDialog.c) |

## Notes

- The German comment in the source calls this the Jahrmarkt dialog of an object. The form name was read from the GOLDTL string push at 0x0059d478.
- Field +0x58 of the packet is left unset when no context character has byte +0x188 set.
