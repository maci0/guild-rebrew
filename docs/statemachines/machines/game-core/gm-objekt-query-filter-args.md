# gm_QueryEntities filter tag dispatcher

Generated from [`data/game-core/gm-objekt-query-filter-args.json`](../../data/game-core/gm-objekt-query-filter-args.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Objekt (object) record lifecycle](gm-objekt-lifecycle.md) / [gm_QueryEntities object query iterator](gm-objekt-query-iterator.md)

gm_QueryEntities reads arg_count tagged arguments from its variable argument list. Each tag byte selects one filter global. Tags 0, 1, 3 and 4 consume one more argument word as the value.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-objekt-query-filter-args)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 10 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![gm_QueryEntities filter tag dispatcher](../../svg/game-core/gm-objekt-query-filter-args.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Read tag" as s0
    state "0 Type id" as s1
    state "1 Instance id" as s2
    state "2 No-op" as s3
    state "3 Owner slot" as s4
    state "4 Prototype kind" as s5
    state "5 Allow any" as s6
    state "6 Include children" as s7
    state "7 Scan whole array" as s8
    state "Other tag" as s9
    [*] --> s0
    s0 --> s1: arg [tag == 0]
    s0 --> s2: arg [tag == 1]
    s0 --> s3: arg [tag == 2]
    s0 --> s4: arg [tag == 3]
    s0 --> s5: arg [tag == 4]
    s0 --> s6: arg [tag == 5]
    s0 --> s7: arg [tag == 6]
    s0 --> s8: arg [tag == 7]
    s0 --> s9: arg
    s1 --> s0
    s2 --> s0
    s3 --> s0
    s4 --> s0
    s5 --> s0
    s6 --> s0
    s7 --> s0
    s8 --> s0
    s9 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read tag |  | initial | Before the loop all filters are reset to their off values. |  |
| 0 Type id | `0` | normal | Only objects of one type are wanted, for example the market storage 0x116 or the room container 0xff. |  |
| 1 Instance id | `1` | normal | One specific object is wanted, identified by its instance id. |  |
| 2 No-op | `2` | normal | Tag 2 is accepted and does nothing. |  |
| 3 Owner slot | `3` | normal | Only objects whose owning character slot equals the value are wanted. |  |
| 4 Prototype kind | `4` | normal | Only objects of one prototype kind are wanted, for example kind 9 for the money items summed as treasury or kind 2 for rooms. |  |
| 5 Allow any | `5` | normal | Every object matches unless another filter rejects it. Used to list a whole container. |  |
| 6 Include children | `6` | normal | The search also looks inside the objects it meets, so nested rooms and stores are covered. |  |
| 7 Scan whole array | `7` | normal | The search covers the whole object table, not one container. |  |
| Other tag |  | normal | No case and no default. The tag is skipped without consuming a value. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read tag | arg | `tag == 0` | 0 Type id | The caller restricts the search to one object type. | `id_filter = value & 0xffff` |  | `SERVER.gm_QueryEntities:33` |
| 1 | Read tag | arg | `tag == 1` | 1 Instance id | The caller looks for one object by instance id. | `inst_filter = value` |  | `SERVER.gm_QueryEntities:37` |
| 2 | Read tag | arg | `tag == 2` | 2 No-op | The caller passes the unused tag 2. |  |  | `SERVER.gm_QueryEntities:41` |
| 3 | Read tag | arg | `tag == 3` | 3 Owner slot | The caller restricts the search to one character slot's objects. | `slot_filter = value & 0xffff` |  | `SERVER.gm_QueryEntities:43` |
| 4 | Read tag | arg | `tag == 4` | 4 Prototype kind | The caller restricts the search to one kind of object. | `kind_filter = value & 0xff` |  | `SERVER.gm_QueryEntities:47` |
| 5 | Read tag | arg | `tag == 5` | 5 Allow any | The caller wants everything in the container. | `allow_any = 1` |  | `SERVER.gm_QueryEntities:51` |
| 6 | Read tag | arg | `tag == 6` | 6 Include children | The caller wants nested objects too. | `children = 1` |  | `SERVER.gm_QueryEntities:54` |
| 7 | Read tag | arg | `tag == 7` | 7 Scan whole array | The caller wants to scan all objects in the game. | `scan_array = 1` |  | `SERVER.gm_QueryEntities:57` |
| 8 | Read tag | arg |  | Other tag | The caller passed an unknown search condition (tag above 7), which is ignored. |  |  | `SERVER.gm_QueryEntities:60` |
| 9 | 0 Type id | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:36` |
| 10 | 1 Instance id | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:40` |
| 11 | 2 No-op | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:42` |
| 12 | 3 Owner slot | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:46` |
| 13 | 4 Prototype kind | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:50` |
| 14 | 5 Allow any | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:53` |
| 15 | 6 Include children | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:56` |
| 16 | 7 Scan whole array | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:59` |
| 17 | Other tag | automatic |  | Read tag | Back to the argument loop for the next tag. |  |  | `SERVER.gm_QueryEntities:61` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `arg` | next tagged argument | The next tag in the caller's argument list is read. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tag` | input | int | 0 | 0..8 | Low byte of the next argument. |
| `value` | input | int | 0 |  | The argument word after the tag. |
| `id_filter` | output | int | 32767 |  | gm_ObjectQueryIdFilter: object type id, 0x7fff = off. |
| `inst_filter` | output | int | -1 |  | gm_ObjectQueryOwnerFilter: compared with the record's instance id at +2, -1 = off. |
| `slot_filter` | output | int | 65535 |  | gm_ObjectQueryTypeFilter: compared with gm_GetEntityType(record), the owning character slot index, 0xffff = off. |
| `kind_filter` | output | int | 255 |  | gm_QueryFilterState: prototype kind byte, 0xff = off. |
| `allow_any` | output | bool | 0 |  | gm_ObjectQueryAllowUnfilteredMatch. |
| `children` | output | bool | 0 |  | gm_ObjectQueryIncludeChildren (stored after the loop). |
| `scan_array` | output | bool | 0 |  | gm_ObjectQueryScanArray (stored after the loop). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_QueryEntities` | C source | RELOC | SERVER `0x10016460` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- Tags 6 and 7 together make gm_QueryEntities log 'Invalid Combination of Flags' and return 0 (SERVER.gm_QueryEntities:65). The client branch of gm_QueryEntities in spiel.c parses the same tags and returns 0 without the log.
- Without the object prototype table the function returns 0 before the reset, so the filters of the previous query stay set (SERVER.gm_QueryEntities:8).
