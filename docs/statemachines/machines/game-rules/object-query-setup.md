# Object query filter setup

Generated from [`data/game-rules/object-query-setup.json`](../../data/game-rules/object-query-setup.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

gm_QueryEntities starts a search through an object list (inventory, room contents, the global instance table). Its variable arguments are filter opcodes that set the global query filters; the search itself is then stepped with gm_NextEntityQueryMatch.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/object-query-setup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 5 | 11 | `gm_QueryActive, gm_QueryCursor` |

Reviewed: a second reader compared every transition with the code.

![Object query filter setup](../../svg/game-rules/object-query-setup.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No query" as s0
    state "Reading filters" as s1
    state "Pick the list" as s2
    state "Query running" as s3
    state "No result" as s4
    [*] --> s0
    s0 --> s1: query [tables_loaded]
    s0 --> s4: query
    s3 --> s1: query [tables_loaded]
    s4 --> s1: query [tables_loaded]
    s1 --> s1: arg [args_left ＞ 0 && op == 7]
    s1 --> s1: arg [args_left ＞ 0 && op == 6]
    s1 --> s1: arg [args_left ＞ 0]
    s1 --> s2: arg
    s2 --> s4: [flag1 && flag2]
    s2 --> s3: [flag1 || has_list]
    s2 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No query |  | initial | No query is being set up. An earlier cursor may still be in use by its caller. |  |
| Reading filters |  | normal | Filters are reset to "match all" and the opcodes are applied one by one. |  |
| Pick the list |  | choice | The list to search is the given container or, with flag 1, the global instance table. |  |
| Query running |  | normal | The cursor is set and the first match (or null) was returned. gm_NextEntityQueryMatch continues from here. |  |
| No result |  | normal | Null was returned: tables missing, no container, or the invalid flag pair 6 with 7. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No query | query | `tables_loaded` | Reading filters | A new query starts: max id 0x7fff, any owner, any type, any state, no flags. | `flag1 = 0`<br>`flag2 = 0`<br>`active = 1` |  | `gm_QueryEntities.c:43` |
| 1 | No query | query |  | No result | The object tables are not loaded yet. Nothing is changed and null is returned. |  |  | `gm_QueryEntities.c:29` |
| 2 | Query running | query | `tables_loaded` | Reading filters | A new query replaces the running one. Queries do not nest: there is one global cursor. | `flag1 = 0`<br>`flag2 = 0` |  | `gm_QueryEntities.c:43` |
| 3 | No result | query | `tables_loaded` | Reading filters | The game looks for an object again after a search without result. All filters are reset. | `flag1 = 0`<br>`flag2 = 0`<br>`active = 1` |  | `gm_QueryEntities.c:43` |
| 4 | Reading filters | arg | `args_left > 0 && op == 7` | Reading filters | Opcode 7: search all object instances instead of one container. | `flag1 = 1`<br>`args_left--` |  | `gm_QueryEntities.c:78` |
| 5 | Reading filters | arg | `args_left > 0 && op == 6` | Reading filters | Opcode 6: the search also descends into the contents of each object it visits (list at +0x14). | `flag2 = 1`<br>`args_left--` |  | `gm_QueryEntities.c:75` |
| 6 | Reading filters | arg | `args_left > 0` | Reading filters | Opcodes 0, 1, 3 and 4 take a value (type id, owner, type word, state); 5 makes objects match by default so that only the set filters can reject them; 2 does nothing. | `args_left--` |  | `gm_QueryEntities.c:53` |
| 7 | Reading filters | arg |  | Pick the list | It is now known what kind of object is wanted. All filter arguments are read, and the list to search is chosen next. |  |  | `gm_QueryEntities.c:85` |
| 8 | Pick the list | automatic | `flag1 && flag2` | No result | Flags 1 and 2 together are invalid, since the array scan cannot descend into contents. This build returns null silently where the server build logs a message; gm_QueryActive stays 1 and the cursor keeps its old value. |  |  | `gm_QueryEntities.c:89` |
| 9 | Pick the list | automatic | `flag1 \|\| has_list` | Query running | The cursor is set to the list (the global instance table for flag 1) and gm_NextEntityQueryMatch fetches the first match, which may be null when nothing matches. | `active = 0` | `gm_NextEntityQueryMatch` | `gm_QueryEntities.c:102` |
| 10 | Pick the list | automatic |  | No result | Nothing can be found, because the caller named no container to search in. gm_QueryActive stays 1. |  |  | `gm_QueryEntities.c:97` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `query` | gm_QueryEntities(container, n, ...) | Any code that needs objects of a kind: timed objects, market goods, graves. |
| `arg` | Read one filter argument | The loop over the variable arguments. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tables_loaded` | input | bool | 1 |  | lpObjektePROT is loaded. |
| `args_left` | internal | int | 1 | 0..8 | Filter arguments still to read. |
| `op` | input | int | 0 | 0 = object type id (max id), 1 = owner id, 2 = no operation, 3 = type word, 4 = state byte, 5 = flag 3: every object matches unless a filter rejects it, 6 = flag 2: also descend into the contents of contained objects, 7 = flag 1: scan the global instance table as an array | Next filter opcode. |
| `flag1` | internal | bool | 0 |  | Opcode 7 was given (gm_QueryFilterFlag1, the byte the server build names gm_ObjectQueryScanArray): the search walks lpObjekteINST in 0x43-byte steps instead of following the +0x3f next links. |
| `flag2` | internal | bool | 0 |  | Opcode 6 was given (gm_QueryFilterFlag2, server name gm_ObjectQueryIncludeChildren): the search also pushes and visits the list at +0x14 of each object, so contents of contained objects are found. |
| `has_list` | input | bool | 1 |  | The container argument is not null. |
| `active` | output | bool | 0 |  | gm_QueryActive, the first-call flag of the query. gm_QueryEntities sets it to 1 once the object tables exist; gm_NextEntityQueryMatch clears it on its first call with a non-null cursor. It stays 1 when gm_QueryEntities returns null after the filters were read. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_QueryEntities` | C source | RELOC | GOLDTL `0x00502cd0` | [`gm_QueryEntities.c`](../../../../src/Develop/DieGildeAddOn/game/gm_QueryEntities.c) |

## Notes

- Callers in this file set use opcode 0 with a type id (market goods), 5 alone (timed objects in use), 7 with 4 and state 0x1d (graves), 4 with state 0x11 and 0 with 0xff.
- The flag meanings come from gm_NextEntityQueryMatch (spiel.c, GoldTL 0x00502850 RELOC), whose server names for the three bytes are gm_ObjectQueryScanArray, gm_ObjectQueryIncludeChildren and gm_ObjectQueryAllowUnfilteredMatch (same order as gm_QueryFilterFlag1, 2, 3 in rebrew-data.toml).
- This is the T&L build of gm_ff_Objekt (server 0x10016460).
