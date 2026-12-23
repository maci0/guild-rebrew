# Gildenkasse (guild treasury) dialog

Generated from [`data/ui/ui-d2-gildenkasse-dialog.json`](../../data/ui/ui-d2-gildenkasse-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows the money in the treasury of a Zunfthaus (guild house). The guild master of that house also gets an amount slider and can pay money from his own purse into the treasury.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gildenkasse-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Gildenkasse (guild treasury) dialog](../../svg/ui/ui-d2-gildenkasse-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Guild master?" as s1
    state "Balance only" as s2
    state "Balance and slider" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s3: [is_master]
    s1 --> s2
    s2 --> s4: right-click
    s3 --> s4: right-click
    s3 --> s4: click-pay [has_stock]
    s3 --> s3: click-pay
    s3 --> s4: click-cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Guild master? |  | choice | Only the master of this guild may move money. |  |
| Balance only |  | normal | Text 0x1a1a shows the treasury balance. |  |
| Balance and slider |  | normal | Text 0x1a1b adds a slider from 0x640 to the player's money (gm_AccumulateTyped2), clamped by d2_ClampAmountToRange to 0x640 .. 0x640 + 320000, starting at 0x640, and two buttons. |  |
| Closed |  | final | Camera mode ended and form destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Guild master? | The player clicks the treasury chest in the guild house. |  | `gm_QueryEntities` `gm_SumQueryEntryValues` `gm_AccumulateTyped2` `d2_LoadForm` `io_AppendText` | `d2_RunGildenkasseDialog.c:57` |
| 1 | Guild master? | automatic | `is_master` | Balance and slider | The guild master gets the amount slider. |  | `io_AppendText` `d2_ClampAmountToRange` `gm_AmountToUnits` `d2_SetElementValue` | `d2_RunGildenkasseDialog.c:91` |
| 2 | Guild master? | automatic |  | Balance only | Everyone else only reads the balance. |  |  | `d2_RunGildenkasseDialog.c:108` |
| 3 | Balance only | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunGildenkasseDialog.c:110` |
| 4 | Balance and slider | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunGildenkasseDialog.c:110` |
| 5 | Balance and slider | click-pay | `has_stock` | Closed | The chosen amount is taken from the guild master and added to the treasury by network command. |  | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `cm_RequestMoveCredits` | `d2_RunGildenkasseDialog.c:122` |
| 6 | Balance and slider | click-pay |  | Balance and slider | The player holds less money than the chosen amount. gm_CheckEntityStock shows text 0x75 in a message box, nothing is paid and the dialog stays open. |  | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` | `d2_RunGildenkasseDialog.c:117` |
| 7 | Balance and slider | click-cancel |  | Closed | The player presses the cancel button. |  |  | `d2_RunGildenkasseDialog.c:132` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGildenkasseDialog(building) | The game calls this function. |
| `click-pay` | First button below the slider | The player clicks this control of the dialog. |
| `click-cancel` | Second button below the slider | The player presses the cancel button (d2_DialogButtonAction is not -1 and the clicked element is the second button). |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_master` | input | bool | 0 |  | Building category and the local player's grade match: 0x17 with 0x1e, 0x18 with 0x1f, 0x19 with 0x20 or 0x1a with 0x21 (the four guild houses and their master titles). |
| `has_stock` | input | bool | 1 |  | gm_CheckEntityStock: the local player holds at least the slider amount of the town currency; otherwise it shows text 0x75 in a message box. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGildenkasseDialog` | C source | RELOC | GOLDTL `0x005a9dd0` | [`d2_RunGildenkasseDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGildenkasseDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- cm_RequestMoveCredits(treasury id, player id, town, amount) sends cmdt_MOVE_CREDITS with the treasury as destination and the player as source. The server handler cm_ExMoveCredits (SERVER 0x1000d7f0, EXACT) calls gm_SubObjekt on the source and gm_AddObjekt on the destination with the town currency kind, so the money goes from the player into the treasury. gm_CheckEntityStock (GOLDTL 0x00526010, RELOC) compares gm_QueryEntitySum(player +0x178, town) with the amount and shows text 0x75 when it is smaller.
- Loop flags 0x677c7.
