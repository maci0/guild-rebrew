# Alchemist building hotspot menu

Generated from [`data/ui/ui-d2-alchemist-menu.json`](../../data/ui/ui-d2-alchemist-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Interior loop of the alchemist building. Registers 3D hotspots depending on the selected entity UI flags and routes a clicked hotspot to its dialog. While the cabinet slot of the room is occupied every other click opens the Domizil cabinet dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-alchemist-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Alchemist building hotspot menu](../../svg/ui/ui-d2-alchemist-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Hotspot loop" as s1
    state "Left" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-transport [ui_flag_400]
    s1 --> s1: click-lager [ui_flag_400]
    s1 --> s1: click-produktion [ui_flag_200 && cabinet_busy]
    s1 --> s1: click-rezeptbuch [ui_flag_200 && cabinet_busy]
    s1 --> s1: click-vertrag [ui_flag_400 && cabinet_busy]
    s1 --> s1: click-contract [ui_flag_400 && cabinet_busy]
    s1 --> s1: click-produktion [ui_flag_200 && progress != 0]
    s1 --> s1: click-produktion [ui_flag_200]
    s1 --> s1: click-rezeptbuch [ui_flag_200]
    s1 --> s1: click-vertrag [ui_flag_400]
    s1 --> s1: click-contract [ui_flag_400]
    s1 --> s1: right-click
    s1 --> s2: [close_requested]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Hotspot loop |  | normal | The player stands in the alchemist's building and can click its hotspots. The loop is main_RunFrameLoop(d2_RunAlchemistMenu, 0x67fff). |  |
| Left |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Hotspot loop | The player enters the alchemist building. The status texts are cleared and the clickable room objects are registered. |  | `d2_ClearStatusTextSlots` | `d2_RunAlchemistMenu.c:38` |
| 1 | Hotspot loop | click-transport | `ui_flag_400` | Hotspot loop | The player clicks the transport hotspot. The transport panel for moving goods opens. | `opened = 1` | `d2_OpenTransportPanel` | `d2_RunAlchemistMenu.c:54` |
| 2 | Hotspot loop | click-lager | `ui_flag_400` | Hotspot loop | The player clicks the Lager (storage) hotspot. The storage options open. | `opened = 2` | `d2_ShowLagerOptions` | `d2_RunAlchemistMenu.c:57` |
| 3 | Hotspot loop | click-produktion | `ui_flag_200 && cabinet_busy` | Hotspot loop | The player clicks the production spot while the room's cabinet is occupied. The Domizil cabinet dialog opens instead of the production dialog. | `opened = 3` | `d2_RunDomizilKabinettDialog` | `d2_RunAlchemistMenu.c:60` |
| 4 | Hotspot loop | click-rezeptbuch | `ui_flag_200 && cabinet_busy` | Hotspot loop | The player clicks the recipe book while the room's cabinet is occupied. The Domizil cabinet dialog opens instead of the book. | `opened = 3` | `d2_RunDomizilKabinettDialog` | `d2_RunAlchemistMenu.c:60` |
| 5 | Hotspot loop | click-vertrag | `ui_flag_400 && cabinet_busy` | Hotspot loop | The player clicks the alchemist contract while the room's cabinet is occupied. The Domizil cabinet dialog opens instead. | `opened = 3` | `d2_RunDomizilKabinettDialog` | `d2_RunAlchemistMenu.c:60` |
| 6 | Hotspot loop | click-contract | `ui_flag_400 && cabinet_busy` | Hotspot loop | The player clicks the contract hotspot while the room's cabinet is occupied. The Domizil cabinet dialog opens instead. | `opened = 3` | `d2_RunDomizilKabinettDialog` | `d2_RunAlchemistMenu.c:60` |
| 7 | Hotspot loop | click-produktion | `ui_flag_200 && progress != 0` | Hotspot loop | The player clicks the production spot while the alchemist is busy with another task. A message box names the task and production stays closed. | `opened = 5` | `he_GetActionProgress` `d2_ShowModalMessageBox` | `d2_RunAlchemistMenu.c:65` |
| 8 | Hotspot loop | click-produktion | `ui_flag_200` | Hotspot loop | The player clicks the production spot and the alchemist is free. The production dialog opens. | `opened = 4` | `he_GetActionProgress` `d2_RunProduktionDialog` | `d2_RunAlchemistMenu.c:69` |
| 9 | Hotspot loop | click-rezeptbuch | `ui_flag_200` | Hotspot loop | The player clicks the Rezeptbuch (recipe book). The alchemy formula book opens. | `opened = 6` | `d2_ShowAlchemyFormulaBook` | `d2_RunAlchemistMenu.c:72` |
| 10 | Hotspot loop | click-vertrag | `ui_flag_400` | Hotspot loop | The player clicks the Alchimistenvertrag (alchemist contract). The dialog with the hired alchemist's skills opens. | `opened = 7` | `d2_RunAlchemistryWorkshopDialog` | `d2_RunAlchemistMenu.c:75` |
| 11 | Hotspot loop | click-contract | `ui_flag_400` | Hotspot loop | The player clicks the contract hotspot. The alchemy recipe order dialog opens. | `opened = 8` | `d2_RunAlchemyDialog` | `d2_RunAlchemistMenu.c:78` |
| 12 | Hotspot loop | right-click |  | Hotspot loop | The player right-clicks in the room to leave the building view. | `close_requested = 1` |  | `d2_RunAlchemistMenu.c:40` |
| 13 | Hotspot loop | automatic | `close_requested` | Left | The room loop ends and the player is back outside the alchemist building. |  |  | `d2_RunAlchemistMenu.c:39` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAlchemistMenu(building, room) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `click-transport` | contact_TRANSPORT clicked | The player clicks the 3D hotspot of that name inside the room. |
| `click-lager` | contact_LAGER clicked | The player clicks the 3D hotspot of that name inside the room. |
| `click-produktion` | contact_PRODUKTION_ALCHIMIST clicked | The player clicks the 3D hotspot of that name inside the room. |
| `click-rezeptbuch` | contact_REZEPTBUCH clicked | The player clicks the 3D hotspot of that name inside the room. |
| `click-vertrag` | contact_ALCHIMISTENVERTRAG clicked | The player clicks the 3D hotspot of that name inside the room. |
| `click-contract` | contact_CONTRACT clicked | The player clicks the 3D hotspot of that name inside the room. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. Registers the recipe book and production hotspots. |
| `ui_flag_400` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x400. Registers contract, Lager, transport and alchemist contract hotspots. |
| `cabinet_busy` | input | bool | 0 |  | Dword room+0x1c is nonzero: the Domizil cabinet of this room is occupied, so every click leads to the cabinet dialog. |
| `progress` | input | int | 0 | 0..4 | he_GetActionProgress result (0 to 4). Nonzero blocks the production dialog. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_OpenTransportPanel, 2 = d2_ShowLagerOptions, 3 = d2_RunDomizilKabinettDialog, 4 = d2_RunProduktionDialog, 5 = message box txt_TextEntries[0x41ac + progress], 6 = d2_ShowAlchemyFormulaBook, 7 = d2_RunAlchemistryWorkshopDialog, 8 = d2_RunAlchemyDialog | Which dialog the last hotspot click opened. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAlchemistMenu` | C source | RELOC | GOLDTL `0x0058aad0` | [`d2_RunAlchemistMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunAlchemistMenu.c) |
| `d2_RunAlchemistCreatureHud` | C source | RELOC | GOLDTL `0x0059f340` | [`d2_RunAlchemistCreatureHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunAlchemistCreatureHud.c) |

## Notes

- The hotspot handles are locals that keep their value from earlier frames. A hotspot registered once can still match after its UI flag was cleared. The guards model the registration frame only.
- d2_RunAlchemistCreatureHud (d2_RunAlchemistCreatureHud.c:15-25) is a second loop of the same pattern with flags 0x67fff: with UI flag 0x200 it registers ob_FLIEGENGLAS, ob_TERRARIUM and ob_TEICH, and a click on ob_TEICH calls d2_RunHandelSuchenDialog. It has no right click exit. The click test has no nonzero check: when ob_TEICH is not in the scene, RegisterStatusText returns 0, so a frame without any click (sv_ClickedObjekt 0) also opens d2_RunHandelSuchenDialog.
- With the cabinet occupied (room +0x1c), a click on any object other than the transport and Lager hotspots opens the Domizil cabinet dialog, also on objects this menu did not register (line 63).
