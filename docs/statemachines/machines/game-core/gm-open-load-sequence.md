# gm_Open load sequence

Generated from [`data/game-core/gm-open-load-sequence.json`](../../data/game-core/gm-open-load-sequence.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Game world tables lifecycle](gm-world-tables-lifecycle.md)

The fixed steps of gm_Open. Each either advances or returns a distinct negative code. The step counter is the program position; no state variable is stored.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-open-load-sequence)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 13 | 17 |  |

Reviewed: a second reader compared every transition with the code.

![gm_Open load sequence](../../svg/game-core/gm-open-load-sequence.svg)

```mermaid
stateDiagram-v2
    state "Seed town markets" as s0
    state "Alloc lpGebaeudePROT" as s1
    state "Alloc lpGebaeudeINST" as s2
    state "Read A_Geb.dat" as s3
    state "Alloc lpObjektePROT" as s4
    state "Alloc lpObjekteINST" as s5
    state "Read A_Obj.dat" as s6
    state "Build maker tables" as s7
    state "Reset character slots" as s8
    state "Patch prototype room counts" as s9
    state "Seed RNG" as s10
    state "Returned 0" as s11
    state "Returned error" as s12
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step [alloc_ok]
    s1 --> s12: step [!alloc_ok]
    s2 --> s3: step [alloc_ok]
    s2 --> s12: step [!alloc_ok]
    s3 --> s4: step [file_ok]
    s3 --> s12: step [!file_ok]
    s4 --> s5: step [alloc_ok]
    s4 --> s12: step [!alloc_ok]
    s5 --> s6: step [alloc_ok]
    s5 --> s12: step [!alloc_ok]
    s6 --> s7: step [file_ok]
    s6 --> s12: step [!file_ok]
    s7 --> s8: step
    s8 --> s9: step
    s9 --> s10: step
    s10 --> s11: step
    s11 --> [*]
    s12 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Seed town markets |  | initial | Log lines 'gm_Open(): enter' and 'gm_Open(): Staedte'. For each of the 5 town market tables (0x2a90 bytes each): copy two header words from the town seed block, set two counters to 1000 and copy gm_ProducerInitDataTable (0x2a80 bytes, 85 slots of 0x80). |  |
| Alloc lpGebaeudePROT |  | normal | Makes room for the 88 building kinds the game knows. lpGebaeudePROT = m_alloc(0xca78): 0x58 prototypes of 0x24d bytes. |  |
| Alloc lpGebaeudeINST |  | normal | Makes room for the buildings of the world, 256 at most. lpGebaeudeINST = m_alloc(0xa900): 0x100 instances of 0xa9 bytes, zero filled. The memset runs before the null test. |  |
| Read A_Geb.dat |  | normal | The building prototypes of the chosen map are read from disk: what each building type contains and how many workers it holds. |  |
| Alloc lpObjektePROT |  | normal | Makes room for the 732 object kinds the game knows. lpObjektePROT = m_alloc(0xb9dc): 0x2dc prototypes of 0x41 bytes. |  |
| Alloc lpObjekteINST |  | normal | Makes room for all goods, rooms and other objects of the world, 20488 at most. lpObjekteINST = m_alloc(0x14f218): 0x5008 records of 0x43 bytes, zero filled. |  |
| Read A_Obj.dat |  | normal | The object prototypes of the chosen map are read from disk: every good, room and item type with its kind and ingredients. |  |
| Build maker tables |  | normal | Works out which building is needed at least to make each object. gm_InitObjektHersteller fills gm_ManufacturerPrototypeByType (25 ints, zeroed, then ten fixed prototype indices) and gm_ObjektNr2MinimalHersteller (732 ints, first 0x58). For each of the first +0x22 component words of every building prototype it computes base = gm_ManufacturerPrototypeByType[object byte +0x21] plus (length of the run of equal-category prototypes starting at base) times (position of the listing prototype in its own run of equal-category prototypes) divided by that run's length, and keeps the smallest value per object. Objects still at 0x58 afterwards get gm_ManufacturerPrototypeByType[object byte +0x21] directly, which is 0 for the 15 classes without a fixed entry. |  |
| Reset character slots |  | normal | All 768 character slots and the 16 dynasty records are emptied so the new world starts without people. |  |
| Patch prototype room counts |  | normal | Log text: 'Das dusselige Datendesign hinbiegen'. For each of the 0x58 prototypes add to byte +0x21 the number of component words that have bit 0x8000 set, are not 0xfd and whose object kind is 2 or 6. |  |
| Seed RNG |  | normal | The random generator is seeded from the system timer so each game differs. |  |
| Returned 0 |  | final | The world tables are ready and a game can be set up. |  |
| Returned error |  | final | Loading stopped. The return code tells the caller which step failed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Seed town markets | step |  | Alloc lpGebaeudePROT | Every town's market starts with the default product list and prices. |  |  | `SERVER.gm_Open:25` |
| 1 | Alloc lpGebaeudePROT | step | `alloc_ok` | Alloc lpGebaeudeINST | Memory for the building prototypes is available. |  | `m_alloc` | `SERVER.gm_Open:54` |
| 2 | Alloc lpGebaeudePROT | step | `!alloc_ok` | Returned error | Logs 'Memory could not be allocated!'. | `ret = -1` |  | `SERVER.gm_Open:57` |
| 3 | Alloc lpGebaeudeINST | step | `alloc_ok` | Read A_Geb.dat | Memory for the 256 building instances is available. |  | `m_alloc` | `SERVER.gm_Open:59` |
| 4 | Alloc lpGebaeudeINST | step | `!alloc_ok` | Returned error | The building instance table could not be allocated. | `ret = -2` |  | `SERVER.gm_Open:62` |
| 5 | Read A_Geb.dat | step | `file_ok` | Alloc lpObjektePROT | fread of 0x58 records of 0x24d bytes from <map_id>A_Geb.dat. |  |  | `SERVER.gm_Open:75` |
| 6 | Read A_Geb.dat | step | `!file_ok` | Returned error | The map's building data file is missing. The log says the Gebaeude data could not be loaded. | `ret = -3` |  | `SERVER.gm_Open:73` |
| 7 | Alloc lpObjektePROT | step | `alloc_ok` | Alloc lpObjekteINST | Memory for the object prototypes is available. |  | `m_alloc` | `SERVER.gm_Open:77` |
| 8 | Alloc lpObjektePROT | step | `!alloc_ok` | Returned error | The object prototype table could not be allocated. | `ret = -4` |  | `SERVER.gm_Open:79` |
| 9 | Alloc lpObjekteINST | step | `alloc_ok` | Read A_Obj.dat | Memory for the object instances is available. |  | `m_alloc` | `SERVER.gm_Open:81` |
| 10 | Alloc lpObjekteINST | step | `!alloc_ok` | Returned error | The object instance table could not be allocated. | `ret = -5` |  | `SERVER.gm_Open:83` |
| 11 | Read A_Obj.dat | step | `file_ok` | Build maker tables | fread of 0x2dc records of 0x41 bytes from <map_id>A_Obj.dat. |  |  | `SERVER.gm_Open:97` |
| 12 | Read A_Obj.dat | step | `!file_ok` | Returned error | The map's object data file is missing. The log says the Objekt data could not be loaded. | `ret = -6` |  | `SERVER.gm_Open:95` |
| 13 | Build maker tables | step |  | Reset character slots | For every good the game now knows the simplest workshop that can make it, which prices use later. |  | `SERVER.gm_InitObjektHersteller` | `SERVER.gm_Open:103` |
| 14 | Reset character slots | step |  | Patch prototype room counts | No characters are left from a previous game. |  | `gm_KillAllSpieler` | `SERVER.gm_Open:105` |
| 15 | Patch prototype room counts | step |  | Seed RNG | Each building prototype's room count now includes its automatically created rooms. |  |  | `SERVER.gm_Open:135` |
| 16 | Seed RNG | step |  | Returned 0 | All game data is loaded and a world can be created. | `ret = 0` | `srv_SeedRandomWithTime` | `SERVER.gm_Open:163` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `alloc_ok` | input | bool | 1 |  | m_alloc returns a non-null block. |
| `file_ok` | input | bool | 1 |  | fopen of the data file succeeds. |
| `ret` | output | int | 1 |  | Return value. 1 means not returned yet. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_Open` | C source | EXACT | SERVER `0x10015950` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_InitObjektHersteller` | C source | EXACT | SERVER `0x100156c0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- SERVERDE differs only in loop form (for loops instead of do/while) and in the order of the header stores of the market seed loop.
