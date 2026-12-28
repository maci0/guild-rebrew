# AI method 0x15 Betrieb upgraden (Credits) (pick)

Generated from [`data/ai/ai-start-betrieb-upgraden.json`](../../data/ai/ai-start-betrieb-upgraden.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x15: upgrade a workshop (Betrieb) with money. It finds an own building through the favor filter, asks ai_FindMissingBuildingUpgrade for a missing upgrade and delegates the purchase to a sub-method.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-betrieb-upgraden)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x15 Betrieb upgraden (Credits) (pick)](../../svg/ai/ai-start-betrieb-upgraden.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level, not kind 3?" as s2
    state "Incoming request empty?" as s3
    state "Building found?" as s4
    state "Missing upgrade?" as s5
    state "Build request" as s6
    state "Delegate purchase" as s7
    state "Selected (returns sub-method id)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [action_kind != 0 || kind3]
    s2 --> s3
    s3 --> s1: [out1_kind != 0]
    s3 --> s4
    s4 --> s1: [!building_found]
    s4 --> s5
    s5 --> s1: [!upgrade_found]
    s5 --> s6
    s6 --> s7: [container != -1]
    s6 --> s7
    s7 --> s8: [sub_ret != 0]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level, not kind 3? |  | choice | Workshop upgrades are planned only by the top-level loop and not for entity kind 3 (meaning not established; such entities have no residence and use flag bits at +0x1e8 instead). |  |
| Incoming request empty? |  | choice | A request already filled in by a caller is refused, whether or not the call is nested (busy == 0 and busy != 0 both test it). |  |
| Building found? |  | choice | A random building owned by the actor (filter kind 4, category mask 0xa07d7bb0 and category 32, not flagged 1 at +0x5a, with a scene object) is picked by probing the 256 building records from a random start. |  |
| Missing upgrade? |  | choice | The building is searched for an upgrade it still lacks. |  |
| Build request |  | choice | b1 = {type 2, item, 1, f 0.44}. |  |
| Delegate purchase |  | choice | The actor lacks a prerequisite, so the callback asks the method table for another method that provides it. |  |
| Selected (returns sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level, not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblUpgradeBetriebCredits:1` |
| 1 | Rejected (returns 0) | start |  | Top-level, not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblUpgradeBetriebCredits:1` |
| 2 | Selected (returns sub-method id) | start |  | Top-level, not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblUpgradeBetriebCredits:1` |
| 3 | Top-level, not kind 3? | automatic | `action_kind != 0 \|\| kind3` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `am_PssblUpgradeBetriebCredits:12` |
| 4 | Top-level, not kind 3? | automatic |  | Incoming request empty? | This test is passed and the evaluation moves on to the next question. |  |  | `am_PssblUpgradeBetriebCredits:12` |
| 5 | Incoming request empty? | automatic | `out1_kind != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `am_PssblUpgradeBetriebCredits:15` |
| 6 | Incoming request empty? | automatic |  | Building found? | This test is passed and the evaluation moves on to the next question. |  |  | `am_PssblUpgradeBetriebCredits:15` |
| 7 | Building found? | automatic | `!building_found` | Rejected (returns 0) | The actor does not own the building this action needs. | returns `0` | `ai_FindEntityInFavorRange` | `am_PssblUpgradeBetriebCredits:25` |
| 8 | Building found? | automatic |  | Missing upgrade? | This test is passed and the evaluation moves on to the next question. |  | `ai_FindEntityInFavorRange` | `am_PssblUpgradeBetriebCredits:25` |
| 9 | Missing upgrade? | automatic | `!upgrade_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_ResolveEntityById` `ai_FindMissingBuildingUpgrade` | `am_PssblUpgradeBetriebCredits:30` |
| 10 | Missing upgrade? | automatic |  | Build request | An upgrade is missing. A purchase request for it is built. |  | `gm_ResolveEntityById` `ai_FindMissingBuildingUpgrade` | `am_PssblUpgradeBetriebCredits:33` |
| 11 | Build request | automatic | `container != -1` | Delegate purchase | The item belongs into a known container of the building, so the request names that container. | `target_type = 1` |  | `am_PssblUpgradeBetriebCredits:38` |
| 12 | Build request | automatic |  | Delegate purchase | The missing item has no container, so the request names the building itself (type 4, building id). | `target_type = 4` |  | `am_PssblUpgradeBetriebCredits:44` |
| 13 | Delegate purchase | automatic | `sub_ret != 0` | Selected (returns sub-method id) | Another method can provide the prerequisite. That method and its request records are returned in place of this one. | `ret = sub_ret` | `ai_SelectBestMethod` | `am_PssblUpgradeBetriebCredits:53` |
| 14 | Delegate purchase | automatic |  | Rejected (returns 0) | No method can provide the prerequisite right now, so the plan is dropped for this turn. | returns `0` | `ai_SelectBestMethod` | `am_PssblUpgradeBetriebCredits:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | am_PssblUpgradeBetriebCredits() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action_kind` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `out1_kind` | input | int | 0 |  | Type byte of the incoming first record. Must be 0. |
| `building_found` | input | bool | 1 |  | ai_FindEntityInFavorRange(kind 4, filter 0xa07d7bb0/1, 0..100) finds a building. |
| `upgrade_found` | input | bool | 1 |  | ai_FindMissingBuildingUpgrade returns nonzero. |
| `container` | input | int | -1 |  | Container id from ai_FindMissingBuildingUpgrade. -1 means none. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod(0x15, entity, 1, ...). |
| `target_type` | output | int | 0 |  | Type of the second request record: 1 = container id, 4 = building id. |
| `ret` | output | int | 0 |  | Return value of am_PssblUpgradeBetriebCredits. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `am_PssblUpgradeBetriebCredits` | C source | EXACT | GOLDTL `0x00498e20` | [`ai_methoden.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_methoden.c) |

## Notes

- am_PssblUpgradeBetriebCredits: GOLD 0x004993f0, GOLDDE 0x00499400, GOLDTL 0x00498e20 and GOLDDETL 0x00487870. The parent id passed to ai_SelectBestMethod is 0x15 itself, so ai_IsMethodActive blocks recursion.
