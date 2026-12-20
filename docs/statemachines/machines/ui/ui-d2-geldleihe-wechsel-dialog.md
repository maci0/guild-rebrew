# Geldleihe Wechsel dialog

Generated from [`data/ui/ui-d2-geldleihe-wechsel-dialog.json`](../../data/ui/ui-d2-geldleihe-wechsel-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Wechsel (bill of exchange) desk of the Geldleihe (money lender). The player picks a money item from the lender's store and then a target town; the pair is confirmed in a nested dialog. While a transfer Handlung runs, no new one can be started.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-geldleihe-wechsel-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 9 | 19 | `running Handlung 0x27 and the two list selections` |

Reviewed: a second reader compared every transition with the code.

![Geldleihe Wechsel dialog](../../svg/ui/ui-d2-geldleihe-wechsel-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Transfer running?" as s1
    state "No item picked" as s2
    state "Item picked" as s3
    state "Transfer under way" as s4
    state "d2_ConfirmExchangeGoods" as s5
    state "d2_RunWechselGebuehrenDialog" as s6
    state "d2_ShowMoneyExchangeDialog" as s7
    state "Closed" as s8
    [*] --> s0
    s0 --> s1: open
    s1 --> s4: [transfer_running]
    s1 --> s2
    s2 --> s3: pick-item
    s3 --> s2: unpick-item
    s3 --> s5: pick-town
    s5 --> s1: sub-closed [confirmed]
    s5 --> s3: sub-closed
    s2 --> s6: click-fees
    s3 --> s6: click-fees
    s4 --> s6: click-fees
    s2 --> s7: click-exchange
    s3 --> s7: click-exchange
    s4 --> s7: click-exchange
    s6 --> s1: sub-closed
    s7 --> s1: sub-closed
    s2 --> s8: right-click
    s3 --> s8: right-click
    s4 --> s8: right-click
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Transfer running? |  | choice | The status line shows either the running transfer's target town (text 0x1901) or that none runs (0x1903). |  |
| No item picked |  | normal | The town rows are disabled until a store item is ticked. |  |
| Item picked |  | normal | The town rows are enabled; ticking a town asks for confirmation. |  |
| Transfer under way |  | normal | The store grid is not refreshed and a town tick has no effect. |  |
| d2_ConfirmExchangeGoods |  | normal | The nested confirmation for item and town is open. |  |
| d2_RunWechselGebuehrenDialog |  | normal | The fee setting dialog is open. |  |
| d2_ShowMoneyExchangeDialog |  | normal | The money exchange dialog is open. |  |
| Closed |  | final | Counters are reset, the form destroyed and the camera mode ended. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Transfer running? | The desk opens with up to four town rows. Text 0x190a appears when the lender holds no money. | `started = 0` | `d2_LoadForm` `d2_CreateButtonRow` `gm_SumContainerCredits` `d2_PopulateGeldleiheRows` | `d2_RunGeldleiheWechselDialog.c:146` |
| 1 | Transfer running? | automatic | `transfer_running` | Transfer under way | A transfer from this lender is already on its way. |  | `he_StartHandlungSearch` | `d2_RunGeldleiheWechselDialog.c:194` |
| 2 | Transfer running? | automatic |  | No item picked | No transfer runs, so a new one can be set up. |  |  | `d2_RunGeldleiheWechselDialog.c:216` |
| 3 | No item picked | pick-item |  | Item picked | The player ticks the money to send. |  | `d2_PopulateInventoryGrid` `d2_SetElementEnabled` | `d2_RunGeldleiheWechselDialog.c:217` |
| 4 | Item picked | unpick-item |  | No item picked | The player unticks the money. |  | `d2_SetElementEnabled` | `d2_RunGeldleiheWechselDialog.c:242` |
| 5 | Item picked | pick-town |  | d2_ConfirmExchangeGoods | The player ticks the target town. |  | `d2_FindSelectedListRow` `ResetDisplayCounters` `d2_ConfirmExchangeGoods` | `d2_RunGeldleiheWechselDialog.c:222` |
| 6 | d2_ConfirmExchangeGoods | sub-closed | `confirmed` | Transfer running? | The transfer was confirmed; all ticks are cleared. | `started++` |  | `d2_RunGeldleiheWechselDialog.c:228` |
| 7 | d2_ConfirmExchangeGoods | sub-closed |  | Item picked | The player backed out; the ticks stay. |  |  | `d2_RunGeldleiheWechselDialog.c:222` |
| 8 | No item picked | click-fees |  | d2_RunWechselGebuehrenDialog | The owner opens the fee settings. |  | `d2_RunWechselGebuehrenDialog` | `d2_RunGeldleiheWechselDialog.c:282` |
| 9 | Item picked | click-fees |  | d2_RunWechselGebuehrenDialog | The owner opens the fee settings. |  | `d2_RunWechselGebuehrenDialog` | `d2_RunGeldleiheWechselDialog.c:282` |
| 10 | Transfer under way | click-fees |  | d2_RunWechselGebuehrenDialog | The owner opens the fee settings. |  | `d2_RunWechselGebuehrenDialog` | `d2_RunGeldleiheWechselDialog.c:282` |
| 11 | No item picked | click-exchange |  | d2_ShowMoneyExchangeDialog | The player opens the money exchange from the desk before picking any money to send. |  | `d2_ShowMoneyExchangeDialog` | `d2_RunGeldleiheWechselDialog.c:285` |
| 12 | Item picked | click-exchange |  | d2_ShowMoneyExchangeDialog | The player opens the money exchange while money to send is picked. |  | `d2_ShowMoneyExchangeDialog` | `d2_RunGeldleiheWechselDialog.c:285` |
| 13 | Transfer under way | click-exchange |  | d2_ShowMoneyExchangeDialog | The player opens the money exchange while a transfer is still under way. |  | `d2_ShowMoneyExchangeDialog` | `d2_RunGeldleiheWechselDialog.c:285` |
| 14 | d2_RunWechselGebuehrenDialog | sub-closed |  | Transfer running? | Back at the desk; the running transfer is looked up again. |  |  | `d2_RunGeldleiheWechselDialog.c:193` |
| 15 | d2_ShowMoneyExchangeDialog | sub-closed |  | Transfer running? | Back at the desk; the running transfer is looked up again. |  |  | `d2_RunGeldleiheWechselDialog.c:193` |
| 16 | No item picked | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunGeldleiheWechselDialog.c:212` |
| 17 | Item picked | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunGeldleiheWechselDialog.c:212` |
| 18 | Transfer under way | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunGeldleiheWechselDialog.c:212` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGeldleiheWechselDialog(obj) | The game calls this function. |
| `pick-item` | Tick an item in the store grid | d2_PopulateInventoryGrid reports a selected store row. |
| `unpick-item` | Untick the item | No store row is selected any more. |
| `pick-town` | Tick a town row | d2_FindSelectedListRow reports a selected town. |
| `click-fees` | First row button | The player clicks this control of the dialog. |
| `click-exchange` | Second row button | The player clicks this control of the dialog. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `transfer_running` | input | bool | 0 |  | A Handlung of type 0x27 exists for this building. |
| `confirmed` | input | bool | 1 |  | d2_ConfirmExchangeGoods returned nonzero. |
| `started` | output | int | 0 |  | Confirmed transfers. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGeldleiheWechselDialog` | C source | RELOC | GOLDTL `0x005a6880` | [`d2_RunGeldleiheWechselDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGeldleiheWechselDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Scroll arrows (button actions 3 and 4) move the town and store lists by 0x4c pixels; they appear only with more than four rows (lines 252 to 294).
- GOLD 0x0059d730 was read: the dialog ends at 0x0059dd44 (tail jump to d3_EndCameraAndUiMode); the 2339 byte inventory extent also covers the next function at 0x0059dd50 (the geldleihe_info dialog). Up to 0x0059dd44 the call order matches GOLDTL 0x005a6880. The differences are the control record layout (32 byte stride, word fields) and the accept test: GOLD tests button action 0 (0x0059dcd3, global 0xf8a668), GOLDTL compares with 2 (0x005a6e18, global 0x100f1dc), as the WECHSEL_ACCEPT macro says.
- Loop flags 0x677c7.
