# Produktion stock row status icon

Generated from [`data/ui/ui-d2-produktion-stock-row-icon.json`](../../data/ui/ui-d2-produktion-stock-row-icon.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Each goods row of the Produktion (production) stock list can carry a small status icon. On every refresh the game looks for an action of type 4, then type 3, tied to the row's good, and shows the icon that matches: working, waiting, or the type 3 icon. The row's progress bar is fed from the same action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-produktion-stock-row-icon)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 16 | `row icon control resource id (control +8)` |

Reviewed: a second reader compared every transition with the code.

![Produktion stock row status icon](../../svg/ui/ui-d2-produktion-stock-row-icon.svg)

```mermaid
stateDiagram-v2
    state "No icon" as s0
    state "Icon 0x4fc" as s1
    state "Icon 0x50b" as s2
    state "Icon 0x50c" as s3
    [*] --> s0
    s0 --> s1: refresh [has_action && action_kind == 4 && in_open_hours…]
    s0 --> s2: refresh [has_action && action_kind == 4]
    s0 --> s3: refresh [has_action && action_kind == 3]
    s0 --> s0: refresh
    s1 --> s1: refresh [has_action && action_kind == 4 && in_open_hours…]
    s1 --> s2: refresh [has_action && action_kind == 4]
    s1 --> s3: refresh [has_action && action_kind == 3]
    s1 --> s0: refresh
    s2 --> s1: refresh [has_action && action_kind == 4 && in_open_hours…]
    s2 --> s2: refresh [has_action && action_kind == 4]
    s2 --> s3: refresh [has_action && action_kind == 3]
    s2 --> s0: refresh
    s3 --> s1: refresh [has_action && action_kind == 4 && in_open_hours…]
    s3 --> s2: refresh [has_action && action_kind == 4]
    s3 --> s3: refresh [has_action && action_kind == 3]
    s3 --> s0: refresh
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No icon | `-1` | initial | The row has no running order. The progress value of the row is 0. |  |
| Icon 0x4fc | `0x4fc` | normal | A type 4 action runs for this row, the building is within its opening hours and the action's field +0xc8 is 0. The row shows icon 0x4fc (probably 'in progress', the art was not inspected). |  |
| Icon 0x50b | `0x50b` | normal | A type 4 action exists for this row but the building is closed or the action's field +0xc8 is set. The row shows icon 0x50b (probably 'paused'). |  |
| Icon 0x50c | `0x50c` | normal | A type 3 action runs for this row. The row shows icon 0x50c. The game meaning of type 3 against type 4 is not named in the code. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No icon | refresh | `has_action && action_kind == 4 && in_open_hours && !held` | Icon 0x4fc | The order for this good is being worked on right now. |  | `he_StartHandlungSearch` `gm_GetSeason` `d2_AddElementToWindow` | `0x00595945` |
| 1 | No icon | refresh | `has_action && action_kind == 4` | Icon 0x50b | The order exists but work is stopped, because the workshop is closed for the night or the order is held. |  | `he_StartHandlungSearch` `d2_AddElementToWindow` | `0x00595954` |
| 2 | No icon | refresh | `has_action && action_kind == 3` | Icon 0x50c | A type 3 action is tied to this good. |  | `he_StartHandlungSearch` `d2_AddElementToWindow` | `0x0059595f` |
| 3 | No icon | refresh |  | No icon | No action with pending amounts is tied to this good. The row stays without icon. |  |  | `0x00595812` |
| 4 | Icon 0x4fc | refresh | `has_action && action_kind == 4 && in_open_hours && !held` | Icon 0x4fc | The order for this good is being worked on right now. The icon is already right and is kept. |  | `he_StartHandlungSearch` `gm_GetSeason` `d2_AddElementToWindow` | `0x00595945` |
| 5 | Icon 0x4fc | refresh | `has_action && action_kind == 4` | Icon 0x50b | The order exists but work is stopped, because the workshop is closed for the night or the order is held. The old icon is removed first. |  | `he_StartHandlungSearch` `d2_AddElementToWindow` | `0x00595954` |
| 6 | Icon 0x4fc | refresh | `has_action && action_kind == 3` | Icon 0x50c | A type 3 action is tied to this good. The old icon is removed first. |  | `he_StartHandlungSearch` `d2_AddElementToWindow` | `0x0059595f` |
| 7 | Icon 0x4fc | refresh |  | No icon | No action with pending amounts is tied to this good. The icon is removed and the progress value reset. |  |  | `0x00595812` |
| 8 | Icon 0x50b | refresh | `has_action && action_kind == 4 && in_open_hours && !held` | Icon 0x4fc | The order for this good is being worked on right now. The old icon is removed first. |  | `he_StartHandlungSearch` `gm_GetSeason` `d2_AddElementToWindow` | `0x00595945` |
| 9 | Icon 0x50b | refresh | `has_action && action_kind == 4` | Icon 0x50b | The order exists but work is stopped, because the workshop is closed for the night or the order is held. The icon is already right and is kept. |  | `he_StartHandlungSearch` `d2_AddElementToWindow` | `0x00595954` |
| 10 | Icon 0x50b | refresh | `has_action && action_kind == 3` | Icon 0x50c | A type 3 action is tied to this good. The old icon is removed first. |  | `he_StartHandlungSearch` `d2_AddElementToWindow` | `0x0059595f` |
| 11 | Icon 0x50b | refresh |  | No icon | No action with pending amounts is tied to this good. The icon is removed and the progress value reset. |  |  | `0x00595812` |
| 12 | Icon 0x50c | refresh | `has_action && action_kind == 4 && in_open_hours && !held` | Icon 0x4fc | The order for this good is being worked on right now. The old icon is removed first. |  | `he_StartHandlungSearch` `gm_GetSeason` `d2_AddElementToWindow` | `0x00595945` |
| 13 | Icon 0x50c | refresh | `has_action && action_kind == 4` | Icon 0x50b | The order exists but work is stopped, because the workshop is closed for the night or the order is held. The old icon is removed first. |  | `he_StartHandlungSearch` `d2_AddElementToWindow` | `0x00595954` |
| 14 | Icon 0x50c | refresh | `has_action && action_kind == 3` | Icon 0x50c | A type 3 action is tied to this good. The icon is already right and is kept. |  | `he_StartHandlungSearch` `d2_AddElementToWindow` | `0x0059595f` |
| 15 | Icon 0x50c | refresh |  | No icon | No action with pending amounts is tied to this good. The icon is removed and the progress value reset. |  |  | `0x00595812` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | Row refresh in d2_RenderProduktionStockRows | The stock list is redrawn, once per row. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_action` | input | bool | 0 |  | An action of type 4 or 3 for the building has field +0xac equal to the row's good and a nonzero amount in +0x14 or +0x18. The type 4 search runs first (0x005957a6); the type 3 search runs only when no type 4 action names the good (0x005957e2). A type 4 match with both amounts zero leads to no icon even if a type 3 action exists (0x005958ee). |
| `action_kind` | input | int | 4 | 3 = type 3, 4 = type 4 | Kind byte of the action tied to the row's good: 4 or 3. The game names of both kinds are not in the code. |
| `in_open_hours` | input | bool | 1 |  | The game hour lies between gm_BuildingOpenHours and gm_BuildingCloseHours for the season. |
| `held` | input | bool | 0 |  | The action's field +0xc8 is nonzero. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RenderProduktionStockRows` | native disassembly | RELOC | GOLDTL `0x00595330` | [`d2_RenderProduktionStockRows.c`](../../../../src/Develop/Units/d2.v1/d2_RenderProduktionStockRows.c) |

## Notes

- Read from GOLDTL native code and in agreement with the C body: the two action searches at 0x005957a6 to 0x00595810, the amount test at 0x005958e2, the opening hours test at 0x005958f4 to 0x00595933 (open hour <= hour < close hour), icon 0x4fc at 0x00595945, 0x50b at 0x00595954, 0x50c at 0x0059595f, the compare of the existing icon's resource id and its removal at 0x0059597d to 0x0059598c, the add at 0x005959ac, the progress writes at 0x005959c8 to 0x00595a2b and the no icon path at 0x00595812 to 0x00595856. Row layout, slot icons and texts of the same function belong to other machines.
- An action of another kind than 3 or 4 would add an icon with resource id 0 (d2_RenderProduktionStockRows:140). The two searches only return types 4 and 3, so this is not modeled.
- Progress: type 4 uses 1 - f_b4 / f_b8, type 3 uses 1 - f_b0 / f_b4 (d2_RenderProduktionStockRows:163-169).
- The slot states of the same list are documented by another machine (ui-d2-produktion-stock-slot).
