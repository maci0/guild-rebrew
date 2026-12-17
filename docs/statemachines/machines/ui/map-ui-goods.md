# Trade and inventory dialogs

Generated from [`data/ui/map-ui-goods.json`](../../data/ui/map-ui-goods.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Trade and inventory dialogs: the 2 machines of this part of the game and what activates them. The player opens a dialog about goods, money or staff, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-goods)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 3 | 4 |  |

![Trade and inventory dialogs](../../svg/ui/map-ui-goods.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Cursor display counter slots" as s1
    state "Goods list row" as s2
    [*] --> s0
    s0 --> s1: to-ui-d2-display-counter-slots
    s1 --> s0: done
    s0 --> s2: to-ui-d2-goods-list-row
    s2 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Cursor display counter slots |  | normal | d2_DisplayCounters holds 6 slots of (resource key, amount) that d2_DrawCursorAndCounters draws next to the mouse cursor: the goods or workers the player has picked up in a trade, equipment or training dialog. A slot is free when its key is -1. | [Cursor display counter slots](ui-d2-display-counter-slots.md) |
| Goods list row |  | normal | One of the 16 rows of the goods list that the money exchange, Geldleihe exchange, money info and player stats dialogs keep for a goods store. | [Goods list row](ui-d2-goods-list-row.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-display-counter-slots |  | Cursor display counter slots | The player opens a dialog about goods, money or staff. |  |  |  |
| 1 | Cursor display counter slots | done |  | View shown | Cursor display counter slots has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-goods-list-row |  | Goods list row | The player opens a dialog about goods, money or staff. |  |  |  |
| 3 | Goods list row | done |  | View shown | Goods list row has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-display-counter-slots` | Cursor display counter slots | The player opens a dialog about goods, money or staff: Cursor display counter slots. |
| `to-ui-d2-goods-list-row` | Goods list row | The player opens a dialog about goods, money or staff: Goods list row. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_AddDisplayCounter` | C source | RELOC | GOLDTL `0x00473690` | [`d2_AddDisplayCounter.c`](../../../../src/Develop/Units/d2.v1/d2_AddDisplayCounter.c) |
| `d2_PopulateInventoryGrid` | C source | RELOC | GOLDTL `0x005a5440` | [`d2_PopulateInventoryGrid.c`](../../../../src/Develop/Units/d2.v1/d2_PopulateInventoryGrid.c) |

## Sub-machines

- [Cursor display counter slots](ui-d2-display-counter-slots.md): d2_DisplayCounters holds 6 slots of (resource key, amount) that d2_DrawCursorAndCounters draws next to the mouse cursor: the goods or workers the player has picked up in a trade, equipment or training dialog. A slot is free when its key is -1. The model follows one key.
- [Goods list row](ui-d2-goods-list-row.md): One of the 16 rows of the goods list that the money exchange, Geldleihe exchange, money info and player stats dialogs keep for a goods store. Each row holds an icon element with an amount slider, a label element, the goods type (key), the amount chosen on the slider and the amount in store. d2_PopulateInventoryGrid claims a free row for every goods type in the store, refreshes the amount and label, frees a row when its goods are gone, and in selection mode lets only one row hold a chosen amount. After any row was claimed or freed d2_LayoutEntityList sorts the rows by name.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
