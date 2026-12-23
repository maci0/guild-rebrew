# Richest person cache

Generated from [`data/game-rules/richest-person-cache.json`](../../data/game-rules/richest-person-cache.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

gm_FindRichestEntity keeps the richest living person in a cached record pointer with the year it was computed and that person's wealth. It rescans all 768 entity slots only when the year has advanced or the cached person is gone, so the turn start, the sermon collection and the chain statistics all see the same person within one year.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/richest-person-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `RICHEST_CACHE (GOLDTL 0x773d5c)` |

Reviewed: a second reader compared every transition with the code.

![Richest person cache](../../svg/game-rules/richest-person-cache.svg)

```mermaid
stateDiagram-v2
    state "No cached person" as s0
    state "Richest person cached" as s1
    [*] --> s0
    s0 --> s1: query [candidate_found]
    s0 --> s0: query [!candidate_found]
    s1 --> s1: query [cache_year ≥ year && cached_valid]
    s1 --> s1: query [(cache_year ＜ year || !cached_valid) && candida…]
    s1 --> s0: query [(cache_year ＜ year || !cached_valid) && !candid…]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No cached person | `0` | initial | Nobody is cached: at game start, or after a scan that found no living person. |  |
| Richest person cached | `record pointer` | normal | The cache points at the entity record of the richest living person found in the scan of cache_year. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No cached person | query | `candidate_found` | Richest person cached | A scan over all persons picks the one with the highest wealth; the caller gets that person and the wealth. | `cache_year = year`<br>`cache_value = best_wealth`<br>returns `1` | `gm_CalcPersonWealth` | `0x004fd431` |
| 1 | No cached person | query | `!candidate_found` | No cached person | No living person qualifies: the caller gets id -1 and the fallback wealth 0xc80. | `cache_year = year`<br>`cache_value = 0xc80`<br>returns `0` |  | `0x004fd4ba` |
| 2 | Richest person cached | query | `cache_year >= year && cached_valid` | Richest person cached | Within the same year the cached person and wealth are returned without a new scan, even if fortunes have changed. | returns `1` |  | `0x004fd498` |
| 3 | Richest person cached | query | `(cache_year < year \|\| !cached_valid) && candidate_found` | Richest person cached | A new year, or the death or removal of the cached person, forces a rescan. | `cache_year = year`<br>`cache_value = best_wealth`<br>returns `1` | `gm_CalcPersonWealth` | `0x004fd41b` |
| 4 | Richest person cached | query | `(cache_year < year \|\| !cached_valid) && !candidate_found` | No cached person | The rescan finds nobody, so the cache is cleared. | `cache_year = year`<br>`cache_value = 0xc80`<br>returns `0` |  | `0x004fd4ba` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `query` | gm_FindRichestEntity(&id, &value) | Called at the start of a player turn (gm_BeginPlayerTurn.c:255), by the sermon collection (gm_ApplyPredigtCollection.c:43), by gm_RefreshEntityChainStats and by spiel_client_004ac.c. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cache_year` | internal | int | 0 |  | RICHEST_CACHE_YEAR (GOLDTL 0x69643c): the game year (gm_GameTime first field) of the last scan. |
| `cache_value` | output | int | 0 |  | RICHEST_CACHE_VALUE (GOLDTL 0x696440): wealth of the cached person from gm_CalcPersonWealth, or 0xc80 when the last scan found nobody. |
| `year` | input | int | 0 |  | Current game year, the first field of gm_GameTime. |
| `cached_valid` | input | bool | 1 |  | The cached record still holds a used slot (id not 0xffff) and its byte +8 is nonzero. Only the slot is checked, so a slot reused by another person passes. |
| `best_wealth` | input | int | 0 |  | Highest gm_CalcPersonWealth value found by the scan. |
| `candidate_found` | input | bool | 1 |  | The scan found a used slot with kind byte below 10, byte +8 nonzero and gm_CalcPersonWealth above -100000 (start value 0xfffe7960 at 0x004fd40f). Ties keep the lowest slot index. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_FindRichestEntity` | native disassembly | NEAR_MATCHING | GOLDTL `0x004fd400` | [`gm_FindRichestEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_FindRichestEntity.c) |

## Notes

- The cache globals are written only by this function in the C sources; nothing resets them when a new game or save is loaded, so a fresh game can reuse the previous game's cached pointer until the year check or the validity check fails.
- GOLD and GOLDDETL use the same code with their own addresses (RICHEST_* defines in the file).
