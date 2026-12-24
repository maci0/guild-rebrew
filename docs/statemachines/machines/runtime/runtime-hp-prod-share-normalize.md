# Workshop production share update

Generated from [`data/runtime/runtime-hp-prod-share-normalize.json`](../../data/runtime/runtime-hp-prod-share-normalize.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

hp_UpdateProdSetting keeps the production plan of a building valid. A plan holds up to seven goods, each with a share in percent. The function adds goods the building can make that are missing from the plan and then shifts the shares one percent at a time until they add up to 100. The file sits under Units/m_alloc by address, it is production planning code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-hp-prod-share-normalize)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Workshop production share update](../../svg/runtime/runtime-hp-prod-share-normalize.svg)

```mermaid
stateDiagram-v2
    state "Plan at rest" as s0
    state "Add missing goods" as s1
    state "Check the sum" as s2
    state "Shift shares" as s3
    [*] --> s0
    s0 --> s0: update [!known_building]
    s0 --> s1: update
    s1 --> s2
    s2 --> s0: [total == 100]
    s2 --> s0: [goods == 0]
    s2 --> s3
    s3 --> s2: pass [total ＞ 100]
    s3 --> s2: pass
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Plan at rest |  | initial | The plan is stored in the building's entry of hp_ProdEntryList and guides what the workshop makes. |  |
| Add missing goods |  | choice | Every good of the building type that the plan lacks takes a free entry, as long as there is one. |  |
| Check the sum |  | choice | The shares of all used entries are added up. A valid plan has exactly 100 percent. |  |
| Shift shares |  | normal | The plan is off by some percent. Entry after entry gives up or gains one percent so the correction is spread evenly. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Plan at rest | update | `!known_building` | Plan at rest | The building type makes no goods, so there is no plan to maintain. | `added = 0` |  | `hp_UpdateProdSetting.c:61` |
| 1 | Plan at rest | update |  | Add missing goods | The list of goods for this building type is compared with the plan. | `added = min(missing_goods, 7 - goods)` | `hp_LookupProdEntry` | `hp_UpdateProdSetting.c:63` |
| 2 | Add missing goods | automatic |  | Check the sum | Each new good starts with a share of 14 percent, one seventh of the whole. Goods beyond seven entries are left out. | `goods += added`<br>`total += added * 14` |  | `hp_UpdateProdSetting.c:77` |
| 3 | Check the sum | automatic | `total == 100` | Plan at rest | The shares already add up and the plan stays as it is. |  |  | `hp_UpdateProdSetting.c:92` |
| 4 | Check the sum | automatic | `goods == 0` | Plan at rest | The plan is empty, so there is no share to adjust. |  |  | `hp_UpdateProdSetting.c:103` |
| 5 | Check the sum | automatic |  | Shift shares | The shares are above or below 100 percent. |  |  | `hp_UpdateProdSetting.c:95` |
| 6 | Shift shares | pass | `total > 100` | Check the sum | Too much is planned: each good loses one percent until the sum fits. | `total -= min(goods, total - 100)` |  | `hp_UpdateProdSetting.c:107` |
| 7 | Shift shares | pass |  | Check the sum | Too little is planned: each good gains one percent until the sum fits. | `total += min(goods, 100 - total)` |  | `hp_UpdateProdSetting.c:107` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | hp_UpdateProdSetting(building, setting) | A plan was just created for a building, or hp_SyncProdSetting refreshes it after the building changed. |
| `pass` | One round over the plan | The adjustment loop visits all seven plan entries once. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `known_building` | input | bool | 1 |  | hp_LookupProdEntry finds the building type (the first byte of the building record) in the special table (types 0x1e, 0x1f, 0x20) or in the recipe table with 37 rows. |
| `missing_goods` | input | int | 3 | 0..10 | Goods the building type can make that are not in the plan yet. The type table lists up to 10. |
| `goods` | internal | int | 0 | 0..7 | Plan entries in use, of seven. Kept between calls. |
| `total` | internal | int | 0 |  | Sum of all shares in percent. Kept between calls through the plan. |
| `added` | output | int | 0 |  | Goods added to the plan by this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hp_UpdateProdSetting` | C source | RELOC | GOLDTL `0x005b1980` | [`hp_UpdateProdSetting.c`](../../../../src/Develop/DieGildeAddOn/game/hp_UpdateProdSetting.c) |
| `hp_LookupProdEntry` | C source | RELOC | GOLDTL `0x005b1aa0` | [`hp_UpdateProdSetting.c`](../../../../src/Develop/DieGildeAddOn/game/hp_UpdateProdSetting.c) |

## Notes

- In the code the whole adjustment runs inside one call. The model uses one pass event per round over the plan.
- A share never leaves the range 0 to 100 (hp_UpdateProdSetting.c:105). The model ignores that an entry at the limit is skipped in its round.
- The loop does not look at the is_locked byte of a plan entry.
- Goods that the building type cannot make any more are not removed from the plan.
- ls_FreeProdNodes in the same file frees the list of plans recursively and has no state of its own.
