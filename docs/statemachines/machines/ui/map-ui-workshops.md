# Workshop and guard rooms

Generated from [`data/ui/map-ui-workshops.json`](../../data/ui/map-ui-workshops.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Workshop and guard rooms: the 25 machines of this part of the game and what activates them. The player enters a workshop, a guard house or a farm, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-workshops)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 26 | 50 |  |

![Workshop and guard rooms](../../svg/ui/map-ui-workshops.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Brauerei contact menu" as s1
    state "Building panel worker row" as s2
    state "Ernten hover and order" as s3
    state "Friedhof action menu" as s4
    state "Friedhof interior menu" as s5
    state "Friedhof seance menu" as s6
    state "Friedhofskapelle menu" as s7
    state "Graveyard grave entry" as s8
    state "Holzfaeller interior HUD" as s9
    state "Personalbuch worker location link" as s10
    state "Produktion panel elements" as s11
    state "Produktion slot tile elements" as s12
    state "Produktion stock grid slot" as s13
    state "Steinbruch interior HUD" as s14
    state "Steinmetz menu" as s15
    state "Tischlerei interior HUD" as s16
    state "Training dialog unit row" as s17
    state "Tutorial Schmiede HUD" as s18
    state "Upgrade tech tree HUD" as s19
    state "Wache interior HUD" as s20
    state "Wachhof regeneration menu" as s21
    state "Wachstube menu" as s22
    state "Wachstube regeneration menu" as s23
    state "Ware lane header of the stock grid" as s24
    state "Workshop book HUD" as s25
    [*] --> s0
    s0 --> s1: to-ui-d2-brauen-menu
    s1 --> s0: done
    s0 --> s2: to-ui-d2-building-worker-row
    s2 --> s0: done
    s0 --> s3: to-ui-d2-ernten-hover
    s3 --> s0: done
    s0 --> s4: to-ui-d2-friedhof-actions
    s4 --> s0: done
    s0 --> s5: to-ui-d2-friedhof-interior-hud
    s5 --> s0: done
    s0 --> s6: to-ui-d2-friedhof-seance-menu
    s6 --> s0: done
    s0 --> s7: to-ui-d2-friedhof-kapelle-menu
    s7 --> s0: done
    s0 --> s8: to-ui-d2-graveyard-dialog
    s8 --> s0: done
    s0 --> s9: to-ui-d2-holzfaeller-interior-hud
    s9 --> s0: done
    s0 --> s10: to-ui-d2-worker-overlay-slot
    s10 --> s0: done
    s0 --> s11: to-ui-d2-produktion-panel
    s11 --> s0: done
    s0 --> s12: to-ui-d2-produktion-slot-tile
    s12 --> s0: done
    s0 --> s13: to-ui-d2-produktion-stock-slot
    s13 --> s0: done
    s0 --> s14: to-ui-d2-steinbruch-interior-hud
    s14 --> s0: done
    s0 --> s15: to-ui-d2-steinmetz-menu
    s15 --> s0: done
    s0 --> s16: to-ui-d2-tischlerei-interior-hud
    s16 --> s0: done
    s0 --> s17: to-ui-d2-training-row
    s17 --> s0: done
    s0 --> s18: to-ui-d2-tutorial-schmiede-hud
    s18 --> s0: done
    s0 --> s19: to-ui-d2-upgrade-tech-tree-hud
    s19 --> s0: done
    s0 --> s20: to-ui-d2-wache-interior-hud
    s20 --> s0: done
    s0 --> s21: to-ui-d2-wachhof-regen-menu
    s21 --> s0: done
    s0 --> s22: to-ui-d2-wachstube-menu
    s22 --> s0: done
    s0 --> s23: to-ui-d2-wachstube-regen-menu
    s23 --> s0: done
    s0 --> s24: to-ui-d2-produktion-ware-lane-header
    s24 --> s0: done
    s0 --> s25: to-ui-d2-workshop-book-hud
    s25 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Brauerei contact menu |  | normal | Menu loop inside the Brauerei (brewery). Registers the contact texts allowed by d2_SelectedEntityUiFlags each frame and opens the dialog of the clicked contact. | [Brauerei contact menu](ui-d2-brauen-menu.md) |
| Building panel worker row |  | normal | One of 32 rows in the worker list of a building panel. A row binds to an employee of the building, shows portrait, name, health and up to two gear icons, and has a toggle that marks the worker as selected. | [Building panel worker row](ui-d2-building-worker-row.md) |
| Ernten hover and order |  | normal | Per frame handler of the Holzfaeller (lumberjack) interior for the plant under the mouse. With workers selected, a click on a grown plant orders every selected worker to harvest it. Otherwise a tooltip names the plant or says that it is not ready. | [Ernten (harvest) hover and order](ui-d2-ernten-hover.md) |
| Friedhof action menu |  | normal | Menu loop of the Friedhof (graveyard). The owner gets eight contacts for the dark arts and the business side; visitors with mask 0x80 can rent a grave. In debug control mode seven keys open the dialogs directly. | [Friedhof action menu](ui-d2-friedhof-actions.md) |
| Friedhof interior menu |  | normal | Menu loop of a Friedhof room with two owner contacts: improve the helpers and the fog of horror. | [Friedhof interior menu](ui-d2-friedhof-interior-hud.md) |
| Friedhof seance menu |  | normal | Menu loop with the single contact SEANCE, which starts the seance action. | [Friedhof seance menu](ui-d2-friedhof-seance-menu.md) |
| Friedhofskapelle menu |  | normal | Menu loop of the Friedhofskapelle (graveyard chapel) workshop: production, transport, master's certificate, helper book and store. | [Friedhofskapelle menu](ui-d2-friedhof-kapelle-menu.md) |
| Graveyard grave entry |  | normal | Entry point at the Friedhof (cemetery) for the family grave: a dynasty that already rents a grave here gets the grave menu, one without any grave gets the rent offer, one with a grave elsewhere gets a message. | [Graveyard grave entry](ui-d2-graveyard-dialog.md) |
| Holzfaeller interior HUD |  | normal | Room HUD of the Holzfaeller (woodcutter) hut: store, wood production, Gelage (feast for the workers), transport and two training objects. The harvest handling runs every frame and the planting button of the info panel is served here. | [Holzfaeller interior HUD](ui-d2-holzfaeller-interior-hud.md) |
| Personalbuch worker location link |  | normal | Lifetime of the location link next to one of up to three entries in the Personalbuch (staff book). The label names where the worker or cart is. | [Personalbuch worker location link](ui-d2-worker-overlay-slot.md) |
| Produktion panel elements |  | normal | Lifetime of one product panel in the Produktion (production) dialog. The refresh creates the panel window on first use, adds or removes the progress overlay depending on a running production Handlung (action) and destroys the panels behind the requested count. | [Produktion panel elements](ui-d2-produktion-panel.md) |
| Produktion slot tile elements |  | normal | Lifetime of the GUI elements of one stock tile in the Produktion (production) and trade grids. While the slot holds an item type the missing elements are created and refreshed; when the type is 0 every element is destroyed. | [Produktion slot tile elements](ui-d2-produktion-slot-tile.md) |
| Produktion stock grid slot |  | normal | Ownership of one of the 16 stock tiles of the Produktion (production) grids. A stored item type claims the first free slot and keeps it while the type stays in storage. The tile elements of a claimed slot are handled by ui-d2-produktion-slot-tile. | [Produktion stock grid slot](ui-d2-produktion-stock-slot.md) |
| Steinbruch interior HUD |  | normal | Frame loop of the quarry and mine interior. Registers contact hotspots while UI flag 0x200 is set and routes a click on one of them to the matching dialog. | [Steinbruch (quarry) interior HUD](ui-d2-steinbruch-interior-hud.md) |
| Steinmetz menu |  | normal | Frame loop of the stonemason workshop. Opens the purchase contact panel every frame and routes hotspot clicks to production, transport, staff book, storage and master certificate dialogs. | [Steinmetz (stonemason) menu](ui-d2-steinmetz-menu.md) |
| Tischlerei interior HUD |  | normal | Frame loop of the joinery. Same routing as the stonemason menu with the joinery production hotspot. | [Tischlerei (joinery) interior HUD](ui-d2-tischlerei-interior-hud.md) |
| Training dialog unit row |  | normal | Lifetime of one of the 32 unit rows in the equipment and training dialogs. A row is created for each entity of the listed group whose category slot is 10 to 12 and destroyed when its entity leaves the list. | [Training dialog unit row](ui-d2-training-row.md) |
| Tutorial Schmiede HUD |  | normal | Frame loop of the smithy used by the tutorial. Every hotspot is registered only when d2_IsTutorialActionAllowed returns 1 for its mask bit; otherwise its handle is reset to 0 in that frame. | [Tutorial Schmiede (smithy) HUD](ui-d2-tutorial-schmiede-hud.md) |
| Upgrade tech tree HUD |  | normal | Frame loop that waits for a click on the object named UPGRADE and opens the tech tree dialog with argument 0x2c. | [Upgrade tech tree HUD](ui-d2-upgrade-tech-tree-hud.md) |
| Wache interior HUD |  | normal | Frame loop of the guard house interior. With UI flag 0x200 it offers the mercenary book and the weapon rack. | [Wache (guard house) interior HUD](ui-d2-wache-interior-hud.md) |
| Wachhof regeneration menu |  | normal | Frame loop of the guard yard. Three hotspots (target, night, regeneration) all open the worker training dialog. Registration and the click test both need UI flag 0x200. | [Wachhof (guard yard) regeneration menu](ui-d2-wachhof-regen-menu.md) |
| Wachstube menu |  | normal | Frame loop of the guard room. Flag 0x200 gives equipment and regeneration, flag 0x400 gives storage and transport. | [Wachstube (guard room) menu](ui-d2-wachstube-menu.md) |
| Wachstube regeneration menu |  | normal | Frame loop with two hotspots (strings at 0x6aa3b0 and 0x6ab2a0) that both open the worker training dialog. Registration and the click test both need UI flag 0x200. | [Wachstube (guard room) regeneration menu](ui-d2-wachstube-regen-menu.md) |
| Ware lane header of the stock grid |  | normal | The stock grid of the Produktion, trade and equipment panels is split into lanes: four input lanes (d2_WareInputLanes) and two output lanes (d2_WareOutputLanes). | [Ware lane header of the stock grid](ui-d2-produktion-ware-lane-header.md) |
| Workshop book HUD |  | normal | Frame loop that offers only the master certificate and the staff book, both registered every frame without a flag test. | [Workshop book HUD](ui-d2-workshop-book-hud.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-brauen-menu |  | Brauerei contact menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 1 | Brauerei contact menu | done |  | View shown | Brauerei contact menu has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-building-worker-row |  | Building panel worker row | The player enters a workshop, a guard house or a farm. |  |  |  |
| 3 | Building panel worker row | done |  | View shown | Building panel worker row has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-ernten-hover |  | Ernten hover and order | The player enters a workshop, a guard house or a farm. |  |  |  |
| 5 | Ernten hover and order | done |  | View shown | Ernten hover and order has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-friedhof-actions |  | Friedhof action menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 7 | Friedhof action menu | done |  | View shown | Friedhof action menu has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-friedhof-interior-hud |  | Friedhof interior menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 9 | Friedhof interior menu | done |  | View shown | Friedhof interior menu has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-d2-friedhof-seance-menu |  | Friedhof seance menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 11 | Friedhof seance menu | done |  | View shown | Friedhof seance menu has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-ui-d2-friedhof-kapelle-menu |  | Friedhofskapelle menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 13 | Friedhofskapelle menu | done |  | View shown | Friedhofskapelle menu has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-ui-d2-graveyard-dialog |  | Graveyard grave entry | The player enters a workshop, a guard house or a farm. |  |  |  |
| 15 | Graveyard grave entry | done |  | View shown | Graveyard grave entry has finished its step and control returns to the caller. |  |  |  |
| 16 | View shown | to-ui-d2-holzfaeller-interior-hud |  | Holzfaeller interior HUD | The player enters a workshop, a guard house or a farm. |  |  |  |
| 17 | Holzfaeller interior HUD | done |  | View shown | Holzfaeller interior HUD has finished its step and control returns to the caller. |  |  |  |
| 18 | View shown | to-ui-d2-worker-overlay-slot |  | Personalbuch worker location link | The player enters a workshop, a guard house or a farm. |  |  |  |
| 19 | Personalbuch worker location link | done |  | View shown | Personalbuch worker location link has finished its step and control returns to the caller. |  |  |  |
| 20 | View shown | to-ui-d2-produktion-panel |  | Produktion panel elements | The player enters a workshop, a guard house or a farm. |  |  |  |
| 21 | Produktion panel elements | done |  | View shown | Produktion panel elements has finished its step and control returns to the caller. |  |  |  |
| 22 | View shown | to-ui-d2-produktion-slot-tile |  | Produktion slot tile elements | The player enters a workshop, a guard house or a farm. |  |  |  |
| 23 | Produktion slot tile elements | done |  | View shown | Produktion slot tile elements has finished its step and control returns to the caller. |  |  |  |
| 24 | View shown | to-ui-d2-produktion-stock-slot |  | Produktion stock grid slot | The player enters a workshop, a guard house or a farm. |  |  |  |
| 25 | Produktion stock grid slot | done |  | View shown | Produktion stock grid slot has finished its step and control returns to the caller. |  |  |  |
| 26 | View shown | to-ui-d2-steinbruch-interior-hud |  | Steinbruch interior HUD | The player enters a workshop, a guard house or a farm. |  |  |  |
| 27 | Steinbruch interior HUD | done |  | View shown | Steinbruch interior HUD has finished its step and control returns to the caller. |  |  |  |
| 28 | View shown | to-ui-d2-steinmetz-menu |  | Steinmetz menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 29 | Steinmetz menu | done |  | View shown | Steinmetz menu has finished its step and control returns to the caller. |  |  |  |
| 30 | View shown | to-ui-d2-tischlerei-interior-hud |  | Tischlerei interior HUD | The player enters a workshop, a guard house or a farm. |  |  |  |
| 31 | Tischlerei interior HUD | done |  | View shown | Tischlerei interior HUD has finished its step and control returns to the caller. |  |  |  |
| 32 | View shown | to-ui-d2-training-row |  | Training dialog unit row | The player enters a workshop, a guard house or a farm. |  |  |  |
| 33 | Training dialog unit row | done |  | View shown | Training dialog unit row has finished its step and control returns to the caller. |  |  |  |
| 34 | View shown | to-ui-d2-tutorial-schmiede-hud |  | Tutorial Schmiede HUD | The player enters a workshop, a guard house or a farm. |  |  |  |
| 35 | Tutorial Schmiede HUD | done |  | View shown | Tutorial Schmiede HUD has finished its step and control returns to the caller. |  |  |  |
| 36 | View shown | to-ui-d2-upgrade-tech-tree-hud |  | Upgrade tech tree HUD | The player enters a workshop, a guard house or a farm. |  |  |  |
| 37 | Upgrade tech tree HUD | done |  | View shown | Upgrade tech tree HUD has finished its step and control returns to the caller. |  |  |  |
| 38 | View shown | to-ui-d2-wache-interior-hud |  | Wache interior HUD | The player enters a workshop, a guard house or a farm. |  |  |  |
| 39 | Wache interior HUD | done |  | View shown | Wache interior HUD has finished its step and control returns to the caller. |  |  |  |
| 40 | View shown | to-ui-d2-wachhof-regen-menu |  | Wachhof regeneration menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 41 | Wachhof regeneration menu | done |  | View shown | Wachhof regeneration menu has finished its step and control returns to the caller. |  |  |  |
| 42 | View shown | to-ui-d2-wachstube-menu |  | Wachstube menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 43 | Wachstube menu | done |  | View shown | Wachstube menu has finished its step and control returns to the caller. |  |  |  |
| 44 | View shown | to-ui-d2-wachstube-regen-menu |  | Wachstube regeneration menu | The player enters a workshop, a guard house or a farm. |  |  |  |
| 45 | Wachstube regeneration menu | done |  | View shown | Wachstube regeneration menu has finished its step and control returns to the caller. |  |  |  |
| 46 | View shown | to-ui-d2-produktion-ware-lane-header |  | Ware lane header of the stock grid | The player enters a workshop, a guard house or a farm. |  |  |  |
| 47 | Ware lane header of the stock grid | done |  | View shown | Ware lane header of the stock grid has finished its step and control returns to the caller. |  |  |  |
| 48 | View shown | to-ui-d2-workshop-book-hud |  | Workshop book HUD | The player enters a workshop, a guard house or a farm. |  |  |  |
| 49 | Workshop book HUD | done |  | View shown | Workshop book HUD has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-brauen-menu` | Brauerei contact menu | The player enters a workshop, a guard house or a farm: Brauerei contact menu. |
| `to-ui-d2-building-worker-row` | Building panel worker row | The player enters a workshop, a guard house or a farm: Building panel worker row. |
| `to-ui-d2-ernten-hover` | Ernten hover and order | The player enters a workshop, a guard house or a farm: Ernten (harvest) hover and order. |
| `to-ui-d2-friedhof-actions` | Friedhof action menu | The player enters a workshop, a guard house or a farm: Friedhof action menu. |
| `to-ui-d2-friedhof-interior-hud` | Friedhof interior menu | The player enters a workshop, a guard house or a farm: Friedhof interior menu. |
| `to-ui-d2-friedhof-seance-menu` | Friedhof seance menu | The player enters a workshop, a guard house or a farm: Friedhof seance menu. |
| `to-ui-d2-friedhof-kapelle-menu` | Friedhofskapelle menu | The player enters a workshop, a guard house or a farm: Friedhofskapelle menu. |
| `to-ui-d2-graveyard-dialog` | Graveyard grave entry | The player enters a workshop, a guard house or a farm: Graveyard grave entry. |
| `to-ui-d2-holzfaeller-interior-hud` | Holzfaeller interior HUD | The player enters a workshop, a guard house or a farm: Holzfaeller interior HUD. |
| `to-ui-d2-worker-overlay-slot` | Personalbuch worker location link | The player enters a workshop, a guard house or a farm: Personalbuch worker location link. |
| `to-ui-d2-produktion-panel` | Produktion panel elements | The player enters a workshop, a guard house or a farm: Produktion panel elements. |
| `to-ui-d2-produktion-slot-tile` | Produktion slot tile elements | The player enters a workshop, a guard house or a farm: Produktion slot tile elements. |
| `to-ui-d2-produktion-stock-slot` | Produktion stock grid slot | The player enters a workshop, a guard house or a farm: Produktion stock grid slot. |
| `to-ui-d2-steinbruch-interior-hud` | Steinbruch interior HUD | The player enters a workshop, a guard house or a farm: Steinbruch (quarry) interior HUD. |
| `to-ui-d2-steinmetz-menu` | Steinmetz menu | The player enters a workshop, a guard house or a farm: Steinmetz (stonemason) menu. |
| `to-ui-d2-tischlerei-interior-hud` | Tischlerei interior HUD | The player enters a workshop, a guard house or a farm: Tischlerei (joinery) interior HUD. |
| `to-ui-d2-training-row` | Training dialog unit row | The player enters a workshop, a guard house or a farm: Training dialog unit row. |
| `to-ui-d2-tutorial-schmiede-hud` | Tutorial Schmiede HUD | The player enters a workshop, a guard house or a farm: Tutorial Schmiede (smithy) HUD. |
| `to-ui-d2-upgrade-tech-tree-hud` | Upgrade tech tree HUD | The player enters a workshop, a guard house or a farm: Upgrade tech tree HUD. |
| `to-ui-d2-wache-interior-hud` | Wache interior HUD | The player enters a workshop, a guard house or a farm: Wache (guard house) interior HUD. |
| `to-ui-d2-wachhof-regen-menu` | Wachhof regeneration menu | The player enters a workshop, a guard house or a farm: Wachhof (guard yard) regeneration menu. |
| `to-ui-d2-wachstube-menu` | Wachstube menu | The player enters a workshop, a guard house or a farm: Wachstube (guard room) menu. |
| `to-ui-d2-wachstube-regen-menu` | Wachstube regeneration menu | The player enters a workshop, a guard house or a farm: Wachstube (guard room) regeneration menu. |
| `to-ui-d2-produktion-ware-lane-header` | Ware lane header of the stock grid | The player enters a workshop, a guard house or a farm: Ware lane header of the stock grid. |
| `to-ui-d2-workshop-book-hud` | Workshop book HUD | The player enters a workshop, a guard house or a farm: Workshop book HUD. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBrauenMenu` | C source | RELOC | GOLDTL `0x005a2f70` | [`d2_RunBrauenMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunBrauenMenu.c) |
| `d2_UpdateBuildingWorkerSlots` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00529890` | [`d2_UpdateBuildingWorkerSlots.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateBuildingWorkerSlots.c) |
| `d2_HandleErnten` | C source | RELOC | GOLDTL `0x005c5990` | [`d2_HandleErnten.c`](../../../../src/Develop/Units/d2.v1/d2_HandleErnten.c) |
| `d2_RunFriedhofActions` | C source | RELOC | GOLDTL `0x0058f0a0` | [`d2_RunFriedhofActions.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofActions.c) |
| `d2_RunFriedhofInteriorHud` | C source | RELOC | GOLDTL `0x00590330` | [`d2_RunFriedhofInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofInteriorHud.c) |
| `d2_RunFriedhofSeanceMenu` | C source | RELOC | GOLDTL `0x0058ff00` | [`d2_RunFriedhofSeanceMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofSeanceMenu.c) |
| `d2_RunFriedhofKapelleMenu` | C source | RELOC | GOLDTL `0x0058fdc0` | [`d2_RunFriedhofKapelleMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofKapelleMenu.c) |
| `d2_RunGraveyardDialog` | C source | RELOC | GOLDTL `0x0058fa40` | [`d2_RunGraveyardDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGraveyardDialog.c) |
| `d2_RunHolzfaellerInteriorHud` | C source | RELOC | GOLDTL `0x0059c9a0` | [`d2_RunHolzfaellerInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunHolzfaellerInteriorHud.c) |
| `d2_UpdateWorkerOverlaySlots` | C source | RELOC | GOLDTL `0x005b6130` | [`d2_UpdateWorkerOverlaySlots.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateWorkerOverlaySlots.c) |
| `d2_UpdateProduktionPanels` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00594de0` | [`d2_UpdateProduktionPanels.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateProduktionPanels.c) |
| `d2_UpdateProduktionSlotTile` | C source | RELOC | GOLDTL `0x00596d70` | [`d2_UpdateProduktionSlotTile.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateProduktionSlotTile.c) |
| `d2_UpdateProduktionSlotGrid` | C source | RELOC | GOLDTL `0x00597bb0` | [`d2_UpdateProduktionSlotGrid.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateProduktionSlotGrid.c) |
| `d2_RunSteinbruchInteriorHud` | C source | RELOC | GOLDTL `0x0059cb40` | [`d2_RunSteinbruchInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunSteinbruchInteriorHud.c) |
| `d2_RunSteinmetzMenu` | C source | RELOC | GOLDTL `0x0059f570` | [`d2_RunSteinmetzMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunSteinmetzMenu.c) |
| `d2_RunTischlereiInteriorHud` | C source | RELOC | GOLDTL `0x0059e5f0` | [`d2_RunTischlereiInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunTischlereiInteriorHud.c) |
| `d2_UpdateTrainingRows` | C source | RELOC | GOLDTL `0x005c6a10` | [`d2_UpdateTrainingRows.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTrainingRows.c) |
| `d2_RunTutorialSchmiedeHud` | C source | RELOC | GOLDTL `0x0059e430` | [`d2_RunTutorialSchmiedeHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunTutorialSchmiedeHud.c) |
| `d2_RunUpgradeTechTreeHud` | C source | RELOC | GOLDTL `0x0059b050` | [`d2_RunUpgradeTechTreeHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunUpgradeTechTreeHud.c) |
| `d2_RunWacheInteriorHud` | C source | RELOC | GOLDTL `0x0059b140` | [`d2_RunWacheInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunWacheInteriorHud.c) |
| `d2_RunWachhofRegenMenu` | C source | RELOC | GOLDTL `0x005b0010` | [`d2_RunWachhofRegenMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWachhofRegenMenu.c) |
| `d2_RunWachstubeMenu` | C source | RELOC | GOLDTL `0x005ae3e0` | [`d2_RunWachstubeMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWachstubeMenu.c) |
| `d2_RunWachstubeRegenMenu` | C source | RELOC | GOLDTL `0x005ae600` | [`d2_RunWachstubeRegenMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWachstubeRegenMenu.c) |
| `d2_DrawProduktionSlotGrid` | C source | RELOC | GOLDTL `0x00597940` | [`d2_DrawProduktionSlotGrid.c`](../../../../src/Develop/Units/d2.v1/d2_DrawProduktionSlotGrid.c) |
| `d2_RunWorkshopBookHud` | C source | RELOC | GOLDTL `0x0059b0b0` | [`d2_RunWorkshopBookHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunWorkshopBookHud.c) |

## Sub-machines

- [Brauerei contact menu](ui-d2-brauen-menu.md): Menu loop inside the Brauerei (brewery). Registers the contact texts allowed by d2_SelectedEntityUiFlags each frame and opens the dialog of the clicked contact.
- [Building panel worker row](ui-d2-building-worker-row.md): One of 32 rows in the worker list of a building panel. A row binds to an employee of the building, shows portrait, name, health and up to two gear icons, and has a toggle that marks the worker as selected. The assign button sends all selected workers to the building's action.
- [Ernten (harvest) hover and order](ui-d2-ernten-hover.md): Per frame handler of the Holzfaeller (lumberjack) interior for the plant under the mouse. With workers selected, a click on a grown plant orders every selected worker to harvest it. Otherwise a tooltip names the plant or says that it is not ready.
- [Friedhof action menu](ui-d2-friedhof-actions.md): Menu loop of the Friedhof (graveyard). The owner gets eight contacts for the dark arts and the business side; visitors with mask 0x80 can rent a grave. In debug control mode seven keys open the dialogs directly.
- [Friedhof interior menu](ui-d2-friedhof-interior-hud.md): Menu loop of a Friedhof room with two owner contacts: improve the helpers and the fog of horror.
- [Friedhof seance menu](ui-d2-friedhof-seance-menu.md): Menu loop with the single contact SEANCE, which starts the seance action.
- [Friedhofskapelle menu](ui-d2-friedhof-kapelle-menu.md): Menu loop of the Friedhofskapelle (graveyard chapel) workshop: production, transport, master's certificate, helper book and store.
- [Graveyard grave entry](ui-d2-graveyard-dialog.md): Entry point at the Friedhof (cemetery) for the family grave: a dynasty that already rents a grave here gets the grave menu, one without any grave gets the rent offer, one with a grave elsewhere gets a message.
- [Holzfaeller interior HUD](ui-d2-holzfaeller-interior-hud.md): Room HUD of the Holzfaeller (woodcutter) hut: store, wood production, Gelage (feast for the workers), transport and two training objects. The harvest handling runs every frame and the planting button of the info panel is served here.
- [Personalbuch worker location link](ui-d2-worker-overlay-slot.md): Lifetime of the location link next to one of up to three entries in the Personalbuch (staff book). The label names where the worker or cart is. When that place is not the building the book was opened for, a clickable overlay is created; a click enters that building.
- [Produktion panel elements](ui-d2-produktion-panel.md): Lifetime of one product panel in the Produktion (production) dialog. The refresh creates the panel window on first use, adds or removes the progress overlay depending on a running production Handlung (action) and destroys the panels behind the requested count.
- [Produktion slot tile elements](ui-d2-produktion-slot-tile.md): Lifetime of the GUI elements of one stock tile in the Produktion (production) and trade grids. While the slot holds an item type the missing elements are created and refreshed; when the type is 0 every element is destroyed.
- [Produktion stock grid slot](ui-d2-produktion-stock-slot.md): Ownership of one of the 16 stock tiles of the Produktion (production) grids. A stored item type claims the first free slot and keeps it while the type stays in storage. The tile elements of a claimed slot are handled by ui-d2-produktion-slot-tile.
- [Steinbruch (quarry) interior HUD](ui-d2-steinbruch-interior-hud.md): Frame loop of the quarry and mine interior. Registers contact hotspots while UI flag 0x200 is set and routes a click on one of them to the matching dialog.
- [Steinmetz (stonemason) menu](ui-d2-steinmetz-menu.md): Frame loop of the stonemason workshop. Opens the purchase contact panel every frame and routes hotspot clicks to production, transport, staff book, storage and master certificate dialogs.
- [Tischlerei (joinery) interior HUD](ui-d2-tischlerei-interior-hud.md): Frame loop of the joinery. Same routing as the stonemason menu with the joinery production hotspot.
- [Training dialog unit row](ui-d2-training-row.md): Lifetime of one of the 32 unit rows in the equipment and training dialogs. A row is created for each entity of the listed group whose category slot is 10 to 12 and destroyed when its entity leaves the list.
- [Tutorial Schmiede (smithy) HUD](ui-d2-tutorial-schmiede-hud.md): Frame loop of the smithy used by the tutorial. Every hotspot is registered only when d2_IsTutorialActionAllowed returns 1 for its mask bit; otherwise its handle is reset to 0 in that frame.
- [Upgrade tech tree HUD](ui-d2-upgrade-tech-tree-hud.md): Frame loop that waits for a click on the object named UPGRADE and opens the tech tree dialog with argument 0x2c.
- [Wache (guard house) interior HUD](ui-d2-wache-interior-hud.md): Frame loop of the guard house interior. With UI flag 0x200 it offers the mercenary book and the weapon rack.
- [Wachhof (guard yard) regeneration menu](ui-d2-wachhof-regen-menu.md): Frame loop of the guard yard. Three hotspots (target, night, regeneration) all open the worker training dialog. Registration and the click test both need UI flag 0x200.
- [Wachstube (guard room) menu](ui-d2-wachstube-menu.md): Frame loop of the guard room. Flag 0x200 gives equipment and regeneration, flag 0x400 gives storage and transport.
- [Wachstube (guard room) regeneration menu](ui-d2-wachstube-regen-menu.md): Frame loop with two hotspots (strings at 0x6aa3b0 and 0x6ab2a0) that both open the worker training dialog. Registration and the click test both need UI flag 0x200.
- [Ware lane header of the stock grid](ui-d2-produktion-ware-lane-header.md): The stock grid of the Produktion, trade and equipment panels is split into lanes: four input lanes (d2_WareInputLanes) and two output lanes (d2_WareOutputLanes). Each lane record of 0x14 bytes keeps its position (+0, +4), the slot count last shown (+8), the slot count wanted (+0xc) and the id of its header element (+0x10). d2_SyncWareProduktionSlotGrid sets the wanted count from the building's lane layout; every grid pass creates a missing header with image 0x743, re-images it to 0x741 + count when the count changed, and shows it only while the lane has at least two slots.
- [Workshop book HUD](ui-d2-workshop-book-hud.md): Frame loop that offers only the master certificate and the staff book, both registered every frame without a flag test.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
