# Kontor trade HUD loop

Generated from [`data/ui/ui-d2-kontor-trade-hud.json`](../../data/ui/ui-d2-kontor-trade-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu inside a Kontor (trading office). Each frame it registers FERNEINKAUF and VERKAUF, updates the interior state, and routes a click to the shop trade panel or the storage trade mode 2.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kontor-trade-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Kontor trade HUD loop](../../svg/ui/ui-d2-kontor-trade-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-ferneinkauf
    s1 --> s1: click-verkauf
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The player is not in this room view. The menu function has not been called. |  |
| Menu loop |  | normal | The player is inside the Kontor (trading office) and can choose long distance buying or selling. Frame mask 0x67fff. d3_UpdateBuildingInteriorState runs every frame. |  |
| Closed |  | final | The player has left the Kontor. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player enters the Kontor and the hotspot list is cleared. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunKontorTradeHud.c:23` |
| 1 | Menu loop | click-ferneinkauf |  | Menu loop | The player clicks Ferneinkauf (remote purchase) and the shop trade panel opens. | `opened = 1` | `d2_OpenShopTradePanel` | `d2_RunKontorTradeHud.c:30` |
| 2 | Menu loop | click-verkauf |  | Menu loop | The player clicks Verkauf (sale) and the storage trade panel opens in mode 2. | `opened = 2` | `d2_OpenLagerTradeMode2` | `d2_RunKontorTradeHud.c:33` |
| 3 | Menu loop | loop-end |  | Closed | The player leaves the room or the frame loop is ended from outside. The menu function returns to its caller. |  |  | `d2_RunKontorTradeHud.c:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKontorTradeHud(a) | The game calls this function to open the screen. |
| `click-ferneinkauf` | Click FERNEINKAUF | The player clicks the FERNEINKAUF hotspot. |
| `click-verkauf` | Click VERKAUF | The player clicks the VERKAUF hotspot. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop reports that this room menu is over, for example because the player left the room. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opened` | output | int | 0 | 0 = none, 1 = d2_OpenShopTradePanel, 2 = d2_OpenLagerTradeMode2 | Last panel opened. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKontorTradeHud` | C source | RELOC | GOLDTL `0x0059e390` | [`d2_RunKontorTradeHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunKontorTradeHud.c) |
