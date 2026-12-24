# gm_QueryEntities object query iterator

Generated from [`data/game-core/gm-objekt-query-iterator.json`](../../data/game-core/gm-objekt-query-iterator.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Objekt (object) record lifecycle](gm-objekt-lifecycle.md)

One global iterator over object records. gm_QueryEntities resets the filter globals, parses the tagged arguments, stores the start cursor and returns the first match. gm_NextEntityQueryMatch returns each further match. A new start overwrites a running query, so nested queries are not possible.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-objekt-query-iterator)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 12 | `gm_QueryCursor, gm_QueryActive` |

Reviewed: a second reader compared every transition with the code.

![gm_QueryEntities object query iterator](../../svg/game-core/gm-objekt-query-iterator.svg)

```mermaid
stateDiagram-v2
    state "No query" as s0
    state "Filters set, first step pending" as s1
    state "Armed on old cursor" as s2
    state "Match returned" as s3
    state "End of walk" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: start [!has_table]
    any_state --> s2: start [scan_array && children]
    any_state --> s2: start [list_empty && !scan_array]
    any_state --> s1: start
    s1 --> s3: [more]
    s1 --> s4: [!more]
    s2 --> s3: next [more]
    s2 --> s4: next [!more]
    s3 --> s3: next [more]
    s3 --> s4: next [!more]
    s4 --> s4: next
    s0 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No query |  | initial | No object search has run yet. gm_QueryCursor is 0 after program start. |  |
| Filters set, first step pending |  | choice | The search conditions are set and the first object is about to be tested. gm_QueryActive = 1, visited count 0, traversal depth 0. | [gm_QueryEntities filter tag dispatcher](gm-objekt-query-filter-args.md) |
| Armed on old cursor |  | normal | Start with an empty list returns 0 before the cursor is written. gm_QueryActive stays 1 and the cursor keeps the value of the previous query. |  |
| Match returned |  | normal | The cursor already points past the returned record. | [Object query traversal stack](gm-objekt-query-traversal.md) |
| End of walk |  | normal | Cursor is 0 (list walk) or the visited count reached gm_ActiveObjectCount (array walk). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | start | `!has_table` | No query | Nothing is written. Shown as idle for simplicity. | `ret = 0` |  | `SERVER.gm_QueryEntities:8` |
| 1 | any state | start | `scan_array && children` | Armed on old cursor | Logs 'gm_ff_Objekt: Invalid Combination of Flags'. Filters are already reset. | `active = 1`<br>`ret = 0` |  | `SERVER.gm_QueryEntities:65` |
| 2 | any state | start | `list_empty && !scan_array` | Armed on old cursor | The container is empty, so there is nothing to find. The old cursor is left in place, which is a quirk of the code. | `active = 1`<br>`ret = 0` |  | `SERVER.gm_QueryEntities:79` |
| 3 | any state | start |  | Filters set, first step pending | With tag 7 the cursor is the base of lpObjekteINST. | `active = 1` |  | `SERVER.gm_QueryEntities:83` |
| 4 | Filters set, first step pending | automatic | `more` | Match returned | The first object that passes the filters is handed to the caller. | `active = 0`<br>`ret = 1` | `gm_NextEntityQueryMatch` | `SERVER.gm_QueryEntities:84` |
| 5 | Filters set, first step pending | automatic | `!more` | End of walk | Nothing in the container passes the filters. | `active = 0`<br>`ret = 0` | `gm_NextEntityQueryMatch` | `SERVER.gm_QueryEntities:84` |
| 6 | Armed on old cursor | next | `more` | Match returned | Continues from the previous query's cursor with the new filters. | `active = 0`<br>`ret = 1` |  | `gm_NextEntityQueryMatch:15` |
| 7 | Armed on old cursor | next | `!more` | End of walk | Nothing passes the filters from the old position on. | `active = 0`<br>`ret = 0` |  | `gm_NextEntityQueryMatch:12` |
| 8 | Match returned | next | `more` | Match returned | The next matching object is handed to the caller. | `ret = 1` |  | `gm_NextEntityQueryMatch:24` |
| 9 | Match returned | next | `!more` | End of walk | No further object matches, the lookup is over. | `ret = 0` |  | `gm_NextEntityQueryMatch:116` |
| 10 | End of walk | next |  | End of walk | The search is over and finds no further object. | `ret = 0` |  | `gm_NextEntityQueryMatch:12` |
| 11 | No query | next |  | No query | No lookup is running, so there is nothing to return. | `ret = 0` |  | `gm_NextEntityQueryMatch:12` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_QueryEntities(list, n, tags...) | Some game code looks something up in an inventory, for example how much of a good a store holds. |
| `next` | gm_NextEntityQueryMatch() | The same code asks for the next object of the lookup. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_table` | input | bool | 1 |  | lpObjektePROT is loaded. |
| `list_empty` | input | bool | 0 |  | The container list head passed in is 0. |
| `scan_array` | input | bool | 0 |  | Tag 7 present: walk the whole instance array instead of a sibling list. |
| `children` | input | bool | 0 |  | Tag 6 present: descend into child lists. |
| `more` | input | bool | 1 |  | A further record passes the filters before the walk ends. |
| `active` | internal | bool | 0 |  | gm_QueryActive: set by start, cleared by the first step. |
| `ret` | output | bool | 0 |  | 1 when a record pointer is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_QueryEntities` | C source | RELOC | SERVER `0x10016460` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_NextEntityQueryMatch` | C source | RELOC | GOLDTL `0x00502850` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_NextQueryItemMatch` | C source | UNKNOWN |  | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [gm_QueryEntities filter tag dispatcher](gm-objekt-query-filter-args.md): gm_QueryEntities reads arg_count tagged arguments from its variable argument list. Each tag byte selects one filter global. Tags 0, 1, 3 and 4 consume one more argument word as the value.
- [Object query traversal stack](gm-objekt-query-traversal.md): In list mode with tag 6 the iterator walks a tree depth first. It keeps a stack of child list heads in gm_ObjectQueryTraversalStack with the depth in gm_ObjectQueryTraversalDepth. The stack is pushed when a record with children is reached and popped when a sibling list ends.

## Notes

- Filter order in gm_NextEntityQueryMatch: allow-any flag, type id (0x7fff = off), instance id (-1 = off), owner slot via gm_GetEntityType (0xffff = off), prototype kind byte (0xff = off). The kind test overwrites the match flag, the other tests can only clear it or set it.
- The visited count is incremented only in array mode. In list mode the walk ends on a null sibling pointer with an empty traversal stack.
- gm_NextQueryItemMatch (gm_NextQueryItemMatch:1) is a second iterator over the same globals that returns on the first match without advancing past it. No target has a row for it, and its comment marks it as discarded by the linker, so it is not modelled as separate transitions.
- gm_QueryEntities: GOLD 0x004ffe90, GOLDDE 0x004ffe90, GOLDTL 0x00502cd0, GOLDDETL 0x004ee060, SERVER 0x10016460 and SERVERDE 0x10014d10. gm_ff_Objekt is its name in the server's log text. The client body was compared line by line with the server body (SERVER.gm_QueryEntities:1): same defaults (0x7fff, -1, 0xffff, 0xff, flags 0), same eight argument codes and the same start through gm_NextEntityQueryMatch. The only difference is that the client returns 0 silently when codes 6 and 7 are combined, where the server first logs 'gm_ff_Objekt: Invalid Combination of Flags'. The globals carry other names on the client (for example gm_QueryResultCount and gm_QueryMatchCount for the visited count and traversal depth).
