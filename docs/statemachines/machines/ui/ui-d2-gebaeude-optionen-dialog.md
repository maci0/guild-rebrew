# Gebaeude options panel

Generated from [`data/ui/ui-d2-gebaeude-optionen-dialog.json`](../../data/ui/ui-d2-gebaeude-optionen-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Options panel of a Gebaeude (building). The owner or user gets the management options, a stranger gets purchase options. Each option opens its own dialog; three options ask a yes or no question and act directly.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gebaeude-optionen-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 14 | 32 | `d2_CurrentElementId against the option handles` |

Reviewed: a second reader compared every transition with the code.

![Gebaeude options panel](../../svg/ui/ui-d2-gebaeude-optionen-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "May open?" as s1
    state "Not opened" as s2
    state "Option list" as s3
    state "d2_RunTechTreeDialog" as s4
    state "d2_ShowSellGebaeudeDialog" as s5
    state "d2_ShowRenovationDialog" as s6
    state "d2_RunSellGebaeudeDialog" as s7
    state "d2_ShowGebaeudeSaleDialog" as s8
    state "d2_RunRoomUpgradeDialog" as s9
    state "d2_RunBuildingUpgradeDialog" as s10
    state "d2_RunFireExtinguishDialog" as s11
    state "d2_ShowTechTreeEffects" as s12
    state "Closed" as s13
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [in_change || !tutorial_ok]
    s1 --> s3
    s3 --> s4: click-tech [(owns || runs) && !locked]
    s3 --> s5: click-sell [(owns || runs) && mode != 2 && !for_sale && !lo…]
    s3 --> s6: click-renovate [(owns || runs) && !locked && !net_lock]
    s3 --> s7: click-offer [!(owns || runs) && mode != 3 && mode != 5 && !s…]
    s3 --> s8: click-sale [(owns || runs) && mode != 2 && for_sale && !net…]
    s3 --> s9: click-rooms [(owns || runs) && has_rooms && !net_lock]
    s3 --> s10: click-upgrade [(owns || runs) && mode != 2 && !upgrading && !n…]
    s3 --> s11: click-fire [runs && burning]
    s3 --> s12: click-effects
    s3 --> s3: click-wohnsitz [runs]
    s3 --> s13: click-demolish [(owns || runs) && mode != 2 && !locked && !net_…]
    s3 --> s3: click-demolish [(owns || runs) && mode != 2 && !locked && !net_…]
    s3 --> s3: click-buy [!(owns || runs) && mode != 3 && mode != 5 && sa…]
    s3 --> s3: click-buy [!(owns || runs) && mode != 3 && mode != 5 && sa…]
    s3 --> s3: click-buy [!(owns || runs) && mode != 3 && mode != 5 && sa…]
    s3 --> s13: click-return [(owns || runs) && mode == 2 && confirm]
    s3 --> s3: click-return [(owns || runs) && mode == 2]
    s3 --> s3: click-take [cheat]
    s4 --> s3: sub-closed
    s5 --> s3: sub-closed
    s6 --> s3: sub-closed
    s7 --> s3: sub-closed
    s8 --> s3: sub-closed
    s9 --> s3: sub-closed
    s10 --> s3: sub-closed
    s11 --> s3: sub-closed
    s12 --> s3: sub-closed
    s3 --> s13: right-click
    s3 --> s13: building-gone
    s2 --> [*]
    s13 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| May open? |  | choice | A building under construction or demolition (flag 0x400) has no panel, and the tutorial can block it. |  |
| Not opened |  | final | No panel appears. |  |
| Option list |  | normal | Parchment panel with the owner, mood and value of the building and the options that fit the viewer. The list is rebuilt when the building flags or the fire state change. |  |
| d2_RunTechTreeDialog |  | normal | The tech tree of the building is open. The panel is hidden meanwhile. |  |
| d2_ShowSellGebaeudeDialog |  | normal | The owner is putting the building up for sale. The panel is hidden meanwhile. |  |
| d2_ShowRenovationDialog |  | normal | The renovation dialog is open. The panel is hidden meanwhile. |  |
| d2_RunSellGebaeudeDialog |  | normal | A dialog about acquiring someone else's building is open. The panel is hidden meanwhile. |  |
| d2_ShowGebaeudeSaleDialog |  | normal | The running sale of the building is shown. The panel is hidden meanwhile. |  |
| d2_RunRoomUpgradeDialog |  | normal | The room extension dialog is open. The panel is hidden meanwhile. |  |
| d2_RunBuildingUpgradeDialog |  | normal | The upgrade check chain runs. The panel is hidden meanwhile. | [Building upgrade request](ui-d2-building-upgrade-dialog.md) |
| d2_RunFireExtinguishDialog |  | normal | The fire fighting dialog is open. The panel is hidden meanwhile. | [Fire extinguish dialog](ui-d2-fire-extinguish-dialog.md) |
| d2_ShowTechTreeEffects |  | normal | The list of active tech effects is shown. The panel is hidden meanwhile. |  |
| Closed |  | final | The panel is gone. If the name field existed, its text was sent as the new building name. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | May open? | The player opens the options of a building. | `renamed = 0` |  | `0x005c3f80` |
| 1 | May open? | automatic | `in_change \|\| !tutorial_ok` | Not opened | The building cannot be handled now. The tutorial flag is 0x100 for own buildings and 0x4000 for others. |  | `d2_TutorialAllowsFlag` | `0x005c3f9a` |
| 2 | May open? | automatic |  | Option list | The panel opens. For a foreign building on sale the sale Handlung (type 0x1b) is looked up. | `renamed = owns` | `gm_GetBuildingTypeCategory` `d2_LoadForm` `gm_CalculateGebaeudeValue` `he_StartHandlungSearch` | `0x005c3ffd` |
| 3 | Option list | click-tech | `(owns \|\| runs) && !locked` | d2_RunTechTreeDialog | The owner opens the tech tree. Not offered for prototype kinds 3 and 0x21. |  | `d2_SetFormVisibility` `d2_RunTechTreeDialog` | `0x005c454c` |
| 4 | Option list | click-sell | `(owns \|\| runs) && mode != 2 && !for_sale && !locked && !net_lock` | d2_ShowSellGebaeudeDialog | The owner wants to sell the building. |  | `d2_SetFormVisibility` `d2_ShowSellGebaeudeDialog` | `0x005c457b` |
| 5 | Option list | click-renovate | `(owns \|\| runs) && !locked && !net_lock` | d2_ShowRenovationDialog | The owner wants to repair the building. |  | `d2_SetFormVisibility` `d2_ShowRenovationDialog` | `0x005c4598` |
| 6 | Option list | click-offer | `!(owns \|\| runs) && mode != 3 && mode != 5 && !sale_offer && !offer_blocked && !net_lock` | d2_RunSellGebaeudeDialog | A stranger starts a purchase request for a building that is not on sale. Not offered for prototype kind 1. |  | `d2_SetFormVisibility` `d2_RunSellGebaeudeDialog` | `0x005c45b5` |
| 7 | Option list | click-sale | `(owns \|\| runs) && mode != 2 && for_sale && !net_lock` | d2_ShowGebaeudeSaleDialog | The owner looks at the running sale. |  | `d2_SetFormVisibility` `d2_ShowGebaeudeSaleDialog` | `0x005c45d2` |
| 8 | Option list | click-rooms | `(owns \|\| runs) && has_rooms && !net_lock` | d2_RunRoomUpgradeDialog | The owner wants to extend the rooms. Offered when the prototype has more than one room. |  | `d2_SetFormVisibility` `d2_RunRoomUpgradeDialog` | `0x005c45ef` |
| 9 | Option list | click-upgrade | `(owns \|\| runs) && mode != 2 && !upgrading && !net_lock` | d2_RunBuildingUpgradeDialog | The owner wants to raise the building to its next level. |  | `d2_SetFormVisibility` `d2_RunBuildingUpgradeDialog` | `0x005c464b` |
| 10 | Option list | click-fire | `runs && burning` | d2_RunFireExtinguishDialog | The building burns and the owner tries to put the fire out. |  | `d2_SetFormVisibility` `d2_RunFireExtinguishDialog` | `0x005c493f` |
| 11 | Option list | click-effects |  | d2_ShowTechTreeEffects | A button action without a current element is meant to open the overview of the building's upgrade effects. The handles are compared in order without a -1 test (0x005c4531 to 0x005c480d), so the action first matches any earlier option whose handle is -1: the tech tree for strangers, else the first unoffered option whose net_lock test passes, else the Wohnsitz request (no net_lock test). This branch is reached only when all of those fail. |  | `d2_ShowTechTreeEffects` | `0x005c481b` |
| 12 | Option list | click-wohnsitz | `runs` | Option list | The player makes this house the Wohnsitz (residence). Offered for prototype kind 2 when it is not the residence already. |  | `cm_RequestSetWohnsitz` | `0x005c4624` |
| 13 | Option list | click-demolish | `(owns \|\| runs) && mode != 2 && !locked && !net_lock && confirm` | Closed | After the question 0x17c7 is confirmed, message type 0x20 is sent for the building and the panel closes. The option is hidden while flags 0x18 are set; the text suggests giving the building up, the exact effect is not named in this function. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` `cm_SendCopyEntityData` | `0x005c4717` |
| 14 | Option list | click-demolish | `(owns \|\| runs) && mode != 2 && !locked && !net_lock` | Option list | The player answers no to the question. |  | `d2_ShowModalMessageBox` | `0x005c4695` |
| 15 | Option list | click-buy | `!(owns \|\| runs) && mode != 3 && mode != 5 && sale_offer && !net_lock && !can_build` | Option list | The player may not own this type of building; message g_14ab294. |  | `gm_CanBuildBuildingType` `d2_ShowModalMessageBox` | `0x005c4759` |
| 16 | Option list | click-buy | `!(owns \|\| runs) && mode != 3 && mode != 5 && sale_offer && !net_lock && cash_ok && confirm` | Option list | The player has more cash than the asking price and confirms question 0x17db, so the building is bought. |  | `gm_AccumulateTyped2` `d2_ShowModalMessageBox` `gm_BuyBuilding` | `0x005c47f6` |
| 17 | Option list | click-buy | `!(owns \|\| runs) && mode != 3 && mode != 5 && sale_offer && !net_lock` | Option list | Too little cash or the player declined; nothing is bought. |  |  | `0x005c4799` |
| 18 | Option list | click-return | `(owns \|\| runs) && mode == 2 && confirm` | Closed | The owner hands a category 2 building back to the town for half of the sum of fields +0x65 and +0x69 (question 0x17e3). |  | `d2_ShowModalMessageBox` `cm_RequestMoveCredits` `cm_SendSetGebBesitzer` `cm_RequestChangeAttribute` | `0x005c48d9` |
| 19 | Option list | click-return | `(owns \|\| runs) && mode == 2` | Option list | The owner declined the question. |  |  | `0x005c48b3` |
| 20 | Option list | click-take | `cheat` | Option list | Debug: the local player becomes owner and user of the building. |  | `cm_SendSetGebBesitzer` | `0x005c4849` |
| 21 | d2_RunTechTreeDialog | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 22 | d2_ShowSellGebaeudeDialog | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 23 | d2_ShowRenovationDialog | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 24 | d2_RunSellGebaeudeDialog | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 25 | d2_ShowGebaeudeSaleDialog | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 26 | d2_RunRoomUpgradeDialog | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 27 | d2_RunBuildingUpgradeDialog | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 28 | d2_RunFireExtinguishDialog | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 29 | d2_ShowTechTreeEffects | sub-closed |  | Option list | The nested dialog ended; the panel is shown again and rebuilt. |  | `d2_SetFormVisibility` | `0x005c4950` |
| 30 | Option list | right-click |  | Closed | The player dismisses the panel. A right click while a control such as the name field is selected does not close. |  |  | `0x005c451e` |
| 31 | Option list | building-gone |  | Closed | The building no longer exists, so its options panel closes itself. |  | `gm_SearchTable67` | `0x005c40a3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGebaeudeOptionenDialog(building) | The game calls this function. |
| `click-tech` | Tech tree item (text 0x17ac) | The player clicks this control of the dialog. |
| `click-sell` | Sell item (text 0x17a4) | The player clicks this control of the dialog. |
| `click-renovate` | Renovate item (text 0x17a5) | The player clicks this control of the dialog. |
| `click-offer` | Stranger's first item (text 0x17ad) | The player clicks this control of the dialog. |
| `click-sale` | Sale status item (text 0x17a7) | The player clicks this control of the dialog. |
| `click-rooms` | Rooms item (text 0x17a8) | The player clicks this control of the dialog. |
| `click-upgrade` | Upgrade item (text 0x17ab) | The player clicks this control of the dialog. |
| `click-fire` | Extinguish item (text 0x17b0) | The player clicks this control of the dialog. |
| `click-effects` | Button action with no current element | A button action arrives while d2_CurrentElementId is -1. |
| `click-wohnsitz` | Residence item (text 0x17a9) | The player clicks this control of the dialog. |
| `click-demolish` | Item with text 0x17a6 | The player clicks this control of the dialog. |
| `click-buy` | Buy item (text 0x17aa) | The player clicks this control of the dialog. |
| `click-return` | Return item (text 0x17af) | The player clicks this control of the dialog. |
| `click-take` | Debug item (text 0x1ba7) | The player clicks this control of the dialog. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `right-click` | Right mouse button released with no control selected | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `building-gone` | Flag 0x400 set or gm_SearchTable67 fails | The building enters construction or demolition or leaves the building table while the panel is open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_change` | input | bool | 0 |  | Building state flag 0x400. |
| `tutorial_ok` | input | bool | 1 |  | d2_TutorialAllowsFlag for the viewer's side. |
| `owns` | input | bool | 1 |  | Field +0x25 (owner slot) is the local player. |
| `runs` | input | bool | 1 |  | Field +0x27 (user slot) is the local player. |
| `mode` | input | int | 1 | 0..8 | gm_GetBuildingTypeCategory(type). |
| `for_sale` | input | bool | 0 |  | State flag 0x2: the building is on sale. |
| `sale_offer` | input | bool | 0 |  | A Handlung of type 0x1b exists for this building (stranger view of a building on sale). |
| `offer_blocked` | input | bool | 0 |  | State flag 0x200: the stranger's first item is disabled. |
| `locked` | input | bool | 0 |  | State flag 0x4: tech tree, sell, renovate and the 0x17a6 item are disabled. |
| `upgrading` | input | bool | 0 |  | State flag 0x40: the upgrade item is disabled. |
| `has_rooms` | input | bool | 1 |  | Prototype byte +0x21 is above 1. |
| `burning` | input | bool | 0 |  | A fire Handlung (type 0x4f) exists for this building. |
| `net_lock` | input | bool | 0 |  | Bit 0x80 of the low byte of gm_ClientModeFlags. Blocks the options that change ownership or cost money. |
| `can_build` | input | bool | 1 |  | gm_CanBuildBuildingType(type, local player) == 1. |
| `cash_ok` | input | bool | 1 |  | gm_AccumulateTyped2(local player) is above the asking price at +0xb0 of the sale Handlung. |
| `confirm` | input | bool | 1 |  | Answer to the yes or no message box. |
| `cheat` | input | bool | 0 |  | gm_AllEntitiesControllable. |
| `renamed` | output | bool | 0 |  | The name edit field exists, so the name is written back on close. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGebaeudeOptionenDialog` | native disassembly | RELOC | GOLDTL `0x005c3f10` | [`d2_RunGebaeudeOptionenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGebaeudeOptionenDialog.c) |

## Notes

- The C body has status SIZE_MISMATCH in all three editions. Read from GoldTL 0x005c3f10; the dispatch agrees with the C body.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Guards combine the conditions under which an option is added to the list (0x005c4160 to 0x005c4494) with the click test; the click handlers themselves only compare control ids.
- The stranger view also needs prototype kind other than 1; the tech tree needs kinds other than 3 and 0x21; the 0x17a6 item needs kind other than 0x10. These prototype kinds are not modelled as variables.
- A stranger gets the purchase request item (0x17ad) for a category 2 building only when its prototype kind is 0x10 (0x17aa is offered instead whenever a sale Handlung exists). The fire Handlung is looked up only when the local player is the user (+0x27), so the extinguish item never appears for an owner who is not the user (0x005c40b9).
- The scan listed this file for a state write; no persistent dialog state exists besides the rebuilt handle set.
- Loop flags 0x657c7. Tutorial input 0x10 is dispatched on open and close for an own building.
