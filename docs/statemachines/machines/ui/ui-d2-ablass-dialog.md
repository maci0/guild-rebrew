# Ablass (indulgence) dialog

Generated from [`data/ui/ui-d2-ablass-dialog.json`](../../data/ui/ui-d2-ablass-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Church dialog that sells an indulgence. The price follows the sum of crime severity and the player's wealth, clamped to 3200..320000 and halved by special object 0x2c6. Buying clears all Straftaten (crimes), pays the church owner and continues with the church top five screen.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-ablass-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Ablass (indulgence) dialog](../../svg/ui/ui-d2-ablass-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Open with buy button" as s1
    state "Open, nothing to absolve" as s2
    state "Kirche top five screen" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter [cost ＞ 0]
    s0 --> s2: enter
    s1 --> s1: buy [stock_ok]
    s1 --> s1: buy [!stock_ok]
    s1 --> s1: right-click
    s2 --> s2: right-click
    s1 --> s3: [close_requested && bought]
    s1 --> s4: [close_requested]
    s2 --> s4: [close_requested]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Open with buy button |  | normal | cost is above 0. |  |
| Open, nothing to absolve |  | normal | cost is 0. No button exists (item is -1). |  |
| Kirche top five screen |  | final | d2_ShowKircheTop5() runs after a purchase. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter | `cost > 0` | Open with buy button | The player asks for an Ablass (indulgence) and has crimes on record. The church shows the price and a buy button. |  | `d2_LoadForm` `d2_GetWindowListItem` | `d2_RunAblassDialog.c:93` |
| 1 | Not running | enter |  | Open, nothing to absolve | The player has no crimes on record. The church dialog only shows a text, there is nothing to buy. |  | `d2_LoadForm` | `d2_RunAblassDialog.c:98` |
| 2 | Open with buy button | buy | `stock_ok` | Open with buy button | The player buys the indulgence and can pay. The price is added to the player's field +0x1ac, the counted crimes are wiped, the price is paid, and a message box (text 0x1964 with the new +0x1ac value and the church rank) confirms it. In a foreign church the owner receives cost / log10(cost) of the price. | `bought = 1`<br>`close_requested = 1` | `gm_CheckEntityStock` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gs_ClearTargetStraftaten` `cm_RequestMoveCredits` `he_NotifyAblassPurchase` `cm_GetCommandStatus` `cm_StepCommandQueue` `io_FormatTextBuffer` `gm_GetKircheRank` `d2_ShowModalMessageBox` | `d2_RunAblassDialog.c:107` |
| 3 | Open with buy button | buy | `!stock_ok` | Open with buy button | The player cannot pay: gm_CheckEntityStock shows message 0x75 in a message box and the dialog stays open. |  | `gm_CheckEntityStock` `gm_QueryEntitySum` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunAblassDialog.c:109` |
| 4 | Open with buy button | right-click |  | Open with buy button | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_RunAblassDialog.c:104` |
| 5 | Open, nothing to absolve | right-click |  | Open, nothing to absolve | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_RunAblassDialog.c:104` |
| 6 | Open with buy button | automatic | `close_requested && bought` | Kirche top five screen | The indulgence was bought. The dialog is replaced by the church's top five donor screen. |  | `d2_DestroyForm` `d2_ShowKircheTop5` | `d2_RunAblassDialog.c:146` |
| 7 | Open with buy button | automatic | `close_requested` | Closed | The player left without buying. The dialog disappears and the camera returns to the church interior. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunAblassDialog.c:150` |
| 8 | Open, nothing to absolve | automatic | `close_requested` | Closed | The player dismissed the text. The dialog disappears and the camera returns to the church interior. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunAblassDialog.c:150` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAblassDialog(church, message) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `buy` | Buy button pressed | d2_CurrentElementId is the list item made from text 0x1963. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cost` | input | int | 3200 | 0..320000 | Computed price. 0 when gm_SumStraftatSeverity is 0. |
| `stock_ok` | input | bool | 1 |  | gm_CheckEntityStock(player, cost, town) returned nonzero. |
| `foreign_owner` | input | bool | 1 |  | The church owner slot is valid and is not the local player. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `bought` | output | bool | 0 |  | Local flag changed. The indulgence was paid. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAblassDialog` | C source | RELOC | GOLDTL `0x005ab3e0` | [`d2_RunAblassDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAblassDialog.c) |

## Notes

- foreign_owner only changes which credit moves are sent. It is listed for the reader and has no guard.
- Price: severity * factor * wealth * 0.005, then a tenth of that clamped to 3200..320000. factor is 1.5 in the player's own church, else (200 - favor) * 0.01 (lines 71-85).
