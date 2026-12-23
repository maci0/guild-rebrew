# Character slot table (ch_CharacterSlots)

Generated from [`data/characters/ch-character-slot-lifecycle.json`](../../data/characters/ch-character-slot-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

ch_CharacterSlots holds 768 pointers to 0x244 byte character records. ch_Create takes the first empty slot and writes its index into the record; a save game load claims a given slot with ch_AllocateCharacterSlot. ch_DestroyCharacter empties the slot, marks the record with -1 and frees it together with its action queue entries and 3D objects. Clear and shutdown destroy every occupied slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-character-slot-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 19 | `ch_CharacterSlots[i] (0 = free)` |

Reviewed: a second reader compared every transition with the code.

![Character slot table (ch_CharacterSlots)](../../svg/characters/ch-character-slot-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No characters" as s0
    state "Some slots used" as s1
    state "All 768 slots used" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    s1 --> s1: create [used ＜ 767]
    s1 --> s2: create [used == 767]
    s2 --> s2: create
    s1 --> s1: create-at [mesh_ok && used ＜ 767]
    s1 --> s1: create-at [!mesh_ok]
    s0 --> s1: create-at [mesh_ok]
    s1 --> s2: create-at [mesh_ok && used == 767]
    s0 --> s0: create-at [!mesh_ok]
    s2 --> s2: create-at
    s0 --> s1: load-slot [slot_free]
    s1 --> s1: load-slot [slot_free && used ＜ 767]
    s1 --> s2: load-slot [slot_free && used == 767]
    s1 --> s1: load-slot [!slot_free]
    s2 --> s2: load-slot
    s1 --> s0: destroy [used == 1]
    s1 --> s1: destroy [used ＞ 1]
    s2 --> s1: destroy
    any_state --> s0: clear
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No characters | `used == 0` | initial | Every slot is free. |  |
| Some slots used | `0 < used < 768` | normal | At least one character exists and a free slot is left. |  |
| All 768 slots used | `used == 768` | normal | No further character can be created with ch_Create. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No characters | create |  | Some slots used | The zeroed record goes into the first free slot and its first field gets the slot index. | `used = used + 1` | `m_alloc` | `ch_Create.c:46` |
| 1 | Some slots used | create | `used < 767` | Some slots used | The zeroed record goes into the first free slot and its first field gets the slot index. | `used = used + 1` | `m_alloc` | `ch_Create.c:46` |
| 2 | Some slots used | create | `used == 767` | All 768 slots used | The last free slot is taken. | `used = 768` | `m_alloc` | `ch_Create.c:46` |
| 3 | All 768 slots used | create |  | All 768 slots used | No slot is free: the new record is freed again, a too many characters message is reported and 0 is returned. |  | `m_FreeTracked` `ReportClientMessage` | `ch_Create.c:50` |
| 4 | Some slots used | create-at | `mesh_ok && used < 767` | Some slots used | A record is created and its model loads, so the character stays in its slot. | `used = used + 1` | `ch_Create` `ch_CreateMesh` | `ch_CreateAtPosition.c:14` |
| 5 | Some slots used | create-at | `!mesh_ok` | Some slots used | The model fails to load, so the new character is destroyed again and 0 is returned; the slot count is unchanged. |  | `ch_Create` `ch_CreateMesh` `ch_DestroyCharacter` | `ch_CreateAtPosition.c:16` |
| 6 | No characters | create-at | `mesh_ok` | Some slots used | The first character is created with its model. | `used = used + 1` | `ch_Create` `ch_CreateMesh` | `ch_CreateAtPosition.c:14` |
| 7 | Some slots used | create-at | `mesh_ok && used == 767` | All 768 slots used | The character created with its model takes the last free slot. | `used = 768` | `ch_Create` `ch_CreateMesh` | `ch_CreateAtPosition.c:14` |
| 8 | No characters | create-at | `!mesh_ok` | No characters | The model fails to load, so the new character is destroyed again and 0 is returned. |  | `ch_Create` `ch_CreateMesh` `ch_DestroyCharacter` | `ch_CreateAtPosition.c:16` |
| 9 | All 768 slots used | create-at |  | All 768 slots used | ch_Create finds no free slot and reports too many characters; ch_CreateMesh and ch_DestroyCharacter return at once for the null record and 0 is returned. |  | `ch_Create` `ch_CreateMesh` `ch_DestroyCharacter` | `ch_CreateAtPosition.c:16` |
| 10 | No characters | load-slot | `slot_free` | Some slots used | The saved character gets back its old slot index. | `used = used + 1` |  | `ch_AllocateCharacterSlot.c:19` |
| 11 | Some slots used | load-slot | `slot_free && used < 767` | Some slots used | The saved character gets back its old slot index. | `used = used + 1` |  | `ch_AllocateCharacterSlot.c:19` |
| 12 | Some slots used | load-slot | `slot_free && used == 767` | All 768 slots used | The saved character gets back its old slot index, which was the last free one. | `used = 768` |  | `ch_AllocateCharacterSlot.c:19` |
| 13 | Some slots used | load-slot | `!slot_free` | Some slots used | The requested slot is taken, so 0 is returned; the record allocated before the test is not freed. |  |  | `ch_AllocateCharacterSlot.c:17` |
| 14 | All 768 slots used | load-slot |  | All 768 slots used | Every slot is taken, so 0 is returned; the record allocated before the test is not freed. |  |  | `ch_AllocateCharacterSlot.c:17` |
| 15 | Some slots used | destroy | `used == 1` | No characters | The last character is removed: its slot is cleared, its index set to -1, its queued actions dropped, its model and extra objects destroyed in the scene context they belong to, and the record freed. | `used = 0` | `ch_ClearActionQueue` `ch_ReleaseMorphAnimation` `d3_DestroyObject` `ch_FreeAuxData` `m_FreeTracked` | `ch_DestroyCharacter.c:28` |
| 16 | Some slots used | destroy | `used > 1` | Some slots used | A character is removed and its slot becomes free. | `used = used - 1` | `ch_ClearActionQueue` `ch_ReleaseMorphAnimation` `d3_DestroyObject` `ch_FreeAuxData` `m_FreeTracked` | `ch_DestroyCharacter.c:28` |
| 17 | All 768 slots used | destroy |  | Some slots used | A character is removed from the full table, freeing one slot. | `used = 767` | `ch_ClearActionQueue` `ch_ReleaseMorphAnimation` `d3_DestroyObject` `ch_FreeAuxData` `m_FreeTracked` | `ch_DestroyCharacter.c:28` |
| 18 | any state | clear |  | No characters | Every occupied slot is destroyed. ch_ShutdownCharacters (ch_ShutdownCharacters.c:40) does the same after freeing the path grid map and the walk path buffers, and then frees the action pool. | `used = 0` | `ch_DestroyCharacter` | `ch_ClearCharacters.c:15` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | ch_Create() | A new character record is needed, directly or through ch_CreateAtPosition and ch_SpawnEntityCharacter. |
| `create-at` | ch_CreateAtPosition() | A character is created and its model loaded at a position, for example by ch_SpawnEntityCharacter for a game entity. |
| `load-slot` | ch_AllocateCharacterSlot(index) | ls_ReadCharacterRecord restores a saved character into the slot index stored in the save game. |
| `destroy` | ch_DestroyCharacter(obj) | A single character is removed. |
| `clear` | ch_ClearCharacters() / ch_ShutdownCharacters() | All characters are removed, when a scene is cleared or the character system shuts down. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `used` | internal | int | 0 | 0..768 | Number of occupied entries in ch_CharacterSlots. |
| `slot_free` | input | bool | 1 |  | The slot index requested by a save game load is empty. |
| `mesh_ok` | input | bool | 1 |  | ch_CreateMesh loaded the character's model at the requested position. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_Create` | C source | RELOC | GOLDTL `0x00403200` | [`ch_Create.c`](../../../../src/Develop/DieGildeAddOn/game/ch_Create.c) |
| `ch_AllocateCharacterSlot` | C source | RELOC | GOLDTL `0x00403270` | [`ch_AllocateCharacterSlot.c`](../../../../src/Develop/DieGildeAddOn/game/ch_AllocateCharacterSlot.c) |
| `ch_DestroyCharacter` | C source | RELOC | GOLDTL `0x004030e0` | [`ch_DestroyCharacter.c`](../../../../src/Develop/DieGildeAddOn/game/ch_DestroyCharacter.c) |
| `ch_CreateAtPosition` | C source | RELOC | GOLDTL `0x00403b90` | [`ch_CreateAtPosition.c`](../../../../src/Develop/DieGildeAddOn/game/ch_CreateAtPosition.c) |
| `ch_SpawnEntityCharacter` | C source | RELOC | GOLDTL `0x004fe2e0` | [`ch_SpawnEntityCharacter.c`](../../../../src/Develop/DieGildeAddOn/game/ch_SpawnEntityCharacter.c) |
| `ch_ClearCharacters` | C source | RELOC | GOLDTL `0x0040c070` | [`ch_ClearCharacters.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ClearCharacters.c) |
| `ch_ShutdownCharacters` | C source | RELOC | GOLDTL `0x0040bfd0` | [`ch_ShutdownCharacters.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ShutdownCharacters.c) |

## Notes

- ch_DestroyCharacter returns 0 and does nothing when the pointer is null or not found in the table.
- ch_DestroyCharacter calls the record's callback at +0x228 before destroying the model, and switches to the record's scene context (+0x88) while it destroys the 3D objects when that is not the active scene.
- ch_ClearCharacters also writes 0 into each slot after ch_DestroyCharacter has already cleared it.
- When slot 0 is used, the search loop in ch_Create pre-increments the index before the bound test, so with all slots up to 767 in use it reads entry 0x300, one pointer past the end of the 768 entry table (ch_Create.c:42); the following i < 0x300 test then rejects it.
- ch_AllocateCharacterSlot allocates and zeroes the record before it checks the slot, and leaks it when the slot is already taken (ch_AllocateCharacterSlot.c:14-17).
- ch_SpawnEntityCharacter stores the result of ch_CreateAtPosition at entity +0x184, names the model sp_<entity id> and links the model back to the entity.
- ch_ClearCharacters.c carries only the GOLDDETL address 0x0040af70; the GOLDTL address is taken from functions.tsv.
