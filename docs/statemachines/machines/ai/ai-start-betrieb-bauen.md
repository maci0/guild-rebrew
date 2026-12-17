# AI method 0x13 Betrieb bauen (pick)

Generated from [`data/ai/ai-start-betrieb-bauen.json`](../../data/ai/ai-start-betrieb-bauen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x13: build, enlarge or buy a business (Betrieb). In order it tries: improve the home first when it lags behind the workshops, enlarge an owned workshop the actor is skilled enough for, build a new workshop for the actor's profession, and as a last resort buy a workshop that is for sale. Each plan is priced against 66% of the treasury, with the loan method as fallback when less than a quarter is missing.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-betrieb-bauen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 11 | 28 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x13 Betrieb bauen (pick)](../../svg/ai/ai-start-betrieb-bauen.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Caller and request fit?" as s2
    state "Home too small for the business?" as s3
    state "Still an empty request?" as s4
    state "Workshop to enlarge?" as s5
    state "May the actor open another workshop?" as s6
    state "Site for a new workshop?" as s7
    state "Workshop for sale?" as s8
    state "Ask for a loan" as s9
    state "Selected (returns 0x13, 0x11 or 0x33)" as s10
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s10 --> s2: start
    s2 --> s1: [kind3 || action != 0 || (phase == 0 && req_type…]
    s2 --> s3
    s3 --> s10: [has_workshops && home_lags && home_ret != 0]
    s3 --> s4
    s4 --> s1: [req_type != 0]
    s4 --> s5
    s5 --> s10: [upgrade_found && up_price ≤ funds]
    s5 --> s9: [upgrade_found && (up_price - funds) * 4 ＜ up_pr…]
    s5 --> s1: [upgrade_found]
    s5 --> s6
    s6 --> s1: [no_build || count ＞ 3]
    s6 --> s7: [slot7_next]
    s6 --> s1: [ones ＞ 0 && (ones ＞ 2 + kind5 || !tick_match)]
    s6 --> s1: [job_type == 0]
    s6 --> s7
    s7 --> s10: [site_ok && price ≤ funds]
    s7 --> s9: [site_ok && (price - funds) * 4 ＜ price]
    s7 --> s1: [site_ok]
    s7 --> s8
    s8 --> s1: [!sale_found]
    s8 --> s10: [sale_price ≤ funds]
    s8 --> s9: [sale_loan_ok]
    s8 --> s1
    s9 --> s10: [loan_ret != 0]
    s9 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Caller and request fit? |  | choice | Entities of kind 3 never build. The callback takes no parent method, and a nested call must carry a building type request. |  |
| Home too small for the business? |  | choice | An actor with workshops and no home, or whose home level counted from the level of building type 4 (home level - type 4 level + 1) is less than a third of the summed workshop levels, improves the home first. A home of type 7 is never improved. |  |
| Still an empty request? |  | choice | The workshop plans below only run for the actor's own decision. |  |
| Workshop to enlarge? |  | choice | The first owned workshop whose level is below half the actor's skill for that trade is enlarged to the next type for 30% of that type's value. |  |
| May the actor open another workshop? |  | choice | Flag 0x1000000 at actor+0x1c8 forbids it (meaning not established), and so do more than three workshops. |  |
| Site for a new workshop? |  | choice | With a free site the workshop is built. Without one the actor looks for a workshop that is for sale. |  |
| Workshop for sale? |  | choice | A workshop for sale must be of the actor's trade and not above the level the actor's skill allows (level 3 for category 0x10). |  |
| Ask for a loan |  | choice | The loan method is called directly with a shortfall request (type 0x12). Its answer becomes the answer of this callback. | [AI method 0x33 Kredit Nehmen (pick)](ai-start-kredit-nehmen.md) |
| Selected (returns 0x13, 0x11 or 0x33) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Caller and request fit? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00498670` |
| 1 | Rejected (returns 0) | start |  | Caller and request fit? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00498670` |
| 2 | Selected (returns 0x13, 0x11 or 0x33) | start |  | Caller and request fit? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00498670` |
| 3 | Caller and request fit? | automatic | `kind3 \|\| action != 0 \|\| (phase == 0 && req_type != 0) \|\| (phase == 1 && req_type != 5)` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x004986b2` |
| 4 | Caller and request fit? | automatic |  | Home too small for the business? | The spending limit is set to 66% of the treasury and the actor's workshops are counted with their levels. |  | `gm_GetSeasonTreasury` `gm_MapBuildingCatToGuildSlot` | `0x004986c8` |
| 5 | Home too small for the business? | automatic | `has_workshops && home_lags && home_ret != 0` | Selected (returns 0x13, 0x11 or 0x33) | The residence method takes over under parent id 0x13 and its answer (0x11 or a loan) is returned. | `plan = 1`<br>`ret = home_ret` | `ai_StartWohnsitzBauen` | `0x00498840` |
| 6 | Home too small for the business? | automatic |  | Still an empty request? | The home is adequate, or the residence method found nothing to do. |  |  | `0x004987cf` |
| 7 | Still an empty request? | automatic | `req_type != 0` | Rejected (returns 0) | A nested building request is not served by the workshop plans. | returns `0` |  | `0x00498873` |
| 8 | Still an empty request? | automatic |  | Workshop to enlarge? | The actor's buildings are scanned for a workshop worth enlarging. |  | `gm_CheckStatLevel` `gm_GetOppositeStatIndex` `gm_MapBuildingCatToGuildSlot` | `0x0049887c` |
| 9 | Workshop to enlarge? | automatic | `upgrade_found && up_price <= funds` | Selected (returns 0x13, 0x11 or 0x33) | The character can afford to enlarge its workshop and will do so. out1 = {type 5, next type, 1}, out2 = {type 4, building id, 1}. | `plan = 2`<br>`ret = 0x13`<br>returns `0x13` | `gm_GetTypeProductValue` | `0x00498a22` |
| 10 | Workshop to enlarge? | automatic | `upgrade_found && (up_price - funds) * 4 < up_price` | Ask for a loan | Less than a quarter is missing, so the actor asks for a loan under parent id 0x13. | `plan = 2`<br>`shortfall = up_price - funds` | `gm_GetTypeProductValue` | `0x00498970` |
| 11 | Workshop to enlarge? | automatic | `upgrade_found` | Rejected (returns 0) | The enlargement is too expensive. The scan stops at this first candidate. | returns `0` | `gm_GetTypeProductValue` | `0x0049896a` |
| 12 | Workshop to enlarge? | automatic |  | May the actor open another workshop? | No workshop can be enlarged, so the actor thinks about a new one. |  |  | `0x004989c3` |
| 13 | May the actor open another workshop? | automatic | `no_build \|\| count > 3` | Rejected (returns 0) | The actor is barred from building or already runs four workshops. | returns `0` |  | `0x004989c3` |
| 14 | May the actor open another workshop? | automatic | `slot7_next` | Site for a new workshop? | A guild slot 7 (church) workshop qualified for the next level. For that trade the next type is built as a new building. |  |  | `0x004989ef` |
| 15 | May the actor open another workshop? | automatic | `ones > 0 && (ones > 2 + kind5 \|\| !tick_match)` | Rejected (returns 0) | With level 1 workshops still around the actor waits: at most 2 of them (3 for kind 5), and the plan is considered only on one tick in eight. | returns `0` |  | `0x004989f5` |
| 16 | May the actor open another workshop? | automatic | `job_type == 0` | Rejected (returns 0) | The actor's profession has no workshop type. | returns `0` | `gm_JobToBuildingType` | `0x00498a63` |
| 17 | May the actor open another workshop? | automatic |  | Site for a new workshop? | The workshop type of the actor's profession is chosen. |  | `gm_JobToBuildingType` | `0x00498a76` |
| 18 | Site for a new workshop? | automatic | `site_ok && price <= funds` | Selected (returns 0x13, 0x11 or 0x33) | The new workshop is affordable. The build order and the site record are returned. | `plan = 3`<br>`ret = 0x13`<br>returns `0x13` | `ai_PrepareBuildSite` `gm_CalcBuildingCost` | `0x00498ac4` |
| 19 | Site for a new workshop? | automatic | `site_ok && (price - funds) * 4 < price` | Ask for a loan | Less than a quarter is missing. The loan request here is made with parent id 0, not 0x13. | `plan = 3`<br>`shortfall = price - funds` | `ai_PrepareBuildSite` `gm_CalcBuildingCost` | `0x00498afa` |
| 20 | Site for a new workshop? | automatic | `site_ok` | Rejected (returns 0) | The new workshop is too expensive. | returns `0` | `ai_PrepareBuildSite` `gm_CalcBuildingCost` | `0x00498ae2` |
| 21 | Site for a new workshop? | automatic |  | Workshop for sale? | No building site is free, so the actor searches the buildings of its trade that are offered for sale (action 0x1b). |  | `gm_MapEntityStatRange` `gm_MapZunftToBuildingCategory` `gm_StartFilteredEntitySearch` `he_StartHandlungSearch` `ai_PrepareBuildSite` `gm_GetOppositeStatIndex` `he_fn_Handlung` `gm_FindNextFilteredEntity` | `0x00498b09` |
| 22 | Workshop for sale? | automatic | `!sale_found` | Rejected (returns 0) | Nothing suitable is for sale. | returns `0` |  | `0x00498c05` |
| 23 | Workshop for sale? | automatic | `sale_price <= funds` | Selected (returns 0x13, 0x11 or 0x33) | The character can pay the asking price and will buy the workshop. out1 = {type 4, building id, 1}, out2 = {type 8, serial of the sale action}. | `plan = 4`<br>`ret = 0x13`<br>returns `0x13` |  | `0x00498bd8` |
| 24 | Workshop for sale? | automatic | `sale_loan_ok` | Ask for a loan | The missing share is small enough. The tolerated gap shrinks when the asking price is above the building's value. | `plan = 4`<br>`shortfall = sale_price - funds` | `gm_CalculateGebaeudeValue` | `0x00498c3d` |
| 25 | Workshop for sale? | automatic |  | Rejected (returns 0) | The asking price is out of reach. | returns `0` | `gm_CalculateGebaeudeValue` | `0x00498c7b` |
| 26 | Ask for a loan | automatic | `loan_ret != 0` | Selected (returns 0x13, 0x11 or 0x33) | A lender offers enough. The actor takes the loan (method 0x33) this turn and builds later. | `ret = loan_ret` | `ai_StartKreditNehmen` | `0x00498988` |
| 27 | Ask for a loan | automatic |  | Rejected (returns 0) | No lender covers the shortfall. | returns `0` |  | `0x00498988` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBetriebBauen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind3` | input | bool | 0 |  | Entity kind byte (+2) is 3. |
| `kind5` | input | bool | 0 |  | Entity kind byte (+2) is 5. Raises the cap on level 1 workshops from 2 to 3. |
| `action` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `phase` | input | int | 0 | 0..4 | Third argument (request code). |
| `req_type` | input | int | 0 | 0..7 | Type byte of the incoming first record. |
| `has_workshops` | input | bool | 1 |  | The sum of prototype levels over the actor's buildings whose category maps to guild slots 1..15 is not 0. |
| `home_lags` | input | bool | 0 |  | No home, or home type not 7 and (home level - level of type 4 + 1) / workshop level sum < 0.33. |
| `home_ret` | input | int | 17 |  | Return value of ai_StartWohnsitzBauen(0x13, actor, 0, ...). |
| `upgrade_found` | input | bool | 0 |  | An owned workshop, flags 0x41 at +0x5a clear, below its level limit, outside guild slot 7 (church), whose level is below half the actor's skill value (rounded up) for its guild slot. |
| `up_price` | input | int | 8000 |  | 0.3 * gm_GetTypeProductValue(workshop type + 1). |
| `slot7_next` | input | bool | 0 |  | A guild slot 7 (church) workshop passed the same skill test. Its next type becomes the type of a new building. |
| `no_build` | input | bool | 0 |  | Flag 0x1000000 at actor+0x1c8 is set. |
| `count` | input | int | 1 | 0..10 | Number of the actor's guild-slot buildings. |
| `ones` | input | int | 0 | 0..10 | Number of those at prototype level 1. |
| `tick_match` | input | bool | 1 |  | gm_GameTime.a modulo 8 equals the low three bits of the actor's entity id. |
| `job_type` | input | int | 32 | 0..255 | gm_JobToBuildingType(actor+0x164): building type for the actor's profession, 0 when none. |
| `site_ok` | input | bool | 1 |  | ai_PrepareBuildSite(0, actor, phase, ...) finds a site for the new workshop. |
| `price` | input | int | 10000 |  | gm_CalcBuildingCost(actor, new type). |
| `sale_found` | input | bool | 0 |  | A building of the profession's category, level within the actor's skill, flag 2 at +0x5a (for sale), with a matching action 0x1b exists. |
| `sale_price` | input | int | 10000 |  | Asking price stored in the action 0x1b record (+0xb0). |
| `sale_loan_ok` | input | bool | 1 |  | Missing share of the asking price is below 0.25 - 0.5 * (price - value) / value, where value is gm_CalculateGebaeudeValue. |
| `funds` | input | int | 20000 |  | 0.66 * gm_GetSeasonTreasury(actor, active town). |
| `loan_ret` | input | int | 51 |  | Return value of ai_StartKreditNehmen. |
| `shortfall` | output | int | 0 |  | Amount written to the loan request (type 0x12). |
| `plan` | output | int | 0 | 0 = nothing, 1 = home first, 2 = enlarge workshop, 3 = new workshop, 4 = buy workshop for sale | What the callback settled on. |
| `ret` | output | int | 0 |  | Return value of ai_StartBetriebBauen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBetriebBauen` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00498670` | [`ai_StartBetriebBauen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBetriebBauen.c) |

## Findings

Native code differs from the recovered C source here.

- ai_StartBetriebBauen.c:102 requires diff >= 0 before the home ratio test; native GOLDTL 0x00498784-0x004987cf only skips a home of type 7 and compares (home level - type 4 level + 1) / sum with 0.33 without a sign test, so a home whose level is below the type 4 level minus one still takes the home-first branch.

## Notes

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. Transitions were read from the GOLDTL disassembly at 0x00498670; ai_StartBetriebBauen.c agrees with it except for the home test listed under findings.
- The home-first branch passes two cleared records to ai_StartWohnsitzBauen. The native clears the first record twice and leaves the second as initialised earlier (type, f1 and f2 are 0).
- The guild slot comes from gm_MapBuildingCatToGuildSlot(prototype category) (gm_hire_wages.c, GOLDTL 0x00507910, RELOC), the skill value from gm_CheckStatLevel and gm_GetOppositeStatIndex. Guild slot 7 is building category 7, which in A_Geb.dat holds only the church buildings: types 20 Kirche "Church", 21 Dom "Abbey" and 22 Kathedrale "Cathedral" (Text_D_Gebaeude.res 0x5a6, 0x5b4, 0x5c2). A church is not enlarged in place: its next type is built as a new building.
- The run callback of method 0x13 is outside this slice part.
- Only the first building with a matching sale action decides the purchase: when it is too expensive the callback asks for a loan or rejects without looking at further buildings.
