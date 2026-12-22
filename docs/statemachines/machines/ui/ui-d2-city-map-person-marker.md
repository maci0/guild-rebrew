# Person marker on the city map

Generated from [`data/ui/ui-d2-city-map-person-marker.json`](../../data/ui/ui-d2-city-map-person-marker.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [City scroll map dialog](ui-d2-city-scroll-map-dialog.md)

Coat of arms marker that follows one character of the town on the Landkarte (city map). Only people who belong to a house of kind 5, 6 or 7 get one, so the player sees where his own and rival people are.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-city-map-person-marker)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 6 | `map->marker[i] (state + 0x637)` |

Reviewed: a second reader compared every transition with the code.

![Person marker on the city map](../../svg/ui/ui-d2-city-map-person-marker.svg)

```mermaid
stateDiagram-v2
    state "No marker" as s0
    state "Marker shown" as s1
    [*] --> s0
    s0 --> s1: frame [in_town && !hidden && !in_vehicle && house_kind…]
    s0 --> s1: frame [in_town && in_vehicle && house_kind ≥ 5 && hou…]
    s1 --> s0: frame [(hidden || !in_town) && !in_vehicle]
    s1 --> s1: frame [in_town]
    s1 --> s1: frame
    s0 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No marker |  | initial | This character is not shown on the map. |  |
| Marker shown |  | normal | The house's emblem stands at the character's place on the map and is clipped to the map window. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No marker | frame | `in_town && !hidden && !in_vehicle && house_kind >= 5 && house_kind <= 7` | Marker shown | A visible character in town whose employer (the related object's field +0x16c) is a house of kind 5, 6 or 7 gets that house's emblem on the map. |  | `d3_TransformPoint` `d2_CreateElement` | `d2_UpdateCityScrollMap.c:204` |
| 1 | No marker | frame | `in_town && in_vehicle && house_kind >= 5 && house_kind <= 7` | Marker shown | A figure that stands for something else (field +0x124 set) is shown, hidden or not, when gm_ResolveParentEntity finds an owner of kind 5, 6 or 7; that owner's emblem is used. |  | `d3_TransformPoint` `gm_ResolveParentEntity` `d2_CreateElement` | `d2_UpdateCityScrollMap.c:222` |
| 2 | Marker shown | frame | `(hidden \|\| !in_town) && !in_vehicle` | No marker | The person went into a building or is hidden, so the emblem is removed. |  | `d2_DestroyElement` | `d2_UpdateCityScrollMap.c:257` |
| 3 | Marker shown | frame | `in_town` | Marker shown | The emblem follows the person and the scrolled map. |  | `d3_TransformPoint` `d2_PositionControl` | `d2_UpdateCityScrollMap.c:249` |
| 4 | Marker shown | frame |  | Marker shown | The figure's owner left the town scene in a way that keeps the emblem at its last place. |  |  | `d2_UpdateCityScrollMap.c:160` |
| 5 | No marker | frame |  | No marker | The character is not in town, is hidden or belongs to nobody who is shown. |  |  | `d2_UpdateCityScrollMap.c:162` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateCityScrollMap(map) | One frame while a city map dialog is open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_town` | input | bool | 1 |  | The character's object is in the town scene, not inside a building. |
| `hidden` | input | bool | 0 |  | The character's object is hidden. |
| `in_vehicle` | input | bool | 0 |  | Character field +0x124 is set: the figure stands for something else, whose owner decides the marker. Vehicle is an assumption. |
| `house_kind` | input | int | 6 | 0..10 | Kind of the house the person works for. 6 is a human player, 7 and 5 are other house kinds. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateCityScrollMap` | C source | RELOC | GOLDTL `0x005b11f0` | [`d2_UpdateCityScrollMap.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateCityScrollMap.c) |

## Notes

- There is one marker slot for each of 0x300 character slots. A slot whose character vanished is skipped, so its marker element is left as it is until the dialog ends.
- World coordinates are stretched outward by up to 51 pixels toward the map edge before they are used.
- The emblem picture is the owner's field +0x54 minus 0x53.
- GOLD uses d2_CreateElementAt, d2_MoveElement and d2_DestroyGuiElement and other field offsets; the logic is the same.
- No marker is created when the character has no related object (+0x204 is 0), when the employer slot is 0xffff, or when d2_CreateElement returns -1; the slot then stays free and is tried again next frame.
