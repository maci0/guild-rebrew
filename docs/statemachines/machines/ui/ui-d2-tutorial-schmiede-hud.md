# Tutorial Schmiede (smithy) HUD

Generated from [`data/ui/ui-d2-tutorial-schmiede-hud.json`](../../data/ui/ui-d2-tutorial-schmiede-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Frame loop of the smithy used by the tutorial. Every hotspot is registered only when d2_IsTutorialActionAllowed returns 1 for its mask bit; otherwise its handle is reset to 0 in that frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-schmiede-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 7 | 11 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Tutorial Schmiede (smithy) HUD](../../svg/ui/ui-d2-tutorial-schmiede-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_ShowLagerOptions" as s1
    state "In d2_RunProduktionDialog" as s2
    state "In d2_OpenTransportPanel" as s3
    state "In d2_ShowPersonalbuch" as s4
    state "In d2_OpenMeisterbriefDialog" as s5
    state "HUD loop ended" as s6
    [*] --> s0
    s0 --> s1: click-lager [(uiFlags & 0x400) != 0 && (allowed & 0x10) != 0]
    s1 --> s0: returned
    s0 --> s2: click-prod [(uiFlags & 0x200) != 0 && (allowed & 0x20) != 0]
    s2 --> s0: returned
    s0 --> s3: click-transport [(uiFlags & 0x400) != 0 && (allowed & 0x100) != 0]
    s3 --> s0: returned
    s0 --> s4: click-personal [(uiFlags & 0x400) != 0 && (allowed & 0x40) != 0]
    s4 --> s0: returned
    s0 --> s5: click-meister [(uiFlags & 0x200) != 0 && (allowed & 0x80) != 0]
    s5 --> s0: returned
    s0 --> s6: exit
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_ShowLagerOptions |  | normal | The player is inside the screen opened by d2_ShowLagerOptions. The room HUD is suspended until that screen ends. |  |
| In d2_RunProduktionDialog |  | normal | The player is inside the screen opened by d2_RunProduktionDialog. The room HUD is suspended until that screen ends. |  |
| In d2_OpenTransportPanel |  | normal | The player is inside the screen opened by d2_OpenTransportPanel. The room HUD is suspended until that screen ends. |  |
| In d2_ShowPersonalbuch |  | normal | The player is inside the screen opened by d2_ShowPersonalbuch. The room HUD is suspended until that screen ends. |  |
| In d2_OpenMeisterbriefDialog |  | normal | The player is inside the screen opened by d2_OpenMeisterbriefDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-lager | `(uiFlags & 0x400) != 0 && (allowed & 0x10) != 0` | In d2_ShowLagerOptions | The player clicked contact_LAGER (storage) while it is offered, so the game opens d2_ShowLagerOptions on top of the room view. | `opened = 1` | `d2_IsTutorialActionAllowed` `RegisterStatusText` `d2_ShowLagerOptions` | `d2_RunTutorialSchmiedeHud.c:72` |
| 1 | In d2_ShowLagerOptions | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunTutorialSchmiedeHud.c:72` |
| 2 | Frame loop: hotspots registered | click-prod | `(uiFlags & 0x200) != 0 && (allowed & 0x20) != 0` | In d2_RunProduktionDialog | The player clicked contact_PRODUKTION_SCHMIEDEN while it is offered, so the game opens d2_RunProduktionDialog on top of the room view. | `opened = 2` | `d2_IsTutorialActionAllowed` `RegisterStatusText` `d2_RunProduktionDialog` | `d2_RunTutorialSchmiedeHud.c:75` |
| 3 | In d2_RunProduktionDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunTutorialSchmiedeHud.c:75` |
| 4 | Frame loop: hotspots registered | click-transport | `(uiFlags & 0x400) != 0 && (allowed & 0x100) != 0` | In d2_OpenTransportPanel | The player clicked contact_TRANSPORT while it is offered, so the game opens d2_OpenTransportPanel on top of the room view. | `opened = 3` | `d2_IsTutorialActionAllowed` `RegisterStatusText` `d2_OpenTransportPanel` | `d2_RunTutorialSchmiedeHud.c:78` |
| 5 | In d2_OpenTransportPanel | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunTutorialSchmiedeHud.c:78` |
| 6 | Frame loop: hotspots registered | click-personal | `(uiFlags & 0x400) != 0 && (allowed & 0x40) != 0` | In d2_ShowPersonalbuch | The player clicked ob_PERSONALBUCH (staff book) while it is offered, so the game opens d2_ShowPersonalbuch on top of the room view. | `opened = 4` | `d2_IsTutorialActionAllowed` `RegisterStatusText` `d2_ShowPersonalbuch` | `d2_RunTutorialSchmiedeHud.c:81` |
| 7 | In d2_ShowPersonalbuch | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunTutorialSchmiedeHud.c:81` |
| 8 | Frame loop: hotspots registered | click-meister | `(uiFlags & 0x200) != 0 && (allowed & 0x80) != 0` | In d2_OpenMeisterbriefDialog | The player clicked ob_MEISTERBRIEF (master certificate) while it is offered, so the game opens d2_OpenMeisterbriefDialog on top of the room view. | `opened = 5` | `d2_IsTutorialActionAllowed` `RegisterStatusText` `d2_OpenMeisterbriefDialog` | `d2_RunTutorialSchmiedeHud.c:84` |
| 9 | In d2_OpenMeisterbriefDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunTutorialSchmiedeHud.c:84` |
| 10 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunTutorialSchmiedeHud.c:35` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-lager` | Click contact_LAGER (storage) | The player clicks the room object or contact point contact_LAGER (storage). |
| `click-prod` | Click contact_PRODUKTION_SCHMIEDEN | The player clicks the room object or contact point contact_PRODUKTION_SCHMIEDEN. |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object or contact point contact_TRANSPORT. |
| `click-personal` | Click ob_PERSONALBUCH (staff book) | The player clicks the room object or contact point ob_PERSONALBUCH (staff book). |
| `click-meister` | Click ob_MEISTERBRIEF (master certificate) | The player clicks the room object or contact point ob_MEISTERBRIEF (master certificate). |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Mask 0x200 gates the production and master certificate hotspots, mask 0x400 the storage, transport and staff book hotspots, each frame. |
| `allowed` | input | int | 496 |  | Set of tutorial action bits for which d2_IsTutorialActionAllowed returns 1: 0x10 storage, 0x20 production, 0x40 staff book, 0x80 master certificate, 0x100 transport. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTutorialSchmiedeHud` | C source | RELOC | GOLDTL `0x0059e430` | [`d2_RunTutorialSchmiedeHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunTutorialSchmiedeHud.c) |

## Notes

- d2_ClearStatusTextSlots runs again after the loop ends (line 88).
- d2_OpenContactEinkaufPanel(e) runs at the end of every frame.
