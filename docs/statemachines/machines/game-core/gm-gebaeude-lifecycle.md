# Gebaeude (building) record lifecycle

Generated from [`data/game-core/gm-gebaeude-lifecycle.json`](../../data/game-core/gm-gebaeude-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md)

Life of one record in lpGebaeudeINST (0x100 records of 0xa9 bytes). Byte 0 is the building prototype index and is 0 while the record is free. gm_AllocGebaeude fills a free record, gm_AssignBuildingOwner binds it to a character slot, gm_CleanupBuildingEntity releases it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-gebaeude-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 5 | 14 | `*(unsigned char*) geb (prototype index, 0 = free)` |

Reviewed: a second reader compared every transition with the code.

![Gebaeude (building) record lifecycle](../../svg/game-core/gm-gebaeude-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Being set up" as s1
    state "Allocated, no slot" as s2
    state "Bound to a character slot" as s3
    state "Releasing type data" as s4
    [*] --> s0
    s0 --> s0: alloc [!has_tables || !slot_free]
    s0 --> s1: alloc
    s1 --> s3: [slot != 0xffff]
    s1 --> s2
    s2 --> s3: assign-owner [new_slot != 0xffff]
    s2 --> s2: assign-owner
    s3 --> s3: assign-owner [new_slot != 0xffff]
    s3 --> s3: assign-owner
    s2 --> s4: cleanup
    s3 --> s4: cleanup
    s4 --> s0
    s2 --> s0: reset-all
    s3 --> s0: reset-all
    s0 --> s0: reset-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `0` | initial | The record holds no building and can be used for a new one. |  |
| Being set up |  | choice | The record was claimed and is being filled with rooms, goods and defaults. | [gm_AllocGebaeude setup sequence](gm-alloc-gebaeude-sequence.md) |
| Allocated, no slot |  | normal | The building stands in the town but belongs to no character. Field +0x27 is 0xffff. |  |
| Bound to a character slot |  | normal | The building belongs to a character. Field +0x27 is the index of the character's slot. | [gm_AssignBuildingOwner steps](gm-assign-building-owner.md) |
| Releasing type data |  | choice | The building's own heap data is given back before the record is freed. | [gm_CleanupBuildingEntity type dispatcher](gm-cleanup-gebaeude-type.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | alloc | `!has_tables \|\| !slot_free` | Free | With no free record the servers log 'gm_AllocGebaeude(): geb overflow HELP !!!!!!'. | `ret = 0` |  | `spiel.c:3073` |
| 1 | Free | alloc |  | Being set up | A new building is placed and claims a free record. +0x25 and +0x27 both take the owner argument. | `slot = owner`<br>`ret = 1` | `gm_SearchStruct` | `spiel.c:3108` |
| 2 | Being set up | automatic | `slot != 0xffff` | Bound to a character slot | The building was created for a character and belongs to that character's slot from the start. |  |  | `spiel.c:3109` |
| 3 | Being set up | automatic |  | Allocated, no slot | The building was created without an owner, for example a public building. |  |  | `spiel.c:3109` |
| 4 | Allocated, no slot | assign-owner | `new_slot != 0xffff` | Bound to a character slot | A previously ownerless building gets a character slot. | `slot = new_slot` |  | `spiel.c:3710` |
| 5 | Allocated, no slot | assign-owner |  | Allocated, no slot | The building gets an owner value but is still bound to no character. Only +0x25 is written. |  |  | `spiel.c:3696` |
| 6 | Bound to a character slot | assign-owner | `new_slot != 0xffff` | Bound to a character slot | The building moves from one character slot to another. | `slot = new_slot` |  | `spiel.c:3710` |
| 7 | Bound to a character slot | assign-owner |  | Bound to a character slot | Only +0x25 is written. No call in this file sets +0x27 back to 0xffff. |  |  | `spiel.c:3696` |
| 8 | Allocated, no slot | cleanup |  | Releasing type data | An ownerless building is removed. |  |  | `spiel.c:2940` |
| 9 | Bound to a character slot | cleanup |  | Releasing type data | An owned building is removed. Its owner loses the residence or workplace link. |  |  | `spiel.c:2940` |
| 10 | Releasing type data | automatic |  | Free | The building is gone and its record can be used for another one. Byte 0 = 0. The slot field itself is not reset, the model clears it for display. | `slot = 0xffff` |  | `spiel.c:2976` |
| 11 | Allocated, no slot | reset-all |  | Free | The world reset removes the building. | `slot = 0xffff` | `gm_CleanupBuildingEntity` `gm_FreeGebaeude` | `spiel.c:1048` |
| 12 | Bound to a character slot | reset-all |  | Free | The world reset removes the building. | `slot = 0xffff` | `gm_CleanupBuildingEntity` `gm_FreeGebaeude` | `spiel.c:1048` |
| 13 | Free | reset-all |  | Free | The whole table is zeroed afterwards. |  |  | `spiel.c:1055` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | gm_AllocGebaeude(type, owner) | A building is created, during map setup or when someone builds. |
| `assign-owner` | gm_AssignBuildingOwner(building, owner, slot) | A building changes hands: bought, inherited, seized or handed to the town. |
| `cleanup` | gm_CleanupBuildingEntity(building) | A single building is removed from the world. |
| `reset-all` | gm_ResetAllEntities() | All buildings are removed, for example before a new game is loaded. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_tables` | input | bool | 1 |  | lpGebaeudePROT is loaded. |
| `slot_free` | input | bool | 1 |  | gm_SearchStruct finds a record with type 0. |
| `owner` | input | int | 65535 |  | Owner slot argument of gm_AllocGebaeude. 0xffff = none. |
| `new_slot` | input | int | 0 |  | Slot argument of gm_AssignBuildingOwner. 0xffff leaves the slot field alone. |
| `slot` | output | int | 65535 |  | Record field +0x27. |
| `ret` | output | bool | 0 |  | 1 when a record pointer is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocGebaeude` | C source | SIZE_MISMATCH | SERVER `0x100174d0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocGebaeude` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005043d0` | [`gm_AllocGebaeude.c`](../../../../src/Develop/DieGildeAddOn/game/spiel_c/gm_AllocGebaeude.c) |
| `gm_SearchStruct` | C source | RELOC | GOLDTL `0x00504100` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AssignBuildingOwner` | C source | RELOC | GOLDTL `0x005059b0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_CleanupBuildingEntity` | C source | EXACT | SERVER `0x10017240` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_ResetAllEntities` | C source | RELOC | GOLDTL `0x005012b0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_CreateBuildingEntity` | native disassembly | SIZE_MISMATCH | GOLD `0x00501580` | [`gm_CreateBuildingEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CreateBuildingEntity.c) |
| `gm_BindBuildingSceneObjects` | native disassembly | NEAR_MATCHING | GOLDTL `0x005109f0` | [`gm_BindBuildingSceneObjects.c`](../../../../src/Develop/DieGildeAddOn/game/gm_BindBuildingSceneObjects.c) |
| `gm_FreeGebaeude` | C source | RELOC | GOLDTL `0x00504130` | [`gm_FreeGebaeude.c`](../../../../src/Develop/DieGildeAddOn/game/gm_FreeGebaeude.c) |

