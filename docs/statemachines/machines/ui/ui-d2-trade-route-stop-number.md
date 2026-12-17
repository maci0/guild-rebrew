# Stop number on the trade route map

Generated from [`data/ui/ui-d2-trade-route-stop-number.json`](../../data/ui/ui-d2-trade-route-stop-number.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Trade route editor (cart route map)](ui-d2-trade-route-editor.md)

Number badge of one of up to eight route stops. The picture is swapped when the stop's place in the route changes, for example after an earlier stop was deleted.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-trade-route-stop-number)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `d2_Controls[slot->id].image` |

Reviewed: a second reader compared every transition with the code.

![Stop number on the trade route map](../../svg/ui/ui-d2-trade-route-stop-number.svg)

```mermaid
stateDiagram-v2
    state "Badge matches the route" as s0
    state "Check the number" as s1
    [*] --> s0
    s0 --> s1: frame [used]
    s0 --> s0: frame
    s1 --> s0: [image != 0x7bb + index]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Badge matches the route |  | initial | The number on the map is the stop's place in the route. |  |
| Check the number |  | choice | The stop is looked up in the route list again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Badge matches the route | frame | `used` | Check the number | The badge of a used stop is checked against the route. |  | `d2_FindLinkedRecordIndex` | `d2_UpdateAllRoutePointImages.c:12` |
| 1 | Badge matches the route | frame |  | Badge matches the route | The slot has no stop, so there is nothing to number. |  |  | `d2_UpdateAllRoutePointImages.c:12` |
| 2 | Check the number | automatic | `image != 0x7bb + index` | Badge matches the route | The stop moved up or down in the route, so the badge gets its new number. | `image = 0x7bb + index` | `d2_SetElementImage` | `d2_UpdateRoutePointImage.c:29` |
| 3 | Check the number | automatic |  | Badge matches the route | The number is still right and the picture is left alone. |  |  | `d2_UpdateRoutePointImage.c:29` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateAllRoutePointImages() | One frame of the trade route editor. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `used` | input | bool | 1 |  | The badge slot belongs to a stop (slot id is not -1). |
| `index` | input | int | 0 | 0..8 | Current place of the stop in the route, counted from 0. |
| `image` | output | int | 1979 |  | Picture shown on the badge: 0x7bb plus the place in the route. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateRoutePointImage` | C source | RELOC | GOLDTL `0x004bfbc0` | [`d2_UpdateRoutePointImage.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateRoutePointImage.c) |
| `d2_UpdateAllRoutePointImages` | C source | RELOC | GOLDTL `0x004bfc10` | [`d2_UpdateAllRoutePointImages.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateAllRoutePointImages.c) |
| `d2_UpdateActiveSlotImages` | C source | RELOC | GOLD `0x004bf3b0` | [`d2_UpdateActiveSlotImages.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateActiveSlotImages.c) |
| `d2_FindLinkedRecordIndex` | C source | EXACT | GOLDTL `0x004be300` | [`d2_FindLinkedRecordIndex.c`](../../../../src/Develop/Units/d2.v1/d2_FindLinkedRecordIndex.c) |

## Notes

- A stop that is not found in the list gets the number after the last one, because d2_FindLinkedRecordIndex returns the list length.
- d2_UpdateActiveSlotImages is the GOLD build of d2_UpdateAllRoutePointImages.
