# Residence rooms

Generated from [`data/ui/map-ui-residence.json`](../../data/ui/map-ui-residence.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Residence rooms: the 6 machines of this part of the game and what activates them. The player enters a room of the residence, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-residence)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 7 | 12 |  |

![Residence rooms](../../svg/ui/map-ui-residence.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Building upgrade request" as s1
    state "Character actions HUD" as s2
    state "Domizil cabinet menu" as s3
    state "Domizil cannon menu" as s4
    state "Geliebte room HUD" as s5
    state "Weinschrank menu" as s6
    [*] --> s0
    s0 --> s1: to-ui-d2-building-upgrade-dialog
    s1 --> s0: done
    s0 --> s2: to-ui-d2-character-actions-hud
    s2 --> s0: done
    s0 --> s3: to-ui-d2-domizil-kabinett-menu
    s3 --> s0: done
    s0 --> s4: to-ui-d2-domizil-kanone-menu
    s4 --> s0: done
    s0 --> s5: to-ui-d2-geliebte-hud
    s5 --> s0: done
    s0 --> s6: to-ui-d2-weinschrank-menu
    s6 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Building upgrade request |  | normal | Check chain for upgrading a Gebaeude (building) to its next level. Each failed check ends with a message box; a confirmed and affordable upgrade sends the building_upgrade request. | [Building upgrade request](ui-d2-building-upgrade-dialog.md) |
| Character actions HUD |  | normal | Menu loop for the own character's action contacts. The tutorial state decides which contacts are registered each frame; a click opens the matching dialog. | [Character actions HUD](ui-d2-character-actions-hud.md) |
| Domizil cabinet menu |  | normal | Menu loop of the Kabinett (cabinet) room in the Domizil (residence): poison, remove spies, creeping paralysis and forge evidence. While the cabinet is busy every click opens the busy dialog instead. | [Domizil cabinet menu](ui-d2-domizil-kabinett-menu.md) |
| Domizil cannon menu |  | normal | Menu loop of the Kanone (cannon) room in the Domizil. One contact opens the cannon view; while the record is busy every click opens the cabinet busy dialog. | [Domizil cannon menu](ui-d2-domizil-kanone-menu.md) |
| Geliebte room HUD |  | normal | Room HUD with a single hotspot that opens the lover list of the residence. | [Geliebte (lover) room HUD](ui-d2-geliebte-hud.md) |
| Weinschrank menu |  | normal | Frame loop that registers the contact_WEINSCHRANK hotspot every frame and opens the wine cellar dialog when it is clicked. | [Weinschrank (wine cabinet) menu](ui-d2-weinschrank-menu.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-building-upgrade-dialog |  | Building upgrade request | The player enters a room of the residence. |  |  |  |
| 1 | Building upgrade request | done |  | View shown | Building upgrade request has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-character-actions-hud |  | Character actions HUD | The player enters a room of the residence. |  |  |  |
| 3 | Character actions HUD | done |  | View shown | Character actions HUD has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-domizil-kabinett-menu |  | Domizil cabinet menu | The player enters a room of the residence. |  |  |  |
| 5 | Domizil cabinet menu | done |  | View shown | Domizil cabinet menu has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-domizil-kanone-menu |  | Domizil cannon menu | The player enters a room of the residence. |  |  |  |
| 7 | Domizil cannon menu | done |  | View shown | Domizil cannon menu has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-geliebte-hud |  | Geliebte room HUD | The player enters a room of the residence. |  |  |  |
| 9 | Geliebte room HUD | done |  | View shown | Geliebte room HUD has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-d2-weinschrank-menu |  | Weinschrank menu | The player enters a room of the residence. |  |  |  |
| 11 | Weinschrank menu | done |  | View shown | Weinschrank menu has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-building-upgrade-dialog` | Building upgrade request | The player enters a room of the residence: Building upgrade request. |
| `to-ui-d2-character-actions-hud` | Character actions HUD | The player enters a room of the residence: Character actions HUD. |
| `to-ui-d2-domizil-kabinett-menu` | Domizil cabinet menu | The player enters a room of the residence: Domizil cabinet menu. |
| `to-ui-d2-domizil-kanone-menu` | Domizil cannon menu | The player enters a room of the residence: Domizil cannon menu. |
| `to-ui-d2-geliebte-hud` | Geliebte room HUD | The player enters a room of the residence: Geliebte (lover) room HUD. |
| `to-ui-d2-weinschrank-menu` | Weinschrank menu | The player enters a room of the residence: Weinschrank (wine cabinet) menu. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBuildingUpgradeDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c30e0` | [`d2_RunBuildingUpgradeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBuildingUpgradeDialog.c) |
| `d2_RunCharacterActionsHud` | C source | RELOC | GOLDTL `0x005a07c0` | [`d2_RunCharacterActionsHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunCharacterActionsHud.c) |
| `d2_RunDomizilKabinettMenu` | C source | RELOC | GOLDTL `0x0058af00` | [`d2_RunDomizilKabinettMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunDomizilKabinettMenu.c) |
| `d2_RunDomizilKanoneMenu` | C source | RELOC | GOLDTL `0x0058ae60` | [`d2_RunDomizilKanoneMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunDomizilKanoneMenu.c) |
| `d2_RunGeliebteHud` | C source | RELOC | GOLDTL `0x005a0250` | [`d2_RunGeliebteHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunGeliebteHud.c) |
| `d2_RunWeinschrankMenu` | C source | RELOC | GOLDTL `0x005a4030` | [`d2_RunWeinschrankMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWeinschrankMenu.c) |

## Sub-machines

- [Building upgrade request](ui-d2-building-upgrade-dialog.md): Check chain for upgrading a Gebaeude (building) to its next level. Each failed check ends with a message box; a confirmed and affordable upgrade sends the building_upgrade request.
- [Character actions HUD](ui-d2-character-actions-hud.md): Menu loop for the own character's action contacts. The tutorial state decides which contacts are registered each frame; a click opens the matching dialog.
- [Domizil cabinet menu](ui-d2-domizil-kabinett-menu.md): Menu loop of the Kabinett (cabinet) room in the Domizil (residence): poison, remove spies, creeping paralysis and forge evidence. While the cabinet is busy every click opens the busy dialog instead.
- [Domizil cannon menu](ui-d2-domizil-kanone-menu.md): Menu loop of the Kanone (cannon) room in the Domizil. One contact opens the cannon view; while the record is busy every click opens the cabinet busy dialog.
- [Geliebte (lover) room HUD](ui-d2-geliebte-hud.md): Room HUD with a single hotspot that opens the lover list of the residence.
- [Weinschrank (wine cabinet) menu](ui-d2-weinschrank-menu.md): Frame loop that registers the contact_WEINSCHRANK hotspot every frame and opens the wine cellar dialog when it is clicked.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
