# Mission deed counter

Generated from [`data/game-rules/mission-action-counter.json`](../../data/game-rules/mission-action-counter.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Missions, scripts and debug keys](map-game-rules-missions.md)

Campaign missions of five kinds count deeds of the player: gm_IncrementMissionActionCount adds one to the counter of the active mission when the deed kind matches the mission kind. Other mission kinds are checked from game state and ignore this call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/mission-action-counter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 8 | `mission + 0x1c` |

Reviewed: a second reader compared every transition with the code.

![Mission deed counter](../../svg/game-rules/mission-action-counter.svg)

```mermaid
stateDiagram-v2
    state "No deed counted" as s0
    state "Deeds counted" as s1
    [*] --> s0
    s0 --> s0: deed [!has_mission]
    s0 --> s1: deed [(kind == 0xb || kind == 0x13 || kind == 0x17 ||…]
    s0 --> s0: deed [kind == 0xb || kind == 0x13 || kind == 0x17 || …]
    s0 --> s0: deed
    s1 --> s1: deed [!has_mission]
    s1 --> s1: deed [(kind == 0xb || kind == 0x13 || kind == 0x17 ||…]
    s1 --> s1: deed [kind == 0xb || kind == 0x13 || kind == 0x17 || …]
    s1 --> s1: deed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No deed counted | `0` | initial | The mission counter is still 0: the player has not done the required deed. |  |
| Deeds counted | `> 0` | normal | At least one deed is counted. The comparison with the goal of the mission is made by the mission check, outside this file. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No deed counted | deed | `!has_mission` | No deed counted | The character has no mission (free play or an AI character). | `ret = 0` |  | `gm_IncrementMissionActionCount.c:21` |
| 1 | No deed counted | deed | `(kind == 0xb \|\| kind == 0x13 \|\| kind == 0x17 \|\| kind == 0x1c \|\| kind == 0x28) && mission_kind == kind` | Deeds counted | The first deed of the kind the mission asks for is counted. | `count++`<br>`ret = 1` |  | `gm_IncrementMissionActionCount.c:31` |
| 2 | No deed counted | deed | `kind == 0xb \|\| kind == 0x13 \|\| kind == 0x17 \|\| kind == 0x1c \|\| kind == 0x28` | No deed counted | A counting deed, but the mission asks for something else. | `ret = 1` |  | `gm_IncrementMissionActionCount.c:33` |
| 3 | No deed counted | deed |  | No deed counted | All other mission kinds are state checks, not counters. | `ret = 0` |  | `gm_IncrementMissionActionCount.c:59` |
| 4 | Deeds counted | deed | `!has_mission` | Deeds counted | The character has no mission (free play or an AI character). | `ret = 0` |  | `gm_IncrementMissionActionCount.c:21` |
| 5 | Deeds counted | deed | `(kind == 0xb \|\| kind == 0x13 \|\| kind == 0x17 \|\| kind == 0x1c \|\| kind == 0x28) && mission_kind == kind` | Deeds counted | The deed is the one the mission asks for and is counted. | `count++`<br>`ret = 1` |  | `gm_IncrementMissionActionCount.c:31` |
| 6 | Deeds counted | deed | `kind == 0xb \|\| kind == 0x13 \|\| kind == 0x17 \|\| kind == 0x1c \|\| kind == 0x28` | Deeds counted | A counting deed, but the mission asks for something else. | `ret = 1` |  | `gm_IncrementMissionActionCount.c:33` |
| 7 | Deeds counted | deed |  | Deeds counted | All other mission kinds are state checks, not counters. | `ret = 0` |  | `gm_IncrementMissionActionCount.c:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `deed` | gm_IncrementMissionActionCount(entity, kind) | A blackmail, a trial, a recorded crime of the local player, a won defence or a wedding has just happened. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_mission` | input | bool | 1 |  | gm_FindMissionByEntityId finds a mission whose entity id (mission +4) equals the character's id (record +4). The callers pass the character record. |
| `mission_kind` | input | int | 11 | 0..64 | Kind of the active mission (mission +0). |
| `kind` | input | int | 11 | 11 = 0xb Erpressung (blackmail) started, 19 = 0x13 Prozess (trial), 23 = 0x17 crime recorded with the local player as offender, 28 = 0x1c battle ended as defender, 40 = 0x28 wedding | Deed kind passed by the caller. |
| `count` | output | int | 0 |  | Mission +0x1c: deeds counted. |
| `ret` | output | int | 0 | 0..1 | Return value: 1 for a counting kind, else 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_IncrementMissionActionCount` | C source | RELOC | GOLDTL `0x004b4650` | [`gm_IncrementMissionActionCount.c`](../../../../src/Develop/DieGildeAddOn/game/gm_IncrementMissionActionCount.c) |

## Notes

- Callers: he_StartDuellChallenge (0xb; despite its name it starts kind 0x45, HE_ERPRESSUNG (blackmail), and counts only a real blackmail of the local player, with +0xb4 = 0, not an interrogation), cut_RunProzess (0x13), d2_ShowCombatEndCutscene for the defender (0x1c), cut_PlayHochzeitCutscene for both partners (0x28). cm_ExAddStraftat (command.c, GoldTL 0x004c9a10 RELOC, call at 0x004c9a62) passes 0x17 when a new crime entry is added and its offender (source +0x26) is the local player (kind 6).
- Named non counting kinds in the source: HAS_THREE_FULLY_EQUIPPED_BUILDINGS, CHECK_SECONDARY_AMOUNT_THRESHOLD, HAS_MIN_ENTITY_GOLD, HAS_THREE_TYPE7_ENTITIES, HAS_THREE_ENTITY_HOLDINGS, HAS_ENTITY_TYPES13_AND_OPTIONAL_OWNERSHIP.
