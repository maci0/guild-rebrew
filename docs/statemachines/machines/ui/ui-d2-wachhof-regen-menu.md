# Wachhof (guard yard) regeneration menu

Generated from [`data/ui/ui-d2-wachhof-regen-menu.json`](../../data/ui/ui-d2-wachhof-regen-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Frame loop of the guard yard. Three hotspots (target, night, regeneration) all open the worker training dialog. Registration and the click test both need UI flag 0x200.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wachhof-regen-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Wachhof (guard yard) regeneration menu](../../svg/ui/ui-d2-wachhof-regen-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_RunWorkerTrainingDialog" as s1
    state "HUD loop ended" as s2
    [*] --> s0
    s0 --> s1: click-any [(uiFlags & 0x200) != 0]
    s1 --> s0: returned
    s0 --> s2: exit
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_RunWorkerTrainingDialog |  | normal | The player is inside the screen opened by d2_RunWorkerTrainingDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-any | `(uiFlags & 0x200) != 0` | In d2_RunWorkerTrainingDialog | The player clicked ob_ZIELSCHEIBE, contact_NACHT or contact_REGENERATION while it is offered, so the game opens d2_RunWorkerTrainingDialog on top of the room view. | `opened = 1` | `d2_RunWorkerTrainingDialog` | `d2_RunWachhofRegenMenu.c:38` |
| 1 | In d2_RunWorkerTrainingDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWachhofRegenMenu.c:38` |
| 2 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunWachhofRegenMenu.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-any` | Click ob_ZIELSCHEIBE, contact_NACHT or contact_REGENERATION | The player clicks the room object or contact point ob_ZIELSCHEIBE, contact_NACHT or contact_REGENERATION. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Mask 0x200 gates both the registration of the three hotspots and the click test; mask 0x400 is not read here. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWachhofRegenMenu` | C source | RELOC | GOLDTL `0x005b0010` | [`d2_RunWachhofRegenMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWachhofRegenMenu.c) |
