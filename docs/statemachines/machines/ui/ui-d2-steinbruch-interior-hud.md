# Steinbruch (quarry) interior HUD

Generated from [`data/ui/ui-d2-steinbruch-interior-hud.json`](../../data/ui/ui-d2-steinbruch-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Frame loop of the quarry and mine interior. Registers contact hotspots while UI flag 0x200 is set and routes a click on one of them to the matching dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-steinbruch-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 15 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Steinbruch (quarry) interior HUD](../../svg/ui/ui-d2-steinbruch-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_ShowLagerOptions" as s1
    state "In d2_RunGelageDialog" as s2
    state "In d2_RunProductionTradeDialog" as s3
    state "In d2_ShowProductionDialog" as s4
    state "In d2_OpenTransportPanel" as s5
    state "In d2_RunMetalProduktionDialog" as s6
    state "In d2_RunWorkerTrainingDialog" as s7
    state "HUD loop ended" as s8
    [*] --> s0
    s0 --> s1: click-lager [(uiFlags & 0x200) != 0]
    s1 --> s0: returned
    s0 --> s2: click-gelage [(uiFlags & 0x200) != 0]
    s2 --> s0: returned
    s0 --> s3: click-abbau [(uiFlags & 0x200) != 0]
    s3 --> s0: returned
    s0 --> s4: click-suchen [(uiFlags & 0x200) != 0]
    s4 --> s0: returned
    s0 --> s5: click-transport [(uiFlags & 0x200) != 0]
    s5 --> s0: returned
    s0 --> s6: click-prod [(uiFlags & 0x200) != 0]
    s6 --> s0: returned
    s0 --> s7: click-training [(uiFlags & 0x200) != 0 && (hasZielscheibe || ha…]
    s7 --> s0: returned
    s0 --> s8: exit
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_ShowLagerOptions |  | normal | The player is inside the screen opened by d2_ShowLagerOptions. The room HUD is suspended until that screen ends. |  |
| In d2_RunGelageDialog |  | normal | The player is inside the screen opened by d2_RunGelageDialog. The room HUD is suspended until that screen ends. |  |
| In d2_RunProductionTradeDialog |  | normal | The player is inside the screen opened by d2_RunProductionTradeDialog. The room HUD is suspended until that screen ends. |  |
| In d2_ShowProductionDialog |  | normal | The player is inside the screen opened by d2_ShowProductionDialog. The room HUD is suspended until that screen ends. |  |
| In d2_OpenTransportPanel |  | normal | The player is inside the screen opened by d2_OpenTransportPanel. The room HUD is suspended until that screen ends. |  |
| In d2_RunMetalProduktionDialog |  | normal | The player is inside the screen opened by d2_RunMetalProduktionDialog. The room HUD is suspended until that screen ends. |  |
| In d2_RunWorkerTrainingDialog |  | normal | The player is inside the screen opened by d2_RunWorkerTrainingDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-lager | `(uiFlags & 0x200) != 0` | In d2_ShowLagerOptions | The player clicked contact_LAGER (storage) while it is offered, so the game opens d2_ShowLagerOptions on top of the room view. | `opened = 1` | `RegisterStatusText` `d3_UpdateBuildingInteriorState` `d2_ShowLagerOptions` | `d2_RunSteinbruchInteriorHud.c:64` |
| 1 | In d2_ShowLagerOptions | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunSteinbruchInteriorHud.c:64` |
| 2 | Frame loop: hotspots registered | click-gelage | `(uiFlags & 0x200) != 0` | In d2_RunGelageDialog | The player clicked contact_GELAGE (feast) while it is offered, so the game opens d2_RunGelageDialog on top of the room view. | `opened = 2` | `RegisterStatusText` `d3_UpdateBuildingInteriorState` `d2_RunGelageDialog` | `d2_RunSteinbruchInteriorHud.c:67` |
| 3 | In d2_RunGelageDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunSteinbruchInteriorHud.c:67` |
| 4 | Frame loop: hotspots registered | click-abbau | `(uiFlags & 0x200) != 0` | In d2_RunProductionTradeDialog | The player clicked contact_ABBAU (mining) while it is offered, so the game opens d2_RunProductionTradeDialog on top of the room view. | `opened = 3` | `RegisterStatusText` `d3_UpdateBuildingInteriorState` `d2_RunProductionTradeDialog` | `d2_RunSteinbruchInteriorHud.c:70` |
| 5 | In d2_RunProductionTradeDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunSteinbruchInteriorHud.c:70` |
| 6 | Frame loop: hotspots registered | click-suchen | `(uiFlags & 0x200) != 0` | In d2_ShowProductionDialog | The player clicked contact_SUCHEN_STEIN (search stone) while it is offered, so the game opens d2_ShowProductionDialog on top of the room view. | `opened = 4` | `RegisterStatusText` `d3_UpdateBuildingInteriorState` `d2_ShowProductionDialog` | `d2_RunSteinbruchInteriorHud.c:73` |
| 7 | In d2_ShowProductionDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunSteinbruchInteriorHud.c:73` |
| 8 | Frame loop: hotspots registered | click-transport | `(uiFlags & 0x200) != 0` | In d2_OpenTransportPanel | The player clicked contact_TRANSPORT while it is offered, so the game opens d2_OpenTransportPanel on top of the room view. | `opened = 5` | `RegisterStatusText` `d3_UpdateBuildingInteriorState` `d2_OpenTransportPanel` | `d2_RunSteinbruchInteriorHud.c:76` |
| 9 | In d2_OpenTransportPanel | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunSteinbruchInteriorHud.c:76` |
| 10 | Frame loop: hotspots registered | click-prod | `(uiFlags & 0x200) != 0` | In d2_RunMetalProduktionDialog | The player clicked contact_PRODUKTION while it is offered, so the game opens d2_RunMetalProduktionDialog on top of the room view. | `opened = 6` | `RegisterStatusText` `d3_UpdateBuildingInteriorState` `d2_RunMetalProduktionDialog` | `d2_RunSteinbruchInteriorHud.c:79` |
| 11 | In d2_RunMetalProduktionDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunSteinbruchInteriorHud.c:79` |
| 12 | Frame loop: hotspots registered | click-training | `(uiFlags & 0x200) != 0 && (hasZielscheibe \|\| hasStrohpuppe)` | In d2_RunWorkerTrainingDialog | The player clicked ob_ZIELSCHEIBE or ob_STROHPUPPE (target or straw dummy) while it is offered, so the game opens d2_RunWorkerTrainingDialog on top of the room view. | `opened = 7` | `gm_QueryEntities` `RegisterStatusText` `d3_UpdateBuildingInteriorState` `d2_RunWorkerTrainingDialog` | `d2_RunSteinbruchInteriorHud.c:82` |
| 13 | In d2_RunWorkerTrainingDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunSteinbruchInteriorHud.c:82` |
| 14 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunSteinbruchInteriorHud.c:46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-lager` | Click contact_LAGER (storage) | The player clicks the room object or contact point contact_LAGER (storage). |
| `click-gelage` | Click contact_GELAGE (feast) | The player clicks the room object or contact point contact_GELAGE (feast). |
| `click-abbau` | Click contact_ABBAU (mining) | The player clicks the room object or contact point contact_ABBAU (mining). |
| `click-suchen` | Click contact_SUCHEN_STEIN (search stone) | The player clicks the room object or contact point contact_SUCHEN_STEIN (search stone). |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object or contact point contact_TRANSPORT. |
| `click-prod` | Click contact_PRODUKTION | The player clicks the room object or contact point contact_PRODUKTION. |
| `click-training` | Click ob_ZIELSCHEIBE or ob_STROHPUPPE (target or straw dummy) | The player clicks the room object or contact point ob_ZIELSCHEIBE or ob_STROHPUPPE (target or straw dummy). The hotspots exist only when gm_QueryEntities finds upgrade 0x34 (target) or 0x35 (straw dummy) in the building. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Only mask 0x200 is tested: while it is set every contact hotspot is registered each frame. |
| `hasZielscheibe` | input | bool | 0 |  | gm_QueryEntities(building, 2, 6, 0, 0x34) != 0. |
| `hasStrohpuppe` | input | bool | 0 |  | gm_QueryEntities(building, 2, 6, 0, 0x35) != 0. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSteinbruchInteriorHud` | C source | RELOC | GOLDTL `0x0059cb40` | [`d2_RunSteinbruchInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunSteinbruchInteriorHud.c) |

## Notes

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- d3_UpdateBuildingInteriorState runs every frame before the click test.
