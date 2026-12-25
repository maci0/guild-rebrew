# Office table lifecycle (reset, populate, save, load)

Generated from [`data/offices/amt-office-table-lifecycle.json`](../../data/offices/amt-office-table-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Lifecycle of the 42 entry office table (Aemter). It is reset to empty slots, filled once at game start or from a savegame, and written back on save. Each slot is 0x18 bytes: id, holder id, office role, applicant count, status, setter id.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-table-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 7 | 11 | `amt_OfficeSlots[42] (client), amt_OfficeSlots (server)` |

Reviewed: a second reader compared every transition with the code.

![Office table lifecycle (reset, populate, save, load)](../../svg/offices/amt-office-table-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Table not initialised" as s0
    state "Reset∶ 42 empty slots" as s1
    state "Filling the 30 city offices" as s2
    state "Populated (new game)" as s3
    state "Checking savegame slot count" as s4
    state "Loaded from savegame" as s5
    state "Load failed" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: save [!write_ok]
    s0 --> s1: reset-table
    s1 --> s2: populate
    s2 --> s3
    any_state --> s4: load
    s4 --> s6: [file_count != (version ≥ 0x10051 ? 42 ∶ 37)]
    s4 --> s6: [!read_ok]
    s4 --> s5
    s3 --> s3: save
    s5 --> s5: save
    s1 --> s1: save
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Table not initialised |  | initial | BSS memory before the first reset. |  |
| Reset: 42 empty slots |  | normal | All bytes zero, then per slot id = index, holder = -1, setter = -1. Status and applicant count stay 0. Role bytes: slots 0 and 1 hold role 1, slot 2 role 2, slot 3 role 3, slots 4 and 5 role 4, slot 6 role 5, slot 7 role 6, slots 8 and 9 role 7, then slot n holds role n - 2 up to slot 41 with role 0x27. |  |
| Filling the 30 city offices |  | normal | A new game fills the 30 city offices with people. amt_InitOfficeHolders creates or reuses 30 characters and assigns one to each of slots 0 to 29. | [Starting office holders of a new game](amt-office-holders-init.md) |
| Populated (new game) |  | normal | A new game has its 30 city offices filled with starting office holders. |  |
| Checking savegame slot count |  | choice | The loader compares the slot count in the file with the count expected for the savegame version. |  |
| Loaded from savegame |  | normal | The office table holds the holders, applicants and statuses of the saved game. |  |
| Load failed |  | normal | The offices could not be read from the savegame. amt_fio_LoadAemter returned 0. The table keeps the reset contents plus any slots read before the failure. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | save | `!write_ok` | same state | No file or a failed write: the save of the office section stops at that field and returns 0. The table itself is unchanged. | `ret = 0` | `vfs_fwrite` | `amt_fio_SaveAemter:9` |
| 1 | Table not initialised | reset-table |  | Reset: 42 empty slots | Town setup or savegame loading wipes the office table so that every office is empty and unassigned. |  | `srv_InitBuildingTypeTable` | `srv_InitBuildingTypeTable:1` |
| 2 | Reset: 42 empty slots | populate |  | Filling the 30 city offices | A new game starts: the town gets its first generation of office holders. |  | `amt_InitOfficeHolders` | `amt_InitOfficeHolders:1` |
| 3 | Filling the 30 city offices | automatic |  | Populated (new game) | All 30 city offices have a holder. amt_InitOfficeHolders returns 1. |  |  | `amt_InitOfficeHolders:343` |
| 4 | any state | load |  | Checking savegame slot count | The loader resets the table first, then reads the count. |  | `srv_InitBuildingTypeTable` `ls_ReadVfsDataChecked` | `amt_fio_LoadAemter:9` |
| 5 | Checking savegame slot count | automatic | `file_count != (version >= 0x10051 ? 42 : 37)` | Load failed | Count mismatch. The message text always names 42 as the expected count. | `ret = 0` |  | `amt_fio_LoadAemter:16` |
| 6 | Checking savegame slot count | automatic | `!read_ok` | Load failed | The savegame ends early or is damaged, so the offices cannot be restored. | `ret = 0` |  | `amt_fio_LoadAemter:21` |
| 7 | Checking savegame slot count | automatic |  | Loaded from savegame | Per slot the fields are read in the order id (1 byte), holder (4), role (1), applicant count (4), status (1), setter (4). | `ret = 1` |  | `amt_fio_LoadAemter:40` |
| 8 | Populated (new game) | save |  | Populated (new game) | The offices are stored in the savegame: the count 42, then the six fields of every slot. | `ret = 1` | `vfs_fwrite` | `amt_fio_SaveAemter:16` |
| 9 | Loaded from savegame | save |  | Loaded from savegame | Saving a loaded game writes all 42 offices with holder, applicants, status and challenger. | `ret = 1` | `vfs_fwrite` | `amt_fio_SaveAemter:16` |
| 10 | Reset: 42 empty slots | save |  | Reset: 42 empty slots | Saving before any holder was appointed writes 42 empty offices. | `ret = 1` | `vfs_fwrite` | `amt_fio_SaveAemter:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset-table` | srv_InitBuildingTypeTable() | Called from gm_LoadCityMap, main_RunGameLoop and the server start. |
| `populate` | amt_InitOfficeHolders() | New game only, from gm_InitStartingEntitiesAndRelations. |
| `load` | amt_fio_LoadAemter(file, version) | A savegame is being loaded and its office section is read. |
| `save` | amt_fio_SaveAemter(file) | The game is being saved and the office table is written to the savegame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `version` | input | int | 65617 |  | Savegame version passed to amt_fio_LoadAemter. From 0x10051 on the file holds 42 slots, before that 37. |
| `file_count` | input | int | 42 |  | Slot count read from the savegame. |
| `read_ok` | input | bool | 1 |  | 0 when a read from the file fails. |
| `write_ok` | input | bool | 1 |  | 0 when the save file pointer is null or a vfs_fwrite call fails. |
| `ret` | output | int | 0 |  | Return value of the last load or save call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_fio_LoadAemter` | C source | RELOC | GOLDTL `0x004ec520` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_fio_SaveAemter` | C source | RELOC | GOLDTL `0x004ec410` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `srv_InitBuildingTypeTable` | C source | RELOC | GOLDTL `0x004e7810` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_fio_LoadAemter` | C source | RELOC | SERVER `0x1000baf0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Sub-machines

- [Starting office holders of a new game](amt-office-holders-init.md): Creates the first generation of the town's 30 city office holders when a new game starts. Existing non player characters are reused, the rest are spawned. Each gets money, age and rank by the level of the office, is appointed, and the top holders also get a title. Then couples are married, some get a child, sixteen extra citizens are added and the historical rulers are spawned.

## Notes

- srv_InitBuildingTypeTable is the recovered name of the office table reset. The name is misleading, the body only touches the office table.
- The server loader (SERVER 0x1000baf0) has the same checks and logs a message per failed field through LogMessageInternal. The client loader fails silently.
- amt_fio_SaveAemter formats the text 'amt_fio_SaveAemter(): count is %i' into a local buffer and never uses it.
- A savegame older than 0x10051 fills 37 slots. Slots 37 to 41 (roles 0x23 to 0x27) then keep their reset values.
