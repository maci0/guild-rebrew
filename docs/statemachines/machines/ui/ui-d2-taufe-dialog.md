# Taufe (baptism, change of confession) dialog

Generated from [`data/ui/ui-d2-taufe-dialog.json`](../../data/ui/ui-d2-taufe-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Church dialog that changes the confession byte (+0xc) of the local player. In the player's own church it flips the confession of the player and family for 15 percent of wealth; in another owner's church it adopts that owner's confession for 1 percent of wealth.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-taufe-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Taufe (baptism, change of confession) dialog](../../svg/ui/ui-d2-taufe-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry checks" as s0
    state "Returned without a form" as s1
    state "Message 0x1970∶ same confession already" as s2
    state "Own church∶ offer to flip confession" as s3
    state "Foreign church∶ offer to convert" as s4
    state "Confirmation message box" as s5
    state "Form destroyed" as s6
    [*] --> s0
    s0 --> s1: call [!valid]
    s0 --> s3: call [own]
    s0 --> s2: call [same]
    s0 --> s4: call
    s2 --> s1: ok
    s3 --> s5: pick-yes [canPay]
    s4 --> s5: pick-yes [canPay]
    s3 --> s6: pick-no
    s4 --> s6: pick-no
    s3 --> s6: rmb
    s4 --> s6: rmb
    s5 --> s6: ok
    s1 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry checks |  | initial | The player visits a church to change confession and the game checks who owns the church. |  |
| Returned without a form |  | final | No conversion is possible here, so no dialog is shown. |  |
| Message 0x1970: same confession already |  | normal | The player is told that they already share the confession of this church. |  |
| Own church: offer to flip confession |  | normal | Text 0x1976, entries 0x1977. Price is (int)(wealth * 0.01) * 15, so the 1 percent is truncated before it is multiplied. |  |
| Foreign church: offer to convert |  | normal | Text 0x1971, entries 0x1972. Price is (int)(wealth * 0.01). |  |
| Confirmation message box |  | normal | Text 0x1979 in the own church, 0x1973 in a foreign church. |  |
| Form destroyed |  | final | The dialog for the Taufe (baptism, change of confession) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry checks | call | `!valid` | Returned without a form | The church has no valid owner. |  |  | `d2_RunTaufeDialog.c:85` |
| 1 | Entry checks | call | `own` | Own church: offer to flip confession | It is the player's own church, so the offer is to switch the whole family to the other confession. | `pricePercent = 15` | `d2_LoadForm` | `d2_RunTaufeDialog.c:91` |
| 2 | Entry checks | call | `same` | Message 0x1970: same confession already | The player already has the confession of this church. | `textId = 0x1970` | `d2_ShowModalMessageBox` | `d2_RunTaufeDialog.c:157` |
| 3 | Entry checks | call |  | Foreign church: offer to convert | The church belongs to someone of the other confession, so the offer is to convert to it. | `pricePercent = 1` | `d2_LoadForm` | `d2_RunTaufeDialog.c:162` |
| 4 | Message 0x1970: same confession already | ok |  | Returned without a form | The player closes the notice. |  |  | `d2_RunTaufeDialog.c:160` |
| 5 | Own church: offer to flip confession | pick-yes | `canPay` | Confirmation message box | The price is paid to nobody (transfer target -1). Also writes the new confession to the entities in ref_table[3..7] and posts text 0x1978 to every other record of type 6 or 7. | `confession = 1 - confession`<br>`textId = 0x1979` | `cm_RequestTransferCurrencyNoKill` `cm_RequestChangeAttribute` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `d2_RunTaufeDialog.c:116` |
| 6 | Foreign church: offer to convert | pick-yes | `canPay` | Confirmation message box | The price goes to the owner. An owner of type 6 or 7 gets message 0x1974. | `confession = ownerConfession`<br>`textId = 0x1973` | `cm_RequestTransferCurrencyNoKill` `cm_RequestChangeAttribute` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `d2_RunTaufeDialog.c:185` |
| 7 | Own church: offer to flip confession | pick-no |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunTaufeDialog.c:146` |
| 8 | Foreign church: offer to convert | pick-no |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunTaufeDialog.c:203` |
| 9 | Own church: offer to flip confession | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunTaufeDialog.c:107` |
| 10 | Foreign church: offer to convert | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunTaufeDialog.c:176` |
| 11 | Confirmation message box | ok |  | Form destroyed | The player closes the confirmation and leaves the church dialog. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunTaufeDialog.c:142` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `pick-yes` | First list entry clicked | The player clicks the first answer in the text list, the one that agrees. |
| `pick-no` | Second list entry clicked | The player clicks the second answer in the text list, the one that declines. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | Building argument is not null and its owner slot is not 0xffff. |
| `own` | input | bool | 0 |  | The building owner slot equals gm_LocalPlayerSlot. |
| `same` | input | bool | 0 |  | Owner confession equals the player confession. |
| `canPay` | input | bool | 1 |  | gm_CheckEntityStock(player, price, town) != 0. |
| `confession` | internal | int | 0 | 0..1 | Confession byte of the local player (0 or 1). |
| `ownerConfession` | input | int | 1 | 0..1 | Confession byte of the church owner. |
| `pricePercent` | output | int | 0 |  | Price as percent of gm_CalcPersonWealth. |
| `textId` | output | int | 0 |  | Text id of the last message box. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTaufeDialog` | C source | RELOC | GOLDTL `0x005ab810` | [`d2_RunTaufeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunTaufeDialog.c) |

## Notes

- When the player cannot pay, the first entry does nothing and the form stays open.
- The confession name text is 0x197a or 0x197c plus the confession value, chosen by whether the year value is at least 0x75.
- d3_EndCameraAndUiMode is not reached on the two early returns or after message 0x1970.
