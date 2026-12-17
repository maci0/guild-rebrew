# Stadt bauen dialog

Generated from [`data/ui/ui-d2-stadt-bauen-dialog.json`](../../data/ui/ui-d2-stadt-bauen-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog where the player builds a town building for the city (categories 8, 9, 10 and 1). A click on a building button checks the funds, hides the form for the placement step lc_GebaeudeAusrichten and, when a place was chosen, sends a kind 0x0d packet and closes. Buttons 3 and 4 scroll the list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-stadt-bauen-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Stadt bauen dialog](../../svg/ui/ui-d2-stadt-bauen-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Funds check" as s2
    state "Placement step" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: click-building
    s2 --> s1: [!funds_ok]
    s2 --> s3
    s3 --> s1: [placed]
    s3 --> s1
    s1 --> s1: scroll-up
    s1 --> s1: scroll-down
    s1 --> s1: right-click
    s1 --> s4: frame [close_requested]
    s1 --> s1: frame
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Dialog loop |  | normal | The player sees the town buildings with their prices and can pick one or scroll. Form BAUEN\STADT_BAUEN (string at 0x6aa2a8), frame mask 0x657c7. One button with id category + 0x427 and a price label per category. |  |
| Funds check |  | choice | The game checks whether the paying treasury can afford the chosen building. The previously selected control is deselected (+0x38 and +0x3c cleared) and the clicked one becomes the selection. |  |
| Placement step |  | choice | The player places the building on the town map while the list is hidden. The form is hidden while lc_GebaeudeAusrichten runs its own modal placement. | [Building placement (lc_GebaeudeAusrichten)](ui-lc-building-placement.md) |
| Closed |  | final | The build list is gone and the HUD shows the player's own money again. d2_DestroyForm unless the handle is -1, d2_HudTreasuryCitySlot = 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The list opens and the HUD money display switches to the town treasury. | `treasury_hud_city = 1`<br>`form_visible = 1`<br>`sent_category = -1`<br>`scroll = 0`<br>`close_requested = 0` | `gm_GetGuildHall` `gm_QueryEntities` `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `gm_CalcBuildingCost` `d2_AddElementToWindow` `d2_FormatCurrencyString` `d2_ShowTxt` `d2_SetElementFont` `d2_SetLabelText` | `0x00599b61` |
| 1 | Dialog loop | click-building |  | Funds check | The player chose a building; it becomes the highlighted entry. |  | `gm_CalcBuildingCost` `d2_CheckFundsAndNotify` | `0x00599d4c` |
| 2 | Funds check | automatic | `!funds_ok` | Dialog loop | The treasury cannot pay; the player was notified and the list stays. |  |  | `0x00599de0` |
| 3 | Funds check | automatic |  | Placement step | The money is there; the list is hidden for the placement. | `form_visible = 0` | `d2_SetFormVisibility` `lc_GebaeudeAusrichten` | `0x00599de9` |
| 4 | Placement step | automatic | `placed` | Dialog loop | The player placed the building; the build order is sent to the server and the dialog ends. Packet kind 0x0d, mode 2, actor and target = local entity id, time = gm_GameTime, owner = city entity id (+4 of the pointer at 0x773da8), category, cost, location, rotation and the name returned by the placement. The form stays hidden. | `sent_category = category`<br>`close_requested = 1` | `gm_CalcBuildingCost` `d3_TransformPoint` `d3_ComputeObjectYawToTarget` `cm_SendCopyEntityData` | `0x00599ec6` |
| 5 | Placement step | automatic |  | Dialog loop | Placement aborted, the form is shown again. | `form_visible = 1` | `d2_SetFormVisibility` | `0x00599ee3` |
| 6 | Dialog loop | scroll-up |  | Dialog loop | The list scrolls up by one step. | `scroll -= 0x46` | `d2_SetForm` `d2_ScrollWindow` | `0x00599ef7` |
| 7 | Dialog loop | scroll-down |  | Dialog loop | The list scrolls down by one step. | `scroll += 0x46` | `d2_SetForm` `d2_ScrollWindow` | `0x00599f0e` |
| 8 | Dialog loop | right-click |  | Dialog loop | The player backs out with the right mouse button. Nothing is sent to the game. | `close_requested = 1` |  | `0x00599f34` |
| 9 | Dialog loop | frame | `close_requested` | Closed | The dialog closes after a build order or a right click. | `treasury_hud_city = 0` | `d2_DestroyForm` | `0x00599f68` |
| 10 | Dialog loop | frame |  | Dialog loop | Nothing was decided this frame; the dialog stays on screen. |  |  | `0x00599f4a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunStadtBauenDialog() | The player opens the list of buildings the town can build. |
| `click-building` | Building button pressed | The player clicks one of the offered town buildings. d2_DialogButtonAction is in 0x427..0x47f. |
| `scroll-up` | d2_DialogButtonAction == 3 | The player presses the scroll up button of the list. |
| `scroll-down` | d2_DialogButtonAction == 4 | The player presses the scroll down button of the list. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop while the dialog is open. The loop reports 0 once a close was requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `funds_ok` | input | bool | 1 |  | d2_CheckFundsAndNotify(query, query+0x14, cost, town) is nonzero. The payer is the entity found by gm_QueryEntities(guild hall +0x5d, 2, 6, 0, 0x115). |
| `placed` | input | bool | 1 |  | lc_GebaeudeAusrichten(category, name) returned a placement object. |
| `category` | input | int | 8 | 1 = prototype 1, 8 = prototype 8, 9 = prototype 9, 10 = prototype 10 | d2_DialogButtonAction - 0x427 of the clicked building button. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `treasury_hud_city` | output | bool | 0 |  | d2_HudTreasuryCitySlot (0x7746f8). 1 while the dialog is open. |
| `form_visible` | output | bool | 0 |  | State set through d2_SetFormVisibility. |
| `sent_category` | output | int | -1 |  | Category in the sent packet, -1 when nothing was sent. |
| `scroll` | output | int | 0 |  | Sum of the requested d2_ScrollWindow steps (0x46 per press) before d2_ScrollWindow clamps them to the list contents. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStadtBauenDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x00599b00` | [`d2_RunStadtBauenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStadtBauenDialog.c) |

## Sub-machines

- [Building placement (lc_GebaeudeAusrichten)](ui-lc-building-placement.md): Modal loop in which the player picks a free construction site for a new building. It loads the 3D variants of the building type, marks every unused site of the matching kind with a pennant, opens the city scroll map once, and then lets a ghost of the building follow the mouse, snapping to the nearest free site and turning green there or red elsewhere. A left click on a site asks to confirm the cost; the function returns the chosen site object and the variant file name, or 0. Called from d2_RunStadtBauenDialog and d2_ShowBuildingMenu, whose 'placing' states it details.

## Notes

- GOLDTL 0x00599b00 is NEAR_MATCHING and the only edition with an address. The listing was read in full and agrees with the C body.
- The category list is the fixed array 8, 9, 10, 1 ended by 0. A new button row starts when the prototype kind byte changes.
- The scroll output is the sum of requested steps. The dialog calls d2_ScrollWindow(0, -0x46 or 0x46, window) (0x00599f25). d2_ScrollWindow (0x0046ed00, RELOC) clamps: an upward step is applied only while the vertical offset (+0x258 plus pending +0x260) is above 0 and replaces the pending distance with max(step, -offset); a downward step is applied only while offset + height is below the content limit (+0x254) and adds min(step, limit - height - offset). Other presses do nothing.
