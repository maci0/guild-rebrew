# Public places and guild houses

Generated from [`data/ui/map-ui-places.json`](../../data/ui/map-ui-places.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Public places and guild houses: the 16 machines of this part of the game and what activates them. The player enters a public building, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-places)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 17 | 32 |  |

![Public places and guild houses](../../svg/ui/map-ui-places.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Einkauf hotspot of foreign buildings" as s1
    state "Fluch contact menu" as s2
    state "Fortune teller menu" as s3
    state "Gilde info room HUD" as s4
    state "Guild level 2 action start" as s5
    state "Mouse cursor shape bank" as s6
    state "Tavern dice game display step" as s7
    state "Theater interior HUD" as s8
    state "Wirtshaus contact menu" as s9
    state "Wirtshaus table menu" as s10
    state "Zigeuner interior HUD" as s11
    state "Zigeuner contact menu" as s12
    state "Zollamt menu" as s13
    state "Zunft level 2 menu" as s14
    state "Zunft menu" as s15
    state "Zunft price manipulation menu" as s16
    [*] --> s0
    s0 --> s1: to-ui-d2-contact-einkauf-hotspot
    s1 --> s0: done
    s0 --> s2: to-ui-d2-curse-contact-dialog
    s2 --> s0: done
    s0 --> s3: to-ui-d2-fortune-teller-hud
    s3 --> s0: done
    s0 --> s4: to-ui-d2-gilde-info-hud
    s4 --> s0: done
    s0 --> s5: to-ui-d2-zunft-level2-start
    s5 --> s0: done
    s0 --> s6: to-ui-d2-cursor-shape-bank
    s6 --> s0: done
    s0 --> s7: to-ui-d2-wirtshaus-dice-step
    s7 --> s0: done
    s0 --> s8: to-ui-d2-theater-interior-hud
    s8 --> s0: done
    s0 --> s9: to-ui-d2-wirtshaus-contact-menu
    s9 --> s0: done
    s0 --> s10: to-ui-d2-wirtshaus-table-menu
    s10 --> s0: done
    s0 --> s11: to-ui-d2-zigeuner-interior-hud
    s11 --> s0: done
    s0 --> s12: to-ui-d2-contact-menu
    s12 --> s0: done
    s0 --> s13: to-ui-d2-zollamt-menu
    s13 --> s0: done
    s0 --> s14: to-ui-d2-zunft-level2-menu
    s14 --> s0: done
    s0 --> s15: to-ui-d2-zunft-menu
    s15 --> s0: done
    s0 --> s16: to-ui-d2-zunft-preismanip-menu
    s16 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Einkauf hotspot of foreign buildings |  | normal | Called every frame inside a building. In a building of another dynasty it labels the purchase counter, whichever of five counter objects the room has, and opens the transport panel when the player clicks it. In the player's own building it does nothing. | [Einkauf (purchase) hotspot of foreign buildings](ui-d2-contact-einkauf-hotspot.md) |
| Fluch contact menu |  | normal | Menu loop with a single contact that casts a curse on the selected character. | [Fluch (curse) contact menu](ui-d2-curse-contact-dialog.md) |
| Fortune teller menu |  | normal | Menu loop at the fortune teller with the single contact FLUCH_WIRKEN (cast a curse). | [Fortune teller menu](ui-d2-fortune-teller-hud.md) |
| Gilde info room HUD |  | normal | Room HUD of the Diebesgilde (thieves guild) office with three hotspots: information, Meisterbrief (master craftsman certificate) and Personalbuch (staff book). | [Gilde info room HUD](ui-d2-gilde-info-hud.md) |
| Guild level 2 action start |  | normal | Entry point of a Zunft (guild) action that needs a target building. amt_CanUpgradeBuildingTier2 decides whether the player may use it. If so the city map opens as a picker and the pick goes to d2_RunZunftLevel2Dialog. | [Guild level 2 action start](ui-d2-zunft-level2-start.md) |
| Mouse cursor shape bank |  | normal | The mouse cursor is drawn from a shape bank that is fetched once and then kept in d2_CursorShapeBank (GOLD: 0x6ed9cc). d2_InitOverlayState clears the pointer when the display is set up or the client shuts down; the next d2_DrawMouseCursor looks the bank up by name, keeps its data pointer and draws the cursor frame at the mouse position, shifted by one pixel and with another frame while the left button is held. | [Mouse cursor shape bank](ui-d2-cursor-shape-bank.md) |
| Tavern dice game display step |  | normal | Shows one step of the dice game in the Wirtshaus (tavern) for a fixed time. The mode picks the text and how the dice are drawn: rolling animations that slow down for modes 1 and 2, a still result for modes 3 and 4. The fast flag skips the animation. | [Tavern dice game display step](ui-d2-wirtshaus-dice-step.md) |
| Theater interior HUD |  | normal | Frame loop of the theatre interior. The play hotspot needs UI flag 0x200, the card game hotspot is always registered. | [Theater interior HUD](ui-d2-theater-interior-hud.md) |
| Wirtshaus contact menu |  | normal | Frame loop of the tavern guest view. Offers dice game, regulars table and dark corner, and has two debug hotkeys. | [Wirtshaus (tavern) contact menu](ui-d2-wirtshaus-contact-menu.md) |
| Wirtshaus table menu |  | normal | Frame loop of the owner view of the tavern. Before the loop it shows the language specific card table object. With UI flag 0x200 it offers transport, storage, master certificate and the card table. | [Wirtshaus (tavern) table menu](ui-d2-wirtshaus-table-menu.md) |
| Zigeuner interior HUD |  | normal | Frame loop of the gypsy camp. Flag 0x200 registers ingredient search, transport, production, storage and begging; flag 0x400 registers staff book and master certificate. All clicks except the staff book are tested only while flag 0x200 is set. | [Zigeuner (gypsy camp) interior HUD](ui-d2-zigeuner-interior-hud.md) |
| Zigeuner contact menu |  | normal | Menu loop that offers the Blutrache (blood feud) and Ehrerbietung (homage) contacts when mask 0x200 of d2_SelectedEntityUiFlags is set. | [Zigeuner contact menu](ui-d2-contact-menu.md) |
| Zollamt menu |  | normal | Frame loop of the customs office. All hotspots and the click test need UI flag 0x200. The customs cash box hotspot exists only when the building has upgrade 0x147 or 0x148. | [Zollamt (customs office) menu](ui-d2-zollamt-menu.md) |
| Zunft level 2 menu |  | normal | Frame loop of the guild hall that offers contact_ZUNFTLEVEL2 only while amt_CanUpgradeBuildingTier2 accepts the local player. | [Zunft (guild) level 2 menu](ui-d2-zunft-level2-menu.md) |
| Zunft menu |  | normal | Frame loop of the guild hall. The guild cash box is always offered. contact_ZUNFTLEVEL3 needs amt_CheckHighOfficeEligibility and a text id chosen once from the player byte +0x169. | [Zunft (guild) menu](ui-d2-zunft-menu.md) |
| Zunft price manipulation menu |  | normal | Frame loop that offers contact_ZUNFTLEVEL1 while gm_CheckZunftPreismanipulation accepts the local player and opens the price manipulation dialog. | [Zunft (guild) price manipulation menu](ui-d2-zunft-preismanip-menu.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-contact-einkauf-hotspot |  | Einkauf hotspot of foreign buildings | The player enters a public building. |  |  |  |
| 1 | Einkauf hotspot of foreign buildings | done |  | View shown | Einkauf hotspot of foreign buildings has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-curse-contact-dialog |  | Fluch contact menu | The player enters a public building. |  |  |  |
| 3 | Fluch contact menu | done |  | View shown | Fluch contact menu has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-fortune-teller-hud |  | Fortune teller menu | The player enters a public building. |  |  |  |
| 5 | Fortune teller menu | done |  | View shown | Fortune teller menu has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-gilde-info-hud |  | Gilde info room HUD | The player enters a public building. |  |  |  |
| 7 | Gilde info room HUD | done |  | View shown | Gilde info room HUD has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-zunft-level2-start |  | Guild level 2 action start | The player enters a public building. |  |  |  |
| 9 | Guild level 2 action start | done |  | View shown | Guild level 2 action start has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-d2-cursor-shape-bank |  | Mouse cursor shape bank | The player enters a public building. |  |  |  |
| 11 | Mouse cursor shape bank | done |  | View shown | Mouse cursor shape bank has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-ui-d2-wirtshaus-dice-step |  | Tavern dice game display step | The player enters a public building. |  |  |  |
| 13 | Tavern dice game display step | done |  | View shown | Tavern dice game display step has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-ui-d2-theater-interior-hud |  | Theater interior HUD | The player enters a public building. |  |  |  |
| 15 | Theater interior HUD | done |  | View shown | Theater interior HUD has finished its step and control returns to the caller. |  |  |  |
| 16 | View shown | to-ui-d2-wirtshaus-contact-menu |  | Wirtshaus contact menu | The player enters a public building. |  |  |  |
| 17 | Wirtshaus contact menu | done |  | View shown | Wirtshaus contact menu has finished its step and control returns to the caller. |  |  |  |
| 18 | View shown | to-ui-d2-wirtshaus-table-menu |  | Wirtshaus table menu | The player enters a public building. |  |  |  |
| 19 | Wirtshaus table menu | done |  | View shown | Wirtshaus table menu has finished its step and control returns to the caller. |  |  |  |
| 20 | View shown | to-ui-d2-zigeuner-interior-hud |  | Zigeuner interior HUD | The player enters a public building. |  |  |  |
| 21 | Zigeuner interior HUD | done |  | View shown | Zigeuner interior HUD has finished its step and control returns to the caller. |  |  |  |
| 22 | View shown | to-ui-d2-contact-menu |  | Zigeuner contact menu | The player enters a public building. |  |  |  |
| 23 | Zigeuner contact menu | done |  | View shown | Zigeuner contact menu has finished its step and control returns to the caller. |  |  |  |
| 24 | View shown | to-ui-d2-zollamt-menu |  | Zollamt menu | The player enters a public building. |  |  |  |
| 25 | Zollamt menu | done |  | View shown | Zollamt menu has finished its step and control returns to the caller. |  |  |  |
| 26 | View shown | to-ui-d2-zunft-level2-menu |  | Zunft level 2 menu | The player enters a public building. |  |  |  |
| 27 | Zunft level 2 menu | done |  | View shown | Zunft level 2 menu has finished its step and control returns to the caller. |  |  |  |
| 28 | View shown | to-ui-d2-zunft-menu |  | Zunft menu | The player enters a public building. |  |  |  |
| 29 | Zunft menu | done |  | View shown | Zunft menu has finished its step and control returns to the caller. |  |  |  |
| 30 | View shown | to-ui-d2-zunft-preismanip-menu |  | Zunft price manipulation menu | The player enters a public building. |  |  |  |
| 31 | Zunft price manipulation menu | done |  | View shown | Zunft price manipulation menu has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-contact-einkauf-hotspot` | Einkauf hotspot of foreign buildings | The player enters a public building: Einkauf (purchase) hotspot of foreign buildings. |
| `to-ui-d2-curse-contact-dialog` | Fluch contact menu | The player enters a public building: Fluch (curse) contact menu. |
| `to-ui-d2-fortune-teller-hud` | Fortune teller menu | The player enters a public building: Fortune teller menu. |
| `to-ui-d2-gilde-info-hud` | Gilde info room HUD | The player enters a public building: Gilde info room HUD. |
| `to-ui-d2-zunft-level2-start` | Guild level 2 action start | The player enters a public building: Guild level 2 action start. |
| `to-ui-d2-cursor-shape-bank` | Mouse cursor shape bank | The player enters a public building: Mouse cursor shape bank. |
| `to-ui-d2-wirtshaus-dice-step` | Tavern dice game display step | The player enters a public building: Tavern dice game display step. |
| `to-ui-d2-theater-interior-hud` | Theater interior HUD | The player enters a public building: Theater interior HUD. |
| `to-ui-d2-wirtshaus-contact-menu` | Wirtshaus contact menu | The player enters a public building: Wirtshaus (tavern) contact menu. |
| `to-ui-d2-wirtshaus-table-menu` | Wirtshaus table menu | The player enters a public building: Wirtshaus (tavern) table menu. |
| `to-ui-d2-zigeuner-interior-hud` | Zigeuner interior HUD | The player enters a public building: Zigeuner (gypsy camp) interior HUD. |
| `to-ui-d2-contact-menu` | Zigeuner contact menu | The player enters a public building: Zigeuner contact menu. |
| `to-ui-d2-zollamt-menu` | Zollamt menu | The player enters a public building: Zollamt (customs office) menu. |
| `to-ui-d2-zunft-level2-menu` | Zunft level 2 menu | The player enters a public building: Zunft (guild) level 2 menu. |
| `to-ui-d2-zunft-menu` | Zunft menu | The player enters a public building: Zunft (guild) menu. |
| `to-ui-d2-zunft-preismanip-menu` | Zunft price manipulation menu | The player enters a public building: Zunft (guild) price manipulation menu. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenContactEinkaufPanel` | C source | RELOC | GOLDTL `0x00597ec0` | [`d2_OpenContactEinkaufPanel.c`](../../../../src/Develop/Units/d2.v1/d2_OpenContactEinkaufPanel.c) |
| `d2_RunCurseContactDialog` | C source | RELOC | GOLD `0x005d9c70` | [`d2_RunCurseContactDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCurseContactDialog.c) |
| `d2_RunFortuneTellerHud` | C source | RELOC | GOLDTL `0x005e68e0` | [`d2_RunFortuneTellerHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunFortuneTellerHud.c) |
| `d2_RunGildeInfoHud` | C source | RELOC | GOLDTL `0x0059cd20` | [`d2_RunGildeInfoHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunGildeInfoHud.c) |
| `d2_StartZunftLevel2Action` | C source | RELOC | GOLDTL `0x005aa390` | [`d2_StartZunftLevel2Action.c`](../../../../src/Develop/Units/d2.v1/d2_StartZunftLevel2Action.c) |
| `d2_DrawMouseCursor` | C source | RELOC | GOLDTL `0x00473a10` | [`d2_DrawMouseCursor.c`](../../../../src/Develop/Units/d2.v1/d2_DrawMouseCursor.c) |
| `d2_ShowWirtshausDiceStep` | C source | RELOC | GOLDTL `0x005a0cd0` | [`d2_ShowWirtshausDiceStep.c`](../../../../src/Develop/Units/d2.v1/d2_ShowWirtshausDiceStep.c) |
| `d2_RunTheaterInteriorHud` | C source | RELOC | GOLDTL `0x005e6950` | [`d2_RunTheaterInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunTheaterInteriorHud.c) |
| `d2_RunWirtshausContactMenu` | C source | RELOC | GOLDTL `0x005a2db0` | [`d2_RunWirtshausContactMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWirtshausContactMenu.c) |
| `d2_RunWirtshausTableMenu` | C source | RELOC | GOLDTL `0x005a3820` | [`d2_RunWirtshausTableMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWirtshausTableMenu.c) |
| `d2_RunZigeunerInteriorHud` | C source | RELOC | GOLDTL `0x005e69f0` | [`d2_RunZigeunerInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunZigeunerInteriorHud.c) |
| `d2_RunContactMenu` | C source | RELOC | GOLDTL `0x005e6840` | [`d2_RunContactMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunContactMenu.c) |
| `d2_RunZollamtMenu` | C source | RELOC | GOLDTL `0x005afd20` | [`d2_RunZollamtMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunZollamtMenu.c) |
| `d2_RunZunftLevel2Menu` | C source | RELOC | GOLDTL `0x005aad40` | [`d2_RunZunftLevel2Menu.c`](../../../../src/Develop/Units/d2.v1/d2_RunZunftLevel2Menu.c) |
| `d2_RunZunftMenu` | C source | RELOC | GOLDTL `0x005aadd0` | [`d2_RunZunftMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunZunftMenu.c) |
| `d2_RunZunftPreismanipMenu` | C source | RELOC | GOLDTL `0x005aaed0` | [`d2_RunZunftPreismanipMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunZunftPreismanipMenu.c) |

## Sub-machines

- [Einkauf (purchase) hotspot of foreign buildings](ui-d2-contact-einkauf-hotspot.md): Called every frame inside a building. In a building of another dynasty it labels the purchase counter, whichever of five counter objects the room has, and opens the transport panel when the player clicks it. In the player's own building it does nothing.
- [Fluch (curse) contact menu](ui-d2-curse-contact-dialog.md): Menu loop with a single contact that casts a curse on the selected character.
- [Fortune teller menu](ui-d2-fortune-teller-hud.md): Menu loop at the fortune teller with the single contact FLUCH_WIRKEN (cast a curse).
- [Gilde info room HUD](ui-d2-gilde-info-hud.md): Room HUD of the Diebesgilde (thieves guild) office with three hotspots: information, Meisterbrief (master craftsman certificate) and Personalbuch (staff book).
- [Guild level 2 action start](ui-d2-zunft-level2-start.md): Entry point of a Zunft (guild) action that needs a target building. amt_CanUpgradeBuildingTier2 decides whether the player may use it. If so the city map opens as a picker and the pick goes to d2_RunZunftLevel2Dialog.
- [Mouse cursor shape bank](ui-d2-cursor-shape-bank.md): The mouse cursor is drawn from a shape bank that is fetched once and then kept in d2_CursorShapeBank (GOLD: 0x6ed9cc). d2_InitOverlayState clears the pointer when the display is set up or the client shuts down; the next d2_DrawMouseCursor looks the bank up by name, keeps its data pointer and draws the cursor frame at the mouse position, shifted by one pixel and with another frame while the left button is held.
- [Tavern dice game display step](ui-d2-wirtshaus-dice-step.md): Shows one step of the dice game in the Wirtshaus (tavern) for a fixed time. The mode picks the text and how the dice are drawn: rolling animations that slow down for modes 1 and 2, a still result for modes 3 and 4. The fast flag skips the animation.
- [Theater interior HUD](ui-d2-theater-interior-hud.md): Frame loop of the theatre interior. The play hotspot needs UI flag 0x200, the card game hotspot is always registered.
- [Wirtshaus (tavern) contact menu](ui-d2-wirtshaus-contact-menu.md): Frame loop of the tavern guest view. Offers dice game, regulars table and dark corner, and has two debug hotkeys.
- [Wirtshaus (tavern) table menu](ui-d2-wirtshaus-table-menu.md): Frame loop of the owner view of the tavern. Before the loop it shows the language specific card table object. With UI flag 0x200 it offers transport, storage, master certificate and the card table.
- [Zigeuner (gypsy camp) interior HUD](ui-d2-zigeuner-interior-hud.md): Frame loop of the gypsy camp. Flag 0x200 registers ingredient search, transport, production, storage and begging; flag 0x400 registers staff book and master certificate. All clicks except the staff book are tested only while flag 0x200 is set.
- [Zigeuner contact menu](ui-d2-contact-menu.md): Menu loop that offers the Blutrache (blood feud) and Ehrerbietung (homage) contacts when mask 0x200 of d2_SelectedEntityUiFlags is set.
- [Zollamt (customs office) menu](ui-d2-zollamt-menu.md): Frame loop of the customs office. All hotspots and the click test need UI flag 0x200. The customs cash box hotspot exists only when the building has upgrade 0x147 or 0x148.
- [Zunft (guild) level 2 menu](ui-d2-zunft-level2-menu.md): Frame loop of the guild hall that offers contact_ZUNFTLEVEL2 only while amt_CanUpgradeBuildingTier2 accepts the local player.
- [Zunft (guild) menu](ui-d2-zunft-menu.md): Frame loop of the guild hall. The guild cash box is always offered. contact_ZUNFTLEVEL3 needs amt_CheckHighOfficeEligibility and a text id chosen once from the player byte +0x169.
- [Zunft (guild) price manipulation menu](ui-d2-zunft-preismanip-menu.md): Frame loop that offers contact_ZUNFTLEVEL1 while gm_CheckZunftPreismanipulation accepts the local player and opens the price manipulation dialog.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
