# Buergerrecht purchase dialog

Generated from [`data/ui/ui-d2-buergerrecht-dialog.json`](../../data/ui/ui-d2-buergerrecht-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Town hall dialog that sells the Buergerrecht (citizenship) for 0x3e80. Any button closes it; the accept button also pays and grants the right when the stock check passes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-buergerrecht-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Buergerrecht purchase dialog](../../svg/ui/ui-d2-buergerrecht-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Wealth check" as s1
    state "Too poor" as s2
    state "Offer shown" as s3
    state "Accept pressed" as s4
    state "Closed, right granted" as s5
    state "Closed without purchase" as s6
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [!wealth_ok]
    s1 --> s3
    s3 --> s4: click-accept
    s4 --> s5: [can_pay]
    s4 --> s6
    s3 --> s6: click-other
    s3 --> s6: right-click
    s2 --> [*]
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Wealth check |  | choice | Decides whether the player is rich enough to be offered citizenship. |  |
| Too poor |  | final | Message box with text 0x1a00, then d3_EndCameraAndUiMode. No form is loaded. |  |
| Offer shown |  | normal | Form str_Locations_Rathaus_Buergerrecht with text 0x19fe. d2_DialogButtonAction is reset to -1. |  |
| Accept pressed |  | choice | The player wants to buy; the money is checked once more. |  |
| Closed, right granted |  | final | After d2_DestroyForm the tutorial input 0x2e is dispatched a second time with argument 1. |  |
| Closed without purchase |  | final | The dialog is gone and nothing was bought. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Wealth check | The game calls the function, which starts this dialog. | `granted = 0` | `gm_AccumulateTyped2` `gm_QueryEntities` | `d2_RunBuergerrechtDialog.c:73` |
| 1 | Wealth check | automatic | `!wealth_ok` | Too poor | The player owns too little, so only a refusal message appears. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` `d3_EndCameraAndUiMode` | `d2_RunBuergerrechtDialog.c:76` |
| 2 | Wealth check | automatic |  | Offer shown | The town hall shows the offer with its price. |  | `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` | `d2_RunBuergerrechtDialog.c:84` |
| 3 | Offer shown | click-accept |  | Accept pressed | The player agrees to buy the citizenship. |  |  | `d2_RunBuergerrechtDialog.c:95` |
| 4 | Accept pressed | automatic | `can_pay` | Closed, right granted | Sends message type 0x69 for the buyer and for the other entities of type 6 or 7 (slots 0 to 767, at most gm_PlayerCount of them), moves 0x3e80 (slot kind 0) from the player to the town hall entity and clears mask 0x4000 in the flags at +0x1c8. Confirmation text 0x19ff and tutorial input 0x2e follow. | `granted = 1` | `gm_CheckEntityStock` `d2_IsTutorialInactive` `gm_AddTime` `gm_RandomMod` `cm_SendCopyEntityData` `cm_RequestTransferCurrencyNoKill` `cm_RequestChangeBits` `io_FormatTextBuffer` `d2_DispatchTutorialInput` `d2_ShowModalMessageBox` | `d2_RunBuergerrechtDialog.c:95` |
| 5 | Accept pressed | automatic |  | Closed without purchase | The player holds less than 0x3e80 of the town currency. gm_CheckEntityStock shows text 0x75 (not enough money) and the dialog closes without a purchase. |  | `gm_CheckEntityStock` `d2_ShowModalMessageBox` | `d2_RunBuergerrechtDialog.c:229` |
| 6 | Offer shown | click-other |  | Closed without purchase | The player declines with another button. |  |  | `d2_RunBuergerrechtDialog.c:229` |
| 7 | Offer shown | right-click |  | Closed without purchase | The player right clicks, which dismisses the dialog. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunBuergerrechtDialog.c:91` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunBuergerrechtDialog(p) | The game calls this function. |
| `click-accept` | Accept button (action 2) | d2_DialogButtonAction is -1 when idle, 2 for the accept button (0 in the GOLD build) and 1 for the cancel button. |
| `click-other` | Any other button | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `wealth_ok` | input | bool | 1 |  | gm_AccumulateTyped2(local player) >= 0x3e80: the summed amount of the player's currency objects for the active town reaches the price. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(player, 0x3e80, town) result. |
| `granted` | output | bool | 0 |  | Local ok flag: the purchase was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBuergerrechtDialog` | C source | RELOC | GOLDTL `0x005a92c0` | [`d2_RunBuergerrechtDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBuergerrechtDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The message time is game time plus 5 minutes while the tutorial is active, otherwise plus 1 to 3 hours (gm_AddTime(time, hours, minutes, seconds), lines 123 to 128).
- The loop is a do/while, so the button test runs once before the first main_RunFrameLoop call.
