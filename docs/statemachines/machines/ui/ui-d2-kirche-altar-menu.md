# Kirche altar menu loop

Generated from [`data/ui/ui-d2-kirche-altar-menu.json`](../../data/ui/ui-d2-kirche-altar-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu at the Kirche (church) altar. Each frame it registers contact_TOP5 and contact_ABLASS and routes a click to the top 5 list or the Ablass (indulgence) dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kirche-altar-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Kirche altar menu loop](../../svg/ui/ui-d2-kirche-altar-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-top5
    s1 --> s1: click-ablass
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The player is not in this room view. The menu function has not been called. |  |
| Menu loop |  | normal | The player stands at the church altar and can click the top 5 list or the Ablass (indulgence) hotspot. Frame mask 0x67fff. |  |
| Closed |  | final | The player has left the altar. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player walks up to the altar and the hotspot list is cleared. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunKircheAltarMenu.c:16` |
| 1 | Menu loop | click-top5 |  | Menu loop | The player clicks the top 5 hotspot and the church ranking list is shown. | `opened = 1` | `d2_ShowKircheTop5` | `d2_RunKircheAltarMenu.c:22` |
| 2 | Menu loop | click-ablass |  | Menu loop | The player clicks the Ablass hotspot and the indulgence dialog opens. | `opened = 2` | `d2_RunAblassDialog` | `d2_RunKircheAltarMenu.c:25` |
| 3 | Menu loop | loop-end |  | Closed | The player leaves the room or the frame loop is ended from outside. The menu function returns to its caller. |  |  | `d2_RunKircheAltarMenu.c:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKircheAltarMenu(building, msg) | The game calls this function to open the screen. |
| `click-top5` | Click contact_TOP5 | The player clicks the contact_TOP5 hotspot at the altar. |
| `click-ablass` | Click contact_ABLASS | The player clicks the contact_ABLASS (indulgence) hotspot at the altar. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop reports that this room menu is over, for example because the player left the room. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowKircheTop5, 2 = d2_RunAblassDialog | Last sub dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKircheAltarMenu` | C source | RELOC | GOLDTL `0x005ace20` | [`d2_RunKircheAltarMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunKircheAltarMenu.c) |
