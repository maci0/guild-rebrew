# Razzia Wache menu loop

Generated from [`data/ui/ui-d2-razzia-wache-menu.json`](../../data/ui/ui-d2-razzia-wache-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu in the Wache (guard house) that offers the Razzia (raid). All six entries are registered and dispatched only while d2_SelectedEntityUiFlags has bit 0x200.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-razzia-wache-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Razzia Wache menu loop](../../svg/ui/ui-d2-razzia-wache-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-lager [ui_flag_200]
    s1 --> s1: click-ausruesten [ui_flag_200]
    s1 --> s1: click-razzia [ui_flag_200]
    s1 --> s1: click-ausspionieren [ui_flag_200]
    s1 --> s1: click-info [ui_flag_200]
    s1 --> s1: click-transport [ui_flag_200]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| Menu loop |  | normal | The room is on screen. The player can click its objects and contact points, each of which opens its own dialog. Frame mask 0x67fff. |  |
| Closed |  | final | The screen is gone and control returns to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player enters the Wache (guard house) room that can order a Razzia (raid). | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunRazziaWacheMenu.c:30` |
| 1 | Menu loop | click-lager | `ui_flag_200` | Menu loop | Opens the storage options of the selected building. Second argument is sv_SelectedBuilding+0x14. | `opened = 1` | `d2_ShowLagerOptions` | `d2_RunRazziaWacheMenu.c:43` |
| 2 | Menu loop | click-ausruesten | `ui_flag_200` | Menu loop | Opens the equipment dialog to arm the guards. | `opened = 2` | `d2_RunEquipmentDialog` | `d2_RunRazziaWacheMenu.c:46` |
| 3 | Menu loop | click-razzia | `ui_flag_200` | Menu loop | Opens the dialog that orders a raid on a suspect building. | `opened = 3` | `d2_OpenRazziaDialog` | `d2_RunRazziaWacheMenu.c:49` |
| 4 | Menu loop | click-ausspionieren | `ui_flag_200` | Menu loop | Opens the spy picker to choose a building to scout. | `opened = 4` | `d2_StartThievesGuildSpyPicker` | `d2_RunRazziaWacheMenu.c:52` |
| 5 | Menu loop | click-info | `ui_flag_200` | Menu loop | Opens the information dialog shared with the Diebesgilde (thieves guild). | `opened = 5` | `d2_RunDiebesgildeInfoDialog` | `d2_RunRazziaWacheMenu.c:55` |
| 6 | Menu loop | click-transport | `ui_flag_200` | Menu loop | Opens the transport panel to load a cart of this building. | `opened = 6` | `d2_OpenTransportPanel` | `d2_RunRazziaWacheMenu.c:58` |
| 7 | Menu loop | loop-end |  | Closed | The player leaves the guard house. |  |  | `d2_RunRazziaWacheMenu.c:61` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRazziaWacheMenu(building) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `click-lager` | Click contact_LAGER | The player clicks the storage (Lager) spot. |
| `click-ausruesten` | Click contact_AUSRUESTEN | The player clicks Ausruesten (equip). |
| `click-razzia` | Click contact_RAZZIA | The player clicks Razzia (raid). |
| `click-ausspionieren` | Click contact_GEBAEUDE_AUSSPIONIEREN | The player clicks Gebaeude ausspionieren (spy on a building). |
| `click-info` | Click ub_INFORMATIONSPERGAMENT | The player clicks the Informationspergament (information parchment). |
| `click-transport` | Click contact_TRANSPORT | The player clicks the transport spot. |
| `loop-end` | main_RunFrameLoop returns 0 | The player leaves the room or the game closes the screen, so the frame loop ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. Gates both registration and click dispatch. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowLagerOptions, 2 = d2_RunEquipmentDialog, 3 = d2_OpenRazziaDialog, 4 = d2_StartThievesGuildSpyPicker, 5 = d2_RunDiebesgildeInfoDialog, 6 = d2_OpenTransportPanel | Last dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRazziaWacheMenu` | C source | RELOC | GOLDTL `0x005afea0` | [`d2_RunRazziaWacheMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunRazziaWacheMenu.c) |

## Notes

- Status text names were read from the GOLDTL string pushes at 0x005afeec to 0x005aff52.
