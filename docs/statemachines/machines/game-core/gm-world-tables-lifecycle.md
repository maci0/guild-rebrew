# Game world tables lifecycle

Generated from [`data/game-core/gm-world-tables-lifecycle.json`](../../data/game-core/gm-world-tables-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md)

Tracks the four heap tables every spiel.c function depends on: building prototypes (lpGebaeudePROT), building instances (lpGebaeudeINST), object prototypes (lpObjektePROT) and object instances (lpObjekteINST). gm_Open allocates and loads them, the reset functions empty them, gm_CleanupAllEntities frees them.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-world-tables-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 4 | 7 | `g_entity_type_table, g_entity_ptr, g_item_def_table, g_query_base` |

Reviewed: a second reader compared every transition with the code.

![Game world tables lifecycle](../../svg/game-core/gm-world-tables-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Closed" as s0
    state "Loading" as s1
    state "Open" as s2
    state "Partly allocated" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [fail_step == 0]
    s1 --> s3: [fail_step != 0]
    s2 --> s2: reset-buildings
    s2 --> s2: reset-objects
    s2 --> s0: close
    s3 --> s0: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Closed |  | initial | All four table pointers are null. gm_ff_Objekt, gm_AllocObjekt, gm_AllocGebaeude, gm_StartFilteredEntitySearch and gm_ResolveEntityById return 0 in this state. |  |
| Loading |  | choice | The map's prototype files are being read and the instance tables allocated. | [gm_Open load sequence](gm-open-load-sequence.md) |
| Open |  | normal | Tables loaded. Buildings, objects and characters can be allocated. |  |
| Partly allocated |  | normal | Loading the game data broke off, so no world can be created. gm_Open returned an error. Tables allocated before the failing step stay allocated, gm_Open frees nothing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Closed | open |  | Loading | The game begins loading the world for the chosen map. |  |  | `spiel.c:873` |
| 1 | Loading | automatic | `fail_step == 0` | Open | Everything loaded. Before the tables are allocated the market seed block of every town is reset (amounts 1000 and a copy of gm_ProducerInitDataTable). After A_Geb.dat and A_Obj.dat are read, gm_InitObjektHersteller and gm_KillAllSpieler run, the count of producible goods is added to byte +0x21 of each of the 0x58 building prototypes and the RNG is seeded from the timer. The world can now hold buildings, goods and characters. | `ret = 0`<br>`tables = 4` | `m_alloc` `fopen` `fread` `fclose` `gm_InitObjektHersteller` `gm_KillAllSpieler` `srv_SeedRandomWithTime` | `spiel.c:1038` |
| 2 | Loading | automatic | `fail_step != 0` | Partly allocated | Loading failed part way. The caller gets a negative code and must still close to release what was allocated. | `ret = 0 - fail_step`<br>`tables = fail_step == 1 ? 0 : fail_step == 2 ? 1 : fail_step <= 4 ? 2 : fail_step == 5 ? 3 : 4` |  | `spiel.c:930` |
| 3 | Open | reset-buildings |  | Open | All buildings are removed while the prototypes stay loaded, as before loading a saved game. |  | `gm_CleanupBuildingEntity` | `spiel.c:1057` |
| 4 | Open | reset-objects |  | Open | All goods and other objects are removed while the prototypes stay loaded. |  | `gm_ResolveEntityById` `gm_RemoveObjectByType` `gm_ClearObjektResources` | `spiel.c:1084` |
| 5 | Open | close |  | Closed | Cleans every building found by the any-match filter search, then frees each non-null table and zeroes its pointer. | `tables = 0` | `gm_StartFilteredEntitySearch` `gm_CleanupBuildingEntity` `m_FreeTracked` | `spiel.c:1145` |
| 6 | Partly allocated | close |  | Closed | Each table is freed only when its pointer is non-null. The building walk is skipped when lpGebaeudePROT is null. | `tables = 0` | `m_FreeTracked` | `spiel.c:1152` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | gm_Open(map_id) | A game is started or loaded and the world data of the chosen map is read. |
| `reset-buildings` | gm_ResetAllEntities() | Cleans every used building slot and zeroes the 0xa900-byte instance table. |
| `reset-objects` | gm_CleanupObjectEntities() | Removes every object record and zeroes the 0x14f218-byte instance table. |
| `close` | gm_CleanupAllEntities() | The game session ends and all world data is released. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fail_step` | input | int | 0 | 0 = no failure, 1 = building prototype alloc, 2 = building instance alloc, 3 = A_Geb.dat open, 4 = object prototype alloc, 5 = object instance alloc, 6 = A_Obj.dat open | Step of gm_Open that fails. 0 means success. |
| `ret` | output | int | 0 |  | Return value of gm_Open: 0 or -1..-6. |
| `tables` | output | int | 0 | 0..4 | Number of the four tables that are allocated. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_Open` | C source | EXACT | SERVER `0x10015950` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_ResetAllEntities` | C source | RELOC | GOLDTL `0x005012b0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_CleanupObjectEntities` | C source | RELOC | GOLDTL `0x005012f0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_CleanupAllEntities` | C source | RELOC | GOLDTL `0x00501550` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [Character name table lifecycle](gm-head-icon-table.md): Client only. gm_HeadIconEntries is a heap table of 48-byte name entries with gm_HeadIconCount entries. init_LoadCharacterNames builds it in two passes over the character names file, gm_FreeHeadIconTable releases it.
- [gm_Open load sequence](gm-open-load-sequence.md): The fixed steps of gm_Open. Each step either advances or returns a distinct negative code. The step counter is the program position, there is no stored state variable.

## Notes

- gm_Open has rows only for the two servers in functions.tsv (SERVER EXACT, SERVERDE RELOC). The client copy of this function is not part of this source file.
- Pure lookup switches in spiel.c that hold no state and are not modelled: gm_GetBuildingTypeCategory (spiel.c:3413), gm_EntityClassCheck (4207), gm_GetGuildBuildingKind (4317), gm_GetStatBuildingKind (4358), gm_GetRangeBuildingKind (4400), gm_GetRangeStatId (4492), gm_GetKindStatRange (4559), gm_MapEntityStatRange (4627), gm_MapItemPairRange (4747), gm_GetBuildingLevel (6507), gm_GetTypeGuild (7729). gm_GetGuildHall (7697) maps a guild number to a building filter search by prototype category.
- fail_step 2 (building instance table allocation failed) cannot return -2: gm_Open runs memset(g_entity_ptr, 0, 0xa900) before the null test (spiel.c:932-936, SERVER EXACT), so a failed allocation writes through a null pointer. The -2 value in the partial transition is only the code value; this out-of-memory path faults.
