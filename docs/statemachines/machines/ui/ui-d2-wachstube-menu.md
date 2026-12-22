# Wachstube (guard room) menu

Generated from [`data/ui/ui-d2-wachstube-menu.json`](../../data/ui/ui-d2-wachstube-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Frame loop of the guard room. Flag 0x200 gives equipment and regeneration, flag 0x400 gives storage and transport.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wachstube-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 9 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Wachstube (guard room) menu](../../svg/ui/ui-d2-wachstube-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_ShowLagerOptions" as s1
    state "In d2_OpenTransportPanel" as s2
    state "In d2_RunEquipmentDialog" as s3
    state "In d2_RunWorkerTrainingDialog" as s4
    state "HUD loop ended" as s5
    [*] --> s0
    s0 --> s1: click-lager [(uiFlags & 0x400) != 0]
    s1 --> s0: returned
    s0 --> s2: click-transport [(uiFlags & 0x400) != 0]
    s2 --> s0: returned
    s0 --> s3: click-ausruesten [(uiFlags & 0x200) != 0]
    s3 --> s0: returned
    s0 --> s4: click-regen [(uiFlags & 0x200) != 0]
    s4 --> s0: returned
    s0 --> s5: exit
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_ShowLagerOptions |  | normal | The player is inside the screen opened by d2_ShowLagerOptions. The room HUD is suspended until that screen ends. |  |
| In d2_OpenTransportPanel |  | normal | The player is inside the screen opened by d2_OpenTransportPanel. The room HUD is suspended until that screen ends. |  |
| In d2_RunEquipmentDialog |  | normal | The player is inside the screen opened by d2_RunEquipmentDialog. The room HUD is suspended until that screen ends. |  |
| In d2_RunWorkerTrainingDialog |  | normal | The player is inside the screen opened by d2_RunWorkerTrainingDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-lager | `(uiFlags & 0x400) != 0` | In d2_ShowLagerOptions | The player clicked contact_LAGER (storage) while it is offered, so the game opens d2_ShowLagerOptions on top of the room view. | `opened = 1` | `d2_ShowLagerOptions` | `d2_RunWachstubeMenu.c:44` |
| 1 | In d2_ShowLagerOptions | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWachstubeMenu.c:44` |
| 2 | Frame loop: hotspots registered | click-transport | `(uiFlags & 0x400) != 0` | In d2_OpenTransportPanel | The player clicked contact_TRANSPORT while it is offered, so the game opens d2_OpenTransportPanel on top of the room view. | `opened = 2` | `d2_OpenTransportPanel` | `d2_RunWachstubeMenu.c:47` |
| 3 | In d2_OpenTransportPanel | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWachstubeMenu.c:47` |
| 4 | Frame loop: hotspots registered | click-ausruesten | `(uiFlags & 0x200) != 0` | In d2_RunEquipmentDialog | The player clicked contact_AUSRUESTEN (equip) while it is offered, so the game opens d2_RunEquipmentDialog on top of the room view. | `opened = 3` | `d2_RunEquipmentDialog` | `d2_RunWachstubeMenu.c:50` |
| 5 | In d2_RunEquipmentDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWachstubeMenu.c:50` |
| 6 | Frame loop: hotspots registered | click-regen | `(uiFlags & 0x200) != 0` | In d2_RunWorkerTrainingDialog | The player clicked contact_REGENERATION while it is offered, so the game opens d2_RunWorkerTrainingDialog on top of the room view. | `opened = 4` | `d2_RunWorkerTrainingDialog` | `d2_RunWachstubeMenu.c:53` |
| 7 | In d2_RunWorkerTrainingDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWachstubeMenu.c:53` |
| 8 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunWachstubeMenu.c:33` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-lager` | Click contact_LAGER (storage) | The player clicks the room object or contact point contact_LAGER (storage). |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object or contact point contact_TRANSPORT. |
| `click-ausruesten` | Click contact_AUSRUESTEN (equip) | The player clicks the room object or contact point contact_AUSRUESTEN (equip). |
| `click-regen` | Click contact_REGENERATION | The player clicks the room object or contact point contact_REGENERATION. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Bit 0x200 and bit 0x400 gate which contact hotspots are registered each frame. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWachstubeMenu` | C source | RELOC | GOLDTL `0x005ae3e0` | [`d2_RunWachstubeMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWachstubeMenu.c) |

## Notes

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- The storage dialog gets the entity id read from sv_SelectedBuilding + 0x14, not from the menu argument.
