# Raeuber interior HUD loop

Generated from [`data/ui/ui-d2-raeuber-interior-hud.json`](../../data/ui/ui-d2-raeuber-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu inside a Raeuber (robber) building. Each frame it registers the status texts allowed by d2_SelectedEntityUiFlags bits 0x200 and 0x400, updates the interior state and routes a click to one of ten actions. It ends when main_RunFrameLoop returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-raeuber-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Raeuber interior HUD loop](../../svg/ui/ui-d2-raeuber-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "HUD loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-lager [ui_flag_400]
    s1 --> s1: click-gelage [ui_flag_400]
    s1 --> s1: click-transport [ui_flag_400]
    s1 --> s1: click-ausruesten [ui_flag_200]
    s1 --> s1: click-zielscheibe [ui_flag_200 && has_zielscheibe]
    s1 --> s1: click-strohpuppe [ui_flag_200 && has_strohpuppe]
    s1 --> s1: click-regeneration [ui_flag_200]
    s1 --> s1: click-auf-lauer [ui_flag_200]
    s1 --> s1: click-angriff [ui_flag_200]
    s1 --> s1: click-schutzgeld [ui_flag_200]
    s1 --> s1: click-ausspionieren [ui_flag_200]
    s1 --> s1: click-raubueberfall [ui_flag_200]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| HUD loop |  | normal | The room is on screen. The player can click its objects and contact points, each of which opens its own dialog. Frame mask 0x67fff. d3_UpdateBuildingInteriorState runs every frame before the click test. |  |
| Closed |  | final | The screen is gone and control returns to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | HUD loop | The player enters the inside of a Raeuber (robber) building and the clickable room objects become active. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunRaeuberInteriorHud.c:65` |
| 1 | HUD loop | click-lager | `ui_flag_400` | HUD loop | Opens the storage options of this building so goods can be moved in and out. | `opened = 1` | `d2_ShowLagerOptions` | `d2_RunRaeuberInteriorHud.c:91` |
| 2 | HUD loop | click-gelage | `ui_flag_400` | HUD loop | Opens the feast dialog, where the gang is treated to a drinking bout. | `opened = 2` | `d2_RunGelageDialog` | `d2_RunRaeuberInteriorHud.c:94` |
| 3 | HUD loop | click-transport | `ui_flag_400` | HUD loop | Opens the transport panel to load a cart of this building. | `opened = 3` | `d2_OpenTransportPanel` | `d2_RunRaeuberInteriorHud.c:97` |
| 4 | HUD loop | click-ausruesten | `ui_flag_200` | HUD loop | Opens the equipment dialog to arm the robbers. | `opened = 4` | `d2_RunEquipmentDialog` | `d2_RunRaeuberInteriorHud.c:100` |
| 5 | HUD loop | click-zielscheibe | `ui_flag_200 && has_zielscheibe` | HUD loop | Opens the worker training dialog. The archery target is one of three ways into it. | `opened = 5` | `d2_RunWorkerTrainingDialog` | `d2_RunRaeuberInteriorHud.c:103` |
| 6 | HUD loop | click-strohpuppe | `ui_flag_200 && has_strohpuppe` | HUD loop | Opens the worker training dialog. The straw dummy is one of three ways into it. | `opened = 5` | `d2_RunWorkerTrainingDialog` | `d2_RunRaeuberInteriorHud.c:103` |
| 7 | HUD loop | click-regeneration | `ui_flag_200` | HUD loop | Opens the worker training dialog. Why the rest spot shares this dialog with the two training objects is not clear from this file. | `opened = 5` | `d2_RunWorkerTrainingDialog` | `d2_RunRaeuberInteriorHud.c:103` |
| 8 | HUD loop | click-auf-lauer | `ui_flag_200` | HUD loop | Opens the Ueberfall (ambush) dialog to post robbers on a road. | `opened = 6` | `d2_OpenUeberfallDialog` | `d2_RunRaeuberInteriorHud.c:106` |
| 9 | HUD loop | click-angriff | `ui_flag_200` | HUD loop | Starts choosing a victim for an attack. The handler behind contact_ANGRIFF is named d2_SelectPickpocketTarget in the source. | `opened = 7` | `d2_SelectPickpocketTarget` | `d2_RunRaeuberInteriorHud.c:109` |
| 10 | HUD loop | click-schutzgeld | `ui_flag_200` | HUD loop | Starts choosing the building whose owner is to pay protection money. | `opened = 8` | `d2_SelectSchutzgeldTarget` | `d2_RunRaeuberInteriorHud.c:112` |
| 11 | HUD loop | click-ausspionieren | `ui_flag_200` | HUD loop | Starts choosing the building to spy on. The handler behind contact_GEBAEUDE_AUSSPIONIEREN is named d2_SelectBriberyTarget in the source. | `opened = 9` | `d2_SelectBriberyTarget` | `d2_RunRaeuberInteriorHud.c:115` |
| 12 | HUD loop | click-raubueberfall | `ui_flag_200` | HUD loop | Starts choosing the target of a Raubzug (raid). | `opened = 10` | `d2_StartRaubzugTargetSelect` | `d2_RunRaeuberInteriorHud.c:118` |
| 13 | HUD loop | loop-end |  | Closed | The player leaves the robber building. Nothing needs to be cleaned up. |  |  | `d2_RunRaeuberInteriorHud.c:121` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRaeuberInteriorHud(e) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `click-lager` | Click contact_LAGER | The player clicks the storage (Lager) spot of the room. |
| `click-gelage` | Click contact_GELAGE | The player clicks the Gelage (feast) spot. |
| `click-transport` | Click TRANSPORT | The player clicks the transport spot. |
| `click-ausruesten` | Click contact_AUSRUESTEN | The player clicks the equip (Ausruesten) spot. |
| `click-zielscheibe` | Click ob_ZIELSCHEIBE | The player clicks the archery target (Zielscheibe), which only exists when the room has one. |
| `click-strohpuppe` | Click ob_STROHPUPPE | The player clicks the straw dummy (Strohpuppe), which only exists when the room has one. |
| `click-regeneration` | Click contact_REGENERATION | The player clicks the Regeneration (rest) spot. |
| `click-auf-lauer` | Click contact_AUF_LAUER_LEGEN | The player clicks Auf Lauer legen (lie in ambush). |
| `click-angriff` | Click contact_ANGRIFF | The player clicks Angriff (attack). |
| `click-schutzgeld` | Click contact_SCHUTZGELD_ERPRESSEN | The player clicks Schutzgeld erpressen (extort protection money). |
| `click-ausspionieren` | Click contact_GEBAEUDE_AUSSPIONIEREN | The player clicks Gebaeude ausspionieren (spy on a building). |
| `click-raubueberfall` | Click contact_RAUBUEBERFALL | The player clicks Raubueberfall (robbery raid). |
| `loop-end` | main_RunFrameLoop returns 0 | The player leaves the room or the game closes the screen, so the frame loop ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. Enables the nine robber action entries. |
| `ui_flag_400` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x400. Enables contact_LAGER, contact_GELAGE and TRANSPORT. |
| `has_strohpuppe` | input | bool | 1 |  | gm_QueryEntities(e+0x5d, 2, 6, 0, 0x35) is nonzero, so ob_STROHPUPPE is registered. |
| `has_zielscheibe` | input | bool | 1 |  | gm_QueryEntities(e+0x5d, 2, 6, 0, 0x34) is nonzero, so ob_ZIELSCHEIBE is registered. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowLagerOptions, 2 = d2_RunGelageDialog, 3 = d2_OpenTransportPanel, 4 = d2_RunEquipmentDialog, 5 = d2_RunWorkerTrainingDialog, 6 = d2_OpenUeberfallDialog, 7 = d2_SelectPickpocketTarget, 8 = d2_SelectSchutzgeldTarget, 9 = d2_SelectBriberyTarget, 10 = d2_StartRaubzugTargetSelect | Last action started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRaeuberInteriorHud` | C source | RELOC | GOLDTL `0x0059de00` | [`d2_RunRaeuberInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunRaeuberInteriorHud.c) |

## Notes

- Status text names were read from the GOLDTL string pushes at 0x0059de6a to 0x0059df9d. The C file refers to them by address only.
- Handles are kept across frames, so a handle registered in an earlier frame can still match after its flag bit clears. The guards model the currently registered case.
- The click chain is an else-if chain in the order lager, gelage, transport, ausruesten, training, auf lauer, angriff, schutzgeld, ausspionieren, raubueberfall.
