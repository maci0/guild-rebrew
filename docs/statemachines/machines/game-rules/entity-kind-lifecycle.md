# Character kind changes

Generated from [`data/game-rules/entity-kind-lifecycle.json`](../../data/game-rules/entity-kind-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

The kind byte at character +2 says what a person is: human player, computer dynasty, ordinary citizen, newborn. This machine collects the kind changes made by the yearly update, by inheritance, by succession after the death of a player character and by the loss of a player dynasty.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/entity-kind-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 9 | 20 | `entity + 2` |

Reviewed: a second reader compared every transition with the code.

![Character kind changes](../../svg/game-rules/entity-kind-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No record" as s0
    state "0x12 Newborn of a player" as s1
    state "8 Child of a family" as s2
    state "3 or 9 Adult citizen or replaced record" as s3
    state "4 Immigrant" as s4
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
    s0 --> s0: born [!alloc_ok]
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
    s6 --> s5: dynasty-lost [kind == 6 && !alive && players_left]
    s6 --> s8: dynasty-lost [!players_left]
    s6 --> s6: dynasty-lost
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No record |  | initial | The person does not exist yet. |  |
| 0x12 Newborn of a player | `18` | normal | A baby of a human player. A birth event is staged for 8 to 11 o'clock on the day that lies 8 hours ahead (the next morning when the birth happens late in the day); the kind keeps the baby out of the normal updates until the round change. |  |
| 8 Child of a family | `8` | normal | A child of a family: a family member without property that takes no AI turns (gm_IsNpcEntityState is false for 8). Like every kind below 10, it is aged each round. |  |
| 3 or 9 Adult citizen or replaced record | `3, 9` | normal | Kind 3 is an adult citizen and gets AI turns; kind 9 is a replaced record. The inheritance code treats both like 8. |  |
| 4 Immigrant | `4` | normal | Kind 4, the immigrant: a non player character that acts for itself through the AI. An heir of kind 3, 8 or 9 becomes kind 4 here when he inherits buildings from someone who was not a computer dynasty. |  |
| 5 Computer dynasty | `5` | normal | A rival dynasty run by the AI; it gets an AI turn on every sweep. |  |
| 6 or 7 Human player | `6, 7` | normal | The character of a human player: 6 on this machine, 7 for a remote player. |  |
| 9 Replaced record | `9` | normal | The old slot of an heir after succession. It holds the data of the deceased, is marked 9 and killed at once. |  |
| Game over |  | final | No human player is alive; the game loop exits. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No record | create | `start_kind == 6 \|\| start_kind == 7` | 6 or 7 Human player | A human player character is created at game start. | `kind = start_kind` |  | `0x00507772` |
| 1 | No record | create | `start_kind == 5` | 5 Computer dynasty | A computer dynasty character is created. | `kind = 5` |  | `0x00507772` |
| 2 | No record | create | `start_kind == 4` | 4 Immigrant | An AI character with property is created. | `kind = 4` |  | `0x00507772` |
| 3 | No record | create | `start_kind == 8` | 8 Child of a family | A dependant is created directly. | `kind = 8` |  | `0x00507772` |
| 4 | No record | create |  | 3 or 9 Adult citizen or replaced record | Any other kind. Only 3 and 9 matter for this machine; the other kinds (workers, masters, churchyard helpers, scratch records) never change kind here. | `kind = start_kind` |  | `0x00507772` |
| 5 | No record | born | `!alloc_ok` | No record | The pregnancy is due (+0x7c above 1.0) and its counter is reset, but the father record is gone or the host refused the allocation, so no child is created. |  | `cm_RequestChangeFloat` `gm_LookupEntityRecordById` `cm_RequestAllocSpieler` | `gm_UpdateEntityPregnancy.c:135` |
| 6 | No record | born | `player_parent` | 0x12 Newborn of a player | A couple where one parent is a human player (kind 6 or 7) has a child: the record is allocated as kind 8, then marked 0x12 by a field delta, and a birth event is staged for 8 to 11 o'clock. | `kind = 0x12` | `cm_RequestChangeFloat` `cm_RequestAllocSpieler` `cm_GetCommandStatus` `cm_GetCommandResult` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `cm_EnqueueStagedPacket` | `gm_UpdateEntityPregnancy.c:142` |
| 7 | No record | born |  | 8 Child of a family | Other couples get a child record of kind 8 without ceremony. | `kind = 8` | `cm_RequestChangeFloat` `cm_RequestAllocSpieler` `cm_GetCommandStatus` | `gm_UpdateEntityPregnancy.c:131` |
| 8 | 0x12 Newborn of a player | round |  | 8 Child of a family | At the round change every newborn becomes an ordinary dependant. | `kind = 8` | `cm_RequestChangeAttribute` | `0x004ff126` |
| 9 | 8 Child of a family | round | `alive` | 8 Child of a family | Each round the person ages by a year. When the age word +0xa equals the float +0x20 minus 1 and the person has a character instance (+0x184), the model becomes stallbursche_MANN or magd_FRAU. The same ageing runs for every kind below 10 and for kind 0x14 whose alive byte is set; their kind does not change. |  | `gm_AgeAndUpdateEntity` `cm_SendSwapEntityModel` | `0x004ff18a` |
| 10 | 8 Child of a family | inherit | `got_buildings && from_dynasty` | 5 Computer dynasty | The heir of a computer dynasty character continues the dynasty and receives treasury and buildings. | `kind = 5` | `cm_RequestMoveCredits` `cm_RequestChangeAttribute` | `0x00509c4d` |
| 11 | 8 Child of a family | inherit | `got_buildings` | 4 Immigrant | An heir who receives buildings becomes an AI character with property. | `kind = 4` | `cm_RequestMoveCredits` `cm_RequestChangeAttribute` | `0x00509c4d` |
| 12 | 8 Child of a family | inherit |  | 8 Child of a family | No building other than city property went to the heir: the treasury and the wealth figure of the deceased (+0x1a8) are still passed on, but the kind stays. |  | `gm_SumTreasury` `cm_RequestMoveCredits` `gm_CalcPersonWealth` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` | `0x00509c9b` |
| 13 | 3 or 9 Adult citizen or replaced record | inherit | `got_buildings && from_dynasty` | 5 Computer dynasty | Same rule for kinds 3 and 9: the heir of a computer dynasty continues it. | `kind = 5` | `cm_RequestMoveCredits` `cm_RequestChangeAttribute` | `0x00509c4d` |
| 14 | 3 or 9 Adult citizen or replaced record | inherit | `got_buildings` | 4 Immigrant | Same rule for kinds 3 and 9: inherited buildings make the heir kind 4. | `kind = 4` | `cm_RequestMoveCredits` `cm_RequestChangeAttribute` | `0x00509c4d` |
| 15 | 8 Child of a family | succeed |  | 9 Replaced record | Succession: the data of the heir moves into the slot of the dead player (which keeps id, kind and slot index, so the player goes on as the heir). The old heir slot gets the data of the deceased, kind 9, and is killed. | `kind = 9` | `gm_LookupEntityRecordById` `gm_ResetMissionEntry` `gm_AssignBuildingOwner` `gm_CalcPersonWealth` `he_FreeActionsByKind` `he_ClearEntityActions` `amt_ClearEntityOffices` `gm_KillSpieler` | `0x00509891` |
| 16 | 6 or 7 Human player | succeed |  | 6 or 7 Human player | Seen from the player slot: it now holds the heir, with 4 action points, cleared per round flags, the wealth figure of the deceased and the kind 9 objects (heirlooms) of the deceased. |  | `gm_CalcPersonWealth` `gm_AddObjekt` | `0x005099b0` |
| 17 | 6 or 7 Human player | dynasty-lost | `kind == 6 && !alive && players_left` | 5 Computer dynasty | A local human player (kind 6) died without an heir while another kind 6 record still lives: the slot becomes a computer dynasty with a new random name and family serial, and its running actions and cutscenes are freed. A dead kind 7 slot is not changed here. | `kind = 5` | `he_FreeAction` `cut_FreeCutscene` | `gm_ResetDynastySlot.c:100` |
| 18 | 6 or 7 Human player | dynasty-lost | `!players_left` | Game over | No living human player is left, so the game ends. | `game_over = 1` |  | `gm_ResetDynastySlot.c:78` |
| 19 | 6 or 7 Human player | dynasty-lost |  | 6 or 7 Human player | The slot is alive or is of kind 7; nothing changes. |  |  | `gm_ResetDynastySlot.c:81` |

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
| `kind` | output | int | 8 | 0 = worker, 1 = master or foreman, 2 = house owner outside the dynasties, 3 = adult citizen, 4 = immigrant, 5 = computer dynasty, 6 = local human player, 7 = another human player, 8 = child of a family, 9 = replaced record, 10 = 0x0A the town itself, 11 = 0x0B cart escort fighter, 12 = 0x0C one of the two judges, 13 = 0x0D hired agent, 14 = 0x0E the dark corner's rogue, 15 = 0x0F dead, 16 = 0x10 hired person, 17 = 0x11 agent, 18 = 0x12 newborn of a player, 19 = 0x13 council applicant, 20 = 0x14 churchyard helper | Value of the kind byte. |
| `game_over` | output | bool | 0 |  | main_ExitGameLoopFlag was set because no human player is left. |
| `alloc_ok` | input | bool | 1 |  | gm_UpdateEntityPregnancy found the father (mother +0x5c) and cm_RequestAllocSpieler did not end with status 2. |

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

- [Pregnancy and birth](pregnancy-cycle.md): Each time a married woman is aged, gm_UpdateEntityPregnancy adds a fertility step to the float at character +0x7c (cm_RequestChangeFloat adds its value). Once the sum is above 1.0 a child is born on the next update and the value drops to between -0.5 and 0.

## Notes

- Native checks (GoldTL): gm_UpdateActiveEntities 0x004ff0f0 (NEAR_MATCHING) writes kind 8 over 0x12 through a field delta and ages records with kind below 10 or equal to 0x14 whose alive byte is set. gm_TransferEntityBuildings 0x005099e0 (SIZE_MISMATCH) computes the new kind as 4 + (kind of deceased == 5) at 0x00509c49 and applies it only if buildings were transferred and the heir kind is 3, 8 or 9. gm_TransferDynastyEstate 0x00509620 (NEAR_MATCHING) writes kind 9 into the copy at 0x00509891, sets the action points (+0x194) to 4 and +0x1c8 to 0 at 0x005099b0 and calls gm_KillSpieler at 0x005099c4.
- The create event relies on the Gold edition body of gm_CreateCharacterEntity (SIZE_MISMATCH, 0x00507690): at 0x00507772 the kind argument is written to byte +2 of the new record. The rest of that function is documented in character-entity-create and was not re-read here. GoldTL allocates through cm_RequestAllocSpieler with the kind as first argument.
- Kind names follow the maintainer's reading of the native code: 0 worker, 1 master or foreman, 2 house owner outside the dynasties (inference), 3 adult citizen, 4 immigrant, 5 computer dynasty, 6 local human player, 7 another human player, 8 child of a family, 0x0A the town, 0x0B cart escort fighter, 0x0C the two judges and 0x0D hired agent (both seen in running games), 0x0E the dark corner's rogue, 0x0F dead, 0x10 hired person, 0x11 agent, 0x12 newborn, 0x13 council applicant, 0x14 churchyard helper (seen in running games). Kind 9 is the replaced record of this machine. gm_IsNpcEntityState counts 2, 3, 4 and 5 as AI driven.
- gm_TransferEntityBuildings also returns category 2 buildings to the city, moves the treasury, and writes the news texts 0x1c4a to 0x1c4e. When the city inherits a workshop, action 0x1b (HE_GEB_VERKAUFEN) offers it for sale and employees get action 0x31 (HE_ENTLASSEN).
- In gm_ResetDynastySlot the second inner loop compares against the kill list instead of the keep list (kill[i] == u->kind under the keep loop bound), so action_state = -1 is applied to kinds 0x5d (HE_NACHWUCHS) and 0x11 (HE_MESSAGEBOX) only if they survived the first loop, which they do not. This is as written in the source.
- gm_TransferDynastyEstate returns -1 without changes when the deceased record is missing (GoldTL 0x0050963b) and -2 when the heir is missing (0x005096cd); by then the deceased's mission entry was reset, his category 2 buildings went to the city and nothing else changed. gm_UpdateActiveEntities ends with gm_MaintainNpcPopulation (0x004ff1fa).
