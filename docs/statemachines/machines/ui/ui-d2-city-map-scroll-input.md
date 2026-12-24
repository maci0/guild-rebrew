# City map scrolling and person lookup

Generated from [`data/ui/ui-d2-city-map-scroll-input.json`](../../data/ui/ui-d2-city-map-scroll-input.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [City scroll map dialog](ui-d2-city-scroll-map-dialog.md)

Lets the player move around the city map by dragging, at the window edge or with the arrow keys, and open a person sheet by holding the right button on a building marker.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-city-map-scroll-input)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![City map scrolling and person lookup](../../svg/ui/ui-d2-city-map-scroll-input.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Map shown" as s0
    state "Person sheet open" as s1
    [*] --> s0
    s0 --> s0: drag [drag_enabled]
    s0 --> s1: hold-right [rested && owner_ok]
    s0 --> s0: hold-right
    s0 --> s0: arrow-key
    s1 --> s0: sheet-closed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Map shown |  | initial | The player looks at the city map. |  |
| Person sheet open |  | normal | The sheet of the building's owner is open over the map. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Map shown | drag | `drag_enabled` | Map shown | The map moves with the mouse and the time of the movement is remembered. | `rested = 0` | `d2_UpdateWindowDrag` `d2_ScrollMapViewport` | `d2_UpdateCityScrollMap.c:124` |
| 1 | Map shown | hold-right | `rested && owner_ok` | Person sheet open | The player asks who owns the building, and the owner's sheet opens. |  | `d2_RunPersonDialog` | `d2_UpdateCityScrollMap.c:132` |
| 2 | Map shown | hold-right |  | Map shown | The map was just moved or the building has no owner to show. |  |  | `d2_UpdateCityScrollMap.c:132` |
| 3 | Map shown | arrow-key |  | Map shown | The map scrolls 4 pixels in the key's direction. Only one direction counts per frame, in the order up, down, left, right. |  | `d2_ScrollWindow` | `d2_UpdateCityScrollMap.c:261` |
| 4 | Person sheet open | sheet-closed |  | Map shown | The player is back on the map. |  |  | `d2_UpdateCityScrollMap.c:142` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `drag` | mouse drag or edge scroll | The player drags the map or pushes the cursor to its edge. |
| `hold-right` | right button held on a marker | The player holds the right button on a building marker. |
| `arrow-key` | arrow key down | The player presses an arrow key. |
| `sheet-closed` | person dialog returns | The player closes the person sheet. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `drag_enabled` | input | bool | 1 |  | The owning dialog allows dragging. The trade route editor turns it off while an input field is active. |
| `rested` | input | bool | 1 |  | More than 0x4b game ticks passed since the last drag, so a hold is not the end of a drag. |
| `owner_ok` | input | bool | 1 |  | The marker under the cursor is a building whose owner word +0x27 is not 0xffff and whose owner's kind byte (+2) is below 10, no tooltip form is open, d2_HoverLatchedFlag is not -1 and the map has at least one marker. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateCityScrollMap` | C source | RELOC | GOLDTL `0x005b11f0` | [`d2_UpdateCityScrollMap.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateCityScrollMap.c) |

## Notes

- io_MiddleButtonHeld is misnamed: io_UpdateMouseClickState sets this flag (input state index 10) when the right button (index 9) stays down for more than 0xf ticks or moves more than 3 pixels.
- GOLD opens ShowPersonTooltip instead of d2_RunPersonDialog and scrolls with d2_ScrollMinimapViewport.
