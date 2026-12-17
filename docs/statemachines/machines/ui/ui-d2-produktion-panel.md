# Produktion panel elements

Generated from [`data/ui/ui-d2-produktion-panel.json`](../../data/ui/ui-d2-produktion-panel.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Lifetime of one product panel in the Produktion (production) dialog. The refresh creates the panel window on first use, adds or removes the progress overlay depending on a running production Handlung (action) and destroys the panels behind the requested count.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-produktion-panel)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 8 | `d2_ProductionPanels[i].element_ids[1]` |

![Produktion panel elements](../../svg/ui/ui-d2-produktion-panel.svg)

```mermaid
stateDiagram-v2
    state "No window (id below 0)" as s0
    state "Panel shown, no production" as s1
    state "Panel shown with progress overlay" as s2
    [*] --> s0
    s0 --> s2: refresh [in_range && active]
    s0 --> s1: refresh [in_range]
    s1 --> s0: refresh [!in_range]
    s1 --> s2: refresh [active]
    s1 --> s1: refresh
    s2 --> s0: refresh [!in_range]
    s2 --> s1: refresh [!active]
    s2 --> s2: refresh
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No window (id below 0) | `-1` | initial | The entry's window id is negative: nothing is drawn for this panel. |  |
| Panel shown, no production |  | normal | Window 0xcd by 0x57 with background 0x749, product icon (0x74a for panel 0, product + 0xdf otherwise), up to four ingredient images and a detail text window. |  |
| Panel shown with progress overlay |  | normal | Element 0x4fd at (0xd, 5). The product icon's progress field +0x1f4 is elapsed minutes over total minutes. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No window (id below 0) | refresh | `in_range && active` | Panel shown with progress overlay | First refresh with a running production: build the panel and add the progress overlay. | `badge = 0x750 + (missing ? 2 : (low ? 1 : 0))` | `d2_CreateChildWindow` `d2_AddElementToWindow` `d2_AddWindowImage` `he_StartHandlungSearch` | `0x00594e84` |
| 1 | No window (id below 0) | refresh | `in_range` | Panel shown, no production | First refresh: build the panel window, product icon, ingredient images and detail window. | `badge = 0x750 + (missing ? 2 : (low ? 1 : 0))` | `d2_CreateChildWindow` `d2_AddElementToWindow` `d2_AddWindowImage` | `0x00594e84` |
| 2 | Panel shown, no production | refresh | `!in_range` | No window (id below 0) | Panel index is past the count: destroy the window and reset all element ids to -1. | `badge = 0` | `d2_DestroyElement` | `0x005952f2` |
| 3 | Panel shown, no production | refresh | `active` | Panel shown with progress overlay | Production started: add the progress overlay 0x4fd and write the progress ratio. | `badge = 0x750 + (missing ? 2 : (low ? 1 : 0))` | `d2_AddElementToWindow` `gm_GetElapsedMinutes` | `0x00595165` |
| 4 | Panel shown, no production | refresh |  | Panel shown, no production | No production: refresh the ingredient overlays, the badge and the text. | `badge = 0x750 + (missing ? 2 : (low ? 1 : 0))` |  | `0x0059510d` |
| 5 | Panel shown with progress overlay | refresh | `!in_range` | No window (id below 0) | Panel index is past the count: destroy the window and reset all element ids to -1. | `badge = 0` | `d2_DestroyElement` | `0x005952f2` |
| 6 | Panel shown with progress overlay | refresh | `!active` | Panel shown, no production | Overlay destroyed, progress field written 0. | `badge = 0x750 + (missing ? 2 : (low ? 1 : 0))` | `d2_DestroyElement` | `0x0059521c` |
| 7 | Panel shown with progress overlay | refresh |  | Panel shown with progress overlay | Production continues: update the progress ratio, the badge and the text. | `badge = 0x750 + (missing ? 2 : (low ? 1 : 0))` | `gm_GetElapsedMinutes` | `0x005951c8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateProduktionPanels() | Called each frame by d2_ShowProductionDialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_range` | input | bool | 1 |  | Panel index is below the panel count argument. |
| `active` | input | bool | 0 |  | A Handlung record was found (kind 9 for panel 0, kind 8 with f_ac == product id for the others) and its f_14 or f_18 is nonzero. |
| `missing` | input | bool | 0 |  | At least one ingredient id is absent from the building stock list. |
| `low` | input | bool | 0 |  | At least one ingredient is in stock below the amount the Objekt prototype asks for. |
| `badge` | output | int | 0 | 0 = no panel, 1872 = 0x750 all ingredients, 1873 = 0x751 too little, 1874 = 0x752 ingredient missing | Overlay sprite of the product icon. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateProduktionPanels` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00594de0` | [`d2_UpdateProduktionPanels.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateProduktionPanels.c) |

## Findings

Native code differs from the recovered C source here.

- d2_UpdateProduktionPanels.c:217-229: the teardown loop of the C body never advances its entry pointer; the native loop adds 0x58 per entry at 0x00595315 and stops at 0x779710 (16 entries from 0x779160).

## Notes

- The C body is SIZE_MISMATCH on GOLDTL and GOLDDETL. All transitions were read from the GOLDTL bytes.
- Teardown writes -1 to the fields +0x2c, +0x30, +0x34, +0x38, +0x3c to +0x48 and +0x4c of each remaining entry whose window id is not negative (0x005952ef to 0x00595312).
- Each ingredient image gets overlay 0x74f (not in stock), 0x74e (too little) or 0x74d (enough). The product badge is 0x750 plus the worst ingredient status.
- The building is d2_VisitedBuilding when set, otherwise d2_InteriorBuilding (0x00594de6). The fourth argument that d2_ShowProductionDialog passes is not read.
- GOLD has no row for this function in functions.tsv.
