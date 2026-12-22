# User interface overview

Generated from [`data/ui/ui-overview.json`](../../data/ui/ui-overview.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md)

Everything the player sees and clicks: the town and building views, room menus, dialogs, books, the tutorial, the widgets and the drawing code below them.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 13 | 24 |  |

![User interface overview](../../svg/ui/ui-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Town view and HUD" as s1
    state "Workshop and guard rooms" as s2
    state "Public places and guild houses" as s3
    state "Residence rooms" as s4
    state "Orders and intrigue dialogs" as s5
    state "Office, title and council screens" as s6
    state "New game, mission and network screens" as s7
    state "Fight and cannon screens" as s8
    state "Books and lists" as s9
    state "Trade and inventory dialogs" as s10
    state "Windows and controls" as s11
    state "Surfaces, shapes and start-up" as s12
    [*] --> s0
    s0 --> s1: to-map-ui-hud
    s1 --> s0: done
    s0 --> s2: to-map-ui-workshops
    s2 --> s0: done
    s0 --> s3: to-map-ui-places
    s3 --> s0: done
    s0 --> s4: to-map-ui-residence
    s4 --> s0: done
    s0 --> s5: to-map-ui-intrigue
    s5 --> s0: done
    s0 --> s6: to-map-ui-office
    s6 --> s0: done
    s0 --> s7: to-map-ui-session
    s7 --> s0: done
    s0 --> s8: to-map-ui-combat
    s8 --> s0: done
    s0 --> s9: to-map-ui-books
    s9 --> s0: done
    s0 --> s10: to-map-ui-goods
    s10 --> s0: done
    s0 --> s11: to-map-ui-widgets
    s11 --> s0: done
    s0 --> s12: to-map-ui-drawing
    s12 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Town view and HUD |  | normal | Town view and HUD: the 25 machines of this part of the game and what activates them. The player is in the town view or uses the HUD, and the matching machine takes over. | [Town view and HUD](map-ui-hud.md) |
| Workshop and guard rooms |  | normal | Workshop and guard rooms: the 25 machines of this part of the game and what activates them. The player enters a workshop, a guard house or a farm, and the matching machine takes over. | [Workshop and guard rooms](map-ui-workshops.md) |
| Public places and guild houses |  | normal | Public places and guild houses: the 15 machines of this part of the game and what activates them. The player enters a public building, and the matching machine takes over. | [Public places and guild houses](map-ui-places.md) |
| Residence rooms |  | normal | Residence rooms: the 6 machines of this part of the game and what activates them. The player enters a room of the residence, and the matching machine takes over. | [Residence rooms](map-ui-residence.md) |
| Orders and intrigue dialogs |  | normal | Orders and intrigue dialogs: the 12 machines of this part of the game and what activates them. The player opens an order against or for another person, and the matching machine takes over. | [Orders and intrigue dialogs](map-ui-intrigue.md) |
| Office, title and council screens |  | normal | Office, title and council screens: the 4 machines of this part of the game and what activates them. The player uses an office or takes part in a session, and the matching machine takes over. | [Office, title and council screens](map-ui-office.md) |
| New game, mission and network screens |  | normal | New game, mission and network screens: the 11 machines of this part of the game and what activates them. The player sets up or ends a game, and the matching machine takes over. | [New game, mission and network screens](map-ui-session.md) |
| Fight and cannon screens |  | normal | Fight and cannon screens: the 9 machines of this part of the game and what activates them. A fight or the cannon view is on screen, and the matching machine takes over. | [Fight and cannon screens](map-ui-combat.md) |
| Books and lists |  | normal | Books and lists: the 5 machines of this part of the game and what activates them. The player opens a book or a list, and the matching machine takes over. | [Books and lists](map-ui-books.md) |
| Trade and inventory dialogs |  | normal | Trade and inventory dialogs: the 2 machines of this part of the game and what activates them. The player opens a dialog about goods, money or staff, and the matching machine takes over. | [Trade and inventory dialogs](map-ui-goods.md) |
| Windows and controls |  | normal | Windows and controls: the 25 machines of this part of the game and what activates them. The player uses the mouse or keyboard on a control, and the matching machine takes over. | [Windows and controls](map-ui-widgets.md) |
| Surfaces, shapes and start-up |  | normal | Surfaces, shapes and start-up: the 20 machines of this part of the game and what activates them. The 2D layer draws or loads a picture, and the matching machine takes over. | [Surfaces, shapes and start-up](map-ui-drawing.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-map-ui-hud |  | Town view and HUD | The player is in the town view or uses the HUD. |  |  |  |
| 1 | Town view and HUD | done |  | View shown | Town view and HUD has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-map-ui-workshops |  | Workshop and guard rooms | The player enters a workshop, a guard house or a farm. |  |  |  |
| 3 | Workshop and guard rooms | done |  | View shown | Workshop and guard rooms has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-map-ui-places |  | Public places and guild houses | The player enters a public building. |  |  |  |
| 5 | Public places and guild houses | done |  | View shown | Public places and guild houses has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-map-ui-residence |  | Residence rooms | The player enters a room of the residence. |  |  |  |
| 7 | Residence rooms | done |  | View shown | Residence rooms has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-map-ui-intrigue |  | Orders and intrigue dialogs | The player opens an order against or for another person. |  |  |  |
| 9 | Orders and intrigue dialogs | done |  | View shown | Orders and intrigue dialogs has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-map-ui-office |  | Office, title and council screens | The player uses an office or takes part in a session. |  |  |  |
| 11 | Office, title and council screens | done |  | View shown | Office, title and council screens has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-map-ui-session |  | New game, mission and network screens | The player sets up or ends a game. |  |  |  |
| 13 | New game, mission and network screens | done |  | View shown | New game, mission and network screens has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-map-ui-combat |  | Fight and cannon screens | A fight or the cannon view is on screen. |  |  |  |
| 15 | Fight and cannon screens | done |  | View shown | Fight and cannon screens has finished its step and control returns to the caller. |  |  |  |
| 16 | View shown | to-map-ui-books |  | Books and lists | The player opens a book or a list. |  |  |  |
| 17 | Books and lists | done |  | View shown | Books and lists has finished its step and control returns to the caller. |  |  |  |
| 18 | View shown | to-map-ui-goods |  | Trade and inventory dialogs | The player opens a dialog about goods, money or staff. |  |  |  |
| 19 | Trade and inventory dialogs | done |  | View shown | Trade and inventory dialogs has finished its step and control returns to the caller. |  |  |  |
| 20 | View shown | to-map-ui-widgets |  | Windows and controls | The player uses the mouse or keyboard on a control. |  |  |  |
| 21 | Windows and controls | done |  | View shown | Windows and controls has finished its step and control returns to the caller. |  |  |  |
| 22 | View shown | to-map-ui-drawing |  | Surfaces, shapes and start-up | The 2D layer draws or loads a picture. |  |  |  |
| 23 | Surfaces, shapes and start-up | done |  | View shown | Surfaces, shapes and start-up has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-map-ui-hud` | Town view and HUD | The player is in the town view or uses the HUD: Town view and HUD. |
| `to-map-ui-workshops` | Workshop and guard rooms | The player enters a workshop, a guard house or a farm: Workshop and guard rooms. |
| `to-map-ui-places` | Public places and guild houses | The player enters a public building: Public places and guild houses. |
| `to-map-ui-residence` | Residence rooms | The player enters a room of the residence: Residence rooms. |
| `to-map-ui-intrigue` | Orders and intrigue dialogs | The player opens an order against or for another person: Orders and intrigue dialogs. |
| `to-map-ui-office` | Office, title and council screens | The player uses an office or takes part in a session: Office, title and council screens. |
| `to-map-ui-session` | New game, mission and network screens | The player sets up or ends a game: New game, mission and network screens. |
| `to-map-ui-combat` | Fight and cannon screens | A fight or the cannon view is on screen: Fight and cannon screens. |
| `to-map-ui-books` | Books and lists | The player opens a book or a list: Books and lists. |
| `to-map-ui-goods` | Trade and inventory dialogs | The player opens a dialog about goods, money or staff: Trade and inventory dialogs. |
| `to-map-ui-widgets` | Windows and controls | The player uses the mouse or keyboard on a control: Windows and controls. |
| `to-map-ui-drawing` | Surfaces, shapes and start-up | The 2D layer draws or loads a picture: Surfaces, shapes and start-up. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateActionPopupFocus` | C source | RELOC | GOLDTL `0x00545aa0` | [`d2_UpdateActionPopupFocus.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateActionPopupFocus.c) |
| `d2_RunBrauenMenu` | C source | RELOC | GOLDTL `0x005a2f70` | [`d2_RunBrauenMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunBrauenMenu.c) |
| `d2_OpenContactEinkaufPanel` | C source | RELOC | GOLDTL `0x00597ec0` | [`d2_OpenContactEinkaufPanel.c`](../../../../src/Develop/Units/d2.v1/d2_OpenContactEinkaufPanel.c) |
| `d2_RunBuildingUpgradeDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c30e0` | [`d2_RunBuildingUpgradeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBuildingUpgradeDialog.c) |
| `d2_RunAlternLassenDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x0058f6a0` | [`d2_RunAlternLassenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAlternLassenDialog.c) |
| `d2_RunAmtsbewerbungDialog` | C source | RELOC | GOLDTL `0x005a96a0` | [`d2_RunAmtsbewerbungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAmtsbewerbungDialog.c) |
| `d2_RunCreatePlayerWizard` | C source | RELOC | GOLDTL `0x005144a0` | [`d2_RunCreatePlayerWizard.c`](../../../../src/Develop/Units/d2.v1/d2_RunCreatePlayerWizard.c) |
| `d2_ShowCombatCommandForm` | C source | RELOC | GOLDTL `0x004cffe0` | [`d2_ShowCombatCommandForm.c`](../../../../src/Develop/Units/d2.v1/d2_ShowCombatCommandForm.c) |
| `d2_OpenJournalBook` | C source | RELOC | GOLD `0x0052f390` | [`d2_OpenBook.c`](../../../../src/Develop/Units/d2.v1/d2_OpenBook.c) |
| `d2_AddDisplayCounter` | C source | RELOC | GOLDTL `0x00473690` | [`d2_AddDisplayCounter.c`](../../../../src/Develop/Units/d2.v1/d2_AddDisplayCounter.c) |
| `d2_UpdateAnimations` | C source | RELOC | GOLDTL `0x0047a090` | [`d2_UpdateAnimations.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateAnimations.c) |
| `d2_Open` | C source | RELOC | GOLDTL `0x004700a0` | [`d2_Open.c`](../../../../src/Develop/Units/d2.v1/d2_Open.c) |

## Sub-machines

- [Books and lists](map-ui-books.md): Books and lists: the 5 machines of this part of the game and what activates them. The player opens a book or a list, and the matching machine takes over.
- [Fight and cannon screens](map-ui-combat.md): Fight and cannon screens: the 9 machines of this part of the game and what activates them. A fight or the cannon view is on screen, and the matching machine takes over.
- [New game, mission and network screens](map-ui-session.md): New game, mission and network screens: the 11 machines of this part of the game and what activates them. The player sets up or ends a game, and the matching machine takes over.
- [Office, title and council screens](map-ui-office.md): Office, title and council screens: the 4 machines of this part of the game and what activates them. The player uses an office or takes part in a session, and the matching machine takes over.
- [Orders and intrigue dialogs](map-ui-intrigue.md): Orders and intrigue dialogs: the 12 machines of this part of the game and what activates them. The player opens an order against or for another person, and the matching machine takes over.
- [Public places and guild houses](map-ui-places.md): Public places and guild houses: the 15 machines of this part of the game and what activates them. The player enters a public building, and the matching machine takes over.
- [Residence rooms](map-ui-residence.md): Residence rooms: the 6 machines of this part of the game and what activates them. The player enters a room of the residence, and the matching machine takes over.
- [Surfaces, shapes and start-up](map-ui-drawing.md): Surfaces, shapes and start-up: the 20 machines of this part of the game and what activates them. The 2D layer draws or loads a picture, and the matching machine takes over.
- [Town view and HUD](map-ui-hud.md): Town view and HUD: the 25 machines of this part of the game and what activates them. The player is in the town view or uses the HUD, and the matching machine takes over.
- [Trade and inventory dialogs](map-ui-goods.md): Trade and inventory dialogs: the 2 machines of this part of the game and what activates them. The player opens a dialog about goods, money or staff, and the matching machine takes over.
- [Windows and controls](map-ui-widgets.md): Windows and controls: the 25 machines of this part of the game and what activates them. The player uses the mouse or keyboard on a control, and the matching machine takes over.
- [Workshop and guard rooms](map-ui-workshops.md): Workshop and guard rooms: the 25 machines of this part of the game and what activates them. The player enters a workshop, a guard house or a farm, and the matching machine takes over.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
