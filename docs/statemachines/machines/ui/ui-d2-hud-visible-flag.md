# HUD visibility switch

Generated from [`data/ui/ui-d2-hud-visible-flag.json`](../../data/ui/ui-d2-hud-visible-flag.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Shows or hides the whole world HUD at once: info panel, event bar, the row of HUD buttons, treasury label, top bar and the floor plan elements.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-hud-visible-flag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 | `d2_HudVisibleFlag` |

Reviewed: a second reader compared every transition with the code.

![HUD visibility switch](../../svg/ui/ui-d2-hud-visible-flag.svg)

```mermaid
stateDiagram-v2
    state "HUD visible" as s0
    state "HUD hidden" as s1
    [*] --> s0
    s0 --> s1: set [!show]
    s1 --> s0: set [show]
    s0 --> s0: set [show]
    s1 --> s1: set
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| HUD visible |  | initial | d2_HudVisibleFlag is 1. All HUD parts that exist are shown. |  |
| HUD hidden |  | normal | d2_HudVisibleFlag is 0. The HUD parts are hidden; the 3D view fills the screen. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | HUD visible | set | `!show` | HUD hidden | Every existing HUD element is hidden, including the event bar toggle button. |  | `d2_SetFormVisibility` `d2_SetEventLeisteVisibility` `d2_SetSlotVisibility` | `d2_UpdateHudVisibility.c:37` |
| 1 | HUD hidden | set | `show` | HUD visible | Every existing HUD element is shown again. The event bar toggle button is not touched on show. |  | `d2_SetFormVisibility` `d2_SetEventLeisteVisibility` `d2_SetSlotVisibility` | `d2_UpdateHudVisibility.c:37` |
| 2 | HUD visible | set | `show` | HUD visible | The visibility is applied again to all parts. |  | `d2_SetFormVisibility` `d2_SetEventLeisteVisibility` `d2_SetSlotVisibility` | `d2_UpdateHudVisibility.c:37` |
| 3 | HUD hidden | set |  | HUD hidden | The hidden state is applied again to all parts. |  | `d2_SetFormVisibility` `d2_SetEventLeisteVisibility` `d2_SetSlotVisibility` | `d2_UpdateHudVisibility.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d2_UpdateHudVisibility(show) | A screen that covers the HUD (loading overlay, cutscene and similar) hides it and restores it afterwards. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `show` | input | bool | 1 |  | Argument: 1 show, 0 hide. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateHudVisibility` | C source | RELOC | GOLDTL `0x005270c0` | [`d2_UpdateHudVisibility.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateHudVisibility.c) |

## Notes

- The buttons are family tree, ranking, city statistics, inventory, player statistics, message filter, one unused button, city map, compass and player title.
- GOLD has the same logic in d2_SetHudVisibility (GOLD 0x00522140, RELOC, d2_UpdateHudVisibility.c:33-40): it stores show in d2_HudVisibleFlag, calls d2_SetTooltipPanelVisible where GOLDTL calls d2_SetEventLeisteVisibility, and uses d2_SetSlotVisibility for the buttons, label, top bar and floor plan elements; the event bar toggle is again touched only on hide.
