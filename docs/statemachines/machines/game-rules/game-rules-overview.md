# Game rules overview

Generated from [`data/game-rules/game-rules-overview.json`](../../data/game-rules/game-rules-overview.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md)

The rules that move the world: rounds and time, people and dynasties, buildings and the market, crimes and privileges, fights, tavern games and missions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/game-rules-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 8 | 14 |  |

![Game rules overview](../../svg/game-rules/game-rules-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Rules waiting" as s0
    state "Rounds, time and weather" as s1
    state "People and dynasties" as s2
    state "Buildings, goods and the market" as s3
    state "Crimes, privileges and laws" as s4
    state "Fights and movement" as s5
    state "Tavern games" as s6
    state "Missions, scripts and debug keys" as s7
    [*] --> s0
    s0 --> s1: to-map-game-rules-time
    s1 --> s0: done
    s0 --> s2: to-map-game-rules-people
    s2 --> s0: done
    s0 --> s3: to-map-game-rules-economy
    s3 --> s0: done
    s0 --> s4: to-map-game-rules-law
    s4 --> s0: done
    s0 --> s5: to-map-game-rules-combat
    s5 --> s0: done
    s0 --> s6: to-map-game-rules-games
    s6 --> s0: done
    s0 --> s7: to-map-game-rules-missions
    s7 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rules waiting |  | initial | No rule is being applied. The world waits for a tick, a round end or an order. |  |
| Rounds, time and weather |  | normal | Rounds, time and weather: the 10 machines of this part of the game and what activates them. A game minute, day or round passes, and the matching machine takes over. | [Rounds, time and weather](map-game-rules-time.md) |
| People and dynasties |  | normal | People and dynasties: the 12 machines of this part of the game and what activates them. A fact about a person changes, and the matching machine takes over. | [People and dynasties](map-game-rules-people.md) |
| Buildings, goods and the market |  | normal | Buildings, goods and the market: the 9 machines of this part of the game and what activates them. A building, its stock or a price is updated, and the matching machine takes over. | [Buildings, goods and the market](map-game-rules-economy.md) |
| Crimes, privileges and laws |  | normal | Crimes, privileges and laws: the 3 machines of this part of the game and what activates them. A deed, a privilege or a law is checked, and the matching machine takes over. | [Crimes, privileges and laws](map-game-rules-law.md) |
| Fights and movement |  | normal | Fights and movement: the 4 machines of this part of the game and what activates them. A fight or a movement order runs, and the matching machine takes over. | [Fights and movement](map-game-rules-combat.md) |
| Tavern games |  | normal | Tavern games: the 3 machines of this part of the game and what activates them. The player sits down at a tavern game, and the matching machine takes over. | [Tavern games](map-game-rules-games.md) |
| Missions, scripts and debug keys |  | normal | Missions, scripts and debug keys: the 4 machines of this part of the game and what activates them. A mission, a script command or a debug key is checked, and the matching machine takes over. | [Missions, scripts and debug keys](map-game-rules-missions.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Rules waiting | to-map-game-rules-time |  | Rounds, time and weather | A game minute, day or round passes. |  |  |  |
| 1 | Rounds, time and weather | done |  | Rules waiting | Rounds, time and weather has finished its step and control returns to the caller. |  |  |  |
| 2 | Rules waiting | to-map-game-rules-people |  | People and dynasties | A fact about a person changes. |  |  |  |
| 3 | People and dynasties | done |  | Rules waiting | People and dynasties has finished its step and control returns to the caller. |  |  |  |
| 4 | Rules waiting | to-map-game-rules-economy |  | Buildings, goods and the market | A building, its stock or a price is updated. |  |  |  |
| 5 | Buildings, goods and the market | done |  | Rules waiting | Buildings, goods and the market has finished its step and control returns to the caller. |  |  |  |
| 6 | Rules waiting | to-map-game-rules-law |  | Crimes, privileges and laws | A deed, a privilege or a law is checked. |  |  |  |
| 7 | Crimes, privileges and laws | done |  | Rules waiting | Crimes, privileges and laws has finished its step and control returns to the caller. |  |  |  |
| 8 | Rules waiting | to-map-game-rules-combat |  | Fights and movement | A fight or a movement order runs. |  |  |  |
| 9 | Fights and movement | done |  | Rules waiting | Fights and movement has finished its step and control returns to the caller. |  |  |  |
| 10 | Rules waiting | to-map-game-rules-games |  | Tavern games | The player sits down at a tavern game. |  |  |  |
| 11 | Tavern games | done |  | Rules waiting | Tavern games has finished its step and control returns to the caller. |  |  |  |
| 12 | Rules waiting | to-map-game-rules-missions |  | Missions, scripts and debug keys | A mission, a script command or a debug key is checked. |  |  |  |
| 13 | Missions, scripts and debug keys | done |  | Rules waiting | Missions, scripts and debug keys has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-map-game-rules-time` | Rounds, time and weather | A game minute, day or round passes: Rounds, time and weather. |
| `to-map-game-rules-people` | People and dynasties | A fact about a person changes: People and dynasties. |
| `to-map-game-rules-economy` | Buildings, goods and the market | A building, its stock or a price is updated: Buildings, goods and the market. |
| `to-map-game-rules-law` | Crimes, privileges and laws | A deed, a privilege or a law is checked: Crimes, privileges and laws. |
| `to-map-game-rules-combat` | Fights and movement | A fight or a movement order runs: Fights and movement. |
| `to-map-game-rules-games` | Tavern games | The player sits down at a tavern game: Tavern games. |
| `to-map-game-rules-missions` | Missions, scripts and debug keys | A mission, a script command or a debug key is checked: Missions, scripts and debug keys. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateAmbientAnimals` | C source | RELOC | GOLDTL `0x004bbd70` | [`gm_UpdateAmbientAnimals.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAmbientAnimals.c) |
| `gm_HandleAllianceCommand` | C source | RELOC | GOLDTL `0x00549c50` | [`gm_HandleAllianceCommand.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleAllianceCommand.c) |
| `gm_TryAutoUpgradeBuildingSlots` | C source | RELOC | GOLDTL `0x00487970` | [`gm_TryAutoUpgradeBuildingSlots.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TryAutoUpgradeBuildingSlots.c) |
| `gm_TryRecordCrime` | C source | RELOC | GOLDTL `0x004f4f60` | [`gm_TryRecordCrime.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TryRecordCrime.c) |
| `gm_HandleCannonAimInput` | C source | RELOC | GOLDTL `0x00536740` | [`gm_HandleCannonAimInput.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleCannonAimInput.c) |
| `gm_StepCardGameRound` | C source | RELOC | GOLDDETL `0x00495950` | [`gm_StepCardGameRound.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StepCardGameRound.c) |
| `gm_DispatchDebugMode` | C source | RELOC | GOLDTL `0x005365d0` | [`gm_DispatchDebugMode.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DispatchDebugMode.c) |

## Sub-machines

- [Buildings, goods and the market](map-game-rules-economy.md): Buildings, goods and the market: the 9 machines of this part of the game and what activates them. A building, its stock or a price is updated, and the matching machine takes over.
- [Crimes, privileges and laws](map-game-rules-law.md): Crimes, privileges and laws: the 3 machines of this part of the game and what activates them. A deed, a privilege or a law is checked, and the matching machine takes over.
- [Fights and movement](map-game-rules-combat.md): Fights and movement: the 4 machines of this part of the game and what activates them. A fight or a movement order runs, and the matching machine takes over.
- [Missions, scripts and debug keys](map-game-rules-missions.md): Missions, scripts and debug keys: the 4 machines of this part of the game and what activates them. A mission, a script command or a debug key is checked, and the matching machine takes over.
- [People and dynasties](map-game-rules-people.md): People and dynasties: the 12 machines of this part of the game and what activates them. A fact about a person changes, and the matching machine takes over.
- [Rounds, time and weather](map-game-rules-time.md): Rounds, time and weather: the 10 machines of this part of the game and what activates them. A game minute, day or round passes, and the matching machine takes over.
- [Tavern games](map-game-rules-games.md): Tavern games: the 3 machines of this part of the game and what activates them. The player sits down at a tavern game, and the matching machine takes over.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
