# City scroll map dialog

Generated from [`data/ui/ui-d2-city-scroll-map-dialog.json`](../../data/ui/ui-d2-city-scroll-map-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Scrollable Landkarte (city map) used as a target picker. The flags argument selects which kind of map element reacts to a left click and whether the click returns a value, opens a nested dialog or calls the callback.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-city-scroll-map-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![City scroll map dialog](../../svg/ui/ui-d2-city-scroll-map-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Map shown" as s1
    state "Returned v" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: click-special [(flags & 4) && has_object && has_cb]
    s1 --> s2: click-special [flags & 4]
    s1 --> s2: click-object [!(flags & 4) && (flags & 8)]
    s1 --> s2: click-item [(flags & 1) && value != 0 && !has_cb]
    s1 --> s1: click-item [(flags & 1) && value != 0]
    s1 --> s2: click-item [!(flags & 1) && (flags & 2) && law_result != 0 …]
    s1 --> s1: click-item [!(flags & 1) && (flags & 2)]
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Map shown |  | normal | d2_UpdateCityScrollMap runs each frame. Dragging is enabled while no control is selected. |  |
| Returned v |  | final | Tutorial input 0xd is dispatched with v, then d2_DestroyMapDialog. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Map shown | The game calls the function, which starts this dialog. | `ret = 0` | `d2_InitLandkarteDialog` `d2_BuildCityScrollMap` | `d2_RunCityScrollMapDialog:18` |
| 1 | Map shown | click-special | `(flags & 4) && has_object && has_cb` | Map shown | The map is hidden while the callback runs. | `ret = value` | `d2_SetFormVisibility` `d2_SetSlotVisibility` `cb` | `d2_RunCityScrollMapDialog:31` |
| 2 | Map shown | click-special | `flags & 4` | Returned v | The clicked marker has no target or no callback exists, so the map closes with that result. | `ret = has_object ? value : 0` |  | `d2_RunCityScrollMapDialog:39` |
| 3 | Map shown | click-object | `!(flags & 4) && (flags & 8)` | Returned v | The player picks a building or object on the map. | `ret = value` |  | `d2_RunCityScrollMapDialog:49` |
| 4 | Map shown | click-item | `(flags & 1) && value != 0 && !has_cb` | Returned v | The player picks a list entry and the map closes with it. | `ret = value` |  | `d2_RunCityScrollMapDialog:75` |
| 5 | Map shown | click-item | `(flags & 1) && value != 0` | Map shown | With bit 2 also set the callback is skipped (d2_RunCityScrollMapDialog:78). | `ret = value` | `d2_SetFormVisibility` `d2_SetSlotVisibility` `cb` | `d2_RunCityScrollMapDialog:83` |
| 6 | Map shown | click-item | `!(flags & 1) && (flags & 2) && law_result != 0 && !has_cb` | Returned v | The nested law dialog produced a target and the map closes with it. | `ret = law_result` | `d2_DispatchLawTargetDialog` | `d2_RunCityScrollMapDialog:67` |
| 7 | Map shown | click-item | `!(flags & 1) && (flags & 2)` | Map shown | The player opens the law target dialog for the entry. The map is hidden while it runs; with a callback the result is kept in v but the callback is not called (d2_RunCityScrollMapDialog:78). | `ret = law_result` | `d2_SetFormVisibility` `d2_SetSlotVisibility` `d2_DispatchLawTargetDialog` | `d2_RunCityScrollMapDialog:67` |
| 8 | Map shown | right-click |  | Returned v | The player right clicks, which dismisses the dialog. The return value is the current v, which may still hold the result of an earlier callback or law dialog click. |  |  | `d2_RunCityScrollMapDialog:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCityScrollMapDialog(flags, state, name, cb) | The game calls this function. |
| `click-special` | Left press on one of the 16 special controls | The player clicks this control of the dialog. |
| `click-object` | Left press on a map object control | The player clicks this control of the dialog. |
| `click-item` | Left press on a queue item | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 1 |  | First argument. Mask 1: queue items return their value. Mask 2: queue items open the law target dialog. Mask 4: the 16 special controls react. Mask 8: map object controls return their object. |
| `has_cb` | input | bool | 0 |  | Callback argument is not null. |
| `has_object` | input | bool | 1 |  | Bit 4 path: the clicked control has an associated object. |
| `law_result` | input | int | 1 |  | Bit 2 path: d2_DispatchLawTargetDialog result. |
| `value` | input | int | 7 |  | Value or object of the clicked element. |
| `ret` | output | int | 0 |  | Return value v. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCityScrollMapDialog` | C source | RELOC | GOLDTL `0x005bdc30` | [`d2_RunCityScrollMapDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCityScrollMapDialog.c) |

## Sub-machines

- [City map scrolling and person lookup](ui-d2-city-map-scroll-input.md): Lets the player move around the city map by dragging, at the window edge or with the arrow keys, and open a person sheet by holding the right button on a building marker.
- [Person marker on the city map](ui-d2-city-map-person-marker.md): Coat of arms marker that follows one character of the town on the Landkarte (city map). Only people who belong to a house of kind 5, 6 or 7 get one, so the player sees where his own and rival people are.

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The queue item loop runs in the same frame as the special and object tests, so one click can match in both.
- A queue item click with neither mask 1 nor mask 2 set only resets v to 0 (d2_RunCityScrollMapDialog:57).
- Loop flags 0x677c7. GoldTL and GoldDETL only.
