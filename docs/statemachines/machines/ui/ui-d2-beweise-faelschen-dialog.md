# Beweise faelschen (forge evidence) dialog

Generated from [`data/ui/ui-d2-beweise-faelschen-dialog.json`](../../data/ui/ui-d2-beweise-faelschen-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Domizil cabinet order: pick a target person, choose one of three quality levels on a gauge and confirm. Price is 1, 1.5 or 2 percent of the combined wealth, action points are n, 1.5n or 2n with n = role level / 3 + 2. Confirm sends packet type 0x99.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-beweise-faelschen-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Beweise faelschen (forge evidence) dialog](../../svg/ui/ui-d2-beweise-faelschen-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Target picker" as s1
    state "Level dialog open" as s2
    state "Wait for the command" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!picked]
    s1 --> s2
    s2 --> s3: confirm [stock_ok && blocker_ok && no_assassin]
    s3 --> s2: command-done
    s2 --> s2: cancel
    s2 --> s2: right-click
    s2 --> s4: [close_requested]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Target picker |  | choice | The player first chooses the person to be framed, using the office overview target picker. | [Office overview target picker](ui-d2-target-picker.md) |
| Level dialog open |  | normal | Form Locations\Domizil\kabinett_spy. |  |
| Wait for the command |  | normal | The order to forge evidence was sent and the dialog waits for the game's answer. main_RunFrameLoop(0, 0x20007) keeps the screen running until the status is nonzero. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Target picker | The player orders forged evidence in the Domizil cabinet. The prices are worked out from wealth and the target picker opens. |  | `gm_CalcPersonWealth` `d2_OpenTargetPicker` | `d2_RunBeweiseFaelschenDialog:25` |
| 1 | Target picker | automatic | `!picked` | Closed | The player left the picker without a target. Nothing is ordered. |  |  | `d2_RunBeweiseFaelschenDialog:26` |
| 2 | Target picker | automatic |  | Level dialog open | A target was picked. The dialog appears with a three step quality gauge showing price and action point cost. |  | `amt_GetRoleLevel` `d2_LoadForm` `d2_AddWindowValueGauge` `d2_GetWindowListItem` | `d2_RunBeweiseFaelschenDialog:37` |
| 3 | Level dialog open | confirm | `stock_ok && blocker_ok && no_assassin` | Wait for the command | The player confirms, can pay money and action points, and no forgery order from this building is still running. The price is added to field +0x28 of the player's entity table entry and paid, the action points are taken and the order is sent. Its second person (+0x58) comes from target +0x170, else +0x16c, else an ai_FindEntityInFavorRange search around the player. | `sent = 1` | `gm_CheckEntityStock` `d2_CheckActionBlocker` `he_HasNoActiveAssassinAction` `gm_GetEntityTableEntry` `cm_RequestTransferCurrencyNoKill` `gm_ModifyHealth` `ai_FindEntityInFavorRange` `cm_SendCopyEntityData` | `d2_RunBeweiseFaelschenDialog:80` |
| 4 | Wait for the command | command-done |  | Level dialog open | The server processed the order. A sound confirms it and the dialog closes. | `close_requested = 1` | `d3snd_PlaySoundEffect` | `d2_RunBeweiseFaelschenDialog:147` |
| 5 | Level dialog open | cancel |  | Level dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_RunBeweiseFaelschenDialog:151` |
| 6 | Level dialog open | right-click |  | Level dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_RunBeweiseFaelschenDialog:72` |
| 7 | Level dialog open | automatic | `close_requested` | Closed | The dialog is removed and the camera returns to the cabinet room. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunBeweiseFaelschenDialog:155` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunBeweiseFaelschenDialog(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `confirm` | First button pressed | First list item made from text 0x4014. |
| `cancel` | Second button pressed | The player presses the button that backs out without ordering anything. |
| `command-done` | cm_GetCommandStatus returns nonzero | The server acknowledged the command that was sent. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `picked` | input | bool | 1 |  | d2_OpenTargetPicker returned a person. |
| `level` | input | int | 0 | 0..2 | Quality level of the forgery chosen on the gauge. Higher levels cost more money and action points. |
| `stock_ok` | input | bool | 1 |  | gm_CheckEntityStock(player, price[level], town) returned nonzero. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(player, points[level]) returned 1. |
| `no_assassin` | input | bool | 1 |  | he_HasNoActiveAssassinAction(building) returned nonzero: no action of type 0x99 (the forgery order this dialog sends) with this building id at +0xb0 is running. Despite the function name it does not look for an assassin order. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `sent` | output | bool | 0 |  | The forgery order (packet 0x99) was sent to the server. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBeweiseFaelschenDialog` | C source | RELOC | GOLDTL `0x00589d00` | [`d2_RunBeweiseFaelschenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeweiseFaelschenDialog.c) |

## Notes

- The early return without a target does not call d3_EndCameraAndUiMode (d2_RunBeweiseFaelschenDialog:27).
- A failed check leaves the dialog open. The checks show their own message boxes: gm_CheckEntityStock text 0x75, d2_CheckActionBlocker text 0x74, he_HasNoActiveAssassinAction he_AssassinActionActiveMessage.
- The target picker state links to ui-d2-target-picker, which keeps its own parent.
