# Building filter search iterator

Generated from [`data/game-core/gm-gebaeude-filter-search.json`](../../data/game-core/gm-gebaeude-filter-search.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md)

One global iterator over the 0x100 building records. gm_StartFilteredEntitySearch resets the filter globals, parses tagged arguments and returns the first match. gm_FindNextFilteredEntity returns each further match. A new start overwrites a running search.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-gebaeude-filter-search)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 14 | `gm_FilterCursor, gm_FilterAtStart, gm_FilterSearchCount` |

Reviewed: a second reader compared every transition with the code.

![Building filter search iterator](../../svg/game-core/gm-gebaeude-filter-search.svg)

```mermaid
stateDiagram-v2
    state "No search" as s0
    state "Filters set, first step pending" as s1
    state "Match returned" as s2
    state "Cursor past the table" as s3
    state "Cursor null" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: start [!has_table]
    s2 --> s2: start [!has_table]
    s3 --> s3: start [!has_table]
    s4 --> s4: start [!has_table]
    any_state --> s1: start
    s1 --> s2: [scan == 0]
    s1 --> s4: [scan == 1]
    s1 --> s3: [scan == 2]
    s2 --> s2: next [count ＞ 0x100]
    s2 --> s2: next [scan == 0]
    s2 --> s4: next [scan == 1]
    s2 --> s3: next
    s3 --> s3: next
    s0 --> s0: next [!has_table]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No search |  | initial | No building search has been started since program start. |  |
| Filters set, first step pending |  | choice | The search conditions are set and the first building is about to be tested. gm_FilterAtStart = 1, count 0, cursor at the first record. | [Building filter tag dispatcher](gm-gebaeude-filter-args.md) |
| Match returned |  | normal | The cursor points at the returned record. |  |
| Cursor past the table |  | normal | Returned 0 because no used record was left. The cursor stays at or beyond the end, so further calls return 0. |  |
| Cursor null |  | normal | Used records were left but none matched: gm_FilterCursor = 0 and 0 is returned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No search | start | `!has_table` | No search | Without world tables there are no buildings to search. | `ret = 0` |  | `gm_StartFilteredEntitySearch:6` |
| 1 | Match returned | start | `!has_table` | Match returned | Without world tables there are no buildings to search. | `ret = 0` |  | `gm_StartFilteredEntitySearch:6` |
| 2 | Cursor past the table | start | `!has_table` | Cursor past the table | Without world tables there are no buildings to search. | `ret = 0` |  | `gm_StartFilteredEntitySearch:6` |
| 3 | Cursor null | start | `!has_table` | Cursor null | Without world tables there are no buildings to search. | `ret = 0` |  | `gm_StartFilteredEntitySearch:6` |
| 4 | any state | start |  | Filters set, first step pending | A new search replaces whatever search was running. The filters are set from the arguments. | `at_start = 1`<br>`count = 0` |  | `gm_StartFilteredEntitySearch:16` |
| 5 | Filters set, first step pending | automatic | `scan == 0` | Match returned | The first building that passes the filters is handed to the caller. | `at_start = 0`<br>`count++`<br>`ret = 1` | `gm_FindNextFilteredEntity` | `gm_FindNextFilteredEntity:15` |
| 6 | Filters set, first step pending | automatic | `scan == 1` | Cursor null | Buildings exist but none passes the filters. | `at_start = 0`<br>`count++`<br>`ret = 0` |  | `gm_FindNextFilteredEntity:96` |
| 7 | Filters set, first step pending | automatic | `scan == 2` | Cursor past the table | There are no buildings at all. | `at_start = 0`<br>`ret = 0` |  | `gm_FindNextFilteredEntity:30` |
| 8 | Match returned | next | `count > 0x100` | Match returned | Guard against endless walks. The cursor is not touched. | `ret = 0` |  | `gm_FindNextFilteredEntity:12` |
| 9 | Match returned | next | `scan == 0` | Match returned | The next matching building is handed to the caller. | `count++`<br>`ret = 1` |  | `gm_FindNextFilteredEntity:25` |
| 10 | Match returned | next | `scan == 1` | Cursor null | The remaining buildings do not pass the filters, the walk is over. | `count++`<br>`ret = 0` |  | `gm_FindNextFilteredEntity:96` |
| 11 | Match returned | next |  | Cursor past the table | No buildings are left, the walk is over. | `ret = 0` |  | `gm_FindNextFilteredEntity:30` |
| 12 | Cursor past the table | next |  | Cursor past the table | The search is over and finds no further building. | `ret = 0` |  | `gm_FindNextFilteredEntity:30` |
| 13 | No search | next | `!has_table` | No search | Without world tables the call returns nothing. | `ret = 0` |  | `gm_FindNextFilteredEntity:9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_StartFilteredEntitySearch(n, tags...) | Some game code begins a walk over buildings, for example over all buildings of a dynasty. |
| `next` | gm_FindNextFilteredEntity() | The same code asks for the next building of the walk. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_table` | input | bool | 1 |  | lpGebaeudePROT is loaded. |
| `scan` | input | int | 0 | 0 = a used record that matches, 1 = used records but none matches, 2 = no used record left | What the scan from the cursor finds. |
| `at_start` | internal | bool | 0 |  | gm_FilterAtStart. |
| `count` | internal | int | 0 |  | gm_FilterSearchCount: records tested since start. |
| `ret` | output | bool | 0 |  | 1 when a building pointer is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_StartFilteredEntitySearch` | C source | RELOC | GOLDTL `0x00503fe0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_FindNextFilteredEntity` | C source | RELOC | GOLDTL `0x00503e80` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [Building filter tag dispatcher](gm-gebaeude-filter-args.md): gm_StartFilteredEntitySearch reads arg_count tagged arguments. Each tag selects one filter global. Tags 0 to 5 consume one more argument word.

## Notes

- A next call in the no-match state is not guarded: the cursor is 0, the function adds 0xa9 and reads that address. Every caller in spiel.c stops at the first null result, so the path is not taken there. No transition is modelled for it.
- The same applies to next in the idle state with tables loaded, which the model leaves out.
- count is incremented once per record tested, the model counts once per call.
- Match rule per record: allow-any flag, prototype index (0xff = off), building id (-1 = off), owner slot +0x25 (0x7fff = off), slot +0x27 (0x7fff = off). A failed test ends the record. The category test (0xff = off) overwrites the match flag.
