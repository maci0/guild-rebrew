# Kirche donation dialog

Generated from [`data/ui/ui-d2-kirche-spenden-dialog.json`](../../data/ui/ui-d2-kirche-spenden-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Kirche menu loop](ui-d2-kirche-menu.md)

Modal Spenden (donation) dialog in a church owned by another player. Four prechecks can skip it. If the local player cannot afford 1 percent of the combined wealth it only shows a refusal text. Otherwise the donate button moves the credits, raises favor with the owner and with every other person of the owner's faith, and closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kirche-spenden-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 6 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Kirche donation dialog](../../svg/ui/ui-d2-kirche-spenden-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Refusal text shown" as s2
    state "Amount slider shown" as s3
    state "Closed" as s4
    state "Rejected" as s5
    [*] --> s0
    s0 --> s1: enter
    s1 --> s5: [!building_ok]
    s1 --> s5: [!foreign]
    s1 --> s5: [!priest_found]
    s1 --> s2: [!can_afford]
    s1 --> s3
    s2 --> s2: right-click
    s2 --> s4: frame [close_requested]
    s2 --> s2: frame
    s3 --> s3: right-click
    s3 --> s3: donate [stock_ok]
    s3 --> s3: donate
    s3 --> s3: cancel
    s3 --> s4: frame [close_requested]
    s3 --> s3: frame
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Prechecks |  | choice | The game checks that the church belongs to another player and has a recipient for the money. |  |
| Refusal text shown |  | normal | The player is too poor to donate. Only an explanation is shown and the player can dismiss it. Text 0x1987. No slider and no buttons exist, the element ids stay -1. |  |
| Amount slider shown |  | normal | The player picks how much to donate to the church owner. Text 0x1988 with a slider from 1 percent of combined wealth up to the clamped balance, buttons from text 0x1989. |  |
| Closed |  | final | The donation dialog is gone and the camera returns to normal play. d2_DestroyForm and d3_EndCameraAndUiMode. |  |
| Rejected |  | final | Donating is not possible here, so no dialog appeared. Returned before any form was loaded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The player clicked the donation box in a church. | `donated = 0`<br>`close_requested = 0` |  | `d2_RunKircheSpendenDialog.c:106` |
| 1 | Prechecks | automatic | `!building_ok` | Rejected | There is no church record or the church has no owner, so there is nobody to donate to. |  |  | `d2_RunKircheSpendenDialog.c:110` |
| 2 | Prechecks | automatic | `!foreign` | Rejected | The church belongs to the player. Donating to yourself is not allowed. |  |  | `d2_RunKircheSpendenDialog.c:116` |
| 3 | Prechecks | automatic | `!priest_found` | Rejected | No object of type 0xe8 was found in the church to receive the money (its exact role is unknown). |  |  | `d2_RunKircheSpendenDialog.c:120` |
| 4 | Prechecks | automatic | `!can_afford` | Refusal text shown | The player's funds are below the minimum donation of 1 percent of both players' wealth. The form shows a refusal text only. |  | `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` | `d2_RunKircheSpendenDialog.c:140` |
| 5 | Prechecks | automatic |  | Amount slider shown | The player can afford the minimum. The form shows the amount slider and the donate and cancel buttons. |  | `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` `d2_ClampAmountToRange` `d2_SetElementValue` | `d2_RunKircheSpendenDialog.c:148` |
| 6 | Refusal text shown | right-click |  | Refusal text shown | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunKircheSpendenDialog.c:170` |
| 7 | Refusal text shown | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunKircheSpendenDialog.c:215` |
| 8 | Refusal text shown | frame |  | Refusal text shown | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunKircheSpendenDialog.c:215` |
| 9 | Amount slider shown | right-click |  | Amount slider shown | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunKircheSpendenDialog.c:170` |
| 10 | Amount slider shown | donate | `stock_ok` | Amount slider shown | The player donates. The money moves to the church object, the owner's opinion of the player rises with the size of the gift, every other person of the owner's faith (byte +0xc, 0 Catholic, 1 Protestant) is pleased a little, and a thank you box (text 0x198a) is shown. Favor value is amount * 255 / combined wealth for the owner and 0.2 of that for each of the 0x300 slots with a valid id and the owner's faith, except the player and the owner. | `donated = 1`<br>`close_requested = 1` | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `cm_RequestMoveCredits` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunKircheSpendenDialog.c:177` |
| 11 | Amount slider shown | donate |  | Amount slider shown | The player pressed donate but holds less money than the chosen amount. gm_CheckEntityStock shows text 0x75 in a message box; nothing is sent and the dialog stays open. |  | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` | `d2_RunKircheSpendenDialog.c:177` |
| 12 | Amount slider shown | cancel |  | Amount slider shown | The player presses cancel and leaves without donating. | `close_requested = 1` |  | `d2_RunKircheSpendenDialog.c:211` |
| 13 | Amount slider shown | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunKircheSpendenDialog.c:215` |
| 14 | Amount slider shown | frame |  | Amount slider shown | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunKircheSpendenDialog.c:215` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKircheSpendenDialog(gebaeude) | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `donate` | Donate button | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the first item of text 0x1989. |
| `cancel` | Cancel button | d2_CurrentElementId is the second item of text 0x1989. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_ok` | input | bool | 1 |  | gebaeude is not null and its slot_index is not 0xffff. |
| `foreign` | input | bool | 1 |  | slot_index differs from gm_LocalPlayerSlot. |
| `priest_found` | input | bool | 1 |  | gm_QueryEntities(object_list_head, 2, 6, 0, 0xe8) returned an object. It receives the credits. |
| `can_afford` | input | bool | 1 |  | gm_AccumulateTyped2 of the local slot is at least 1 percent of the summed gm_CalcPersonWealth of both players (each at least 1). |
| `stock_ok` | input | bool | 1 |  | gm_CheckEntityStock accepts the amount chosen on the slider. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `donated` | output | bool | 0 |  | cm_RequestMoveCredits and the favor requests were sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKircheSpendenDialog` | C source | RELOC | GOLDTL `0x005aaf60` | [`d2_RunKircheSpendenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunKircheSpendenDialog.c) |

## Notes

- GOLD reads the entities from g_slot_table and the T&L clients from gm_EntitySlotTable, both through macros. The control flow in the C body is shared by all three editions (all RELOC).
