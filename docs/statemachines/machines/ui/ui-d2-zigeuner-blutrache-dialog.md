# Zigeuner Blutrache (gypsy blood feud) dialog

Generated from [`data/ui/ui-d2-zigeuner-blutrache-dialog.json`](../../data/ui/ui-d2-zigeuner-blutrache-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Lets the player name a victim (card 0) and up to four people to set against the victim (cards 1 to 4). The action point cost grows with the role level of each chosen person. The form redraws when a card changes and every 140 game ticks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-zigeuner-blutrache-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Zigeuner Blutrache (gypsy blood feud) dialog](../../svg/ui/ui-d2-zigeuner-blutrache-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry check" as s0
    state "Green message box∶ already used" as s1
    state "Returned without a form" as s2
    state "Form Locations\zigeuner\blutrache open" as s3
    state "In d2_OpenTargetPicker" as s4
    state "Message 0x41b9" as s5
    state "Form destroyed" as s6
    [*] --> s0
    s0 --> s1: call [usedFlag]
    s1 --> s2: ok
    s0 --> s3: call
    s3 --> s3: frame [refresh]
    s3 --> s6: rmb
    s3 --> s5: btn-start [victim && helpers ＞ 0 && blockerOk]
    s5 --> s6: ok
    s3 --> s6: btn-cancel
    s3 --> s4: card0
    s3 --> s4: card-helper [slots ＞ 1]
    s4 --> s3: returned
    s3 --> s3: ticks140
    s2 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry check |  | initial | The player asks the gypsies to stir up a blood feud. |  |
| Green message box: already used |  | normal | Texts txt_TextEntries[0x41b2] and txt_TextEntries[0x41b3]. |  |
| Returned without a form |  | final | The feud cannot be ordered, so the dialog is not shown. |  |
| Form Locations\zigeuner\blutrache open |  | normal | Loop flags 0x677c7. The start button is enabled only with a victim and a nonzero cost. |  |
| In d2_OpenTargetPicker |  | normal | Request kind 6, size 0x400, excluding the people already on the other four cards. |  |
| Message 0x41b9 |  | normal | The player is told that the gypsies will spread the rumours. |  |
| Form destroyed |  | final | The dialog for the Blutrache (blood feud) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry check | call | `usedFlag` | Green message box: already used | The player already ordered a blood feud that has not been cleared yet. |  | `d2_ShowGreenMessageBox` | `d2_RunZigeunerBlutracheDialog.c:104` |
| 1 | Green message box: already used | ok |  | Returned without a form | The player closes the notice. |  |  | `d2_RunZigeunerBlutracheDialog.c:106` |
| 2 | Entry check | call |  | Form Locations\zigeuner\blutrache open | The dialog opens with empty person cards. | `refresh = 1` | `d2_LoadForm` `d2_CreateButtonRow` | `d2_RunZigeunerBlutracheDialog.c:108` |
| 3 | Form Locations\zigeuner\blutrache open | frame | `refresh` | Form Locations\zigeuner\blutrache open | Cards at index >= slots are emptied. Cost is the sum over helper cards of role level / 3 + 2. | `refresh = 0` | `gm_CountBuildingExtensions` `d2_BuildPersonStatusDesc` `d2_DrawPersonCard` `amt_GetRoleLevel` `d2_SetElementEnabled` | `d2_RunZigeunerBlutracheDialog.c:133` |
| 4 | Form Locations\zigeuner\blutrache open | rmb |  | Form destroyed | The player right clicks to leave. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunZigeunerBlutracheDialog.c:175` |
| 5 | Form Locations\zigeuner\blutrache open | btn-start | `victim && helpers > 0 && blockerOk` | Message 0x41b9 | For each helper a relation change of -(50 + 50 * duel score) toward the victim is requested. Sets bit 8 in player field 0x1cc. | `started = 1` | `cm_RequestCopyEntityData` `gm_ModifyHealth` `cm_RequestChangeBits` `he_ShowZigeunerGroupMessage` `d2_ShowModalMessageBox` | `d2_RunZigeunerBlutracheDialog.c:179` |
| 6 | Message 0x41b9 | ok |  | Form destroyed | The player closes the confirmation and leaves the camp dialog. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunZigeunerBlutracheDialog.c:216` |
| 7 | Form Locations\zigeuner\blutrache open | btn-cancel |  | Form destroyed | The player cancels, so no Blutrache (blood feud) is started. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunZigeunerBlutracheDialog.c:219` |
| 8 | Form Locations\zigeuner\blutrache open | card0 |  | In d2_OpenTargetPicker | The player clicks the victim card to choose who the feud is aimed at. |  | `d2_OpenTargetPicker` | `d2_RunZigeunerBlutracheDialog.c:224` |
| 9 | Form Locations\zigeuner\blutrache open | card-helper | `slots > 1` | In d2_OpenTargetPicker | The player clicks a helper card to choose someone to turn against the victim. |  | `d2_OpenTargetPicker` | `d2_RunZigeunerBlutracheDialog.c:224` |
| 10 | In d2_OpenTargetPicker | returned |  | Form Locations\zigeuner\blutrache open | The chosen person (or nobody) is put on the card and the cost is recalculated. | `refresh = 1` |  | `d2_RunZigeunerBlutracheDialog.c:239` |
| 11 | Form Locations\zigeuner\blutrache open | ticks140 |  | Form Locations\zigeuner\blutrache open | Cards whose person slot was freed or reused (id differs from the cached id) are emptied first. | `refresh = 1` |  | `d2_RunZigeunerBlutracheDialog.c:247` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `frame` | Frame | One pass of the dialog frame loop. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-start` | Button 1 (start) | The player presses the button that starts the feud. |
| `btn-cancel` | Button 2 (cancel) | The player presses the cancel button. |
| `card0` | Victim card clicked | The player clicks the top card. |
| `card-helper` | Helper card 1 to 4 clicked | The player clicks one of the four lower cards. |
| `ticks140` | More than 140 game ticks since the last redraw | The periodic check that the people on the cards still exist is due. |
| `returned` | Target picker returns | The person picker has closed. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `usedFlag` | input | bool | 0 |  | Player byte +0x1cc has bit 8 (blood feud already used). |
| `slots` | input | int | 5 | 1..5 | gm_CountBuildingExtensions(building) + 1, the number of usable cards. |
| `victim` | internal | bool | 0 |  | Card 0 holds a person. |
| `helpers` | internal | int | 0 | 0..4 | Number of cards 1 to 4 that hold a person. |
| `pickOk` | input | bool | 1 |  | d2_OpenTargetPicker returned a person. |
| `blockerOk` | input | bool | 1 |  | d2_CheckActionBlocker(player, cost) == 1. |
| `refresh` | internal | bool | 1 |  | Redraw pending. |
| `started` | output | bool | 0 |  | The feud was started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunZigeunerBlutracheDialog` | C source | RELOC | GOLDTL `0x005e53b0` | [`d2_RunZigeunerBlutracheDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunZigeunerBlutracheDialog.c) |

## Notes

- The picker result is not tracked per card here; victim and helpers must be set by hand in the simulator. A cancelled picker clears the card.
- GOLD reads the window width as a short at stride 964, the other editions as an int at stride 972. GOLD is 1709 bytes, GOLDTL and GOLDDETL 1685.
- The start button is disabled by d2_SetElementEnabled when there is no victim or the cost is 0; the guard models that.
