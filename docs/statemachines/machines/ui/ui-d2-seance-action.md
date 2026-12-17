# Seance action flow

Generated from [`data/ui/ui-d2-seance-action.json`](../../data/ui/ui-d2-seance-action.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Runs one Seance (spirit summoning at a rented grave) for the local player. It needs a grave slot entry for the building, shows the seance menu, charges the chosen ritual (status bit 0x800000 and an action point cost) and then runs the result dialog for kind 1, 2 or 3.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-seance-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Seance action flow](../../svg/ui/ui-d2-seance-action.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Grave slot check" as s1
    state "Seance menu" as s2
    state "Charge and dispatch" as s3
    state "1 Evidence seance" as s4
    state "2 Item seance" as s5
    state "3 Treasure seance" as s6
    state "Ended" as s7
    state "Rejected" as s8
    [*] --> s0
    s0 --> s1: enter
    s1 --> s8: [!slot_found]
    s1 --> s7: [!form_ok]
    s1 --> s2
    s2 --> s7: menu-cancelled
    s2 --> s3: menu-accepted
    s3 --> s4: [kind == 1]
    s3 --> s5: [kind == 2]
    s3 --> s6: [kind == 3]
    s3 --> s7
    s4 --> s7: dialog-closed
    s5 --> s7: dialog-closed
    s6 --> s7: dialog-closed
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Grave slot check |  | choice | The game checks whether the player has rented a grave here, which a seance needs. |  |
| Seance menu |  | normal | The player sees the rented graves and chooses whose spirit to call and which ritual to hold. Rent a grave form created by d2_CreateRentAGraveDialog, driven by d2_RunSeanceMenu. The form is destroyed when the menu returns. | [Seance menu loop](ui-d2-seance-menu.md) |
| Charge and dispatch |  | choice | The ritual is paid for and the matching result screen is selected. |  |
| 1 Evidence seance | `1` | normal | The spirit is asked for evidence against an enemy. | [Seance result dialog: evidence](ui-d2-seance-dialog.md) |
| 2 Item seance | `2` | normal | The spirit is asked for a rare object. | [Seance result dialog: item](ui-d2-seance-items-dialog.md) |
| 3 Treasure seance | `3` | normal | The spirit is asked for treasure. | [Seance result dialog: treasure](ui-d2-seance-treasure-dialog.md) |
| Ended |  | final | The seance is over and the camera and UI return to normal play. d3_EndCameraAndUiMode (tail jump). |  |
| Rejected |  | final | The player has no rented grave here and is told so. The seance never starts. Message box only, no d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Grave slot check | The game looks for the player's rented grave in this building. | `ap_paid = 0`<br>`bit_requested = 0`<br>`msgbox = 0` | `FindSlotEntryFiltered` | `0x0058eea5` |
| 1 | Grave slot check | automatic | `!slot_found` | Rejected | No rented grave was found, so a message box explains that the seance is not possible. Branch to 0x58eff9, call at 0x58f002. | `msgbox = 1` | `d2_ShowModalMessageBox` | `0x0058eeb1` |
| 2 | Grave slot check | automatic | `!form_ok` | Ended | The grave list could not be built, so the seance ends without a menu. Tail jump at 0x58ef14. |  | `d2_CreateRentAGraveDialog` `d3_EndCameraAndUiMode` | `0x0058ef0a` |
| 3 | Grave slot check | automatic |  | Seance menu | The grave list is shown and the seance menu starts. |  | `gm_GetEntitySlotIndex` `io_FormatTextBuffer` `d2_CreateRentAGraveDialog` `d2_RunSeanceMenu` | `0x0058ef24` |
| 4 | Seance menu | menu-cancelled |  | Ended | The player backed out; nothing is charged. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x0058ef3a` |
| 5 | Seance menu | menu-accepted |  | Charge and dispatch | The player committed to a ritual. The player is marked as having held a seance (status bit 0x800000, exact meaning of the bit not established) and pays the ritual's price in action points. gm_ModifyHealth at 0x58ef93 is skipped when cost is 0 (test at 0x58ef73). | `bit_requested = 1`<br>`ap_paid = cost` | `d2_DestroyForm` `cm_RequestChangeBits` `gm_ModifyHealth` | `0x0058ef67` |
| 6 | Charge and dispatch | automatic | `kind == 1` | 1 Evidence seance | Ritual 1 was chosen: the evidence seance runs. Call at 0x58efe4. |  | `d2_RunSeanceDialog` | `0x0058efa0` |
| 7 | Charge and dispatch | automatic | `kind == 2` | 2 Item seance | Ritual 2 was chosen: the object seance runs. Call at 0x58efc9. |  | `d2_RunSeanceItemsDialog` | `0x0058efa3` |
| 8 | Charge and dispatch | automatic | `kind == 3` | 3 Treasure seance | Ritual 3 was chosen: the treasure seance runs. Call at 0x58efae. |  | `d2_RunSeanceTreasureDialog` | `0x0058efa6` |
| 9 | Charge and dispatch | automatic |  | Ended | No known ritual kind was returned, so nothing more happens. |  | `d3_EndCameraAndUiMode` | `0x0058efa6` |
| 10 | 1 Evidence seance | dialog-closed |  | Ended | The evidence seance is over. |  | `d3_EndCameraAndUiMode` | `0x0058eff4` |
| 11 | 2 Item seance | dialog-closed |  | Ended | The player closes the result of the object seance and the seance is over. |  | `d3_EndCameraAndUiMode` | `0x0058efd9` |
| 12 | 3 Treasure seance | dialog-closed |  | Ended | The treasure seance is over. |  | `d3_EndCameraAndUiMode` | `0x0058efbe` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSeanceAction(building) | The player starts a Seance (spirit summoning) at a Friedhof (graveyard) building. |
| `menu-accepted` | d2_RunSeanceMenu returns nonzero | The player picked a grave and a ritual in the seance menu. |
| `menu-cancelled` | d2_RunSeanceMenu returns 0 | The player left the seance menu without choosing a ritual. |
| `dialog-closed` | Result dialog returns | The player closed the result screen of the ritual. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_found` | input | bool | 1 |  | FindSlotEntryFiltered(local slot, building, 0, gm_SameEntityId, 0xff) found the grave slot entry. |
| `form_ok` | input | bool | 1 |  | d2_CreateRentAGraveDialog(dlg, g_14b5650) returned nonzero. |
| `kind` | input | int | 1 | 0 = none, 1 = evidence seance, 2 = item seance, 3 = treasure seance | result.kind written by d2_OpenSeanceDialog. |
| `cost` | input | int | 4 | 0..8 | result.cost, the action point price of the ritual. |
| `ap_paid` | output | int | 0 |  | Action points charged: the amount passed negated to gm_ModifyHealth. |
| `bit_requested` | output | bool | 0 |  | cm_RequestChangeBits(entity, 0x1cc, 4, 0x800000, 0) was sent. |
| `msgbox` | output | bool | 0 |  | The message box with text g_14b5674 was shown because no grave slot exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSeanceAction` | native disassembly | NEAR_MATCHING | GOLDTL `0x0058ee70` | [`d2_RunSeanceAction.c`](../../../../src/Develop/Units/d2.v1/d2_RunSeanceAction.c) |

## Sub-machines

- [Seance formula playback](ui-d2-seance.md): Shows the seance incantation before a result dialog. Eight formula lines are rolled, the crypt script is started, and the lines appear one by one. With sound ready each line follows its voice clip. Without sound a tick timer paces the lines and then closes the form.
- [Seance menu loop](ui-d2-seance-menu.md): Modal loop over the rent a grave form during a seance. A button press on one of the 8 grave entries stores its index and opens d2_OpenSeanceDialog. A nonzero result closes the loop with return value 1. A right click closes it with 0.
- [Seance result dialog: evidence](ui-d2-seance-dialog.md): Result of seance kind 1. After the formula playback it either links up to 4 pieces of evidence against the most wanted crime target, pays a random money gift when no target exists, or reports that the spirit did not come. A right click closes the Friedhof form.
- [Seance result dialog: item](ui-d2-seance-items-dialog.md): Result of seance kind 2. After the formula playback it grants one of 15 objects (ids 0x2b8 to 0x2c6) the player does not own yet, or a money gift when the player carries 6 objects and none of them is a seance object usable now, or when all 15 seance objects count as blocked, or reports that the spirit did not come.
- [Seance result dialog: treasure](ui-d2-seance-treasure-dialog.md): Result of seance kind 3. After the formula playback the player either receives a quarter of the own wealth, clamped to 0x27100..0xc3500, together with a type 0x8e event message, or the spirit does not come.

## Notes

- NEAR_MATCHING in GOLD, GOLDDETL and GOLDTL. All transitions were read from the GOLDTL listing at 0x0058ee70 (419 bytes). The control flow equals the C body.
- d2_OpenSeanceDialog sets kind from the pressed ritual button times d2_CheckActionBlocker(local slot, 4, 6 or 8), so the costs match those action point checks. That function belongs to another part of the ui slice.
- Callers: d2_RunFriedhofSeanceMenu and, in GOLD only, d2_RunSeanceContactDialog.
