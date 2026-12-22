# Mine interior HUD loop

Generated from [`data/ui/ui-d2-mine-interior-hud.json`](../../data/ui/ui-d2-mine-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu inside a mine. With d2_SelectedEntityUiFlags bit 0x200 it registers contact_SUCHEN_ERZ and contact_ABBAUEN and routes a click to the production dialog or the production trade dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-mine-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Mine interior HUD loop](../../svg/ui/ui-d2-mine-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-suchen-erz [ui_flag_200]
    s1 --> s1: click-abbauen [ui_flag_200]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The player is not in this room view. The menu function has not been called. |  |
| Menu loop |  | normal | The player is inside a mine and can click the prospecting or the mining hotspot. Frame mask 0x67fff. | [Production trade dialog](ui-d2-production-trade-dialog.md) |
| Closed |  | final | The player has left the mine. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player enters the mine and the hotspot list is cleared. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunMineInteriorHud.c:21` |
| 1 | Menu loop | click-suchen-erz | `ui_flag_200` | Menu loop | The player clicks the ore search hotspot and the production dialog opens. | `opened = 1` | `d2_ShowProductionDialog` | `d2_RunMineInteriorHud.c:31` |
| 2 | Menu loop | click-abbauen | `ui_flag_200` | Menu loop | The player clicks the mining hotspot and the production trade dialog opens. | `opened = 2` | `d2_RunProductionTradeDialog` | `d2_RunMineInteriorHud.c:34` |
| 3 | Menu loop | loop-end |  | Closed | The player leaves the room or the frame loop is ended from outside. The menu function returns to its caller. |  |  | `d2_RunMineInteriorHud.c:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunMineInteriorHud(a) | The game calls this function to open the screen. |
| `click-suchen-erz` | Click contact_SUCHEN_ERZ | The player clicks contact_SUCHEN_ERZ (search for ore). |
| `click-abbauen` | Click contact_ABBAUEN | The player clicks contact_ABBAUEN (mine). |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop reports that this room menu is over, for example because the player left the room. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowProductionDialog, 2 = d2_RunProductionTradeDialog | Last dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunMineInteriorHud` | C source | RELOC | GOLDTL `0x0059c760` | [`d2_RunMineInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunMineInteriorHud.c) |

## Notes

- The handles keep their last value when bit 0x200 turns off. The guards model the registered case.
