# AI method 0x34 Change Profession (pick)

Generated from [`data/ai/ai-start-change-profession.json`](../../data/ai/ai-start-change-profession.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x34: a dynasty (entity kind 5) takes up a new profession by building its first workshop. It probes the 16 guild slots from a random start for a profession the dynasty lacks and that has fewer than 1..4 buildings in town, then prepares a build site.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-change-profession)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x34 Change Profession (pick)](../../svg/ai/ai-start-change-profession.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Dynasty entity?" as s2
    state "4 action points?" as s3
    state "Table entry found?" as s4
    state "Treasury / 32 ≥ 5000?" as s5
    state "No pending action 0x24?" as s6
    state "Free profession slot?" as s7
    state "Building type known?" as s8
    state "Build site prepared?" as s9
    state "Treasury covers the price?" as s10
    state "Selected (returns 0x34)" as s11
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s11 --> s2: start
    s2 --> s1: [!kind5]
    s2 --> s3
    s3 --> s1: [x194 ＜ 4]
    s3 --> s4
    s4 --> s1: [!entry_found]
    s4 --> s5
    s5 --> s1: [treasury / 0x20 ＜ 5000]
    s5 --> s6
    s6 --> s1: [action_pending]
    s6 --> s7
    s7 --> s1: [!slot_found]
    s7 --> s8
    s8 --> s1: [building_type == 0]
    s8 --> s9
    s9 --> s1: [!site_ok]
    s9 --> s10
    s10 --> s1: [treasury ＜ price]
    s10 --> s11
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Dynasty entity? |  | choice | Only a dynasty (entity kind 5) changes or adds a profession. |  |
| 4 action points? |  | choice | The dynasty needs at least 4 action points (+0x194). |  |
| Table entry found? |  | choice | The dynasty's table entry holds its profession ranks. |  |
| Treasury / 32 >= 5000? |  | choice | The dynasty needs a comfortable treasury before it starts a new trade. |  |
| No pending action 0x24? |  | choice | While the entity takes a master exam (action 0x24, HE_MEISTER_PRUEFUNG) it starts no new profession. |  |
| Free profession slot? |  | choice | A trade the dynasty does not practise yet and that has few workshops in town is looked for. |  |
| Building type known? |  | choice | The trade must map to a workshop building type. |  |
| Build site prepared? |  | choice | A free building site for the workshop is needed. |  |
| Treasury covers the price? |  | choice | The dynasty must be able to pay for the workshop. |  |
| Selected (returns 0x34) | `0x34` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Dynasty entity? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartChangeProfession.c:24` |
| 1 | Rejected (returns 0) | start |  | Dynasty entity? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartChangeProfession.c:24` |
| 2 | Selected (returns 0x34) | start |  | Dynasty entity? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartChangeProfession.c:24` |
| 3 | Dynasty entity? | automatic | `!kind5` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetEntityTableEntry` | `ai_StartChangeProfession.c:39` |
| 4 | Dynasty entity? | automatic |  | 4 action points? | This test is passed and the evaluation moves on to the next question. |  | `gm_GetEntityTableEntry` | `ai_StartChangeProfession.c:39` |
| 5 | 4 action points? | automatic | `x194 < 4` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartChangeProfession.c:42` |
| 6 | 4 action points? | automatic |  | Table entry found? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartChangeProfession.c:42` |
| 7 | Table entry found? | automatic | `!entry_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartChangeProfession.c:45` |
| 8 | Table entry found? | automatic |  | Treasury / 32 >= 5000? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartChangeProfession.c:45` |
| 9 | Treasury / 32 >= 5000? | automatic | `treasury / 0x20 < 5000` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetSeasonTreasury` | `ai_StartChangeProfession.c:49` |
| 10 | Treasury / 32 >= 5000? | automatic |  | No pending action 0x24? | This test is passed and the evaluation moves on to the next question. |  | `gm_GetSeasonTreasury` | `ai_StartChangeProfession.c:49` |
| 11 | No pending action 0x24? | automatic | `action_pending` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `he_StartHandlungSearch` `he_fn_Handlung` | `ai_StartChangeProfession.c:54` |
| 12 | No pending action 0x24? | automatic |  | Free profession slot? | This test is passed and the evaluation moves on to the next question. |  | `he_StartHandlungSearch` `he_fn_Handlung` | `ai_StartChangeProfession.c:54` |
| 13 | Free profession slot? | automatic | `!slot_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetOppositeStatIndex` `gm_MapBuildingCatToGuildSlot` `gm_RandomMod` | `ai_StartChangeProfession.c:109` |
| 14 | Free profession slot? | automatic |  | Building type known? | This test is passed and the evaluation moves on to the next question. |  | `gm_GetOppositeStatIndex` `gm_MapBuildingCatToGuildSlot` `gm_RandomMod` | `ai_StartChangeProfession.c:109` |
| 15 | Building type known? | automatic | `building_type == 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetRangeStatId` `gm_JobToBuildingType` | `ai_StartChangeProfession.c:85` |
| 16 | Building type known? | automatic |  | Build site prepared? | This test is passed and the evaluation moves on to the next question. |  | `gm_GetRangeStatId` `gm_JobToBuildingType` | `ai_StartChangeProfession.c:85` |
| 17 | Build site prepared? | automatic | `!site_ok` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `ai_PrepareBuildSite` | `ai_StartChangeProfession.c:95` |
| 18 | Build site prepared? | automatic |  | Treasury covers the price? | This test is passed and the evaluation moves on to the next question. |  | `ai_PrepareBuildSite` | `ai_StartChangeProfession.c:95` |
| 19 | Treasury covers the price? | automatic | `treasury < price` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetTypeProductValue` | `ai_StartChangeProfession.c:98` |
| 20 | Treasury covers the price? | automatic |  | Selected (returns 0x34) | The dynasty will start a new trade by building its first workshop. a3 = {type 5, building type, 1, +0x10 stat id}, a4 = site record. | `ret = 0x34` | `gm_GetTypeProductValue` | `ai_StartChangeProfession.c:101` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartChangeProfession() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind5` | input | bool | 1 |  | entity+2 == 5. |
| `x194` | input | int | 4 |  | Action points of the actor (field +0x194). |
| `entry_found` | input | bool | 1 |  | gm_GetEntityTableEntry(entity) != 0. |
| `treasury` | input | int | 320000 |  | gm_GetSeasonTreasury(entity, active town). |
| `action_pending` | input | bool | 0 |  | An active action 0x24 (HE_MEISTER_PRUEFUNG, master exam) already names the entity (+0xac). |
| `slot_found` | input | bool | 1 |  | One of the 16 probed guild slots (random start, stepping by one) is nonzero, has rank 0 for the dynasty and a town-wide building count (all owners) below gm_RandomMod(4)+1. |
| `building_type` | input | int | 20 |  | gm_JobToBuildingType(gm_GetRangeStatId(slot, 1)). |
| `site_ok` | input | bool | 1 |  | ai_PrepareBuildSite(a0, entity, a2, build, site, 1) != 0. |
| `price` | input | int | 100000 |  | gm_GetTypeProductValue(build type). |
| `ret` | output | int | 0 |  | Return value of ai_StartChangeProfession. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartChangeProfession` | C source | RELOC | GOLDTL `0x0049f000` | [`ai_StartChangeProfession.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartChangeProfession.c) |

## Notes

- The first and third arguments are only forwarded to ai_PrepareBuildSite.
- The scan flagged a state write in this file; it is the local command record, not persistent state.
- Entity kind 5 is called a dynasty in this machine because it owns a table entry with 16 profession slots and children records. The kind name itself is not in the code; gm_IsNpcEntityState lists kinds 2, 3, 4 and 5 as computer-run.
