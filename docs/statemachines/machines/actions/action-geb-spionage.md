# GebSpionage (building espionage) action, kind 0x40

Generated from [`data/actions/action-geb-spionage.json`](../../data/actions/action-geb-spionage.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Sends up to 8 spies (entity ids at +0x8c) from their own building (+0xb0) to the target building (+0xac). State 0 starts the walk, state 1 waits for arrival and computes the observation time from the target's protection level and the spies' average skill 2, state 2 sends them home, reports the target's wealth and stock value as a war event (cm_RequestAllocWarEvent) and frees the record. Failed building lookups write -1; the -1 / -2 handler recalls the spies. Kind 0x40 is HE_GEB_SPIONAGE (building espionage) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-geb-spionage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 12 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![GebSpionage (building espionage) action, kind 0x40](../../svg/actions/action-geb-spionage.svg)

```mermaid
stateDiagram-v2
    state "0 Send spies" as s0
    state "1 Wait for arrival" as s1
    state "2 Observe and report" as s2
    state "-1 / -2 Cancelled" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s3: tick [!target_found]
    s0 --> s1: tick [target_found]
    s1 --> s3: tick [!target_found]
    s1 --> s1: tick [target_found && !all_arrived]
    s1 --> s4: tick [target_found && all_arrived && spy_count == 0]
    s1 --> s2: tick [target_found && all_arrived && spy_count ＞ 0]
    s2 --> s3: tick [!home_found]
    s2 --> s4: tick [home_found && spy_count == 0]
    s2 --> s3: tick [home_found && spy_count ＞ 0 && !target_found]
    s2 --> s4: tick [home_found && spy_count ＞ 0 && target_found]
    s3 --> s4: tick
    any_state --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Send spies | `0` | initial | The spies have not left yet; the next call sends them to the target building. |  |
| 1 Wait for arrival | `1` | normal | Polls every 5 minutes. |  |
| 2 Observe and report | `2` | normal | Entered with +0x52 set to the end of the observation time. |  |
| -1 / -2 Cancelled | `-1` | normal | Next call: cancels the spies' actions, walks them to their own building when it exists (tag "GebSpionage"), clears their action slots with he_AssignActionSlot(0, 0, index, 0) and frees the record. |  |
| Freed |  | final | The spies are done, with or without a report. he_FreeHandlungsEinheit released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Send spies | tick | `!target_found` | -1 / -2 Cancelled | The target building does not exist, so the mission is aborted before the spies leave. |  | `gm_StartFilteredEntitySearch` | `0x0056af3a` |
| 1 | 0 Send spies | tick | `target_found` | 1 Wait for arrival | Each resolved spy: cancel actions, ch_StartMovement(spy, target id, -1, 0, 1, "GebSpionage"), he_AssignActionSlot(target, 0, index, action). +0x52 = now + 10 minutes. |  | `gm_LookupEntityRecordById` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `gm_AddTime` | `0x0056afe8` |
| 2 | 1 Wait for arrival | tick | `!target_found` | -1 / -2 Cancelled | Also reached at 0x56b12b when the second lookup of the target fails. |  | `gm_StartFilteredEntitySearch` | `0x0056b01d` |
| 3 | 1 Wait for arrival | tick | `target_found && !all_arrived` | 1 Wait for arrival | At least one spy is still walking to the target building. The action looks again in 5 minutes (+0x52 = now + 5 minutes). |  | `gm_IsEntityAtBuilding` `gm_AddTime` | `0x0056b1ff` |
| 4 | 1 Wait for arrival | tick | `target_found && all_arrived && spy_count == 0` | Freed | No spy left: he_FreeHandlungsEinheit (0x56b653). |  | `he_FreeHandlungsEinheit` | `0x0056b0d8` |
| 5 | 1 Wait for arrival | tick | `target_found && all_arrived && spy_count > 0` | 2 Observe and report | Duration = min(2880, protection level * 120 * (252 / max(1, average skill 2)) / spy count). Copies gm_GameTime to +0x44 and +0x52 and adds the duration in minutes to +0x52. |  | `gm_GetScaledEntitySkill` `gm_GetBuildingProtLevel` `gm_AddTime` | `0x0056b1ed` |
| 6 | 2 Observe and report | tick | `!home_found` | -1 / -2 Cancelled | The spies' own building no longer exists, so the mission is aborted without a report. |  | `gm_StartFilteredEntitySearch` | `0x0056b25a` |
| 7 | 2 Observe and report | tick | `home_found && spy_count == 0` | Freed | No spy is left when the observation ends, so the record is released without a report. |  | `he_FreeHandlungsEinheit` | `0x0056b323` |
| 8 | 2 Observe and report | tick | `home_found && spy_count > 0 && !target_found` | -1 / -2 Cancelled | The spies were already sent home and their slots released before this lookup. |  | `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `gm_StartFilteredEntitySearch` | `0x0056b391` |
| 9 | 2 Observe and report | tick | `home_found && spy_count > 0 && target_found` | Freed | Sends the spies home, builds the report (target id, 10 percent of the target owner's wealth, the wealth first capped at 1600000 so the figure is at most 160000, stock value of storage object 0x2a at season prices, tech effect 7, a percentage clamped to 2..100 from spy count * max(42, average skill) * 0.25 / protection level + gm_RandomMod(4) - 2) and sends cm_RequestAllocWarEvent(home building, report). If the spying dynasty is a player (state 6 or 7) and the home building owner does not have bit 0 at +0x1b4, shows text 0x19f8 with kind 0x5f0 and tag "_NACHRICHTEN_HS_78". Then he_FreeHandlungsEinheit (0x56b5a9). | `reported = 1` | `gm_SetupEntityQuery` `gm_GetScaledEntitySkill` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `gm_ff_Objekt` `gm_CalcPersonWealth` `gm_GetMsgField` `gm_GetSeasonPrice` `gm_GetBuildingProtLevel` `gm_RandomMod` `gm_GetBuildingTechEffect` `cm_RequestAllocWarEvent` `gm_FindBuildingOwner` `io_sprintf` `gm_FindBuildingPrimarySlot` `he_MessageBoxQuickjump` `he_FreeHandlungsEinheit` | `0x0056b516` |
| 10 | -1 / -2 Cancelled | tick |  | Freed | Abort cleanup: the spies drop what they do, walk back to their own building when it still exists, lose their link to this action, and the record is released. |  | `gm_StartFilteredEntitySearch` `gm_SetupEntityQuery` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `0x0056b5bc` |
| 11 | any state | cancel |  | -1 / -2 Cancelled | Jump table entries for -2 and -1 both point to 0x56b5bc. |  |  | `0x0056b668` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunGebSpionage(action) | One call from he_UpdateRealTime through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) found the target building. |
| `home_found` | input | bool | 1 |  | State 2: gm_StartFilteredEntitySearch(1, 1, +0xb0) found the spies' own building. |
| `all_arrived` | input | bool | 0 |  | State 1: no spy with a character instance is both away from the target building and still has a nonzero field +0x128 in its character object. |
| `spy_count` | input | int | 1 | 0..8 | Number of ids at +0x8c that resolve to an entity. |
| `reported` | output | bool | 0 |  | cm_RequestAllocWarEvent was sent with the spy report. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunGebSpionage` | native disassembly | EXACT | GOLDTL `0x0056aef0` | [`he_actions.c`](../../../../src/Develop/DieGildeAddOn/game/he_actions.c) |
| `he_InitGebSpionage` | C source | EXACT | GOLDTL `0x0056aeb0` | [`he_actions.c`](../../../../src/Develop/DieGildeAddOn/game/he_actions.c) |

## Notes

- Addresses: GOLD 0x00562bc0, GOLDDE 0x005628e0, GOLDTL 0x0056aef0 and GOLDDETL 0x00550ef0, 1932 bytes each. Control flow, state writes and call order were checked in the GOLDTL disassembly and agree with the C body. The float formulas were re-derived from the instructions: the duration at 0x0056b14a-0x0056b182 is protection level * 120.0 (double 0x665ee0) * (252.0f 0x66413c / (int) max(1.0, average skill)) / spy count, capped at 2880.0f (0x665ed8); the wealth share at 0x0056b3f3 uses 0.1 (double 0x6629f8); the stock value at 0x0056b42a-0x0056b457 sums field * season price; the percentage at 0x0056b472-0x0056b4c1 is spy count * max(42.0f, average skill) * 0.25f (0x6628bc) / protection level + gm_RandomMod(4) - 2, clamped to 2..100.
- The dispatch is a 5-entry jump table at 0x56b668 indexed by action_state + 2.
- he_InitGebSpionage sets +0x52 to now + 1 second (he_InitGebSpionage:4).
- -2 is never written by this function; the cancel event covers external writers.
