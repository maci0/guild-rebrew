# Weinschrank (wine cabinet) menu

Generated from [`data/ui/ui-d2-weinschrank-menu.json`](../../data/ui/ui-d2-weinschrank-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Residence rooms](map-ui-residence.md)

Frame loop that registers the contact_WEINSCHRANK hotspot every frame and opens the wine cellar dialog when it is clicked.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-weinschrank-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Weinschrank (wine cabinet) menu](../../svg/ui/ui-d2-weinschrank-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_RunWeinkellerDialog" as s1
    state "HUD loop ended" as s2
    [*] --> s0
    s0 --> s1: click-schrank
    s1 --> s0: returned
    s0 --> s2: exit
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_RunWeinkellerDialog |  | normal | The player is inside the screen opened by d2_RunWeinkellerDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-schrank |  | In d2_RunWeinkellerDialog | The player clicked contact_WEINSCHRANK while it is offered, so the game opens d2_RunWeinkellerDialog on top of the room view. | `opened = 1` | `d2_RunWeinkellerDialog` | `d2_RunWeinschrankMenu.c:27` |
| 1 | In d2_RunWeinkellerDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWeinschrankMenu.c:27` |
| 2 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunWeinschrankMenu.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-schrank` | Click contact_WEINSCHRANK | The player clicks the room object or contact point contact_WEINSCHRANK. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWeinschrankMenu` | C source | RELOC | GOLDTL `0x005a4030` | [`d2_RunWeinschrankMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWeinschrankMenu.c) |
