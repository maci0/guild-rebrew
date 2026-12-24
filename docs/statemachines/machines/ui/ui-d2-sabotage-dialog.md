# Sabotage order dialog

Generated from [`data/ui/ui-d2-sabotage-dialog.json`](../../data/ui/ui-d2-sabotage-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal confirmation for sabotaging a building. It computes the price, runs seven prechecks that return 0 (five of them with a message box), then shows a scroll form with one order entry. Choosing the entry sends action 0x19 and closes with result 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-sabotage-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Sabotage order dialog](../../svg/ui/ui-d2-sabotage-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!target_ok]
    s1 --> s4: [!can_pay]
    s1 --> s4: [already_ordered]
    s1 --> s4: [blocked_4b]
    s1 --> s4: [blocked_2e]
    s1 --> s4: [blocked_62]
    s1 --> s4: [blocked_88]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: press-close
    s2 --> s2: choose-order
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The sabotage order dialog is not shown. The player has just picked a target building on the city map. |  |
| Prechecks |  | choice | The game checks whether the player may order this sabotage at all. Price = wealth of the local player's person * flt_0_02 + building value * flt_0_05, halved with the privilege. |  |
| Dialog loop |  | normal | The player reads a scroll that names the target, its owner and the price, and can place the order or back out. Form misc_perga_rolle. Text 0x1700 carries the price, the owner and the building name. d2_DrawLawCandidateStatus draws the status block. |  |
| Closed |  | final | The scroll is gone. The caller learns whether the sabotage was ordered. d2_DestroyForm, returns result. |  |
| Rejected |  | final | The sabotage is not possible. The player saw at most a message that explains why. Returns 0 without loading the form. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The request starts with no message shown and no order placed. | `msgbox = 0`<br>`result = 0`<br>`close_requested = 0` |  | `d2_RunSabotageDialog.c:52` |
| 1 | Prechecks | automatic | `!target_ok` | Rejected | There is no valid target or the building has no owner, so there is nobody to sabotage. |  |  | `d2_RunSabotageDialog.c:53` |
| 2 | Prechecks | automatic | `!can_pay` | Rejected | The player cannot afford the price. The dialog does not open. gm_CheckEntityStock itself shows the not enough money message (text 0x75). |  | `gm_CalcPersonWealth` `gm_CalculateGebaeudeValue` `gm_CheckPrivilege` `gm_CheckEntityStock` | `d2_RunSabotageDialog.c:70` |
| 3 | Prechecks | automatic | `already_ordered` | Rejected | The player already has a sabotage running against this building and is told so. | `msgbox = 0x1702` | `he_StartHandlungSearch` `he_fn_Handlung` `d2_ShowModalMessageBox` | `d2_RunSabotageDialog.c:79` |
| 4 | Prechecks | automatic | `blocked_4b` | Rejected | A running event of type 0x4b blocks the sabotage and the player is told so. What that event is, is not named beyond its number. | `msgbox = 0x1703` | `he_HasNoActiveEvent04b` `d2_ShowModalMessageBox` | `d2_RunSabotageDialog.c:86` |
| 5 | Prechecks | automatic | `blocked_2e` | Rejected | A running action of type 0x2e blocks the sabotage and the player is told so. What that action is, is not named beyond its number. | `msgbox = 0x1704` | `he_HasNoActiveAction0x2e` `d2_ShowModalMessageBox` | `d2_RunSabotageDialog.c:94` |
| 6 | Prechecks | automatic | `blocked_62` | Rejected | A running action of type 0x62 on the building blocks the sabotage and the player is told so. What that action is, is not named beyond its number. | `msgbox = 0x1705` | `he_HasNoActiveAction0x62` `d2_ShowModalMessageBox` | `d2_RunSabotageDialog.c:102` |
| 7 | Prechecks | automatic | `blocked_88` | Rejected | A running action of type 0x88 blocks the sabotage and the player is told so. What that action is, is not named beyond its number. | `msgbox = 0x409f` | `he_HasNoActiveAction0x88` `d2_ShowModalMessageBox` | `d2_RunSabotageDialog.c:107` |
| 8 | Prechecks | automatic |  | Dialog loop | All checks passed and the order scroll is shown. |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `d2_SetOverlayAnimation` `io_AppendText` `d2_GetWindowListItem` `d2_DrawLawCandidateStatus` | `d2_RunSabotageDialog.c:115` |
| 9 | Dialog loop | right-click |  | Dialog loop | The player backs out. No sabotage is ordered. | `close_requested = 1` |  | `d2_RunSabotageDialog.c:135` |
| 10 | Dialog loop | press-close |  | Dialog loop | The player closes the scroll. No sabotage is ordered. | `close_requested = 1` |  | `d2_RunSabotageDialog.c:135` |
| 11 | Dialog loop | choose-order |  | Dialog loop | The player orders the sabotage. The order goes to the server and a confirmation message is shown. Packet: type 0x19, +8 local player entity id, +0xc id of d2_VisitedBuilding, +0x36 = 1, +0x58 building id, +0x7c price. Log tag sabotage. | `msgbox = 0x1701`<br>`result = 1`<br>`close_requested = 1` | `cm_SendLogAction` `cm_SendCopyEntityData` `cm_SendTraceEnd` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunSabotageDialog.c:138` |
| 12 | Dialog loop | frame | `close_requested` | Closed | The scroll is destroyed and the result goes back to the caller. |  | `d2_DestroyForm` | `d2_RunSabotageDialog.c:134` |
| 13 | Dialog loop | frame |  | Dialog loop | Nothing asked for a close, so the dialog stays on screen for another frame. |  |  | `d2_RunSabotageDialog.c:134` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSabotageDialog(obj, record) | The city map picker hands over the building the player chose for sabotage. |
| `choose-order` | Order entry chosen | The player clicks the order line on the scroll. d2_DialogButtonAction equals 2 and d2_CurrentElementId is the list item of text 0x1700. |
| `press-close` | Button action 1 | The player presses the scroll's close control. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the general cancel gesture of the 2D UI. |
| `frame` | main_RunFrameLoop returns | One frame of the game ran (input, rendering, network) and control came back to the dialog. Frame mask 0x677c7. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_ok` | input | bool | 1 |  | record is not null and word record+0x27 is not 0xffff. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock accepts the price for the local player. |
| `discount` | input | bool | 0 |  | gm_CheckPrivilege(0x1b, local slot) has mask 2 set. The price is halved. |
| `already_ordered` | input | bool | 0 |  | An action of type 0x19 by the local player already has field +0xac equal to the building id. |
| `blocked_4b` | input | bool | 0 |  | he_HasNoActiveEvent04b returns 0. |
| `blocked_2e` | input | bool | 0 |  | he_HasNoActiveAction0x2e returns 0. |
| `blocked_62` | input | bool | 0 |  | he_HasNoActiveAction0x62 returns 0. |
| `blocked_88` | input | bool | 0 |  | he_HasNoActiveAction0x88 returns 0. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `msgbox` | output | int | 0 | 0 = none, 5889 = 0x1701 order confirmed, 5890 = 0x1702 already ordered, 5891 = 0x1703, 5892 = 0x1704, 5893 = 0x1705, 16543 = 0x409f | Text id of the message box shown, 0 for none. |
| `result` | output | bool | 0 |  | Return value. 1 when the order was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSabotageDialog` | C source | RELOC | GOLDTL `0x005bf0d0` | [`d2_RunSabotageDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSabotageDialog.c) |

## Notes

- The loop is a while loop: main_RunFrameLoop runs before the first input check.
- The packet buffer ev is also used for the 0x1705 message text, so the packet fields that the loop does not write keep whatever the stack held. The source comment records this as native behavior.
- No credit move is sent here. The price travels in the packet at +0x7c.
- Addresses: GOLD 0x005b3780, GOLDDE 0x005b3630, GOLDTL 0x005bf0d0 and GOLDDETL 0x005a1510.
