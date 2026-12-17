# Town view and HUD

Generated from [`data/ui/map-ui-hud.json`](../../data/ui/map-ui-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Town view and HUD: the 25 machines of this part of the game and what activates them. The player is in the town view or uses the HUD, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 26 | 50 |  |

![Town view and HUD](../../svg/ui/map-ui-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Action popup focus" as s1
    state "Building entry request" as s2
    state "Building floor plan widget" as s3
    state "Building interior visit" as s4
    state "City map building chooser" as s5
    state "Entity status popup slot" as s6
    state "Event bar expand toggle" as s7
    state "Floating stat text over a character" as s8
    state "HUD click rectangle slots" as s9
    state "HUD visibility switch" as s10
    state "Info panel slot" as s11
    state "Inventory panel item slot" as s12
    state "Loading progress overlay" as s13
    state "Market square object clicks" as s14
    state "Market square object clicks" as s15
    state "Options menu fade transition" as s16
    state "Player bar form for person pick dialogs" as s17
    state "Player bar open" as s18
    state "Quick chat line overlay" as s19
    state "Right click and Enter handling in the" as s20
    state "Scene and element tooltip" as s21
    state "Selection info panel" as s22
    state "Status banner text" as s23
    state "What a clicked person says" as s24
    state "World HUD loop" as s25
    [*] --> s0
    s0 --> s1: to-ui-d2-action-popup-focus
    s1 --> s0: done
    s0 --> s2: to-ui-d2-enter-building-objekt
    s2 --> s0: done
    s0 --> s3: to-ui-d2-building-groundplan
    s3 --> s0: done
    s0 --> s4: to-ui-d2-enter-gebaeude-interior
    s4 --> s0: done
    s0 --> s5: to-ui-d2-entity-chooser
    s5 --> s0: done
    s0 --> s6: to-ui-d2-entity-status-popup-open
    s6 --> s0: done
    s0 --> s7: to-ui-d2-event-bar-toggle
    s7 --> s0: done
    s0 --> s8: to-ui-floating-stat-text
    s8 --> s0: done
    s0 --> s9: to-ui-d2-hud-rect-slots
    s9 --> s0: done
    s0 --> s10: to-ui-d2-hud-visible-flag
    s10 --> s0: done
    s0 --> s11: to-ui-d2-info-panel-open
    s11 --> s0: done
    s0 --> s12: to-ui-d2-inventory-item-slot
    s12 --> s0: done
    s0 --> s13: to-ui-d2-progress-overlay
    s13 --> s0: done
    s0 --> s14: to-ui-d2-marktplatz-click-dispatch
    s14 --> s0: done
    s0 --> s15: to-ui-d2-market-square-objects
    s15 --> s0: done
    s0 --> s16: to-ui-d2-town-view-fade
    s16 --> s0: done
    s0 --> s17: to-ui-d2-player-bar-form
    s17 --> s0: done
    s0 --> s18: to-ui-d2-player-bar-open
    s18 --> s0: done
    s0 --> s19: to-ui-d2-quick-chat-overlay
    s19 --> s0: done
    s0 --> s20: to-ui-d2-building-view-right-click
    s20 --> s0: done
    s0 --> s21: to-ui-d2-scene-tooltip
    s21 --> s0: done
    s0 --> s22: to-ui-d2-selection-info-panel
    s22 --> s0: done
    s0 --> s23: to-ui-d2-status-banner
    s23 --> s0: done
    s0 --> s24: to-ui-d2-person-speech-click
    s24 --> s0: done
    s0 --> s25: to-ui-d2-world-hud-loop
    s25 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Action popup focus |  | normal | Up to 16 action popups (event notices, tutorial pages and similar) sit as buttons on the HUD. At most one is open at a time. Selecting a popup button opens its form and closes the previous one. | [Action popup focus](ui-d2-action-popup-focus.md) |
| Building entry request |  | normal | Requests that the view moves into a building or into one of its rooms (Objekt, a room or object record inside a Gebaeude). | [Building entry request](ui-d2-enter-building-objekt.md) |
| Building floor plan widget |  | normal | The small picture at the top right of the HUD. In the town it shows the city's coat of arms. Inside a building it shows the floor plan; each room has its own colour in a hidden mask image, so hovering names the room and clicking walks there. | [Building floor plan widget](ui-d2-building-groundplan.md) |
| Building interior visit |  | normal | Takes the player from the town view into a building (Gebaeude) and back. It checks that entry is allowed, loads or reuses the interior scene, runs the interior screen that fits the building type and restores the town scene and camera when that screen returns. | [Building interior visit](ui-d2-enter-gebaeude-interior.md) |
| City map building chooser |  | normal | HUD handler for the city map button, the compass button and key scancode 0x32. It opens the scrollable city map, lets the player pick a building and then either moves the camera to it or requests entry into it. | [City map building chooser](ui-d2-entity-chooser.md) |
| Entity status popup slot |  | normal | Shows a small floating window over a character in the 3D view with a skill bar and a health gauge. Up to 32 popups exist at once. The first free slot of d2_EntityStatusPopupWinIds is used. | [Entity status popup slot](ui-d2-entity-status-popup-open.md) |
| Event bar expand toggle |  | normal | The town HUD shows the action popup icons in a bar at the bottom right. | [Event bar expand toggle](ui-d2-event-bar-toggle.md) |
| Floating stat text over a character |  | normal | Sixteen slots hold numbers that float up over a character during fights and cutscenes. | [Floating stat text over a character](ui-floating-stat-text.md) |
| HUD click rectangle slots |  | normal | Counter-based allocator for d2_HudRectSlots, screen rectangles that d2_ProcessMouseInput hit-tests each frame to report a hovered or pressed HUD area. | [HUD click rectangle slots](ui-d2-hud-rect-slots.md) |
| HUD visibility switch |  | normal | Shows or hides the whole world HUD at once: info panel, event bar, the row of HUD buttons, treasury label, top bar and the floor plan elements. | [HUD visibility switch](ui-d2-hud-visible-flag.md) |
| Info panel slot |  | normal | The right edge of the HUD has one info panel slot. d2_InfoPanelFormId holds the form shown there or -1. | [Info panel slot (right side panel)](ui-d2-info-panel-open.md) |
| Inventory panel item slot |  | normal | One of six item buttons of the inventory panel. A slot binds to an item instance carried by the shown person, shows its count, greys out while a special item is in use, and is removed when the item is gone. | [Inventory panel item slot](ui-d2-inventory-item-slot.md) |
| Loading progress overlay |  | normal | The loading bar shown while a scene is built. The first call hides the HUD, clears the screen and creates a 400 unit gauge near the bottom. Phase 0 fills the first half, phase 1 the second. | [Loading progress overlay](ui-d2-progress-overlay.md) |
| Market square object clicks |  | normal | Per frame handler of the Marktplatz (market square) scene. It registers hover texts for the stalls, the notice board and the stand, and opens the matching panel or dialog when the player clicks one of them. | [Market square object clicks](ui-d2-marktplatz-click-dispatch.md) |
| Market square object clicks |  | normal | Per frame handler of the market square (Marktplatz) scene. | [Market square object clicks](ui-d2-market-square-objects.md) |
| Options menu fade transition |  | normal | Screen transition between the 3D world HUD and the in-game options menu in the GOLD edition (the only callers are the options menu at 0x005d78c0 and d2_ShowGameOptions). | [Options menu fade transition (GOLD)](ui-d2-town-view-fade.md) |
| Player bar form for person pick dialogs |  | normal | Dialogs that let the player pick one of their own people (training, healing, attack, Razzia, grave care and others) show the player bar, a side panel with up to 32 worker slots, in place of the info panel. d2_InitPlayerBar creates it once and d2_RestoreHudAfterDialog removes it and brings the info panel back. | [Player bar form for person pick dialogs](ui-d2-player-bar-form.md) |
| Player bar open |  | normal | GOLD: opens the player bar, the side panel that lists the player's workers so they can be selected for an order. It only opens when no player bar exists, hides the info panel, empties the 32 worker slots and clears old selection marks. | [Player bar open (GOLD)](ui-d2-player-bar-open.md) |
| Quick chat line overlay |  | normal | Shows the most recent chat line in a small box for 0x23a ticks after it arrived, unless the full chat console is open. | [Quick chat line overlay](ui-d2-quick-chat-overlay.md) |
| Right click and Enter handling in the |  | normal | Per frame input handler shared by the world HUD and building interiors. | [Right click and Enter handling in the world and building views](ui-d2-building-view-right-click.md) |
| Scene and element tooltip |  | normal | The single hover tooltip form. Called once per frame from main_RunFrameLoop. A latched element hover or a scene object under the cursor with the right button held opens a tooltip for an Objekt (item), a Gebaeude (building), a contact or a person. | [Scene and element tooltip](ui-d2-scene-tooltip.md) |
| Selection info panel |  | normal | Which info panel form the in-world HUD shows for the current selection. Every frame eight selection values are compared with their snapshots. | [Selection info panel](ui-d2-selection-info-panel.md) |
| Status banner text |  | normal | One line of announcement text near the bottom of the screen. Any code can set it; it is drawn every frame and erases itself after 0x15e game ticks. The tutorial uses it for lesson completion messages. | [Status banner text](ui-d2-status-banner.md) |
| What a clicked person says |  | normal | When the player clicks a person in the street, that person says something: a hint about the job they are doing (crimes included), a comment on the state of the town, or a remark on a recent event. | [What a clicked person says](ui-d2-person-speech-click.md) |
| World HUD loop |  | normal | Main loop of the 3D town view. Setup saves the mouse bounds and starts ambience; each frame handles jail, camera, chimney smoke, the build button, entering the selected building and the pending building entry flag; teardown restores cursor and bounds. | [World HUD loop (town view)](ui-d2-world-hud-loop.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-action-popup-focus |  | Action popup focus | The player is in the town view or uses the HUD. |  |  |  |
| 1 | Action popup focus | done |  | View shown | Action popup focus has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-enter-building-objekt |  | Building entry request | The player is in the town view or uses the HUD. |  |  |  |
| 3 | Building entry request | done |  | View shown | Building entry request has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-building-groundplan |  | Building floor plan widget | The player is in the town view or uses the HUD. |  |  |  |
| 5 | Building floor plan widget | done |  | View shown | Building floor plan widget has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-enter-gebaeude-interior |  | Building interior visit | The player is in the town view or uses the HUD. |  |  |  |
| 7 | Building interior visit | done |  | View shown | Building interior visit has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-entity-chooser |  | City map building chooser | The player is in the town view or uses the HUD. |  |  |  |
| 9 | City map building chooser | done |  | View shown | City map building chooser has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-d2-entity-status-popup-open |  | Entity status popup slot | The player is in the town view or uses the HUD. |  |  |  |
| 11 | Entity status popup slot | done |  | View shown | Entity status popup slot has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-ui-d2-event-bar-toggle |  | Event bar expand toggle | The player is in the town view or uses the HUD. |  |  |  |
| 13 | Event bar expand toggle | done |  | View shown | Event bar expand toggle has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-ui-floating-stat-text |  | Floating stat text over a character | The player is in the town view or uses the HUD. |  |  |  |
| 15 | Floating stat text over a character | done |  | View shown | Floating stat text over a character has finished its step and control returns to the caller. |  |  |  |
| 16 | View shown | to-ui-d2-hud-rect-slots |  | HUD click rectangle slots | The player is in the town view or uses the HUD. |  |  |  |
| 17 | HUD click rectangle slots | done |  | View shown | HUD click rectangle slots has finished its step and control returns to the caller. |  |  |  |
| 18 | View shown | to-ui-d2-hud-visible-flag |  | HUD visibility switch | The player is in the town view or uses the HUD. |  |  |  |
| 19 | HUD visibility switch | done |  | View shown | HUD visibility switch has finished its step and control returns to the caller. |  |  |  |
| 20 | View shown | to-ui-d2-info-panel-open |  | Info panel slot | The player is in the town view or uses the HUD. |  |  |  |
| 21 | Info panel slot | done |  | View shown | Info panel slot has finished its step and control returns to the caller. |  |  |  |
| 22 | View shown | to-ui-d2-inventory-item-slot |  | Inventory panel item slot | The player is in the town view or uses the HUD. |  |  |  |
| 23 | Inventory panel item slot | done |  | View shown | Inventory panel item slot has finished its step and control returns to the caller. |  |  |  |
| 24 | View shown | to-ui-d2-progress-overlay |  | Loading progress overlay | The player is in the town view or uses the HUD. |  |  |  |
| 25 | Loading progress overlay | done |  | View shown | Loading progress overlay has finished its step and control returns to the caller. |  |  |  |
| 26 | View shown | to-ui-d2-marktplatz-click-dispatch |  | Market square object clicks | The player is in the town view or uses the HUD. |  |  |  |
| 27 | Market square object clicks | done |  | View shown | Market square object clicks has finished its step and control returns to the caller. |  |  |  |
| 28 | View shown | to-ui-d2-market-square-objects |  | Market square object clicks | The player is in the town view or uses the HUD. |  |  |  |
| 29 | Market square object clicks | done |  | View shown | Market square object clicks has finished its step and control returns to the caller. |  |  |  |
| 30 | View shown | to-ui-d2-town-view-fade |  | Options menu fade transition | The player is in the town view or uses the HUD. |  |  |  |
| 31 | Options menu fade transition | done |  | View shown | Options menu fade transition has finished its step and control returns to the caller. |  |  |  |
| 32 | View shown | to-ui-d2-player-bar-form |  | Player bar form for person pick dialogs | The player is in the town view or uses the HUD. |  |  |  |
| 33 | Player bar form for person pick dialogs | done |  | View shown | Player bar form for person pick dialogs has finished its step and control returns to the caller. |  |  |  |
| 34 | View shown | to-ui-d2-player-bar-open |  | Player bar open | The player is in the town view or uses the HUD. |  |  |  |
| 35 | Player bar open | done |  | View shown | Player bar open has finished its step and control returns to the caller. |  |  |  |
| 36 | View shown | to-ui-d2-quick-chat-overlay |  | Quick chat line overlay | The player is in the town view or uses the HUD. |  |  |  |
| 37 | Quick chat line overlay | done |  | View shown | Quick chat line overlay has finished its step and control returns to the caller. |  |  |  |
| 38 | View shown | to-ui-d2-building-view-right-click |  | Right click and Enter handling in the | The player is in the town view or uses the HUD. |  |  |  |
| 39 | Right click and Enter handling in the | done |  | View shown | Right click and Enter handling in the has finished its step and control returns to the caller. |  |  |  |
| 40 | View shown | to-ui-d2-scene-tooltip |  | Scene and element tooltip | The player is in the town view or uses the HUD. |  |  |  |
| 41 | Scene and element tooltip | done |  | View shown | Scene and element tooltip has finished its step and control returns to the caller. |  |  |  |
| 42 | View shown | to-ui-d2-selection-info-panel |  | Selection info panel | The player is in the town view or uses the HUD. |  |  |  |
| 43 | Selection info panel | done |  | View shown | Selection info panel has finished its step and control returns to the caller. |  |  |  |
| 44 | View shown | to-ui-d2-status-banner |  | Status banner text | The player is in the town view or uses the HUD. |  |  |  |
| 45 | Status banner text | done |  | View shown | Status banner text has finished its step and control returns to the caller. |  |  |  |
| 46 | View shown | to-ui-d2-person-speech-click |  | What a clicked person says | The player is in the town view or uses the HUD. |  |  |  |
| 47 | What a clicked person says | done |  | View shown | What a clicked person says has finished its step and control returns to the caller. |  |  |  |
| 48 | View shown | to-ui-d2-world-hud-loop |  | World HUD loop | The player is in the town view or uses the HUD. |  |  |  |
| 49 | World HUD loop | done |  | View shown | World HUD loop has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-action-popup-focus` | Action popup focus | The player is in the town view or uses the HUD: Action popup focus. |
| `to-ui-d2-enter-building-objekt` | Building entry request | The player is in the town view or uses the HUD: Building entry request. |
| `to-ui-d2-building-groundplan` | Building floor plan widget | The player is in the town view or uses the HUD: Building floor plan widget. |
| `to-ui-d2-enter-gebaeude-interior` | Building interior visit | The player is in the town view or uses the HUD: Building interior visit. |
| `to-ui-d2-entity-chooser` | City map building chooser | The player is in the town view or uses the HUD: City map building chooser. |
| `to-ui-d2-entity-status-popup-open` | Entity status popup slot | The player is in the town view or uses the HUD: Entity status popup slot. |
| `to-ui-d2-event-bar-toggle` | Event bar expand toggle | The player is in the town view or uses the HUD: Event bar expand toggle. |
| `to-ui-floating-stat-text` | Floating stat text over a character | The player is in the town view or uses the HUD: Floating stat text over a character. |
| `to-ui-d2-hud-rect-slots` | HUD click rectangle slots | The player is in the town view or uses the HUD: HUD click rectangle slots. |
| `to-ui-d2-hud-visible-flag` | HUD visibility switch | The player is in the town view or uses the HUD: HUD visibility switch. |
| `to-ui-d2-info-panel-open` | Info panel slot | The player is in the town view or uses the HUD: Info panel slot (right side panel). |
| `to-ui-d2-inventory-item-slot` | Inventory panel item slot | The player is in the town view or uses the HUD: Inventory panel item slot. |
| `to-ui-d2-progress-overlay` | Loading progress overlay | The player is in the town view or uses the HUD: Loading progress overlay. |
| `to-ui-d2-marktplatz-click-dispatch` | Market square object clicks | The player is in the town view or uses the HUD: Market square object clicks. |
| `to-ui-d2-market-square-objects` | Market square object clicks | The player is in the town view or uses the HUD: Market square object clicks. |
| `to-ui-d2-town-view-fade` | Options menu fade transition | The player is in the town view or uses the HUD: Options menu fade transition (GOLD). |
| `to-ui-d2-player-bar-form` | Player bar form for person pick dialogs | The player is in the town view or uses the HUD: Player bar form for person pick dialogs. |
| `to-ui-d2-player-bar-open` | Player bar open | The player is in the town view or uses the HUD: Player bar open (GOLD). |
| `to-ui-d2-quick-chat-overlay` | Quick chat line overlay | The player is in the town view or uses the HUD: Quick chat line overlay. |
| `to-ui-d2-building-view-right-click` | Right click and Enter handling in the | The player is in the town view or uses the HUD: Right click and Enter handling in the world and building views. |
| `to-ui-d2-scene-tooltip` | Scene and element tooltip | The player is in the town view or uses the HUD: Scene and element tooltip. |
| `to-ui-d2-selection-info-panel` | Selection info panel | The player is in the town view or uses the HUD: Selection info panel. |
| `to-ui-d2-status-banner` | Status banner text | The player is in the town view or uses the HUD: Status banner text. |
| `to-ui-d2-person-speech-click` | What a clicked person says | The player is in the town view or uses the HUD: What a clicked person says. |
| `to-ui-d2-world-hud-loop` | World HUD loop | The player is in the town view or uses the HUD: World HUD loop (town view). |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateActionPopupFocus` | C source | RELOC | GOLDTL `0x00545aa0` | [`d2_UpdateActionPopupFocus.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateActionPopupFocus.c) |
| `d2_EnterBuildingObjekt` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00526920` | [`d2_EnterBuildingObjekt.c`](../../../../src/Develop/Units/d2.v1/d2_EnterBuildingObjekt.c) |
| `d2_UpdateBuildingGroundplan` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005279f0` | [`d2_UpdateBuildingGroundplan.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateBuildingGroundplan.c) |
| `d2_EnterGebaeudeInterior` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005a80d0` | [`d2_EnterGebaeudeInterior.c`](../../../../src/Develop/Units/d2.v1/d2_EnterGebaeudeInterior.c) |
| `d2_HandleEntityChooser` | C source | RELOC | GOLDTL `0x00599f90` | [`d2_HandleEntityChooser.c`](../../../../src/Develop/Units/d2.v1/d2_HandleEntityChooser.c) |
| `d2_OpenEntityStatusPopup` | C source | RELOC | GOLDTL `0x004cfab0` | [`d2_OpenEntityStatusPopup.c`](../../../../src/Develop/Units/d2.v1/d2_OpenEntityStatusPopup.c) |
| `d2_RefreshTownView` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00527f60` | [`d2_RefreshTownView.c`](../../../../src/Develop/Units/m_alloc/d2_RefreshTownView.c) |
| `d2_UpdateFloatingStatTexts` | C source | RELOC | GOLDTL `0x004cfca0` | [`d2_UpdateFloatingStatTexts.c`](../../../../src/Develop/Units/m_alloc/d2_UpdateFloatingStatTexts.c) |
| `d2_AllocHudRectSlot` | C source | RELOC | GOLDTL `0x00475290` | [`d2_hud_rect_slots.c`](../../../../src/Develop/Units/d2.v1/d2_hud_rect_slots.c) |
| `d2_UpdateHudVisibility` | C source | RELOC | GOLDTL `0x005270c0` | [`d2_UpdateHudVisibility.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateHudVisibility.c) |
| `d2_OpenBuildingInfoPanel` | C source | RELOC | GOLDTL `0x0052e5a0` | [`d2_OpenBuildingInfoPanel.c`](../../../../src/Develop/Units/d2.v1/d2_OpenBuildingInfoPanel.c) |
| `d2_UpdateActiveItemSlots` | native disassembly | RELOC | GOLDTL `0x005c5e70` | [`d2_UpdateActiveItemSlots.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateActiveItemSlots.c) |
| `d2_UpdateProgressOverlay` | C source | RELOC | GOLDTL `0x00526bf0` | [`d2_UpdateProgressOverlay.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateProgressOverlay.c) |
| `d2_UpdateMarktplatzInteractions` | C source | RELOC | GOLD `0x0059a950` | [`d2_UpdateMarktplatzInteractions.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateMarktplatzInteractions.c) |
| `d2_HandleMarketSquareObjects` | C source | RELOC | GOLDTL `0x005a3b30` | [`d2_HandleMarketSquareObjects.c`](../../../../src/Develop/Units/d2.v1/d2_HandleMarketSquareObjects.c) |
| `d2_RunTownViewFadeIn` | C source | RELOC | GOLD `0x005d70f0` | [`d2_RunTownViewFadeIn.c`](../../../../src/Develop/Unassigned/d2_RunTownViewFadeIn.c) |
| `d2_InitPlayerBar` | C source | RELOC | GOLDTL `0x0052a0c0` | [`d2_InitPlayerBar.c`](../../../../src/Develop/Units/d2.v1/d2_InitPlayerBar.c) |
| `d2_OpenPlayerBar` | C source | RELOC | GOLD `0x00525260` | [`d2_OpenPlayerBar.c`](../../../../src/Develop/Units/d2.v1/d2_OpenPlayerBar.c) |
| `d2_UpdateQuickChatOverlay` | C source | RELOC | GOLDTL `0x00536b10` | [`d2_UpdateQuickChatOverlay.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateQuickChatOverlay.c) |
| `d2_UpdateBuildingCameraAndUi` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00533090` | [`d2_UpdateBuildingCameraAndUi.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateBuildingCameraAndUi.c) |
| `d2_UpdateSceneTooltip` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00590670` | [`d2_UpdateSceneTooltip.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSceneTooltip.c) |
| `d2_UpdateSelectionPanels` | native disassembly | NEAR_MATCHING | GOLDTL `0x0052f7b0` | [`d2_UpdateSelectionPanels.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectionPanels.c) |
| `d2_ShowStatusBanner` | C source | RELOC | GOLDTL `0x00533a40` | [`d2_ShowStatusBanner.c`](../../../../src/Develop/Units/d2.v1/d2_ShowStatusBanner.c) |
| `d2_UpdateHoverTooltip` | native disassembly | RELOC | GOLDTL `0x00531d20` | [`d2_UpdateHoverTooltip.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateHoverTooltip.c) |
| `d2_RunWorldHudLoop` | C source | RELOC | GOLDTL `0x0059a340` | [`d2_RunWorldHudLoop.c`](../../../../src/Develop/Units/d2.v1/d2_RunWorldHudLoop.c) |

## Sub-machines

- [Action popup focus](ui-d2-action-popup-focus.md): Up to 16 action popups (event notices, tutorial pages and similar) sit as buttons on the HUD. At most one is open at a time. Selecting a popup button opens its form and closes the previous one. Popups of a pausing kind stop the game clock while open in single player.
- [Building entry request](ui-d2-enter-building-objekt.md): Requests that the view moves into a building or into one of its rooms (Objekt, a room or object record inside a Gebaeude). The request sets d2_InsideBuildingActive and either throws control back to the world HUD loop, which performs the entry, or asks the open dialogs to close first. A second request is ignored while one is pending.
- [Building floor plan widget](ui-d2-building-groundplan.md): The small picture at the top right of the HUD. In the town it shows the city's coat of arms. Inside a building it shows the floor plan; each room has its own colour in a hidden mask image, so hovering names the room and clicking walks there.
- [Building interior visit](ui-d2-enter-gebaeude-interior.md): Takes the player from the town view into a building (Gebaeude) and back. It checks that entry is allowed, loads or reuses the interior scene, runs the interior screen that fits the building type and restores the town scene and camera when that screen returns.
- [City map building chooser](ui-d2-entity-chooser.md): HUD handler for the city map button, the compass button and key scancode 0x32. It opens the scrollable city map, lets the player pick a building and then either moves the camera to it or requests entry into it.
- [Entity status popup slot](ui-d2-entity-status-popup-open.md): Shows a small floating window over a character in the 3D view with a skill bar and a health gauge. Up to 32 popups exist at once. The first free slot of d2_EntityStatusPopupWinIds is used.
- [Event bar expand toggle](ui-d2-event-bar-toggle.md): The town HUD shows the action popup icons in a bar at the bottom right. With more than three icons a toggle button appears that expands the bar to the left so every icon is visible. d2_RefreshTownView keeps the expanded flag, relays the bar out when the icon count changes or the toggle is clicked, and draws an arrow sprite while expanded.
- [Floating stat text over a character](ui-floating-stat-text.md): Sixteen slots hold numbers that float up over a character during fights and cutscenes. A slot is filled by d3_ScheduleActionTimer, gets a text element on the first update while the character is on screen, rises by half a pixel per update, and is released after 128 updates.
- [HUD click rectangle slots](ui-d2-hud-rect-slots.md): Counter-based allocator for d2_HudRectSlots, screen rectangles that d2_ProcessMouseInput hit-tests each frame to report a hovered or pressed HUD area. The only allocation in the reconstruction is the 48x48 clock rectangle created with the HUD panels and freed when they are destroyed. Allocation always uses the slot numbered count + 1; freeing clears the given slot and decrements the count without checking that it was the last one.
- [HUD visibility switch](ui-d2-hud-visible-flag.md): Shows or hides the whole world HUD at once: info panel, event bar, the row of HUD buttons, treasury label, top bar and the floor plan elements.
- [Info panel slot (right side panel)](ui-d2-info-panel-open.md): The right edge of the HUD has one info panel slot. d2_InfoPanelFormId holds the form shown there or -1. Three open functions modelled here fill the slot only while it is empty, and d2_DestroySelectionPanel empties it. d2_ShowBuildingInfoPanel and d2_ShowGebaeudeItemInfoPanel also load panel\infopanel_gebaeude into the same slot when it is empty; they are not modelled here.
- [Inventory panel item slot](ui-d2-inventory-item-slot.md): One of six item buttons of the inventory panel. A slot binds to an item instance carried by the shown person, shows its count, greys out while a special item is in use, and is removed when the item is gone.
- [Loading progress overlay](ui-d2-progress-overlay.md): The loading bar shown while a scene is built. The first call hides the HUD, clears the screen and creates a 400 unit gauge near the bottom. Phase 0 fills the first half, phase 1 the second. When phase 1 reaches its end the gauge is removed and the screen fades in from black.
- [Market square object clicks](ui-d2-market-square-objects.md): Per frame handler of the market square (Marktplatz) scene. It registers the hover names of the clickable objects and opens the screen that belongs to the clicked one: seven market stall panels, the notice board, the bard poem, and in Nuernberg three contact stalls.
- [Market square object clicks](ui-d2-marktplatz-click-dispatch.md): Per frame handler of the Marktplatz (market square) scene. It registers hover texts for the stalls, the notice board and the stand, and opens the matching panel or dialog when the player clicks one of them.
- [Options menu fade transition (GOLD)](ui-d2-town-view-fade.md): Screen transition between the 3D world HUD and the in-game options menu in the GOLD edition (the only callers are the options menu at 0x005d78c0 and d2_ShowGameOptions). Each direction creates a full screen BLACK overlay sprite, runs frames until the sprite reports that its fade is done (flag 4), swaps the screen content, then starts the opposite fade.
- [Player bar form for person pick dialogs](ui-d2-player-bar-form.md): Dialogs that let the player pick one of their own people (training, healing, attack, Razzia, grave care and others) show the player bar, a side panel with up to 32 worker slots, in place of the info panel. d2_InitPlayerBar creates it once and d2_RestoreHudAfterDialog removes it and brings the info panel back.
- [Player bar open (GOLD)](ui-d2-player-bar-open.md): GOLD: opens the player bar, the side panel that lists the player's workers so they can be selected for an order. It only opens when no player bar exists, hides the info panel, empties the 32 worker slots and clears old selection marks.
- [Quick chat line overlay](ui-d2-quick-chat-overlay.md): Shows the most recent chat line in a small box for 0x23a ticks after it arrived, unless the full chat console is open.
- [Right click and Enter handling in the world and building views](ui-d2-building-view-right-click.md): Per frame input handler shared by the world HUD and building interiors. It decides what a right click or the Enter key means: confirm or dismiss the open action popup, leave a room for the building overview, leave the building for the town, or just clear the selection. Clicking a door inside a building changes the room.
- [Scene and element tooltip](ui-d2-scene-tooltip.md): The single hover tooltip form. Called once per frame from main_RunFrameLoop. A latched element hover or a scene object under the cursor with the right button held opens a tooltip for an Objekt (item), a Gebaeude (building), a contact or a person. Leaving the hover or releasing the button destroys it.
- [Selection info panel](ui-d2-selection-info-panel.md): Which info panel form the in-world HUD shows for the current selection. Every frame eight selection values are compared with their snapshots. On a difference, or when the dirty flag is set, the panel is destroyed and the first matching opener builds the new one.
- [Status banner text](ui-d2-status-banner.md): One line of announcement text near the bottom of the screen. Any code can set it; it is drawn every frame and erases itself after 0x15e game ticks. The tutorial uses it for lesson completion messages.
- [What a clicked person says](ui-d2-person-speech-click.md): When the player clicks a person in the street, that person says something: a hint about the job they are doing (crimes included), a comment on the state of the town, or a remark on a recent event. The function picks one text and hands it to the label above the character.
- [World HUD loop (town view)](ui-d2-world-hud-loop.md): Main loop of the 3D town view. Setup saves the mouse bounds and starts ambience; each frame handles jail, camera, chimney smoke, the build button, entering the selected building and the pending building entry flag; teardown restores cursor and bounds.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