## Sub-machines

- [Building filter search iterator](gm-gebaeude-filter-search.md): One global iterator over the 0x100 building records. gm_StartFilteredEntitySearch resets the filter globals, parses tagged arguments and returns the first match. gm_FindNextFilteredEntity returns each further match. A new start overwrites a running search.
- [Fallback public building cursor](sim-service-building-cursor.md): Picks a building for a character to visit. A character with a home building gets that building. Otherwise a global cursor walks the 0x100 building records round robin and returns the next building of prototype category 3, 0x16 or 0xf.
- [gm_AllocGebaeude setup sequence](gm-alloc-gebaeude-sequence.md): Steps gm_AllocGebaeude runs on a free building record: common defaults, on the clients a name pick, the walk over the prototype's component list, the interior object id, the per type init switch and finally worker limits and starting goods.
- [gm_AssignBuildingOwner steps](gm-assign-building-owner.md): Binds a building to an owner and a character slot. It updates the slot's residence pointer, releases the master figure of the building, re-owns the building's carts and, on the clients, updates production settings, cart textures and the ownership pennant.
- [gm_CleanupBuildingEntity type dispatcher](gm-cleanup-gebaeude-type.md): Releases the type specific heap data of a building, then removes every reference to the building from the character slots, frees its object list and marks the record free.
- [Hausbau construction action](../game-rules/hausbau-action.md): Hausbau (house building) action record. Each tick of gm_HandleHausbau runs the step for action_state: pay, request the building record, create the scene model, clear the lot, then raise the build stages until the building is complete. Steps that change shared data advance through cm_SendSetHE, so the new state arrives with the processed command.

