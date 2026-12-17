# Mission condition check

Generated from [`data/game-rules/mission-condition-check.json`](../../data/game-rules/mission-condition-check.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Missions, scripts and debug keys](map-game-rules-missions.md)

gm_CheckMissionCondition decides whether one victory condition of a mission is fulfilled. The condition number selects one of 24 tests on the player, the dynasty, its buildings or the town.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/mission-condition-check)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 55 | `request.op` |

![Mission condition check](../../svg/game-rules/mission-condition-check.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Gate and select test" as s1
    state "Condition met" as s2
    state "Condition not met" as s3
    [*] --> s0
    s0 --> s1: check
    s2 --> s1: check
    s3 --> s1: check
    s1 --> s3: [!in_world || !spec_found]
    s1 --> s2: [trigger && mission ≥ 0 && mission ≤ 5]
    s1 --> s3: [!entity_found]
    s1 --> s2: [(op == 11 || op == 19 || op == 23 || op == 28 |…]
    s1 --> s3: [op == 11 || op == 19 || op == 23 || op == 28 ||…]
    s1 --> s2: [(op == 1 || op == 6 || op == 14 || op == 22 || …]
    s1 --> s3: [(op == 1 || op == 6 || op == 14 || op == 22 || …]
    s1 --> s2: [(op == 2 || op == 7) && pred]
    s1 --> s3: [(op == 2 || op == 7)]
    s1 --> s2: [(op == 3 || op == 10 || op == 24) && pred]
    s1 --> s3: [(op == 3 || op == 10 || op == 24)]
    s1 --> s2: [(op == 5 || op == 13 || op == 21 || op == 30) &…]
    s1 --> s3: [(op == 5 || op == 13 || op == 21 || op == 30)]
    s1 --> s2: [op == 31 && pred]
    s1 --> s3: [op == 31]
    s1 --> s2: [(op == 4 || op == 9 || op == 29) && pred]
    s1 --> s3: [(op == 4 || op == 9 || op == 29)]
    s1 --> s2: [(op == 15 || op == 16 || op == 17 || op == 18 |…]
    s1 --> s3: [(op == 15 || op == 16 || op == 17 || op == 18 |…]
    s1 --> s2: [op == 8 && pred]
    s1 --> s3: [op == 8]
    s1 --> s2: [op == 12 && pred]
    s1 --> s3: [op == 12]
    s1 --> s2: [(op == 20 || op == 25 || op == 36) && pred]
    s1 --> s3: [(op == 20 || op == 25 || op == 36)]
    s1 --> s2: [(op == 26 || op == 37) && pred]
    s1 --> s3: [(op == 26 || op == 37)]
    s1 --> s2: [op == 27 && pred]
    s1 --> s3: [op == 27]
    s1 --> s2: [op == 41 && pred]
    s1 --> s3: [op == 41]
    s1 --> s2: [op == 39 && pred]
    s1 --> s3: [op == 39]
    s1 --> s2: [op == 38 && pred]
    s1 --> s3: [op == 38]
    s1 --> s2: [op == 33 && pred]
    s1 --> s3: [op == 33]
    s1 --> s2: [op == 43 && pred]
    s1 --> s3: [op == 43]
    s1 --> s2: [op == 44 && pred]
    s1 --> s3: [op == 44]
    s1 --> s2: [op == 45 && pred]
    s1 --> s3: [op == 45]
    s1 --> s2: [op == 46 && pred]
    s1 --> s3: [op == 46]
    s1 --> s2: [op == 47 && pred]
    s1 --> s3: [op == 47]
    s1 --> s2: [op == 48 && pred]
    s1 --> s3: [op == 48]
    s1 --> s2: [op == 49 && pred]
    s1 --> s3: [op == 49]
    s1 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No condition has been tested yet. |  |
| Gate and select test |  | choice | The general requirements are checked, then the condition number picks its test. |  |
| Condition met |  | normal | The condition is fulfilled. The caller got 1. |  |
| Condition not met |  | normal | The condition is not fulfilled or could not be tested. The caller got 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | check |  | Gate and select test | The mission watcher asks whether one victory condition of the running mission is fulfilled. | `ret = 0` | `gm_LookupMissionSpec` | `gm_CheckMissionCondition.c:49` |
| 1 | Condition met | check |  | Gate and select test | The next condition is tested. | `ret = 0` | `gm_LookupMissionSpec` | `gm_CheckMissionCondition.c:49` |
| 2 | Condition not met | check |  | Gate and select test | The next condition is tested. | `ret = 0` | `gm_LookupMissionSpec` | `gm_CheckMissionCondition.c:49` |
| 3 | Gate and select test | automatic | `!in_world \|\| !spec_found` | Condition not met | Conditions only count while the player is in the town view, and only for condition numbers the mission table knows. |  |  | `gm_CheckMissionCondition.c:51` |
| 4 | Gate and select test | automatic | `trigger && mission >= 0 && mission <= 5` | Condition met | A one time override: when the trigger flag is set in a mission game, the condition counts as fulfilled once and the flag is cleared. Who sets the flag was not found in the C sources; it reads like a test or cheat hook. | `trigger = 0`<br>`ret = 1` |  | `gm_CheckMissionCondition.c:55` |
| 5 | Gate and select test | automatic | `!entity_found` | Condition not met | The person the condition is about no longer exists. |  |  | `gm_CheckMissionCondition.c:59` |
| 6 | Gate and select test | automatic | `(op == 11 \|\| op == 19 \|\| op == 23 \|\| op == 28 \|\| op == 40) && level >= need` | Condition met | Conditions 11, 19, 23, 28 and 40 compare a level passed in by the caller with the level the mission table asks for. | `ret = 1` |  | `gm_CheckMissionCondition.c:98` |
| 7 | Gate and select test | automatic | `op == 11 \|\| op == 19 \|\| op == 23 \|\| op == 28 \|\| op == 40` | Condition not met | The level passed in is still below the level the mission table asks for. |  |  | `gm_CheckMissionCondition.c:98` |
| 8 | Gate and select test | automatic | `(op == 1 \|\| op == 6 \|\| op == 14 \|\| op == 22 \|\| op == 32) && pred` | Condition met | Condition 1, 6, 14, 22, 32 is fulfilled. The player's cash must exceed the amount in the mission table. | `ret = 1` | `ai_ExceedsEntityGoldThreshold` | `gm_CheckMissionCondition.c:67` |
| 9 | Gate and select test | automatic | `(op == 1 \|\| op == 6 \|\| op == 14 \|\| op == 22 \|\| op == 32)` | Condition not met | Condition 1, 6, 14, 22, 32 is not fulfilled yet. The player's cash must exceed the amount in the mission table. |  | `ai_ExceedsEntityGoldThreshold` | `gm_CheckMissionCondition.c:67` |
| 10 | Gate and select test | automatic | `(op == 2 \|\| op == 7) && pred` | Condition met | Condition 2, 7 is fulfilled. A rank or statistic of the player must reach the required value. | `ret = 1` | `gm_CheckStatRankThreshold` | `gm_CheckMissionCondition.c:70` |
| 11 | Gate and select test | automatic | `(op == 2 \|\| op == 7)` | Condition not met | Condition 2, 7 is not fulfilled yet. A rank or statistic of the player must reach the required value. |  | `gm_CheckStatRankThreshold` | `gm_CheckMissionCondition.c:70` |
| 12 | Gate and select test | automatic | `(op == 3 \|\| op == 10 \|\| op == 24) && pred` | Condition met | Condition 3, 10, 24 is fulfilled. A ranking among candidates must be reached. The exact ranking was not read. | `ret = 1` | `ai_FilterRankCandidateLimit` | `gm_CheckMissionCondition.c:74` |
| 13 | Gate and select test | automatic | `(op == 3 \|\| op == 10 \|\| op == 24)` | Condition not met | Condition 3, 10, 24 is not fulfilled yet. A ranking among candidates must be reached. The exact ranking was not read. |  | `ai_FilterRankCandidateLimit` | `gm_CheckMissionCondition.c:74` |
| 14 | Gate and select test | automatic | `(op == 5 \|\| op == 13 \|\| op == 21 \|\| op == 30) && pred` | Condition met | Condition 5, 13, 21, 30 is fulfilled. The whole dynasty's wealth must reach the required sum. | `ret = 1` | `gm_HasMinDynastyWealth` | `gm_CheckMissionCondition.c:79` |
| 15 | Gate and select test | automatic | `(op == 5 \|\| op == 13 \|\| op == 21 \|\| op == 30)` | Condition not met | Condition 5, 13, 21, 30 is not fulfilled yet. The whole dynasty's wealth must reach the required sum. |  | `gm_HasMinDynastyWealth` | `gm_CheckMissionCondition.c:79` |
| 16 | Gate and select test | automatic | `op == 31 && pred` | Condition met | Condition 31 is fulfilled. The player must hold a minimum amount of gold. | `ret = 1` | `gm_HasMinEntityGold` | `gm_CheckMissionCondition.c:81` |
| 17 | Gate and select test | automatic | `op == 31` | Condition not met | Condition 31 is not fulfilled yet. The player must hold a minimum amount of gold. |  | `gm_HasMinEntityGold` | `gm_CheckMissionCondition.c:81` |
| 18 | Gate and select test | automatic | `(op == 4 \|\| op == 9 \|\| op == 29) && pred` | Condition met | Condition 4, 9, 29 is fulfilled. One of the player's skills must reach the required level. | `ret = 1` | `gm_HasSkillThreshold` | `gm_CheckMissionCondition.c:85` |
| 19 | Gate and select test | automatic | `(op == 4 \|\| op == 9 \|\| op == 29)` | Condition not met | Condition 4, 9, 29 is not fulfilled yet. One of the player's skills must reach the required level. |  | `gm_HasSkillThreshold` | `gm_CheckMissionCondition.c:85` |
| 20 | Gate and select test | automatic | `(op == 15 \|\| op == 16 \|\| op == 17 \|\| op == 18 \|\| op == 34 \|\| op == 35) && pred` | Condition met | Condition 15, 16, 17, 18, 34, 35 is fulfilled. The player must hold the required Amt (office) within the allowed time. | `ret = 1` | `gm_HasMissionOfficeWithinLimit` | `gm_CheckMissionCondition.c:92` |
| 21 | Gate and select test | automatic | `(op == 15 \|\| op == 16 \|\| op == 17 \|\| op == 18 \|\| op == 34 \|\| op == 35)` | Condition not met | Condition 15, 16, 17, 18, 34, 35 is not fulfilled yet. The player must hold the required Amt (office) within the allowed time. |  | `gm_HasMissionOfficeWithinLimit` | `gm_CheckMissionCondition.c:92` |
| 22 | Gate and select test | automatic | `op == 8 && pred` | Condition met | Condition 8 is fulfilled. The player must own a fully developed building of category 2. | `ret = 1` | `gm_HasMatureCategory2Building` | `gm_CheckMissionCondition.c:100` |
| 23 | Gate and select test | automatic | `op == 8` | Condition not met | Condition 8 is not fulfilled yet. The player must own a fully developed building of category 2. |  | `gm_HasMatureCategory2Building` | `gm_CheckMissionCondition.c:100` |
| 24 | Gate and select test | automatic | `op == 12 && pred` | Condition met | Condition 12 is fulfilled. The player must own three fully equipped buildings. | `ret = 1` | `gm_HasThreeFullyEquippedBuildings` | `gm_CheckMissionCondition.c:102` |
| 25 | Gate and select test | automatic | `op == 12` | Condition not met | Condition 12 is not fulfilled yet. The player must own three fully equipped buildings. |  | `gm_HasThreeFullyEquippedBuildings` | `gm_CheckMissionCondition.c:102` |
| 26 | Gate and select test | automatic | `(op == 20 \|\| op == 25 \|\| op == 36) && pred` | Condition met | Condition 20, 25, 36 is fulfilled. Two amounts added together must reach the required sum. Which amounts was not read. | `ret = 1` | `gm_CheckCombinedAmountThreshold` | `gm_CheckMissionCondition.c:106` |
| 27 | Gate and select test | automatic | `(op == 20 \|\| op == 25 \|\| op == 36)` | Condition not met | Condition 20, 25, 36 is not fulfilled yet. Two amounts added together must reach the required sum. Which amounts was not read. |  | `gm_CheckCombinedAmountThreshold` | `gm_CheckMissionCondition.c:106` |
| 28 | Gate and select test | automatic | `(op == 26 \|\| op == 37) && pred` | Condition met | Condition 26, 37 is fulfilled. A first amount must reach its threshold. Which amount was not read. | `ret = 1` | `gm_CheckPrimaryAmountThreshold` | `gm_CheckMissionCondition.c:109` |
| 29 | Gate and select test | automatic | `(op == 26 \|\| op == 37)` | Condition not met | Condition 26, 37 is not fulfilled yet. A first amount must reach its threshold. Which amount was not read. |  | `gm_CheckPrimaryAmountThreshold` | `gm_CheckMissionCondition.c:109` |
| 30 | Gate and select test | automatic | `op == 27 && pred` | Condition met | Condition 27 is fulfilled. A second amount must reach its threshold. Which amount was not read. | `ret = 1` | `gm_CheckSecondaryAmountThreshold` | `gm_CheckMissionCondition.c:111` |
| 31 | Gate and select test | automatic | `op == 27` | Condition not met | Condition 27 is not fulfilled yet. A second amount must reach its threshold. Which amount was not read. |  | `gm_CheckSecondaryAmountThreshold` | `gm_CheckMissionCondition.c:111` |
| 32 | Gate and select test | automatic | `op == 41 && pred` | Condition met | Condition 41 is fulfilled. The player must own a minimum percentage of some kind of property. | `ret = 1` | `gm_HasMinOwnedEntityPercent` | `gm_CheckMissionCondition.c:113` |
| 33 | Gate and select test | automatic | `op == 41` | Condition not met | Condition 41 is not fulfilled yet. The player must own a minimum percentage of some kind of property. |  | `gm_HasMinOwnedEntityPercent` | `gm_CheckMissionCondition.c:113` |
| 34 | Gate and select test | automatic | `op == 39 && pred` | Condition met | Condition 39 is fulfilled. The player must have the required types of holdings. The details were not read. | `ret = 1` | `gm_HasEntityTypes13AndOptionalOwnership` | `gm_CheckMissionCondition.c:115` |
| 35 | Gate and select test | automatic | `op == 39` | Condition not met | Condition 39 is not fulfilled yet. The player must have the required types of holdings. The details were not read. |  | `gm_HasEntityTypes13AndOptionalOwnership` | `gm_CheckMissionCondition.c:115` |
| 36 | Gate and select test | automatic | `op == 38 && pred` | Condition met | Condition 38 is fulfilled. The player must have three holdings of the required kind. | `ret = 1` | `gm_HasThreeEntityHoldings` | `gm_CheckMissionCondition.c:117` |
| 37 | Gate and select test | automatic | `op == 38` | Condition not met | Condition 38 is not fulfilled yet. The player must have three holdings of the required kind. |  | `gm_HasThreeEntityHoldings` | `gm_CheckMissionCondition.c:117` |
| 38 | Gate and select test | automatic | `op == 33 && pred` | Condition met | Condition 33 is fulfilled. The player must have three entities of type 7. | `ret = 1` | `gm_HasThreeType7Entities` | `gm_CheckMissionCondition.c:119` |
| 39 | Gate and select test | automatic | `op == 33` | Condition not met | Condition 33 is not fulfilled yet. The player must have three entities of type 7. |  | `gm_HasThreeType7Entities` | `gm_CheckMissionCondition.c:119` |
| 40 | Gate and select test | automatic | `op == 43 && pred` | Condition met | Condition 43 is fulfilled. The player must own every building of one trade group, a monopoly. | `ret = 1` | `gm_HasBuildingGroupMonopoly` | `gm_CheckMissionCondition.c:121` |
| 41 | Gate and select test | automatic | `op == 43` | Condition not met | Condition 43 is not fulfilled yet. The player must own every building of one trade group, a monopoly. |  | `gm_HasBuildingGroupMonopoly` | `gm_CheckMissionCondition.c:121` |
| 42 | Gate and select test | automatic | `op == 44 && pred` | Condition met | Condition 44 is fulfilled. The player must own one building of every category asked for. | `ret = 1` | `gm_HasAllCategoryBuildings` | `gm_CheckMissionCondition.c:123` |
| 43 | Gate and select test | automatic | `op == 44` | Condition not met | Condition 44 is not fulfilled yet. The player must own one building of every category asked for. |  | `gm_HasAllCategoryBuildings` | `gm_CheckMissionCondition.c:123` |
| 44 | Gate and select test | automatic | `op == 45 && pred` | Condition met | Condition 45 is fulfilled. Statistics of the town must reach the required values. | `ret = 1` | `gm_CheckCityStatThresholds` | `gm_CheckMissionCondition.c:125` |
| 45 | Gate and select test | automatic | `op == 45` | Condition not met | Condition 45 is not fulfilled yet. Statistics of the town must reach the required values. |  | `gm_CheckCityStatThresholds` | `gm_CheckMissionCondition.c:125` |
| 46 | Gate and select test | automatic | `op == 46 && pred` | Condition met | Condition 46 is fulfilled. An economic ranking must be reached. The details were not read. | `ret = 1` | `gm_CheckEconomyCandidateLimit` | `gm_CheckMissionCondition.c:127` |
| 47 | Gate and select test | automatic | `op == 46` | Condition not met | Condition 46 is not fulfilled yet. An economic ranking must be reached. The details were not read. |  | `gm_CheckEconomyCandidateLimit` | `gm_CheckMissionCondition.c:127` |
| 48 | Gate and select test | automatic | `op == 47 && pred` | Condition met | Condition 47 is fulfilled. The player must own a minimum share of the town's buildings. | `ret = 1` | `gm_HasMinBuildingOwnershipShare` | `gm_CheckMissionCondition.c:129` |
| 49 | Gate and select test | automatic | `op == 47` | Condition not met | Condition 47 is not fulfilled yet. The player must own a minimum share of the town's buildings. |  | `gm_HasMinBuildingOwnershipShare` | `gm_CheckMissionCondition.c:129` |
| 50 | Gate and select test | automatic | `op == 48 && pred` | Condition met | Condition 48 is fulfilled. The sum over laws 0x11 to 0x1c must be zero, so certain laws must not be in force. | `ret = 1` | `gm_HasZeroWeightedLawFactor` | `gm_CheckMissionCondition.c:131` |
| 51 | Gate and select test | automatic | `op == 48` | Condition not met | Condition 48 is not fulfilled yet. The sum over laws 0x11 to 0x1c must be zero, so certain laws must not be in force. |  | `gm_HasZeroWeightedLawFactor` | `gm_CheckMissionCondition.c:131` |
| 52 | Gate and select test | automatic | `op == 49 && pred` | Condition met | Condition 49 is fulfilled. No rival dynasty (kind 5) may own property of the kind asked for. | `ret = 1` | `gm_HasNoType5Owner` | `gm_CheckMissionCondition.c:133` |
| 53 | Gate and select test | automatic | `op == 49` | Condition not met | Condition 49 is not fulfilled yet. No rival dynasty (kind 5) may own property of the kind asked for. |  | `gm_HasNoType5Owner` | `gm_CheckMissionCondition.c:133` |
| 54 | Gate and select test | automatic |  | Condition not met | Unknown condition numbers never count as fulfilled. |  |  | `gm_CheckMissionCondition.c:135` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | gm_CheckMissionCondition(request) | The mission action evaluates one condition. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `op` | input | int | 1 | 0..49 | Condition number, first field of the request. |
| `in_world` | input | bool | 1 |  | gm_InWorldHud is nonzero: the town view is active. |
| `spec_found` | input | bool | 1 |  | gm_LookupMissionSpec(op) returns an entry of the mission table. |
| `trigger` | internal | bool | 0 |  | gm_MissionCheckTriggerFlag, a one shot flag that forces the next check to succeed. |
| `mission` | input | int | 0 | -1..5 | gm_SelectedMissionIndex. -1 means a free game. |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(request.id) returns the person. |
| `pred` | input | bool | 0 |  | Result of the test function chosen by op. |
| `level` | input | int | 0 | 0..100 | Request field +0x1c, a level supplied by the caller. |
| `need` | input | int | 1 | 0..100 | Mission table field +0x14, the required value. |
| `ret` | output | int | 0 |  | 1 when the condition is fulfilled. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_CheckMissionCondition` | C source | RELOC | GOLDTL `0x004b5070` | [`gm_CheckMissionCondition.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CheckMissionCondition.c) |

## Notes

- The test functions themselves were not read. Their docs are derived from the function names in the repository and are marked where the name does not say enough.
- gm_MissionCheckTriggerFlag is only read and cleared here (lines 53 to 55). No C file in the repository sets it.
- Condition numbers without a case (0, 33, 38, 39, 41, 42 and above 49) return 0.
