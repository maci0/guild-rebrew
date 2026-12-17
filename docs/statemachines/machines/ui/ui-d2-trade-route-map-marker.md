# Building marker in the trade route editor

Generated from [`data/ui/ui-d2-trade-route-map-marker.json`](../../data/ui/ui-d2-trade-route-map-marker.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Trade route editor (cart route map)](ui-d2-trade-route-editor.md)

Highlight of one building marker on the route map. A building is lit while it is the one the player just picked or while it is a stop of the route being edited.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-trade-route-map-marker)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 | `d2_Controls[marker].value_03c` |

Reviewed: a second reader compared every transition with the code.

![Building marker in the trade route editor](../../svg/ui/ui-d2-trade-route-map-marker.svg)

```mermaid
stateDiagram-v2
    state "Plain marker" as s0
    state "Highlighted marker" as s1
    [*] --> s0
    s0 --> s1: frame [picked || on_route]
    s1 --> s0: frame [!picked && !on_route]
    s1 --> s1: frame
    s0 --> s0: frame [!picked && !on_route]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Plain marker |  | initial | The building is not part of the route and not picked. Control flag 1 is set and the highlight field is 0. |  |
| Highlighted marker |  | normal | The building is picked or is a route stop. Control flag 1 is clear and the highlight field is 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Plain marker | frame | `picked \|\| on_route` | Highlighted marker | The building was picked or became a stop, so its marker lights up. |  |  | `d2_UpdateRouteMapControlStates.c:62` |
| 1 | Highlighted marker | frame | `!picked && !on_route` | Plain marker | The stop was removed or another building was picked, so the marker goes back to normal. |  |  | `d2_UpdateRouteMapControlStates.c:37` |
| 2 | Highlighted marker | frame |  | Highlighted marker | The building is still picked or a stop of the route, so its marker stays lit. |  |  | `d2_UpdateRouteMapControlStates.c:46` |
| 3 | Plain marker | frame | `!picked && !on_route` | Plain marker | The building is neither picked nor a stop of the route, so its marker stays plain. |  |  | `d2_UpdateRouteMapControlStates.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateRouteMapControlStates(route, map) | One frame of the trade route editor. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `picked` | input | bool | 0 |  | The player has clicked this building and may add it to the route. |
| `on_route` | input | bool | 0 |  | The building is the target of one of the stops in the edited route. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateRouteMapControlStates` | C source | RELOC | GOLDTL `0x004bfca0` | [`d2_UpdateRouteMapControlStates.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateRouteMapControlStates.c) |

## Notes

- Both fields are rewritten every frame: first from the picked building, then from the route list.
