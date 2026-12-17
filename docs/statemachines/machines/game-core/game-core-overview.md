# World records overview

Generated from [`data/game-core/game-core-overview.json`](../../data/game-core/game-core-overview.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md)

The records the whole game is built on: the world tables, buildings (Gebaeude), objects (Objekte), characters, the market availability and the game clock.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/game-core-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 7 | 12 |  |

![World records overview](../../svg/game-core/game-core-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "World unchanged" as s0
    state "Game clock and season" as s1
    state "Game world tables lifecycle" as s2
    state "Gebaeude record lifecycle" as s3
    state "Market availability refresh" as s4
    state "Objekt record lifecycle" as s5
    state "Spieler slot lifecycle" as s6
    [*] --> s0
    s0 --> s1: to-gm-game-clock
    s1 --> s0: done
    s0 --> s2: to-gm-world-tables-lifecycle
    s2 --> s0: done
    s0 --> s3: to-gm-gebaeude-lifecycle
    s3 --> s0: done
    s0 --> s4: to-gm-market-availability-refresh
    s4 --> s0: done
    s0 --> s5: to-gm-objekt-lifecycle
    s5 --> s0: done
    s0 --> s6: to-gm-spieler-slot-lifecycle
    s6 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| World unchanged |  | initial | The tables hold their values and nothing is created or removed. |  |
| Game clock and season |  | normal | The game clock is a 14-byte block: round counter, hour, minute, second. Adding time carries seconds into minutes, minutes into hours and hours into the round counter. | [Game clock and season](gm-game-clock.md) |
| Game world tables lifecycle |  | normal | Tracks the four heap tables every spiel.c function depends on: building prototypes (lpGebaeudePROT), building instances (lpGebaeudeINST), object prototypes (lpObjektePROT) and object instances (lpObjekteINST). gm_Open allocates and loads them, the reset functions empty them, gm_CleanupAllEntities frees them. | [Game world tables lifecycle](gm-world-tables-lifecycle.md) |
| Gebaeude record lifecycle |  | normal | Life of one record in lpGebaeudeINST (0x100 records of 0xa9 bytes). | [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md) |
| Market availability refresh |  | normal | Recomputes which of the 85 market slots of the active town are available. A slot is available when some building's production room holds the slot's product, or when the product is an ingredient of an available one. | [Market availability refresh (gm_ObjectsAvailble)](gm-market-availability-refresh.md) |
| Objekt record lifecycle |  | normal | Life of one record in lpObjekteINST (0x5008 records of 0x43 bytes). Objekte are goods, rooms, storage areas, carts and other things that hang in a tree below a building, a character slot or another object. The record's type word is 0 while free. | [Objekt (object) record lifecycle](gm-objekt-lifecycle.md) |
| Spieler slot lifecycle |  | normal | Life of one of the 0x300 character slots of 0x21c bytes. Spieler here means every person in the game, not only human players. The id word at +0 is 0xffff while the slot is free. | [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | World unchanged | to-gm-game-clock |  | Game clock and season | Time is added to the game clock. |  |  |  |
| 1 | Game clock and season | done |  | World unchanged | Game clock and season has finished its step and control returns to the caller. |  |  |  |
| 2 | World unchanged | to-gm-world-tables-lifecycle |  | Game world tables lifecycle | A world is loaded or closed. |  |  |  |
| 3 | Game world tables lifecycle | done |  | World unchanged | Game world tables lifecycle has finished its step and control returns to the caller. |  |  |  |
| 4 | World unchanged | to-gm-gebaeude-lifecycle |  | Gebaeude record lifecycle | A building is built, changes its owner or is torn down. |  |  |  |
| 5 | Gebaeude record lifecycle | done |  | World unchanged | Gebaeude record lifecycle has finished its step and control returns to the caller. |  |  |  |
| 6 | World unchanged | to-gm-market-availability-refresh |  | Market availability refresh | The market checks which goods are for sale. |  |  |  |
| 7 | Market availability refresh | done |  | World unchanged | Market availability refresh has finished its step and control returns to the caller. |  |  |  |
| 8 | World unchanged | to-gm-objekt-lifecycle |  | Objekt record lifecycle | An object is created, moved or removed. |  |  |  |
| 9 | Objekt record lifecycle | done |  | World unchanged | Objekt record lifecycle has finished its step and control returns to the caller. |  |  |  |
| 10 | World unchanged | to-gm-spieler-slot-lifecycle |  | Spieler slot lifecycle | A person enters or leaves the game. |  |  |  |
| 11 | Spieler slot lifecycle | done |  | World unchanged | Spieler slot lifecycle has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-gm-game-clock` | Game clock and season | Time is added to the game clock: Game clock and season. |
| `to-gm-world-tables-lifecycle` | Game world tables lifecycle | A world is loaded or closed: Game world tables lifecycle. |
| `to-gm-gebaeude-lifecycle` | Gebaeude record lifecycle | A building is built, changes its owner or is torn down: Gebaeude (building) record lifecycle. |
| `to-gm-market-availability-refresh` | Market availability refresh | The market checks which goods are for sale: Market availability refresh (gm_ObjectsAvailble). |
| `to-gm-objekt-lifecycle` | Objekt record lifecycle | An object is created, moved or removed: Objekt (object) record lifecycle. |
| `to-gm-spieler-slot-lifecycle` | Spieler slot lifecycle | A person enters or leaves the game: Spieler (character) slot lifecycle. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AddTime` | C source | EXACT | GOLDTL `0x00500bb0` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `gm_Open` | C source | EXACT | SERVER `0x10015950` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocGebaeude` | C source | SIZE_MISMATCH | SERVER `0x100174d0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_ObjectsAvailble` | C source | EXACT | SERVER `0x10015f70` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocObjekt` | C source | NEAR_MATCHING | SERVER `0x10016760` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocSpieler` | C source | EXACT | SERVER `0x10018850` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [Game clock and season](gm-game-clock.md): The game clock is a 14-byte block: round counter, hour, minute, second. Adding time carries seconds into minutes, minutes into hours and hours into the round counter. The round counter modulo 4 is the season, and gm_PackGameTime shows the counter as the year 1400 + n with month 1, 4, 7 or 10.
- [Game world tables lifecycle](gm-world-tables-lifecycle.md): Tracks the four heap tables every spiel.c function depends on: building prototypes (lpGebaeudePROT), building instances (lpGebaeudeINST), object prototypes (lpObjektePROT) and object instances (lpObjekteINST). gm_Open allocates and loads them, the reset functions empty them, gm_CleanupAllEntities frees them.
- [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md): Life of one record in lpGebaeudeINST (0x100 records of 0xa9 bytes). Byte 0 is the building prototype index and is 0 while the record is free. gm_AllocGebaeude fills a free record, gm_AssignBuildingOwner binds it to a character slot, gm_CleanupBuildingEntity releases it.
- [Market availability refresh (gm_ObjectsAvailble)](gm-market-availability-refresh.md): Recomputes which of the 85 market slots of the active town are available. A slot is available when some building's production room holds the slot's product, or when the product is an ingredient of an available one. Missing product objects are then created in the market stalls and the stall counters are refreshed.
- [Objekt (object) record lifecycle](gm-objekt-lifecycle.md): Life of one record in lpObjekteINST (0x5008 records of 0x43 bytes). Objekte are goods, rooms, storage areas, carts and other things that hang in a tree below a building, a character slot or another object. The record's type word is 0 while free. Amount changes go through gm_AddObjekt, gm_SubObjekt and gm_SubObjectNoKill.
- [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md): Life of one of the 0x300 character slots of 0x21c bytes. Spieler here means every person in the game, not only human players. The id word at +0 is 0xffff while the slot is free. The state byte at +2 is the character's role and becomes 0xf when the character is dead but its data is kept for family trees.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
