# Theater interior HUD

Generated from [`data/ui/ui-d2-theater-interior-hud.json`](../../data/ui/ui-d2-theater-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Frame loop of the theatre interior. The play hotspot needs UI flag 0x200, the card game hotspot is always registered.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-theater-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 5 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Theater interior HUD](../../svg/ui/ui-d2-theater-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_ShowBlutracheDialog" as s1
    state "In d2_RunCardGameDialog" as s2
    state "HUD loop ended" as s3
    [*] --> s0
    s0 --> s1: click-stueck [(uiFlags & 0x200) != 0]
    s1 --> s0: returned
    s0 --> s2: click-karten
    s2 --> s0: returned
    s0 --> s3: exit
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_ShowBlutracheDialog |  | normal | The player is inside the screen opened by d2_ShowBlutracheDialog. The room HUD is suspended until that screen ends. |  |
| In d2_RunCardGameDialog |  | normal | The player is inside the screen opened by d2_RunCardGameDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-stueck | `(uiFlags & 0x200) != 0` | In d2_ShowBlutracheDialog | The player clicked contact_THEATERSTUECK (stage play) while it is offered, so the game opens d2_ShowBlutracheDialog on top of the room view. | `opened = 1` | `RegisterStatusText` `d2_ShowBlutracheDialog` | `d2_RunTheaterInteriorHud.c:29` |
| 1 | In d2_ShowBlutracheDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunTheaterInteriorHud.c:29` |
| 2 | Frame loop: hotspots registered | click-karten |  | In d2_RunCardGameDialog | The player clicked contact_KARTENSPIEL (card game) while it is offered, so the game opens d2_RunCardGameDialog on top of the room view. | `opened = 2` | `RegisterStatusText` `d2_RunCardGameDialog` | `d2_RunTheaterInteriorHud.c:32` |
| 3 | In d2_RunCardGameDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunTheaterInteriorHud.c:32` |
| 4 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunTheaterInteriorHud.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-stueck` | Click contact_THEATERSTUECK (stage play) | The player clicks the room object or contact point contact_THEATERSTUECK (stage play). |
| `click-karten` | Click contact_KARTENSPIEL (card game) | The player clicks the room object or contact point contact_KARTENSPIEL (card game). |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Only mask 0x200 is tested; it gates the stage play hotspot. The card game hotspot is registered every frame. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTheaterInteriorHud` | C source | RELOC | GOLDTL `0x005e6950` | [`d2_RunTheaterInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunTheaterInteriorHud.c) |

## Notes

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
