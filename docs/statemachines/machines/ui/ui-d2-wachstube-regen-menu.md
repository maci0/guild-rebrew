# Wachstube (guard room) regeneration menu

Generated from [`data/ui/ui-d2-wachstube-regen-menu.json`](../../data/ui/ui-d2-wachstube-regen-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Frame loop with two hotspots (strings at 0x6aa3b0 and 0x6ab2a0) that both open the worker training dialog. Registration and the click test both need UI flag 0x200.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wachstube-regen-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Wachstube (guard room) regeneration menu](../../svg/ui/ui-d2-wachstube-regen-menu.svg)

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
| 0 | Frame loop: hotspots registered | click-any | `(uiFlags & 0x200) != 0` | In d2_RunWorkerTrainingDialog | The player clicked either hotspot while it is offered, so the game opens d2_RunWorkerTrainingDialog on top of the room view. | `opened = 1` | `d2_RunWorkerTrainingDialog` | `d2_RunWachstubeRegenMenu.c:30` |
| 1 | In d2_RunWorkerTrainingDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWachstubeRegenMenu.c:30` |
| 2 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunWachstubeRegenMenu.c:33` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-any` | Click either hotspot | The player clicks either hotspot: the target board object ob_ZIELSCHEIBE or the contact point contact_NACHT. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Mask 0x200 gates both the registration of the two hotspots and the click test; mask 0x400 is not read here. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWachstubeRegenMenu` | C source | RELOC | GOLDTL `0x005ae600` | [`d2_RunWachstubeRegenMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWachstubeRegenMenu.c) |

## Notes

- The two hotspot names are the scene object names "ob_ZIELSCHEIBE" (target board, 0x6aa3b0, pushed at 0x005ae63c) and "contact_NACHT" (0x6ab2a0, pushed at 0x005ae64f), passed to RegisterStatusText with the text pointers in g_14abc2c and g_14abc30.
