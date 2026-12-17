# Character entity creation

Generated from [`data/game-rules/character-entity-create.json`](../../data/game-rules/character-entity-create.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

gm_CreateCharacterEntity (Gold) claims one of the 768 entity slots and fills a new character. Preset characters and rulers take short paths. Everyone else is built from the parents when both exist, otherwise as a founder with a new family id.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/character-entity-create)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 14 |  |

![Character entity creation](../../svg/game-rules/character-entity-create.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Find slot" as s1
    state "Init record" as s2
    state "Location and parents" as s3
    state "Assign family id" as s4
    state "Finish" as s5
    state "Created" as s6
    state "Failed" as s7
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: create
    s1 --> s2: [free_slot]
    s1 --> s2: [dead_slot]
    s1 --> s7
    s2 --> s6: [kind == 0x10 && preset_found]
    s2 --> s6: [kind == 0x15 || kind == 0x16]
    s2 --> s3
    s3 --> s5: [mother_found && father_found]
    s3 --> s4
    s4 --> s7: [(kind == 6 || kind == 7 || kind == 5) && player…]
    s4 --> s5: [kind == 6 || kind == 7 || kind == 5]
    s4 --> s5: [kind ≥ 0xa]
    s4 --> s5
    s5 --> s6
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No character is being created. |  |
| Find slot |  | choice | Looks for a place in the 768 entry character table. |  |
| Init record |  | choice | A slot is claimed. The kind of person decides how it is filled. |  |
| Location and parents |  | choice | An ordinary person is being made. Whether both parents exist decides between a child and a founder. |  |
| Assign family id |  | choice | A person without parents starts a new family and needs a family number. |  |
| Finish |  | choice | Attributes are set. The first name and the last details are still to come. |  |
| Created |  | normal | The new character exists and its slot index was returned. |  |
| Failed |  | normal | No character was created and the caller got -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | create |  | Find slot | The game needs a new person, for example a newborn child, and looks for a free place in the character table. |  |  | `0x00507690` |
| 1 | Find slot | automatic | `free_slot` | Init record | An unused slot is taken and the count of characters goes up. | `active++` |  | `0x005076a5` |
| 2 | Find slot | automatic | `dead_slot` | Init record | The table is full, so the slot of the first dead character (kind 0x0f) is reused. The count is decremented and incremented again. |  |  | `0x005076fb` |
| 3 | Find slot | automatic |  | Failed | The table is full and nobody is dead. The person cannot be created. | `ret = -1` |  | `0x0050770c` |
| 4 | Init record | automatic | `kind == 0x10 && preset_found` | Created | A preset townsman is requested: the record is copied from an unused entry of the preset character list and its kind becomes 3 (0x00507856). Returns at 0x00507a44. | `ret = 0` | `gm_PickUnusedPresetCharacter` `gm_FindHeadIconIndex` `gm_RandomQuadratic` | `0x0050784f` |
| 5 | Init record | automatic | `kind == 0x15 \|\| kind == 0x16` | Created | Kinds 0x15 and 0x16 are rulers. Their record is filled by the office module. | `ret = 0` | `amt_InitRulerEntity` | `0x00508599` |
| 6 | Init record | automatic |  | Location and parents | Everyone else starts from a zeroed record with a fresh id and the lowest title (2 for kinds 3, 0x10 and 0x13). |  |  | `0x00507a58` |
| 7 | Location and parents | automatic | `mother_found && father_found` | Finish | A child is born: it inherits faith, family and name from a parent and its attributes are mixed from both parents. |  | `gm_LookupEntityRecordById` `gm_RandomMod` `gm_RandomFloat01` | `0x00507b7c` |
| 8 | Location and parents | automatic |  | Assign family id | No parents: the person is a founder with random attributes from the template of its profession or category. |  | `gm_MapEntityStatRange` `gm_RandomStatModifier` `gm_RandomMod` | `0x00508072` |
| 9 | Assign family id | automatic | `(kind == 6 \|\| kind == 7 \|\| kind == 5) && player_families >= 0x10` | Failed | A player or rival dynasty is requested but 16 such families exist already. The slot stays initialised when this path fails. | `ret = -1` |  | `0x0050835e` |
| 10 | Assign family id | automatic | `kind == 6 \|\| kind == 7 \|\| kind == 5` | Finish | Players and rival dynasties (kinds 5, 6, 7) get a dynasty number with bit 0x8000 set in the family word +0x50. |  | `gm_GetEntityTableEntry` | `0x0050836a` |
| 11 | Assign family id | automatic | `kind >= 0xa` | Finish | Non person kinds get the fixed family word 0x7fff, meaning no family. |  |  | `0x00508335` |
| 12 | Assign family id | automatic |  | Finish | An ordinary townsman founds the next numbered family (counter at 0x6f1bb8). |  |  | `0x00508340` |
| 13 | Finish | automatic |  | Created | The person gets a random first name matching its sex. Kinds 3, 4, 2 and 0x13 get a bonus of 0x2a on one random attribute. | `ret = 0` | `ahm_ResetEntityState` `gm_RandomMod` | `0x00508524` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | gm_CreateCharacterEntity(kind, mother, father, ...) | The game needs a new person: a townsman at start, a newborn child, a player or a ruler. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `free_slot` | input | bool | 1 |  | A slot with index word 0xffff exists. |
| `dead_slot` | input | bool | 0 |  | A slot with kind byte +2 equal to 0x0f exists. Kind 0x0f marks a dead character. |
| `kind` | input | int | 1 | 0..22 | First argument, written to kind byte +2. |
| `preset_found` | input | bool | 1 |  | gm_PickUnusedPresetCharacter returns a preset. |
| `mother_found` | input | bool | 0 |  | The mother id argument resolves to a character. |
| `father_found` | input | bool | 0 |  | The father id argument resolves to a character. |
| `player_families` | input | int | 0 | 0..16 | Counter at 0x6f1bbc, families of kinds 5, 6 and 7. |
| `active` | internal | int | 0 | 0..768 | Counter at 0x6f1bc0, characters in use. |
| `ret` | output | int | 0 |  | -1 on failure, otherwise 0 stands for the slot index. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_CreateCharacterEntity` | native disassembly | SIZE_MISMATCH | GOLD `0x00507690` | [`gm_CreateCharacterEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CreateCharacterEntity.c) |

## Notes

- Read from Gold 0x00507690 (3872 bytes, C status SIZE_MISMATCH). The function has no GoldTL or GoldDETL address in the repository.
- Verified in the listing: the two slot searches, the -1 returns at 0x0050770c and 0x0050835e, the kind 0x10 and 0x15/0x16 branches, both parent lookups at 0x00507b4d and 0x00507b60, the family id branches at 0x00508321..0x0050836a and the call to ahm_ResetEntityState at 0x00508524.
- Not verified: the attribute, relation, age and name computations between 0x00507b83 and 0x00508072 (child path) and between 0x00508072 and 0x00508321 (founder path), the home or work building assignment at 0x00507a58..0x00507ab7, and where the child path joins the tail. The player_families increment was not located.
- The reading of kinds 5, 6 and 7 as dynasties and of 0x0f as dead follows their use in this function and in the privilege handlers. Other kind values were not named.
