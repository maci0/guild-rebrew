# AI method 0x12 Wohnsitz upgraden (Credits)

Generated from [`data/ai/ai-method-wohnsitz-upgraden.json`](../../data/ai/ai-method-wohnsitz-upgraden.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x12: upgrade the residence (Wohnsitz). It looks for a missing upgrade of the home building and delegates the purchase to a sub-method under parent id 0x15. The registered run callback is a stub that returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-wohnsitz-upgraden)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x12 Wohnsitz upgraden (Credits)](../../svg/ai/ai-method-wohnsitz-upgraden.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Not kind 3, home set, empty request?" as s2
    state "Missing upgrade found?" as s3
    state "Build request" as s4
    state "Delegate purchase" as s5
    state "Selected (returns sub-method id)" as s6
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s6 --> s2: start
    s2 --> s1: [kind3 || !has_home || out1_type != 0]
    s2 --> s3
    s3 --> s1: [!upgrade_found]
    s3 --> s4
    s4 --> s5: [container != -1]
    s4 --> s5
    s5 --> s6: [sub_ret != 0]
    s5 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Not kind 3, home set, empty request? |  | choice | The actor must have a residence (Wohnsitz), must not be entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead), and the caller must not have preset a request. |  |
| Missing upgrade found? |  | choice | The residence is searched for an upgrade or furnishing it still lacks. |  |
| Build request |  | choice | b={type 2, item, 1}, a.f = 0.44. |  |
| Delegate purchase |  | choice | The actor lacks a prerequisite, so the callback asks the method table for another method that provides it. |  |
| Selected (returns sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Not kind 3, home set, empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblUpgradeWohnsitzCredits:1` |
| 1 | Rejected (returns 0) | start |  | Not kind 3, home set, empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblUpgradeWohnsitzCredits:1` |
| 2 | Selected (returns sub-method id) | start |  | Not kind 3, home set, empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblUpgradeWohnsitzCredits:1` |
| 3 | Not kind 3, home set, empty request? | automatic | `kind3 \|\| !has_home \|\| out1_type != 0` | Rejected (returns 0) | The actor is of kind 3, has no residence, or the caller preset a request, so the method is refused. | returns `0` |  | `am_PssblUpgradeWohnsitzCredits:8` |
| 4 | Not kind 3, home set, empty request? | automatic |  | Missing upgrade found? | This test is passed and the evaluation moves on to the next question. |  |  | `am_PssblUpgradeWohnsitzCredits:8` |
| 5 | Missing upgrade found? | automatic | `!upgrade_found` | Rejected (returns 0) | The residence lacks nothing the search looks for, so nothing is bought. | returns `0` | `ai_FindMissingBuildingUpgrade` | `am_PssblUpgradeWohnsitzCredits:10` |
| 6 | Missing upgrade found? | automatic |  | Build request | Something is missing. A purchase request for it is built. |  | `ai_FindMissingBuildingUpgrade` | `am_PssblUpgradeWohnsitzCredits:11` |
| 7 | Build request | automatic | `container != -1` | Delegate purchase | The item belongs into a known container (room) of the residence, so the request names that container. | `target_type = 1` |  | `am_PssblUpgradeWohnsitzCredits:15` |
| 8 | Build request | automatic |  | Delegate purchase | The missing item has no container (-1), so the request names the home building itself (record type 4). | `target_type = 4` |  | `am_PssblUpgradeWohnsitzCredits:19` |
| 9 | Delegate purchase | automatic | `sub_ret != 0` | Selected (returns sub-method id) | The missing piece for the residence will be bought by the method that answered the request. The order records are out1 = b and out2 = a. | `ret = sub_ret` | `ai_SelectBestMethod` | `am_PssblUpgradeWohnsitzCredits:24` |
| 10 | Delegate purchase | automatic |  | Rejected (returns 0) | No method can provide the prerequisite right now, so the plan is dropped for this turn. | returns `0` | `ai_SelectBestMethod` | `am_PssblUpgradeWohnsitzCredits:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | am_PssblUpgradeWohnsitzCredits() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `y` | input | int | 0 |  | Third argument (request code). |
| `out1_type` | input | int | 0 |  | Type byte of the incoming first record. |
| `has_home` | input | bool | 1 |  | entity+0x170 (home building pointer) is set. |
| `upgrade_found` | input | bool | 1 |  | ai_FindMissingBuildingUpgrade returns nonzero and fills the item id and container id. |
| `container` | input | int | -1 |  | Container id returned by ai_FindMissingBuildingUpgrade. -1 means none. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod(0x15, entity, 1, ...). |
| `target_type` | output | int | 0 |  | Type of the second request record: 1 = container id, 4 = home building id. |
| `ret` | output | int | 0 |  | Return value of am_PssblUpgradeWohnsitzCredits. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `am_PssblUpgradeWohnsitzCredits` | C source | EXACT | GOLDTL `0x00498570` | [`ai_methoden.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_methoden.c) |
| `ai_RunWohnsitzUpgraden` | C source | EXACT | GOLDTL `0x00498660` | [`ai_methoden.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_methoden.c) |

## Notes

- ai_RunWohnsitzUpgraden (GOLDTL 0x00498660, 3 bytes) returns 0, so method 0x12 itself never executes. Only the sub-method id returned by ai_SelectBestMethod is stored and run.
- The condition (y || out1->type == 0) at am_PssblUpgradeWohnsitzCredits:8 is implied by the later out1->type == 0 test.
- am_PssblUpgradeWohnsitzCredits also binds GOLD.
