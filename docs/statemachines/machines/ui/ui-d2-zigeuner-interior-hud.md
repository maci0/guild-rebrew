# Zigeuner (gypsy camp) interior HUD

Generated from [`data/ui/ui-d2-zigeuner-interior-hud.json`](../../data/ui/ui-d2-zigeuner-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Frame loop of the gypsy camp. Flag 0x200 registers ingredient search, transport, production, storage and begging; flag 0x400 registers staff book and master certificate. All clicks except the staff book are tested only while flag 0x200 is set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-zigeuner-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 15 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Zigeuner (gypsy camp) interior HUD](../../svg/ui/ui-d2-zigeuner-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_RunRohstoffsuchenDialog" as s1
    state "In d2_OpenTransportPanel" as s2
    state "In d2_RunProduktionDialog" as s3
    state "In d2_ShowLagerOptions" as s4
    state "In d2_OpenMeisterbriefDialog" as s5
    state "In d2_OpenBlutracheDialog" as s6
    state "In d2_ShowPersonalbuch" as s7
    state "HUD loop ended" as s8
    [*] --> s0
    s0 --> s1: click-zutaten [(uiFlags & 0x200) != 0]
    s1 --> s0: returned
    s0 --> s2: click-transport [(uiFlags & 0x200) != 0]
    s2 --> s0: returned
    s0 --> s3: click-prod [(uiFlags & 0x200) != 0]
    s3 --> s0: returned
    s0 --> s4: click-lager [(uiFlags & 0x200) != 0]
    s4 --> s0: returned
    s0 --> s5: click-meister [(uiFlags & 0x200) != 0 && (uiFlags & 0x400) != 0]
    s5 --> s0: returned
    s0 --> s6: click-betteln [(uiFlags & 0x200) != 0]
    s6 --> s0: returned
    s0 --> s7: click-personal [(uiFlags & 0x400) != 0]
    s7 --> s0: returned
    s0 --> s8: exit
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_RunRohstoffsuchenDialog |  | normal | The player is inside the screen opened by d2_RunRohstoffsuchenDialog. The room HUD is suspended until that screen ends. |  |
| In d2_OpenTransportPanel |  | normal | The player is inside the screen opened by d2_OpenTransportPanel. The room HUD is suspended until that screen ends. |  |
| In d2_RunProduktionDialog |  | normal | The player is inside the screen opened by d2_RunProduktionDialog. The room HUD is suspended until that screen ends. |  |
| In d2_ShowLagerOptions |  | normal | The player is inside the screen opened by d2_ShowLagerOptions. The room HUD is suspended until that screen ends. |  |
| In d2_OpenMeisterbriefDialog |  | normal | The player is inside the screen opened by d2_OpenMeisterbriefDialog. The room HUD is suspended until that screen ends. |  |
| In d2_OpenBlutracheDialog |  | normal | The player is inside the screen opened by d2_OpenBlutracheDialog. The room HUD is suspended until that screen ends. |  |
| In d2_ShowPersonalbuch |  | normal | The player is inside the screen opened by d2_ShowPersonalbuch. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-zutaten | `(uiFlags & 0x200) != 0` | In d2_RunRohstoffsuchenDialog | The player clicked contact_ZUTATEN_SUCHEN_ZIGEUNER (search ingredients) while it is offered, so the game opens d2_RunRohstoffsuchenDialog on top of the room view. | `opened = 1` | `d2_RunRohstoffsuchenDialog` | `d2_RunZigeunerInteriorHud.c:58` |
| 1 | In d2_RunRohstoffsuchenDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZigeunerInteriorHud.c:58` |
| 2 | Frame loop: hotspots registered | click-transport | `(uiFlags & 0x200) != 0` | In d2_OpenTransportPanel | The player clicked contact_TRANSPORT while it is offered, so the game opens d2_OpenTransportPanel on top of the room view. | `opened = 2` | `d2_OpenTransportPanel` | `d2_RunZigeunerInteriorHud.c:61` |
| 3 | In d2_OpenTransportPanel | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZigeunerInteriorHud.c:61` |
| 4 | Frame loop: hotspots registered | click-prod | `(uiFlags & 0x200) != 0` | In d2_RunProduktionDialog | The player clicked contact_PRODUKTION_ZIGEUNER while it is offered, so the game opens d2_RunProduktionDialog on top of the room view. | `opened = 3` | `d2_RunProduktionDialog` | `d2_RunZigeunerInteriorHud.c:64` |
| 5 | In d2_RunProduktionDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZigeunerInteriorHud.c:64` |
| 6 | Frame loop: hotspots registered | click-lager | `(uiFlags & 0x200) != 0` | In d2_ShowLagerOptions | The player clicked contact_LAGER (storage) while it is offered, so the game opens d2_ShowLagerOptions on top of the room view. | `opened = 4` | `d2_ShowLagerOptions` | `d2_RunZigeunerInteriorHud.c:67` |
| 7 | In d2_ShowLagerOptions | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZigeunerInteriorHud.c:67` |
| 8 | Frame loop: hotspots registered | click-meister | `(uiFlags & 0x200) != 0 && (uiFlags & 0x400) != 0` | In d2_OpenMeisterbriefDialog | The player clicked contact_MEISTERBRIEF (master certificate) while it is offered, so the game opens d2_OpenMeisterbriefDialog on top of the room view. | `opened = 5` | `d2_OpenMeisterbriefDialog` | `d2_RunZigeunerInteriorHud.c:70` |
| 9 | In d2_OpenMeisterbriefDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZigeunerInteriorHud.c:70` |
| 10 | Frame loop: hotspots registered | click-betteln | `(uiFlags & 0x200) != 0` | In d2_OpenBlutracheDialog | The player clicked contact_BETTELN (begging) while it is offered, so the game opens d2_OpenBlutracheDialog on top of the room view. | `opened = 6` | `d2_OpenBlutracheDialog` | `d2_RunZigeunerInteriorHud.c:73` |
| 11 | In d2_OpenBlutracheDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZigeunerInteriorHud.c:73` |
| 12 | Frame loop: hotspots registered | click-personal | `(uiFlags & 0x400) != 0` | In d2_ShowPersonalbuch | The player clicked contact_PERSONALBUCH (staff book) while it is offered, so the game opens d2_ShowPersonalbuch on top of the room view. | `opened = 7` | `d2_ShowPersonalbuch` | `d2_RunZigeunerInteriorHud.c:77` |
| 13 | In d2_ShowPersonalbuch | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZigeunerInteriorHud.c:77` |
| 14 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunZigeunerInteriorHud.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-zutaten` | Click contact_ZUTATEN_SUCHEN_ZIGEUNER (search ingredients) | The player clicks the room object or contact point contact_ZUTATEN_SUCHEN_ZIGEUNER (search ingredients). |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object or contact point contact_TRANSPORT. |
| `click-prod` | Click contact_PRODUKTION_ZIGEUNER | The player clicks the room object or contact point contact_PRODUKTION_ZIGEUNER. |
| `click-lager` | Click contact_LAGER (storage) | The player clicks the room object or contact point contact_LAGER (storage). |
| `click-meister` | Click contact_MEISTERBRIEF (master certificate) | The player clicks the room object or contact point contact_MEISTERBRIEF (master certificate). |
| `click-betteln` | Click contact_BETTELN (begging) | The player clicks the room object or contact point contact_BETTELN (begging). |
| `click-personal` | Click contact_PERSONALBUCH (staff book) | The player clicks the room object or contact point contact_PERSONALBUCH (staff book). |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Bit 0x200 and bit 0x400 gate which contact hotspots are registered each frame. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunZigeunerInteriorHud` | C source | RELOC | GOLDTL `0x005e69f0` | [`d2_RunZigeunerInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunZigeunerInteriorHud.c) |

## Notes

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- d3_UpdateBuildingInteriorState runs at the end of every frame.
- The storage dialog is called with entity id 0 here.
