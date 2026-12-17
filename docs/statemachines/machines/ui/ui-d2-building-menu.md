# Building menu (construct a new building)

Generated from [`data/ui/ui-d2-building-menu.json`](../../data/ui/ui-d2-building-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md) / [World HUD loop (town view)](ui-d2-world-hud-loop.md)

Build menu of the town view. The left window holds category buttons, the right window the buildable types of the selected category with their price. Clicking an affordable type hides the form and starts placement; a placed building sends command 0x0d and closes the menu.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-building-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 11 | `d2_BuildMenuSelectedCategory` |

Reviewed: a second reader compared every transition with the code.

![Building menu (construct a new building)](../../svg/ui/ui-d2-building-menu.svg)

```mermaid
stateDiagram-v2
    state "Tutorial gate" as s0
    state "Returned∶ build menu not allowed" as s1
    state "Type list out of date" as s2
    state "Menu open" as s3
    state "In lc_GebaeudeAusrichten (form hidden)" as s4
    state "Form destroyed" as s5
    [*] --> s0
    s0 --> s1: call [!tutFlag]
    s0 --> s2: call
    s2 --> s3: frame
    s3 --> s2: cat-btn [clickedCategory != category]
    s3 --> s3: cat-btn
    s3 --> s4: type-btn [fundsOk]
    s3 --> s3: type-btn
    s4 --> s5: returned [placed]
    s4 --> s3: returned [!placed]
    s3 --> s5: rmb
    s2 --> s5: rmb
    s1 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Tutorial gate |  | initial | The player pressed the build button; the tutorial may still forbid building at this point. |  |
| Returned: build menu not allowed |  | final | The tutorial has not unlocked building yet, so the menu does not appear. |  |
| Type list out of date |  | normal | category differs from shownCategory. The same frame clears window 3 and adds one element per type of the category. |  |
| Menu open |  | normal | Loop flags 0x657c7. Text 0x17eb. |  |
| In lc_GebaeudeAusrichten (form hidden) |  | normal | The player positions and rotates the building in the 3D view. | [Building placement (lc_GebaeudeAusrichten)](ui-lc-building-placement.md) |
| Form destroyed |  | final | d2_HudTreasuryCitySlot = 0 and tutorial input 0xe is dispatched again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Tutorial gate | call | `!tutFlag` | Returned: build menu not allowed | The tutorial script has not reached the step that allows building, so the click on the build button is ignored. |  | `d2_TutorialAllowsFlag` | `0x0059936a` |
| 1 | Tutorial gate | call |  | Type list out of date | Category buttons 1, 3, 4, 6, 7, 8 and 9 are created (2 and 5 are skipped). Button 3 is disabled unless the player type byte is 0x0f or 0x0a; button 7 is disabled unless the occupation code is 0x34 to 0x39. | `shownCategory = -1` | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_CreateWindowScrollbar` `d2_AddElementToWindow` | `0x0059938e` |
| 2 | Type list out of date | frame |  | Menu open | The right window is filled with the buildings of the chosen category. gm_CanBuildBuildingType 1 adds a clickable type with price unless its prototype category is 0x0f or 6; result 2 adds a locked placeholder (image 0x4fb). | `shownCategory = category`<br>`treasuryMode = category == 3` | `d2_ClearWindowChildren` `gm_FindPublicTreasury` `gm_GetBuildingTypeCategory` `gm_CanBuildBuildingType` `gm_CalcBuildingCost` `d2_FormatCurrencyString` | `0x00599603` |
| 3 | Menu open | cat-btn | `clickedCategory != category` | Type list out of date | The player picks another building category; its list of building types has to be drawn. | `category = clickedCategory` |  | `0x00599603` |
| 4 | Menu open | cat-btn |  | Menu open | The player clicked the category that is already shown; nothing changes. |  |  | `0x00599603` |
| 5 | Menu open | type-btn | `fundsOk` | In lc_GebaeudeAusrichten (form hidden) | The player chose a building type and can afford it. The menu hides so the building outline can be placed in the town. |  | `gm_CalcBuildingCost` `d2_CheckFundsAndNotify` `gm_CheckEntityStock` `d2_SetFormVisibility` `lc_GebaeudeAusrichten` | `0x00599983` |
| 6 | Menu open | type-btn |  | Menu open | Not enough money: only the highlight moves to the clicked element. |  | `gm_CalcBuildingCost` `d2_CheckFundsAndNotify` `gm_CheckEntityStock` | `0x00599963` |
| 7 | In lc_GebaeudeAusrichten (form hidden) | returned | `placed` | Form destroyed | Command 0x0d carries type, cost, position, yaw and the placement path name. The context entity is the city for category 3, else the player. | `built = 1`<br>`treasuryMode = 0` | `d3_TransformPoint` `d3_ComputeObjectYawToTarget` `cm_SendCopyEntityData` `d2_DestroyForm` `d2_DispatchTutorialInput` | `0x00599a78` |
| 8 | In lc_GebaeudeAusrichten (form hidden) | returned | `!placed` | Menu open | The player aborted the placement, so the menu comes back. |  | `d2_SetFormVisibility` | `0x00599a8f` |
| 9 | Menu open | rmb |  | Form destroyed | The player right clicks to leave the build menu without building. | `treasuryMode = 0` | `d2_DestroyForm` `d2_DispatchTutorialInput` | `0x00599aa7` |
| 10 | Type list out of date | rmb |  | Form destroyed | The player right clicks to leave the build menu without building. | `treasuryMode = 0` | `d2_DestroyForm` `d2_DispatchTutorialInput` | `0x00599aa7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `frame` | Frame | One pass of the menu frame loop. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `cat-btn` | Category button clicked | d2_DialogButtonAction in 0x6d4 to 0x6dd. |
| `type-btn` | Building type clicked | d2_DialogButtonAction in 0x427 to 0x47f; the type is the action minus 0x427. |
| `returned` | Placement returns | The 3D placement step has ended, with or without a chosen spot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tutFlag` | input | bool | 1 |  | d2_TutorialAllowsFlag(0x40) != 0. |
| `category` | internal | int | 1 | 1..9 | d2_BuildMenuSelectedCategory, a global that survives between openings. |
| `shownCategory` | internal | int | -1 |  | Category whose type list is currently built (local). |
| `clickedCategory` | input | int | 4 | 1..9 | Category of the clicked button, action code minus 0x6d4. |
| `fundsOk` | input | bool | 1 |  | Category 3 (public buildings): d2_CheckFundsAndNotify on the public treasury. Other categories: gm_CheckEntityStock on the player. |
| `placed` | input | bool | 1 |  | lc_GebaeudeAusrichten returned a placement object. |
| `treasuryMode` | output | bool | 0 |  | d2_HudTreasuryCitySlot: the HUD shows the city treasury. |
| `built` | output | bool | 0 |  | Command 0x0d was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowBuildingMenu` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00599350` | [`d2_ShowBuildingMenu.c`](../../../../src/Develop/Units/d2.v1/d2_ShowBuildingMenu.c) |

## Notes

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- GOLD (0x00590a80) is 1988 bytes, GOLDTL and GOLDDETL 1955; the GOLD difference was not analysed.
- The constants were checked in the GOLDTL listing: categories 2 and 5 are skipped (0x0059942d, 0x00599436); button 3 is enabled when the player's entity byte +0x166 is 0x0f or 0x0a (0x0059945c); button 7 when byte +0x164 is 0x34 to 0x39 (0x00599483); action codes are 0x6d4 plus the category (0x00599495, 0x00599595); buttons sit in two columns at x = 0x30 + (n % 2) * 0x46, y = 0x0f + (n / 2) * 0x5a (0x005994a4 to 0x005994c5); type entries use three columns of 0x5a; prototype categories 0x0f and 6 are not listed (0x0059968d); result 2 of gm_CanBuildBuildingType adds image 0x4fb (0x005997fa); text 0x17eb (0x00599411) and loop flags 0x657c7 (0x00599aad).