## Notes

- gm_CleanupBuildingEntity exists only in the servers. Its client twin is gm_FreeGebaeude, which gm_ResetAllEntities calls on the clients (GoldTL 0x005012c1); it also drops the building from the production overview (hp_RemoveProdEntry) when the owner slot has state 6.
- gm_ChangePlayerIdentityImpl hands every residence of the old character to the town entity through gm_AssignBuildingOwner (spiel.c:5304).
- gm_CreateBuildingEntity was read from Gold 0x00501580 (C status SIZE_MISMATCH). GoldTL 0x005043d0 (gm_AllocGebaeude) has the same 519 instructions with every operand equal after a consistent one to one address mapping (for example the jump table 0x00501ad8 is 0x00504928), and GoldDETL 0x004ef750 differs from Gold only by two alignment nops after the function (0x00501b4e).
- Type specific init, Gold jump table at 0x00501ad8 indexed by type - 4: 4..7 store the game time in +0x69 and the owner's entity id (or -1) in +0x65; 0x0b..0x0d set +0x65 to -1; 0x0e..0x10 set +0x65, +0x69, +0x6d to 10, 3, 5; 0x14..0x16 add object 0x1b5; 0x1e allocates a 0x600 byte plant map and falls into 0x1f, 0x20 (+0x30 = 100, price factor 0.8); 0x35..0x37 clear +0x65..+0x6d; 0x47 sets +0x30 to 80000; 0x48..0x4a allocate the graveyard field and assign 3 residents; 0x4b..0x4d allocate AHM_INFO.
- gm_BindBuildingSceneObjects was read from GoldTL 0x005109f0 (NEAR_MATCHING). A scene object with +0x218 == 0 and a parent in +0x1fc copies the parent's building pointer (0x00510af4).
- gm_FreeGebaeude returns -1 for a null pointer and -2 for a record that is already free (lines 27 to 31). It frees the plant map of type 0x1e, the graveyard fields of 0x48..0x4a and AHM_INFO of 0x4b..0x4d, and clears home and work pointers of all 768 entities.
- No transition models construction. The server construction handlers were read (command.c, both EXACT in SERVER): cm_ExAllocRaum (0x1000d350, command.c:3162) stamps gm_NextObjectId, resolves the owner id to a character slot (0xffff without owner, a log and failure for an unknown owner), calls gm_AllocGebaeude(type, slot), copies the flag word +0x5a from the request and, when the request says so, 12 dwords into +0x65. cm_ExDestroyBuilding (0x1000f680, command.c:6553) looks the building up, removes the links of every kind 0x1d object of class 4 that points at it, clears the workplace pointer +0x16c of all characters and frees the record through gm_CleanupBuildingEntity; the clients use gm_FreeGebaeude after removing the scene object and script.
