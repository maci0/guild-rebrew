# Character kind changes

Generated from [`data/game-rules/entity-kind-lifecycle.json`](../../data/game-rules/entity-kind-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

The kind byte at character +2 says what a person is: human player, computer dynasty, ordinary citizen, newborn. This machine collects the kind changes made by the yearly update, by inheritance, by succession after the death of a player character and by the loss of a player dynasty.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/entity-kind-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 9 | 19 | `entity + 2` |

Not yet reviewed by a second reader.

![Character kind changes](../../svg/game-rules/entity-kind-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No record" as s0
    state "0x12 Newborn of a player" as s1
    state "8 Dependant" as s2
    state "3 or 9 Other non owning kinds" as s3
    state "4 AI character with property" as s4
    state "5 Computer dynasty" as s5
    state "6 or 7 Human player" as s6
    state "9 Replaced record" as s7
    state "Game over" as s8
    [*] --> s0
    s0 --> s6: create [start_kind == 6 || start_kind == 7]
    s0 --> s5: create [start_kind == 5]
    s0 --> s4: create [start_kind == 4]
    s0 --> s2: create [start_kind == 8]
    s0 --> s3: create
    s0 --> s1: born [player_parent]
    s0 --> s2: born
    s1 --> s2: round
    s2 --> s2: round [alive]
    s2 --> s5: inherit [got_buildings && from_dynasty]
    s2 --> s4: inherit [got_buildings]
    s2 --> s2: inherit
    s3 --> s5: inherit [got_buildings && from_dynasty]
    s3 --> s4: inherit [got_buildings]
    s2 --> s7: succeed
    s6 --> s6: succeed
    s6 --> s5: dynasty-lost [!alive && players_left]
    s6 --> s8: dynasty-lost [!players_left]
    s6 --> s6: dynasty-lost
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No record |  | initial | The person does not exist yet. |  |
| 0x12 Newborn of a player | `18` | normal | A baby of a human player. The birth is announced to the player by a scheduled event the next morning; the kind keeps the baby out of the normal updates until the round change. |  |
| 8 Dependant | `8` | normal | A family member without property: a child or relative that is aged each round but takes no AI turns (gm_IsNpcEntityState is false for 8). |  |
| 3 or 9 Other non owning kinds | `3, 9` | normal | Kinds 3 and 9 are treated like 8 by the inheritance code. Kind 3 gets AI turns. Their exact roles are not established in this file set. |  |
| 4 AI character with property | `4` | normal | A non player character that owns buildings and acts for itself through the AI. |  |
| 5 Computer dynasty | `5` | normal | A rival dynasty run by the AI; it gets an AI turn on every sweep. |  |
| 6 or 7 Human player | `6, 7` | normal | The character of a human player: 6 on this machine, 7 for a remote player. |  |
| 9 Replaced record | `9` | normal | The old slot of an heir after succession. It holds the data of the deceased, is marked 9 and killed at once. |  |
| Game over |  | final | No human player is alive; the game loop exits. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No record | create | `start_kind == 6 \|\| start_kind == 7` | 6 or 7 Human player | A human player character is created at game start. | `kind = start_kind` |  | `0x00507772` |
| 1 | No record | create | `start_kind == 5` | 5 Computer dynasty | A computer dynasty character is created. | `kind = 5` |  | `0x00507772` |
| 2 | No record | create | `start_kind == 4` | 4 AI character with property | An AI character with property is created. | `kind = 4` |  | `0x00507772` |
| 3 | No record | create | `start_kind == 8` | 8 Dependant | A dependant is created directly. | `kind = 8` |  | `0x00507772` |
| 4 | No record | create |  | 3 or 9 Other non owning kinds | Any other kind. Only 3 and 9 matter for this machine; the other kinds (workers, servants, scratch records) never change kind here. | `kind = start_kind` |  | `0x00507772` |
| 5 | No record | born | `player_parent` | 0x12 Newborn of a player | A player couple has a child: the record is created and marked 0x12, and a birth event is staged for 8 to 11 in the morning. | `kind = 0x12` | `cm_RequestAllocSpieler` `cm_EnqueueStagedPacket` | `gm_UpdateEntityPregnancy.c:142` |
| 6 | No record | born |  | 8 Dependant | Other couples get a child record of kind 8 without ceremony. | `kind = 8` | `cm_RequestAllocSpieler` | `gm_UpdateEntityPregnancy.c:131` |
| 7 | 0x12 Newborn of a player | round |  | 8 Dependant | At the round change every newborn becomes an ordinary dependant. | `kind = 8` | `cm_RequestChangeAttribute` | `0x004ff126` |
| 8 | 8 Dependant | round | `alive` | 8 Dependant | Each round the person ages by a year. A child that comes of age gets the model stallbursche_MANN or magd_FRAU. |  | `gm_AgeAndUpdateEntity` | `0x004ff18a` |
| 9 | 8 Dependant | inherit | `got_buildings && from_dynasty` | 5 Computer dynasty | The heir of a computer dynasty character continues the dynasty and receives treasury and buildings. | `kind = 5` | `cm_RequestMoveCredits` `cm_RequestChangeAttribute` | `0x00509c4d` |
| 10 | 8 Dependant | inherit | `got_buildings` | 4 AI character with property | An heir who receives buildings becomes an AI character with property. | `kind = 4` | `cm_RequestMoveCredits` `cm_RequestChangeAttribute` | `0x00509c4d` |
| 11 | 8 Dependant | inherit |  | 8 Dependant | Nothing but money was inherited (the only buildings went to the city), so the kind stays. |  |  | `0x00509cc2` |
| 12 | 3 or 9 Other non owning kinds | inherit | `got_buildings && from_dynasty` | 5 Computer dynasty | Same rule for kinds 3 and 9: the heir of a computer dynasty continues it. | `kind = 5` | `cm_RequestChangeAttribute` | `0x00509c4d` |
| 13 | 3 or 9 Other non owning kinds | inherit | `got_buildings` | 4 AI character with property | Same rule for kinds 3 and 9: inherited buildings make an AI owner. | `kind = 4` | `cm_RequestChangeAttribute` | `0x00509c4d` |
| 14 | 8 Dependant | succeed |  | 9 Replaced record | Succession: the data of the heir moves into the slot of the dead player (which keeps id, kind and slot index, so the player goes on as the heir). The old heir slot gets the data of the deceased, kind 9, and is killed. | `kind = 9` | `he_ClearEntityActions` `amt_ClearEntityOffices` `gm_KillSpieler` | `0x00509891` |
| 15 | 6 or 7 Human player | succeed |  | 6 or 7 Human player | Seen from the player slot: it now holds the heir, with 4 action points, cleared per round flags, the wealth figure of the deceased and the kind 9 objects (heirlooms) of the deceased. |  | `gm_CalcPersonWealth` `gm_AddObjekt` | `0x005099b0` |
| 16 | 6 or 7 Human player | dynasty-lost | `!alive && players_left` | 5 Computer dynasty | A human player died without an heir while others still play: the slot becomes a computer dynasty with a new random name and family serial, and its running actions and cutscenes are freed. | `kind = 5` | `he_FreeAction` `cut_FreeCutscene` | `gm_ResetDynastySlot.c:100` |
| 17 | 6 or 7 Human player | dynasty-lost | `!players_left` | Game over | No living human player is left, so the game ends. | `game_over = 1` |  | `gm_ResetDynastySlot.c:78` |
| 18 | 6 or 7 Human player | dynasty-lost |  | 6 or 7 Human player | The slot is alive; nothing changes. |  |  | `gm_ResetDynastySlot.c:81` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | Character allocated | Game setup, immigration or another caller creates a character with a given kind (see character-entity-create). |
| `born` | Birth | gm_UpdateEntityPregnancy allocates a child record. |
| `round` | Round change | gm_UpdateActiveEntities in the round update. |
| `inherit` | gm_TransferEntityBuildings(dead, heir) | A character died and this record is the heir. |
| `succeed` | gm_TransferDynastyEstate(dead, heir) | This record is the heir that takes over the identity of a dead player character. |
| `dynasty-lost` | gm_ResetDynastySlot(slot) | The round summary found this player slot dead. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_kind` | input | int | 3 | 0..22 | Kind argument of the character allocation. |
| `player_parent` | input | bool | 0 |  | One parent of the newborn is a human player character (kind 6 or 7). |
| `got_buildings` | input | bool | 1 |  | At least one building that is not city property went to the heir. |
| `from_dynasty` | input | bool | 0 |  | The deceased was a computer dynasty character (kind 5). |
| `alive` | input | bool | 1 |  | Alive byte +8 of the record is nonzero. |
| `players_left` | input | bool | 1 |  | Some record with kind 6 is still alive. |
| `kind` | output | int | 8 | 3 = citizen kind 3, 4 = AI owner, 5 = computer dynasty, 6 = local human player, 7 = remote human player, 8 = dependant, 9 = replaced record, 18 = 0x12 newborn of a player | Value of the kind byte. |
| `game_over` | output | bool | 0 |  | main_ExitGameLoopFlag was set because no human player is left. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateActiveEntities` | native disassembly | NEAR_MATCHING | GOLDTL `0x004ff0f0` | [`gm_UpdateActiveEntities.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateActiveEntities.c) |
| `gm_TransferEntityBuildings` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005099e0` | [`gm_TransferEntityBuildings.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TransferEntityBuildings.c) |
| `gm_TransferDynastyEstate` | native disassembly | NEAR_MATCHING | GOLDTL `0x00509620` | [`gm_TransferDynastyEstate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TransferDynastyEstate.c) |
| `gm_ResetDynastySlot` | C source | RELOC | GOLDTL `0x005413d0` | [`gm_ResetDynastySlot.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ResetDynastySlot.c) |
| `gm_UpdateEntityPregnancy` | C source | RELOC | GOLDTL `0x004ff490` | [`gm_UpdateEntityPregnancy.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateEntityPregnancy.c) |
| `gm_IsNpcEntityState` | C source | EXACT | GOLDTL `0x0047d220` | [`gm_IsNpcEntityState.c`](../../../../src/Develop/DieGildeAddOn/game/gm_IsNpcEntityState.c) |
| `gm_CreateCharacterEntity` | native disassembly | SIZE_MISMATCH | GOLD `0x00507690` | [`gm_CreateCharacterEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CreateCharacterEntity.c) |

## Sub-machines

- [Pregnancy and birth](pregnancy-cycle.md): Each time a married woman is aged, gm_UpdateEntityPregnancy rolls a fertility value into the float at character +0x7c. A value above 1.0 means a child is born on the next update; the value then drops below zero.

## Notes

- Native checks (GoldTL): gm_UpdateActiveEntities 0x004ff0f0 (NEAR_MATCHING) writes kind 8 over 0x12 through a field delta and ages records with kind below 10 or equal to 0x14 whose alive byte is set. gm_TransferEntityBuildings 0x005099e0 (SIZE_MISMATCH) computes the new kind as 4 + (kind of deceased == 5) at 0x00509c49 and applies it only if buildings were transferred and the heir kind is 3, 8 or 9. gm_TransferDynastyEstate 0x00509620 (NEAR_MATCHING) writes kind 9 into the copy at 0x00509891, sets the action points (+0x194) to 4 and +0x1c8 to 0 at 0x005099b0 and calls gm_KillSpieler at 0x005099c4.
- The create event relies on the Gold edition body of gm_CreateCharacterEntity (SIZE_MISMATCH, 0x00507690): at 0x00507772 the kind argument is written to byte +2 of the new record. The rest of that function is documented in character-entity-create and was not re-read here. GoldTL allocates through cm_RequestAllocSpieler with the kind as first argument.
- Kind names: 6 and 7 as human player and 5 as computer dynasty agree with the ai and actions slices; 0x0f marks a dead record (character-entity-create). The names used here for 4, 8, 3 and 9 are inferred from this code and gm_IsNpcEntityState, which counts 2, 3, 4 and 5 as AI driven.
- gm_TransferEntityBuildings also returns category 2 buildings to the city, moves the treasury, and writes the news texts 0x1c4a to 0x1c4e. When the city inherits a workshop, action 0x1b (HE_GEB_VERKAUFEN) offers it for sale and employees get action 0x31 (HE_ENTLASSEN).
- In gm_ResetDynastySlot the second inner loop compares against the kill list instead of the keep list (kill[i] == u->kind under the keep loop bound), so action_state = -1 is applied to kinds 0x5d (HE_NACHWUCHS) and 0x11 (HE_MESSAGEBOX) only if they survived the first loop, which they do not. This is as written in the source.
