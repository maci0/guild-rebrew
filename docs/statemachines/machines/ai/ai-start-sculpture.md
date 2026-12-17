# AI method 0x43 Sculpture (pick)

Generated from [`data/ai/ai-start-sculpture.json`](../../data/ai/ai-start-sculpture.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x43: build or enlarge a monument (building type 0x54, registered as Sculpture). With an existing building it orders the next level (below level 3), otherwise it prepares a site for a new one. When 50% of the actor's stock value falls short by less than a quarter of the price, the callback passes the difference to the loan callback, which always refuses parent id 0x43, so that path never selects anything.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-sculpture)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 17 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x43 Sculpture (pick)](../../svg/ai/ai-start-sculpture.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Eligible, top-level, nothing under construction?" as s2
    state "Building exists?" as s3
    state "Upgrade∶ site and funds?" as s4
    state "New building∶ site and funds?" as s5
    state "Ask for a loan" as s6
    state "Selected (returns 0x43)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [!eligible || phase != 0 || (action != 0x43 && a…]
    s2 --> s3
    s3 --> s4: [has_building && upgradable]
    s3 --> s1: [has_building]
    s3 --> s5
    s4 --> s1: [!site_ok]
    s4 --> s7: [price ≤ funds]
    s4 --> s6: [(price - funds) * 4 ＜ price]
    s4 --> s1
    s5 --> s1: [!site_ok]
    s5 --> s7: [price ≤ funds]
    s5 --> s6: [(price - funds) * 4 ＜ price]
    s5 --> s1
    s6 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Eligible, top-level, nothing under construction? |  | choice | The actor must qualify for this building, the call must be its own or top-level, and no building project (action 0xd) may be running for the actor. |  |
| Building exists? |  | choice | An existing building is upgraded. Without one a new building of type 0x54 is planned. |  |
| Upgrade: site and funds? |  | choice | The build site must be prepared and the price is compared with 50% of the actor's stock value. |  |
| New building: site and funds? |  | choice | The build site must be prepared and the price is compared with 50% of the actor's stock value. |  |
| Ask for a loan |  | choice | ai_StartKreditNehmen is called directly with parent id 0x43 and a shortfall request (out1 = {type 0x12, +8 shortfall}). Its answer becomes the answer of this callback, but it accepts only parent ids 0x33, 0x13, 0x10 and 0x11 (ai_StartKreditNehmen.c:68), so it always returns 0 here. | [AI method 0x33 Kredit Nehmen (pick)](ai-start-kredit-nehmen.md) |
| Selected (returns 0x43) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Eligible, top-level, nothing under construction? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0048e850` |
| 1 | Rejected (returns 0) | start |  | Eligible, top-level, nothing under construction? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0048e850` |
| 2 | Selected (returns 0x43) | start |  | Eligible, top-level, nothing under construction? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0048e850` |
| 3 | Eligible, top-level, nothing under construction? | automatic | `!eligible \|\| phase != 0 \|\| (action != 0x43 && action != 0) \|\| build_active` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `ai_CheckSculptureEligibility` `he_StartHandlungSearch` | `0x0048e850` |
| 4 | Eligible, top-level, nothing under construction? | automatic |  | Building exists? | This test is passed and the evaluation moves on to the next question. |  |  | `0x0048e850` |
| 5 | Building exists? | automatic | `has_building && upgradable` | Upgrade: site and funds? | The building can grow one level. The upgrade costs 30% of the next type's value. |  | `gm_GetTypeProductValue` `ai_PrepareBuildSite` | `0x0048e850` |
| 6 | Building exists? | automatic | `has_building` | Rejected (returns 0) | The building is already at level 3, or a bit of mask 0x41 is set in its state flags at +0x5a (meaning not established). | returns `0` |  | `0x0048e850` |
| 7 | Building exists? | automatic |  | New building: site and funds? | The actor has no such building and looks for a place to build one. |  | `ai_PrepareBuildSite` `gm_CalcBuildingCost` | `0x0048e850` |
| 8 | Upgrade: site and funds? | automatic | `!site_ok` | Rejected (returns 0) | The monument cannot be enlarged, because ai_PrepareBuildSite finds no usable site. The plan is dropped for this turn. | returns `0` |  | `0x0048e850` |
| 9 | Upgrade: site and funds? | automatic | `price <= funds` | Selected (returns 0x43) | The actor can pay. The build order and the site record are returned. | `ret = 0x43`<br>returns `0x43` | `gm_SumQueryEntryValues` | `0x0048e850` |
| 10 | Upgrade: site and funds? | automatic | `(price - funds) * 4 < price` | Ask for a loan | Less than a quarter of the price is missing, so the actor tries to borrow the difference. | `shortfall = price - funds` |  | `0x0048e850` |
| 11 | Upgrade: site and funds? | automatic |  | Rejected (returns 0) | Too much money is missing for a loan to make sense. | returns `0` |  | `0x0048e850` |
| 12 | New building: site and funds? | automatic | `!site_ok` | Rejected (returns 0) | The monument cannot be built, because ai_PrepareBuildSite finds no usable site. The plan is dropped for this turn. | returns `0` |  | `0x0048e850` |
| 13 | New building: site and funds? | automatic | `price <= funds` | Selected (returns 0x43) | The actor can pay. The build order and the site record are returned. | `ret = 0x43`<br>returns `0x43` | `gm_SumQueryEntryValues` | `0x0048e850` |
| 14 | New building: site and funds? | automatic | `(price - funds) * 4 < price` | Ask for a loan | Less than a quarter of the price is missing, so the actor tries to borrow the difference. | `shortfall = price - funds` |  | `0x0048e850` |
| 15 | New building: site and funds? | automatic |  | Rejected (returns 0) | Too much money is missing for a loan to make sense. | returns `0` |  | `0x0048e850` |
| 16 | Ask for a loan | automatic |  | Rejected (returns 0) | The loan callback refuses parent id 0x43, so no loan is taken and nothing is built this turn. out1 keeps the shortfall record. | returns `0` | `ai_StartKreditNehmen` | `0x0048e9a2` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartSculpture() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `eligible` | input | bool | 1 |  | ai_CheckSculptureEligibility returns nonzero. It also yields the existing building, if any. |
| `phase` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `action` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x43. |
| `build_active` | input | bool | 0 |  | An active action 0xd (building in progress) of the actor exists. |
| `has_building` | input | bool | 0 |  | The eligibility check returned an existing building. |
| `upgradable` | input | bool | 1 |  | Prototype level of the building is at most 2 and no bit of mask 0x41 is set in its state flags at +0x5a. |
| `site_ok` | input | bool | 1 |  | ai_PrepareBuildSite returns nonzero. |
| `price` | input | int | 10000 |  | Upgrade: 0.3 * gm_GetTypeProductValue(next type). New: gm_CalcBuildingCost(actor, 0x54). |
| `funds` | input | int | 20000 |  | 0.5 * gm_SumQueryEntryValues(actor+0x178, active town). |
| `shortfall` | output | int | 0 |  | Amount written to the loan request (type 0x12). |
| `ret` | output | int | 0 |  | Return value of ai_StartSculpture. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartSculpture` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0048e850` | [`ai_StartSculpture.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartSculpture.c) |

## Notes

- Status is SIZE_MISMATCH in every edition. The transitions were read from the GOLDTL decompile at 0x0048e850. The C body in ai_StartSculpture.c (lines 35..101) shows the same control flow.
- The native call at 0x0048e9a0 pushes 0x43 as parent id for ai_StartKreditNehmen (RELOC), whose test at ai_StartKreditNehmen.c:68 accepts only 0x33, 0x13, 0x10 and 0x11. The loan path therefore never succeeds in this matched code.
