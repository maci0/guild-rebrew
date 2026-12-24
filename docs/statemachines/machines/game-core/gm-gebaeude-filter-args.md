# Building filter tag dispatcher

Generated from [`data/game-core/gm-gebaeude-filter-args.json`](../../data/game-core/gm-gebaeude-filter-args.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md) / [Building filter search iterator](gm-gebaeude-filter-search.md)

gm_StartFilteredEntitySearch reads arg_count tagged arguments. Each tag selects one filter global. Tags 0 to 5 consume one more argument word.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-gebaeude-filter-args)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 9 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Building filter tag dispatcher](../../svg/game-core/gm-gebaeude-filter-args.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Read tag" as s0
    state "0 Prototype index" as s1
    state "1 Building id" as s2
    state "2 Text" as s3
    state "3 Owner slot" as s4
    state "4 Slot" as s5
    state "5 Category" as s6
    state "6 Allow any" as s7
    state "default" as s8
    [*] --> s0
    s0 --> s1: arg [tag == 0]
    s0 --> s2: arg [tag == 1]
    s0 --> s3: arg [tag == 2]
    s0 --> s4: arg [tag == 3]
    s0 --> s5: arg [tag == 4]
    s0 --> s6: arg [tag == 5]
    s0 --> s7: arg [tag == 6]
    s0 --> s8: arg
    s1 --> s0
    s2 --> s0
    s3 --> s0
    s4 --> s0
    s5 --> s0
    s6 --> s0
    s7 --> s0
    s8 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read tag |  | initial | Before the loop all filters are reset to their off values and gm_FilterTextDest is set to 0. |  |
| 0 Prototype index | `0` | normal | Only buildings of one prototype are wanted, for example all buildings of type 0x47. |  |
| 1 Building id | `1` | normal | One specific building is wanted, identified by its id. |  |
| 2 Text | `2` | normal | strcpy of the argument string to gm_FilterTextDest, which was just set to 0. |  |
| 3 Owner slot | `3` | normal | Only buildings with a given value in the owner field (+0x25) are wanted. |  |
| 4 Slot | `4` | normal | Only buildings bound to a given character slot (+0x27) are wanted, for example all buildings of one dynasty. |  |
| 5 Category | `5` | normal | Only buildings of one prototype category are wanted, for example category 0xa for the market or 1 for houses. |  |
| 6 Allow any | `6` | normal | Every used building matches unless another filter rejects it. |  |
| default |  | normal | An unknown tag changes nothing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read tag | arg | `tag == 0` | 0 Prototype index | The caller restricts the search to one building prototype. | `f_type = value & 0xff` |  | `gm_StartFilteredEntitySearch:29` |
| 1 | Read tag | arg | `tag == 1` | 1 Building id | The caller looks for one building by id. | `f_id = value` |  | `gm_StartFilteredEntitySearch:33` |
| 2 | Read tag | arg | `tag == 2` | 2 Text | The caller passes a text. As written the copy targets a null pointer, so this tag is unusable. |  |  | `gm_StartFilteredEntitySearch:37` |
| 3 | Read tag | arg | `tag == 3` | 3 Owner slot | The caller restricts the search by the owner field. | `f_owner = value & 0xffff` |  | `gm_StartFilteredEntitySearch:41` |
| 4 | Read tag | arg | `tag == 4` | 4 Slot | The caller restricts the search to one character slot's buildings. | `f_slot = value & 0xffff` |  | `gm_StartFilteredEntitySearch:45` |
| 5 | Read tag | arg | `tag == 5` | 5 Category | The caller restricts the search to one building category. | `f_cat = value & 0xff` |  | `gm_StartFilteredEntitySearch:49` |
| 6 | Read tag | arg | `tag == 6` | 6 Allow any | The caller wants all buildings. | `allow_any = 1` |  | `gm_StartFilteredEntitySearch:53` |
| 7 | Read tag | arg |  | default | The caller passed an unknown search condition (tag above 6), which is ignored. |  |  | `gm_StartFilteredEntitySearch:56` |
| 8 | 0 Prototype index | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `gm_StartFilteredEntitySearch:32` |
| 9 | 1 Building id | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `gm_StartFilteredEntitySearch:36` |
| 10 | 2 Text | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `gm_StartFilteredEntitySearch:40` |
| 11 | 3 Owner slot | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `gm_StartFilteredEntitySearch:44` |
| 12 | 4 Slot | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `gm_StartFilteredEntitySearch:48` |
| 13 | 5 Category | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `gm_StartFilteredEntitySearch:52` |
| 14 | 6 Allow any | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `gm_StartFilteredEntitySearch:55` |
| 15 | default | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `gm_StartFilteredEntitySearch:57` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `arg` | next tagged argument | The next tag in the caller's argument list is read. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tag` | input | int | 0 | 0..7 | Low byte of the next argument. |
| `value` | input | int | 0 |  | The argument word after the tag. |
| `f_type` | output | int | 255 |  | gm_FilterBuildingType: prototype index, 0xff = off. |
| `f_id` | output | int | -1 |  | gm_FilterBuildingId: building id at +1, -1 = off. |
| `f_owner` | output | int | 32767 |  | gm_FilterOwnerSlot: field +0x25, 0x7fff = off. |
| `f_slot` | output | int | 32767 |  | gm_FilterBuildingSlot: field +0x27, 0x7fff = off. |
| `f_cat` | output | int | 255 |  | gm_FilterBuildingCategory: prototype category byte, 0xff = off. |
| `allow_any` | output | bool | 0 |  | gm_FilterAllowAny. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_StartFilteredEntitySearch` | C source | RELOC | GOLDTL `0x00503fe0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- Tag 2 would copy through a null pointer as written. No caller in spiel.c or sim.c passes tag 2.
- When the building prototype table (g_entity_type_table) is not loaded the function returns 0 before the reset, so the filters of the previous search stay set (gm_StartFilteredEntitySearch:5).
