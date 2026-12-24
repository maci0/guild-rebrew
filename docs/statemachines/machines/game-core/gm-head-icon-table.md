# Character name table lifecycle

Generated from [`data/game-core/gm-head-icon-table.json`](../../data/game-core/gm-head-icon-table.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Game world tables lifecycle](gm-world-tables-lifecycle.md)

Client only. gm_HeadIconEntries is a heap table of 48-byte name entries with gm_HeadIconCount entries. init_LoadCharacterNames builds it in two passes over the character names file, gm_FreeHeadIconTable releases it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-head-icon-table)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 4 | `gm_HeadIconEntries, gm_HeadIconCount` |

Reviewed: a second reader compared every transition with the code.

![Character name table lifecycle](../../svg/game-core/gm-head-icon-table.svg)

```mermaid
stateDiagram-v2
    state "No table" as s0
    state "Table loaded" as s1
    [*] --> s0
    s0 --> s1: load
    s1 --> s1: load
    s1 --> s1: append
    s1 --> s0: free
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No table |  | initial | No character names are loaded. gm_HeadIconEntries is null. |  |
| Table loaded |  | normal | The name entries are in memory and can be looked up by index. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No table | load |  | Table loaded | Pass 1 counts 0x80-byte reads until feof, then m_alloc(count * 48). Pass 2 resets the count and copies each record into its 48-byte entry. The read that hits the end of the file is counted too, so the table gets one entry more than the file has records, a second copy of the last record. | `count = file_ok ? records + 1 : 0` | `fopen` `fread` `fclose` `m_alloc` | `init_LoadCharacterNames:1` |
| 1 | Table loaded | load |  | Table loaded | The old table is not freed first. | `count = file_ok ? records + 1 : 0` |  | `init_LoadCharacterNames:20` |
| 2 | Table loaded | append |  | Table loaded | Only when the BMP loads and a sprite is created. The entry name is the file name without extension. | `count++` | `d2_ReadBmp24Dimensions` `d2_LoadBmp24Surface` `shp_CreateSpriteFromSurface` `d2_AppendShapeToBank` `m_FreeTracked` `d2_ReleaseSurface` | `sim_LoadBmpShape:20` |
| 3 | Table loaded | free |  | No table | The count global is not reset by this function, the model zeroes it for display. | `count = 0` | `m_FreeTracked` | `gm_FreeHeadIconTable:3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | init_LoadCharacterNames() | The client starts up and reads the list of character names. |
| `append` | sim_LoadBmpShape(path) | Directory walk callback that appends one entry named after a BMP file. |
| `free` | gm_FreeHeadIconTable() | The client shuts the game down and gives the table back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `file_ok` | input | bool | 1 |  | The names file opens. |
| `records` | input | int | 10 | 0.. | Number of complete 0x80-byte records in the file. |
| `count` | output | int | 0 |  | gm_HeadIconCount. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `init_LoadCharacterNames` | C source | RELOC | GOLDTL `0x00500900` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `gm_FreeHeadIconTable` | C source | RELOC | GOLDTL `0x00500a20` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `sim_LoadBmpShape` | C source | RELOC | GOLDTL `0x00500830` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |

## Sub-machines

- [Head set portrait icon cache](gm-head-set-icon-cache.md): Each head set (a character model name such as handwerker_MANN) caches the indexes of up to four portrait icons in head[0..3]. The static tables start every slot at 255. The first lookup searches the head icon table for <base>_HEAD<i>_<kind>_ICON.bmp and stores the hits; a portrait then picks one of the found icons by the character's seed. A set whose first icon is missing stays at 255 and is searched again on every lookup.

## Notes

- With a missing file the first pass leaves the count at 0 and m_alloc(0) is still called.
- GOLD and GOLDDE compile their own body of gm_FreeHeadIconTable (GOLD.gm_FreeHeadIconTable:1); it frees the same table.
- sim_CountBmpFiles (sim_CountBmpFiles:1) only increments gm_HeadIconCount for .BMP/.bmp paths. Its caller is outside this file.
