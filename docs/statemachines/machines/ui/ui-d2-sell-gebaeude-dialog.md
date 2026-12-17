# Gebaeude purchase offer dialog

Generated from [`data/ui/ui-d2-sell-gebaeude-dialog.json`](../../data/ui/ui-d2-sell-gebaeude-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog on form Panel\Gebaeude_Verkaufen_pergament that lets the local player bid for a Gebaeude (building). It needs gm_CanBuildBuildingType to return 1. The amount control starts at the building value. OK checks the player's funds, sends a type 0x21 message with the bid and sets bit 0x200 on the building. The dialog also closes when the building is flagged or no longer listed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-sell-gebaeude-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Gebaeude purchase offer dialog](../../svg/ui/ui-d2-sell-gebaeude-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Permission check" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!can_build]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: ok [can_pay]
    s2 --> s2: ok
    s2 --> s2: cancel
    s2 --> s3: frame [close_requested || building_gone]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Permission check |  | choice | The game checks that the player is allowed to own this type of building. |  |
| Dialog loop |  | normal | The player sees the building's value and sets the amount to offer. Frame mask 0x677c7. Text 0x17de. The control range is value * 0.5 to value * 10 with the value as start. |  |
| Closed |  | final | The offer dialog is removed. d2_DestroyForm. |  |
| Rejected |  | final | The player may not own this building type and is told so. No offer dialog opens. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Permission check | The permission to own this building type is looked up. | `sent = 0`<br>`msgbox = 0`<br>`close_requested = 0` | `gm_CanBuildBuildingType` | `0x005c35f4` |
| 1 | Permission check | automatic | `!can_build` | Rejected | The player lacks the right to this building type; a message box explains it. Call at 0x5c3609. | `msgbox = 1` | `d2_ShowModalMessageBox` | `0x005c35ff` |
| 2 | Permission check | automatic |  | Dialog loop | The offer parchment opens with the building's value as the suggested price. One frame runs with a null handler at 0x5c36b5 before the loop. |  | `d2_LoadForm` `d2_CenterDialogWindows` `gm_CalculateGebaeudeValue` `gm_AmountToUnits` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` `d2_SetElementValue` `d2_SetOverlayAnimation` `main_RunFrameLoop` | `0x005c3625` |
| 3 | Dialog loop | right-click |  | Dialog loop | The player dismisses the dialog with the right mouse button. Nothing is sent. | `close_requested = 1` |  | `0x005c36ef` |
| 4 | Dialog loop | ok | `can_pay` | Dialog loop | The player can pay the bid: the offer goes to the owner and the building is marked as having an open offer (bit 0x200, meaning inferred from this use). Message type 0x21, sub type 9, owner entity, building id, bid, bidder entity (0x5c37ba). Then cm_RequestChangeBits(building, 0x5a, 2, 0x200, 0) at 0x5c37ce. | `sent = 1`<br>`close_requested = 1` | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `cm_SendCopyEntityData` `cm_RequestChangeBits` | `0x005c3744` |
| 5 | Dialog loop | ok |  | Dialog loop | The player cannot pay the bid. gm_CheckEntityStock shows its not enough money message (text 0x75), nothing is sent and the dialog closes. | `close_requested = 1` | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `d2_ShowModalMessageBox` | `0x005c3744` |
| 6 | Dialog loop | cancel |  | Dialog loop | The player withdraws without bidding. | `close_requested = 1` |  | `0x005c37e4` |
| 7 | Dialog loop | frame | `close_requested \|\| building_gone` | Closed | The dialog ends, either on the player's decision or because the building was flagged or removed while the dialog was open. The building test at 0x5c36cc sets d2_DialogCloseRequested at the top of every pass. |  | `d2_DestroyForm` | `0x005c3800` |
| 8 | Dialog loop | frame |  | Dialog loop | Nothing was decided in this frame, so the dialog stays open. |  |  | `0x005c37f6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSellGebaeudeDialog(building) | The player opens the purchase offer for another owner's building. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `ok` | d2_DialogButtonAction is 2 | The player presses OK to submit the bid. |
| `cancel` | d2_DialogButtonAction is 1 | The player presses Cancel. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_build` | input | bool | 1 |  | gm_CanBuildBuildingType(building type, local slot) returns 1. |
| `building_gone` | input | bool | 0 |  | Byte building+0x5b has bit 4 set or gm_SearchTable67(building id) returns 0. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local slot, bid, town) is nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `sent` | output | bool | 0 |  | The 0x21 message and the bit change were sent. |
| `msgbox` | output | bool | 0 |  | Message box with the text at 0x14ab29c. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSellGebaeudeDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c35d0` | [`d2_RunSellGebaeudeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSellGebaeudeDialog.c) |

## Notes

- NEAR_MATCHING in GOLDDETL and GOLDTL, no GOLD row in functions.tsv although the C file has a REBREW_GOLD block. All transitions were read from the GOLDTL listing and decompile of 0x005c35d0 (586 bytes). The control flow equals the C body.
- The function name says sell, but the checks (gm_CanBuildBuildingType for the local player, the local player's funds, the owner as message subject) show the local player as the bidder.
- The reject text address differs by edition according to the C file: GOLDTL 0x14ab29c, GOLDDETL 0x14501fc, GOLD 0x144013c.
