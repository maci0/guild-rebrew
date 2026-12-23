# Zollamt (customs office) menu

Generated from [`data/ui/ui-d2-zollamt-menu.json`](../../data/ui/ui-d2-zollamt-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Frame loop of the customs office. All hotspots and the click test need UI flag 0x200. The customs cash box hotspot exists only when the building has upgrade 0x147 or 0x148.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-zollamt-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 7 | 11 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Zollamt (customs office) menu](../../svg/ui/ui-d2-zollamt-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_ShowPersonalbuch" as s1
    state "In d2_ShowProductionSelection" as s2
    state "In d2_SelectPatrolTarget" as s3
    state "In d2_StartZollkasseTargetSelect" as s4
    state "In d2_OpenMeisterbriefDialog" as s5
    state "HUD loop ended" as s6
    [*] --> s0
    s0 --> s1: click-personal [(uiFlags & 0x200) != 0]
    s1 --> s0: returned
    s0 --> s2: click-a [(uiFlags & 0x200) != 0]
    s2 --> s0: returned
    s0 --> s3: click-b [(uiFlags & 0x200) != 0]
    s3 --> s0: returned
    s0 --> s4: click-kasse [(uiFlags & 0x200) != 0 && hasKasse]
    s4 --> s0: returned
    s0 --> s5: click-meister [(uiFlags & 0x200) != 0]
    s5 --> s0: returned
    s0 --> s6: exit
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_ShowPersonalbuch |  | normal | The player is inside the screen opened by d2_ShowPersonalbuch. The room HUD is suspended until that screen ends. |  |
| In d2_ShowProductionSelection |  | normal | The player is inside the screen opened by d2_ShowProductionSelection. The room HUD is suspended until that screen ends. |  |
| In d2_SelectPatrolTarget |  | normal | The player is inside the screen opened by d2_SelectPatrolTarget. The room HUD is suspended until that screen ends. |  |
| In d2_StartZollkasseTargetSelect |  | normal | The player is inside the screen opened by d2_StartZollkasseTargetSelect. The room HUD is suspended until that screen ends. |  |
| In d2_OpenMeisterbriefDialog |  | normal | The player is inside the screen opened by d2_OpenMeisterbriefDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-personal | `(uiFlags & 0x200) != 0` | In d2_ShowPersonalbuch | The player clicked staff book (string 0x6aa34c) while it is offered, so the game opens d2_ShowPersonalbuch on top of the room view. | `opened = 1` | `d2_ShowPersonalbuch` | `d2_RunZollamtMenu.c:48` |
| 1 | In d2_ShowPersonalbuch | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZollamtMenu.c:48` |
| 2 | Frame loop: hotspots registered | click-a | `(uiFlags & 0x200) != 0` | In d2_ShowProductionSelection | The player clicked hotspot at string 0x6ab3a0 while it is offered, so the game opens d2_ShowProductionSelection on top of the room view. | `opened = 2` | `d2_ShowProductionSelection` | `d2_RunZollamtMenu.c:51` |
| 3 | In d2_ShowProductionSelection | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZollamtMenu.c:51` |
| 4 | Frame loop: hotspots registered | click-b | `(uiFlags & 0x200) != 0` | In d2_SelectPatrolTarget | The player clicked hotspot at string 0x6ab394 while it is offered, so the game opens d2_SelectPatrolTarget on top of the room view. | `opened = 3` | `d2_SelectPatrolTarget` | `d2_RunZollamtMenu.c:54` |
| 5 | In d2_SelectPatrolTarget | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZollamtMenu.c:54` |
| 6 | Frame loop: hotspots registered | click-kasse | `(uiFlags & 0x200) != 0 && hasKasse` | In d2_StartZollkasseTargetSelect | The player clicked Zollkasse (customs cash box) while it is offered, so the game opens d2_StartZollkasseTargetSelect on top of the room view. | `opened = 4` | `d2_StartZollkasseTargetSelect` | `d2_RunZollamtMenu.c:57` |
| 7 | In d2_StartZollkasseTargetSelect | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZollamtMenu.c:57` |
| 8 | Frame loop: hotspots registered | click-meister | `(uiFlags & 0x200) != 0` | In d2_OpenMeisterbriefDialog | The player clicked master certificate (string 0x6a9924) while it is offered, so the game opens d2_OpenMeisterbriefDialog on top of the room view. | `opened = 5` | `d2_OpenMeisterbriefDialog` | `d2_RunZollamtMenu.c:60` |
| 9 | In d2_OpenMeisterbriefDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZollamtMenu.c:60` |
| 10 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunZollamtMenu.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-personal` | Click staff book (string 0x6aa34c) | The player clicks the room object or contact point staff book (string 0x6aa34c). |
| `click-a` | Click hotspot at string 0x6ab3a0 | The player clicks the room object or contact point hotspot at string 0x6ab3a0. |
| `click-b` | Click hotspot at string 0x6ab394 | The player clicks the room object or contact point hotspot at string 0x6ab394. |
| `click-kasse` | Click Zollkasse (customs cash box) | The player clicks the room object or contact point Zollkasse (customs cash box). |
| `click-meister` | Click master certificate (string 0x6a9924) | The player clicks the room object or contact point master certificate (string 0x6a9924). |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Mask 0x200 gates both the registration of all hotspots and the click test; mask 0x400 is not read here. |
| `hasKasse` | input | bool | 0 |  | gm_QueryEntities(building, 2, 6, 0, 0x147) or (..., 0x148) is nonzero. The two upgrades register different hotspot strings (0x6ab384, 0x6ab368). |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunZollamtMenu` | C source | RELOC | GOLDTL `0x005afd20` | [`d2_RunZollamtMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunZollamtMenu.c) |

## Notes

- Hotspot names are referenced through externs s_6ab3a0, s_6ab394, s_6aa34c, s_6a9924, s_6ab384 and s_6ab368; the labels here come from the text ids and handlers, not from the strings.
