# Workshop book HUD

Generated from [`data/ui/ui-d2-workshop-book-hud.json`](../../data/ui/ui-d2-workshop-book-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Frame loop that offers only the master certificate and the staff book, both registered every frame without a flag test.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-workshop-book-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 5 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Workshop book HUD](../../svg/ui/ui-d2-workshop-book-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_OpenMeisterbriefDialog" as s1
    state "In d2_ShowPersonalbuch" as s2
    state "HUD loop ended" as s3
    [*] --> s0
    s0 --> s1: click-meister
    s1 --> s0: returned
    s0 --> s2: click-personal
    s2 --> s0: returned
    s0 --> s3: exit
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_OpenMeisterbriefDialog |  | normal | The player is inside the screen opened by d2_OpenMeisterbriefDialog. The room HUD is suspended until that screen ends. |  |
| In d2_ShowPersonalbuch |  | normal | The player is inside the screen opened by d2_ShowPersonalbuch. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-meister |  | In d2_OpenMeisterbriefDialog | The player clicked ob_MEISTERBRIEF (master certificate) while it is offered, so the game opens d2_OpenMeisterbriefDialog on top of the room view. | `opened = 1` | `d2_OpenMeisterbriefDialog` | `d2_RunWorkshopBookHud.c:24` |
| 1 | In d2_OpenMeisterbriefDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWorkshopBookHud.c:24` |
| 2 | Frame loop: hotspots registered | click-personal |  | In d2_ShowPersonalbuch | The player clicked ob_PERSONALBUCH (staff book) while it is offered, so the game opens d2_ShowPersonalbuch on top of the room view. | `opened = 2` | `d2_ShowPersonalbuch` | `d2_RunWorkshopBookHud.c:27` |
| 3 | In d2_ShowPersonalbuch | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWorkshopBookHud.c:27` |
| 4 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunWorkshopBookHud.c:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-meister` | Click ob_MEISTERBRIEF (master certificate) | The player clicks the room object or contact point ob_MEISTERBRIEF (master certificate). |
| `click-personal` | Click ob_PERSONALBUCH (staff book) | The player clicks the room object or contact point ob_PERSONALBUCH (staff book). |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWorkshopBookHud` | C source | RELOC | GOLDTL `0x0059b0b0` | [`d2_RunWorkshopBookHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunWorkshopBookHud.c) |
