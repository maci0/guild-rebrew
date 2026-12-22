# Produktion slot tile elements

Generated from [`data/ui/ui-d2-produktion-slot-tile.json`](../../data/ui/ui-d2-produktion-slot-tile.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Lifetime of the GUI elements of one stock tile in the Produktion (production) and trade grids. While the slot holds an item type the missing elements are created and refreshed; when the type is 0 every element is destroyed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-produktion-slot-tile)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 3 | `r->item_type_id, r->icon, r->title` |

Reviewed: a second reader compared every transition with the code.

![Produktion slot tile elements](../../svg/ui/ui-d2-produktion-slot-tile.svg)

```mermaid
stateDiagram-v2
    state "No elements (ids -1)" as s0
    state "Tile elements exist" as s1
    [*] --> s0
    s0 --> s1: refresh [item]
    s1 --> s1: refresh [item]
    s1 --> s0: refresh [!item]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No elements (ids -1) | `-1` | initial | All element ids of the tile are -1 and nothing is drawn. |  |
| Tile elements exist |  | normal | Each element is created only while its id is -1, so later refreshes reuse them. The icon's progress field shows a running Handlung (kinds 4 and 3) for the item. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No elements (ids -1) | refresh | `item` | Tile elements exist | The slot has an item type: create gauge, icon, badge and price labels as the mode asks. | `gauge = 1`<br>`icon = make_icon ? 2 : 1`<br>`badge = (mode & 1) ? 0x747 : ((mode & 2) ? 0x746 : 0)`<br>`price_a = (mode & 2) != 0`<br>`price_b = (mode & 1) != 0` | `d2_AddWindowValueGauge` `d2_AddWindowField` `d2_AddElementToWindow` `d2_ShowTxt` | `d2_UpdateProduktionSlotTile.c:124` |
| 1 | Tile elements exist | refresh | `item` | Tile elements exist | Refresh prices, amount range, progress and positions. Create any element still missing. | `badge = badge ? badge : ((mode & 1) ? 0x747 : ((mode & 2) ? 0x746 : 0))`<br>`price_a \|= (mode & 2) != 0`<br>`price_b \|= (mode & 1) != 0` | `d2_SetLabelText` `d2_SetElementValue` `d2_PositionControl` `he_StartHandlungSearch` | `d2_UpdateProduktionSlotTile.c:164` |
| 2 | Tile elements exist | refresh | `!item` | No elements (ids -1) | The slot lost its item type: destroy every element and close the extra window. | `gauge = 0`<br>`icon = 0`<br>`badge = 0`<br>`price_a = 0`<br>`price_b = 0` | `d2_DestroyElement` `d2_CloseWindow` | `d2_UpdateProduktionSlotTile.c:276` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateProduktionSlotTile() | Called per tile by d2_DrawProduktionSlotGrid, d2_LayoutProduktionSlotGrid and d2_RefreshWorkshopInventoryGrids. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `item` | input | bool | 0 |  | r->item_type_id != 0 (see ui-d2-produktion-stock-slot). |
| `make_icon` | input | bool | 0 |  | Argument 4: build the icon as an input field (amount selector) instead of a plain image. |
| `mode` | input | int | 3 | 0..3 | Argument 5 (flag byte). Mask 1 adds the 0x747 badge and the second price, mask 2 the first price and, when mask 1 is clear, the 0x746 badge. |
| `gauge` | output | bool | 0 |  | Fill gauge r->title exists (resource 0x6a, range 0 to 100 at creation). |
| `icon` | output | int | 0 | 0 = none, 1 = image, 2 = input field | Item icon r->icon. |
| `badge` | output | int | 0 |  | Resource of the badge r->icon2, 0 when absent. |
| `price_a` | output | bool | 0 |  | Price label r->text1 exists. |
| `price_b` | output | bool | 0 |  | Price label r->text2 exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateProduktionSlotTile` | C source | RELOC | GOLDTL `0x00596d70` | [`d2_UpdateProduktionSlotTile.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateProduktionSlotTile.c) |

## Notes

- The icon kind is fixed at creation. A later refresh with another make_icon value keeps the existing element but still runs the branch for the new value (lines 220 to 249).
- First price (mode mask 2): season price of the item times 1.1 when the building prototype's first byte is 0x0a, times the float at building+0x49 otherwise, and the price of town building+0x65 when the building type is 0x47. Second price (mode mask 1): season price times 0.9, or the same town price for type 0x47.
- Input field tiles clamp the selected amount to r->item_quantity and limit the range to quantity minus r->f2c unless d2_SelectedEntityUiFlags has mask 0x200. For both icon kinds, control field +0x60 is 1 when the quantity is 0.
- GOLD uses d2_AddWindowValueGauge, d2_DestroyElement and the 0x3c4 window stride for the same steps. GOLD has no row in functions.tsv; GOLDTL and GOLDDETL are RELOC.
