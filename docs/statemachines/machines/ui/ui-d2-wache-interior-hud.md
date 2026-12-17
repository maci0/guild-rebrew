# Wache (guard house) interior HUD

Generated from [`data/ui/ui-d2-wache-interior-hud.json`](../../data/ui/ui-d2-wache-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Frame loop of the guard house interior. With UI flag 0x200 it offers the mercenary book and the weapon rack.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wache-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 5 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Wache (guard house) interior HUD](../../svg/ui/ui-d2-wache-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_RunSoeldnerbuchDialog" as s1
    state "In d2_RunEquipmentDialog" as s2
    state "HUD loop ended" as s3
    [*] --> s0
    s0 --> s1: click-soeldner [(uiFlags & 0x200) != 0]
    s1 --> s0: returned
    s0 --> s2: click-waffen [(uiFlags & 0x200) != 0]
    s2 --> s0: returned
    s0 --> s3: exit
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_RunSoeldnerbuchDialog |  | normal | The player is inside the screen opened by d2_RunSoeldnerbuchDialog. The room HUD is suspended until that screen ends. |  |
| In d2_RunEquipmentDialog |  | normal | The player is inside the screen opened by d2_RunEquipmentDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-soeldner | `(uiFlags & 0x200) != 0` | In d2_RunSoeldnerbuchDialog | The player clicked ob_SOELDNERBUCH (mercenary book) while it is offered, so the game opens d2_RunSoeldnerbuchDialog on top of the room view. | `opened = 1` | `RegisterStatusText` `d2_RunSoeldnerbuchDialog` | `d2_RunWacheInteriorHud.c:30` |
| 1 | In d2_RunSoeldnerbuchDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWacheInteriorHud.c:30` |
| 2 | Frame loop: hotspots registered | click-waffen | `(uiFlags & 0x200) != 0` | In d2_RunEquipmentDialog | The player clicked ub_STAENDER_WAFFEN (weapon rack) while it is offered, so the game opens d2_RunEquipmentDialog on top of the room view. | `opened = 2` | `RegisterStatusText` `d2_RunEquipmentDialog` | `d2_RunWacheInteriorHud.c:33` |
| 3 | In d2_RunEquipmentDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWacheInteriorHud.c:33` |
| 4 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunWacheInteriorHud.c:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-soeldner` | Click ob_SOELDNERBUCH (mercenary book) | The player clicks the room object or contact point ob_SOELDNERBUCH (mercenary book). |
| `click-waffen` | Click ub_STAENDER_WAFFEN (weapon rack) | The player clicks the room object or contact point ub_STAENDER_WAFFEN (weapon rack). |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Mask 0x200 gates both contact hotspots registered each frame; mask 0x400 is not tested here. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWacheInteriorHud` | C source | RELOC | GOLDTL `0x0059b140` | [`d2_RunWacheInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunWacheInteriorHud.c) |

## Notes

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
