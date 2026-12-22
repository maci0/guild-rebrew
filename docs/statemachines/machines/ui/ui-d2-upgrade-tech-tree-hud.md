# Upgrade tech tree HUD

Generated from [`data/ui/ui-d2-upgrade-tech-tree-hud.json`](../../data/ui/ui-d2-upgrade-tech-tree-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Frame loop that waits for a click on the object named UPGRADE and opens the tech tree dialog with argument 0x2c.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-upgrade-tech-tree-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Upgrade tech tree HUD](../../svg/ui/ui-d2-upgrade-tech-tree-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ waiting for UPGRADE" as s0
    state "In d2_RunTechTreeDialog" as s1
    state "HUD loop ended" as s2
    [*] --> s0
    s0 --> s1: click-upgrade
    s1 --> s0: returned
    s0 --> s2: exit
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: waiting for UPGRADE |  | initial | The player is in the room and can click the object named UPGRADE. Each frame compares the name in sv_ClickedObjekt with "UPGRADE" using strcmpi; no status text hotspots are registered. Loop flags 0x67fff. |  |
| In d2_RunTechTreeDialog |  | normal | The player is inside the screen opened by d2_RunTechTreeDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: waiting for UPGRADE | click-upgrade |  | In d2_RunTechTreeDialog | The player clicked object "UPGRADE" while it is offered, so the game opens d2_RunTechTreeDialog on top of the room view. | `opened = 1` | `d2_RunTechTreeDialog` | `d2_RunUpgradeTechTreeHud.c:13` |
| 1 | In d2_RunTechTreeDialog | returned |  | Frame loop: waiting for UPGRADE | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunUpgradeTechTreeHud.c:13` |
| 2 | Frame loop: waiting for UPGRADE | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunUpgradeTechTreeHud.c:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-upgrade` | Click object "UPGRADE" | The player clicks the room object or contact point object "UPGRADE". sv_ClickedObjekt is nonzero and strcmpi("UPGRADE", sv_ClickedObjekt) returns 0. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunUpgradeTechTreeHud` | C source | RELOC | GOLDTL `0x0059b050` | [`d2_RunUpgradeTechTreeHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunUpgradeTechTreeHud.c) |
