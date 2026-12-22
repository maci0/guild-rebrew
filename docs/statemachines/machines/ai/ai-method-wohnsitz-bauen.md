# AI method 0x11 Wohnsitz bauen

Generated from [`data/ai/ai-method-wohnsitz-bauen.json`](../../data/ai/ai-method-wohnsitz-bauen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x11: build or enlarge the residence (Wohnsitz). The pick callback chooses between enlarging the current home, building a new house of type 6 or 4, or serving a build request from another method. It compares the price with 66% of the actor's treasury and asks the loan method when less than a quarter is missing. The run callback sends the upgrade order and pays 30% of the type value, or starts a new construction.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-wohnsitz-bauen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 17 | 42 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x11 Wohnsitz bauen](../../svg/ai/ai-method-wohnsitz-bauen.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Caller and request fit?" as s2
    state "Nothing under construction?" as s3
    state "Owns a residence-class building?" as s4
    state "Own decision or request?" as s5
    state "Can the current home be enlarged?" as s6
    state "Enlargement affordable?" as s7
    state "New type 6 house possible?" as s8
    state "New type 4 house possible?" as s9
    state "Requested house∶ upgrade or new?" as s10
    state "Requested house affordable?" as s11
    state "Ask for a loan" as s12
    state "Selected (returns 0x11 or 0x33)" as s13
    state "Upgrade or new construction?" as s14
    state "Executed" as s15
    state "Run failed (returns 0)" as s16
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s13 --> s2: start
    s15 --> s2: start
    s16 --> s2: start
    s13 --> s14: run
    s2 --> s1: [kind3 || (phase == 0 && req_type != 0) || (phas…]
    s2 --> s3
    s3 --> s1: [build_active]
    s3 --> s4
    s4 --> s1: [!owns_residence]
    s4 --> s5
    s5 --> s6: [req_type == 0]
    s5 --> s10: [req_type == 5]
    s5 --> s1
    s6 --> s7: [has_home && home_is_house && !home_busy && (hom…]
    s6 --> s1: [has_home && home_is_house && !home_busy && (hom…]
    s6 --> s1: [has_home && home_is_house && !home_busy && home…]
    s6 --> s8
    s7 --> s13: [price ≤ funds]
    s7 --> s12: [(price - funds) * 4 ＜ price]
    s7 --> s1
    s8 --> s13: [site_ok && price ≤ funds]
    s8 --> s12: [site_ok && (price - funds) * 4 ＜ price]
    s8 --> s9
    s9 --> s1: [!site4_ok]
    s9 --> s13: [price4 ≤ funds]
    s9 --> s12: [(price4 - funds) * 4 ＜ price4]
    s9 --> s1
    s10 --> s1: [has_home && (!home_is_house || req_building - h…]
    s10 --> s11: [has_home && site_ok]
    s10 --> s1: [has_home]
    s10 --> s11: [req_is_house && site_ok && kind5]
    s10 --> s1
    s11 --> s13: [price ≤ funds]
    s11 --> s12: [(price - funds) * 4 ＜ price]
    s11 --> s1
    s12 --> s13: [loan_ret != 0]
    s12 --> s1
    s14 --> s15: [order_type == 4]
    s14 --> s15: [build_ok]
    s14 --> s16
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Caller and request fit? |  | choice | Entities of kind 3 never build homes. A top-level call must come without a request, a nested call must carry a building type (5) or building reference (4). |  |
| Nothing under construction? |  | choice | Only one building project (action 0xd) may run per actor. |  |
| Owns a residence-class building? |  | choice | The building list is scanned for a building of the actor whose class is in the residence mask. Why an actor without one is refused is not established. |  |
| Own decision or request? |  | choice | At top level the actor decides itself what to build. A nested request names the house type wanted. |  |
| Can the current home be enlarged? |  | choice | A house (class 2) that is not burning or under construction and whose prototype level byte is 0, 1 or 3 can go to the next house type in the order 4, 5, 6, 7. |  |
| Enlargement affordable? |  | choice | The price of the next house type is compared with the spending limit. |  |
| New type 6 house possible? |  | choice | A site for house type 6 is looked for and its cost compared with the spending limit. |  |
| New type 4 house possible? |  | choice | The same test for the cheaper house type 4. |  |
| Requested house: upgrade or new? |  | choice | With a home the request must be the next type up from it (4 to 5 or 6 to 7). Without a home a new house of the requested type is built. |  |
| Requested house affordable? |  | choice | The price of the requested house is compared with the spending limit. |  |
| Ask for a loan |  | choice | The loan method is called directly with a shortfall request (type 0x12). Its answer becomes the answer of this callback. | [AI method 0x33 Kredit Nehmen (pick)](ai-start-kredit-nehmen.md) |
| Selected (returns 0x11 or 0x33) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| Upgrade or new construction? |  | choice | The stored second record tells the run callback whether an existing building is enlarged (type 4) or a new one goes up on a site. |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Caller and request fit? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x00497ec0` |
| 1 | Rejected (returns 0) | start |  | Caller and request fit? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x00497ec0` |
| 2 | Selected (returns 0x11 or 0x33) | start |  | Caller and request fit? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x00497ec0` |
| 3 | Executed | start |  | Caller and request fit? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x00497ec0` |
| 4 | Run failed (returns 0) | start |  | Caller and request fit? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x00497ec0` |
| 5 | Selected (returns 0x11 or 0x33) | run |  | Upgrade or new construction? | The decision loop executes the stored method for the entity. |  |  | `ai_RunWohnsitzBauen.c:24` |
| 6 | Caller and request fit? | automatic | `kind3 \|\| (phase == 0 && req_type != 0) \|\| (phase == 1 && req_type != 5 && req_type != 4)` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x00497ec0` |
| 7 | Caller and request fit? | automatic |  | Nothing under construction? | This test is passed and the evaluation moves on to the next question. |  |  | `0x00497ec0` |
| 8 | Nothing under construction? | automatic | `build_active` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `he_StartHandlungSearch` | `0x00497ec0` |
| 9 | Nothing under construction? | automatic |  | Owns a residence-class building? | This test is passed and the evaluation moves on to the next question. |  |  | `0x00497ec0` |
| 10 | Owns a residence-class building? | automatic | `!owns_residence` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x00497ec0` |
| 11 | Owns a residence-class building? | automatic |  | Own decision or request? | The spending limit is set to 66% of the actor's treasury in the active town. |  | `gm_GetSeasonTreasury` | `0x00497ec0` |
| 12 | Own decision or request? | automatic | `req_type == 0` | Can the current home be enlarged? | No request came in, so the actor reviews its own housing. |  |  | `0x00497ec0` |
| 13 | Own decision or request? | automatic | `req_type == 5` | Requested house: upgrade or new? | Another method asks for a specific house type. |  |  | `0x00497ec0` |
| 14 | Own decision or request? | automatic |  | Rejected (returns 0) | A building reference (type 4) is accepted by the entry test but has no plan here. | returns `0` |  | `0x00497ec0` |
| 15 | Can the current home be enlarged? | automatic | `has_home && home_is_house && !home_busy && (home_level < 2 \|\| home_level == 3) && site_ok` | Enlargement affordable? | The home is enlarged to the next type (4 to 5, 6 to 7). A home of type 7 cannot reach this branch (its level byte is 4); if it did, the native loop would read the stack slot before the type list, which holds the scan index of the residence building found (0x0049811d), not 0. | `plan = 1` | `ai_PrepareBuildSite` `gm_CalcBuildingCost` | `0x00498104` |
| 16 | Can the current home be enlarged? | automatic | `has_home && home_is_house && !home_busy && (home_level < 2 \|\| home_level == 3)` | Rejected (returns 0) | The site check for the enlargement failed. | returns `0` |  | `0x0049815f` |
| 17 | Can the current home be enlarged? | automatic | `has_home && home_is_house && !home_busy && home_level == 5` | Rejected (returns 0) | A home with prototype level byte 5 is left alone. What level 5 stands for was not established. | returns `0` |  | `0x00497ec0` |
| 18 | Can the current home be enlarged? | automatic |  | New type 6 house possible? | There is no home that can be enlarged, so a new house is planned, the better type 6 first. |  |  | `0x00497ec0` |
| 19 | Enlargement affordable? | automatic | `price <= funds` | Selected (returns 0x11 or 0x33) | The character can afford to enlarge its home and will do so. out1 = {type 5, next house type, 1}, out2 = {type 4, home building id, 1}. | `ret = 0x11`<br>returns `0x11` |  | `0x00497ec0` |
| 20 | Enlargement affordable? | automatic | `(price - funds) * 4 < price` | Ask for a loan | Less than a quarter of the price is missing, so the actor tries to borrow the difference. | `shortfall = price - funds` |  | `0x00497ec0` |
| 21 | Enlargement affordable? | automatic |  | Rejected (returns 0) | Too much money is missing for a loan to make sense. | returns `0` |  | `0x00497ec0` |
| 22 | New type 6 house possible? | automatic | `site_ok && price <= funds` | Selected (returns 0x11 or 0x33) | A type 6 house is affordable and a site exists. | `plan = 2`<br>`ret = 0x11`<br>returns `0x11` | `ai_PrepareBuildSite` `gm_CalcBuildingCost` | `0x00497ec0` |
| 23 | New type 6 house possible? | automatic | `site_ok && (price - funds) * 4 < price` | Ask for a loan | A type 6 house is nearly affordable, so the actor asks for a loan. | `plan = 2`<br>`shortfall = price - funds` |  | `0x00497ec0` |
| 24 | New type 6 house possible? | automatic |  | New type 4 house possible? | Type 6 has no site or is far too expensive. The actor falls back to the cheaper type 4 house. |  |  | `0x00497ec0` |
| 25 | New type 4 house possible? | automatic | `!site4_ok` | Rejected (returns 0) | No site for a type 4 house either. | returns `0` | `ai_PrepareBuildSite` | `0x00497ec0` |
| 26 | New type 4 house possible? | automatic | `price4 <= funds` | Selected (returns 0x11 or 0x33) | A type 4 house is affordable. | `plan = 3`<br>`ret = 0x11`<br>returns `0x11` | `gm_CalcBuildingCost` | `0x00497ec0` |
| 27 | New type 4 house possible? | automatic | `(price4 - funds) * 4 < price4` | Ask for a loan | A type 4 house is nearly affordable, so the actor asks for a loan. | `plan = 3`<br>`shortfall = price4 - funds` |  | `0x00497ec0` |
| 28 | New type 4 house possible? | automatic |  | Rejected (returns 0) | Even the cheap house is out of reach. | returns `0` |  | `0x00497ec0` |
| 29 | Requested house: upgrade or new? | automatic | `has_home && (!home_is_house \|\| req_building - home_type != 1 \|\| home_type == 5 \|\| home_type == 7)` | Rejected (returns 0) | The requested type is not the direct successor of the current home, or the home is already the top of its line. | returns `0` |  | `0x00497ec0` |
| 30 | Requested house: upgrade or new? | automatic | `has_home && site_ok` | Requested house affordable? | The home is upgraded to the requested type. The price is 30% of the new type's value. | `plan = 4` | `gm_GetTypeProductValue` `ai_PrepareBuildSite` | `0x00497ec0` |
| 31 | Requested house: upgrade or new? | automatic | `has_home` | Rejected (returns 0) | The site check for the requested upgrade failed. | returns `0` |  | `0x00497ec0` |
| 32 | Requested house: upgrade or new? | automatic | `req_is_house && site_ok && kind5` | Requested house affordable? | The actor has no home and plans a new house of the requested type. Only entities of kind 5 do this. | `plan = 5` | `ai_PrepareBuildSite` `gm_CalcBuildingCost` | `0x00497ec0` |
| 33 | Requested house: upgrade or new? | automatic |  | Rejected (returns 0) | The requested type is not a house, no site was found, or the actor is not of kind 5. | returns `0` |  | `0x00497ec0` |
| 34 | Requested house affordable? | automatic | `price <= funds` | Selected (returns 0x11 or 0x33) | The actor can pay. The build order and the site record are returned to the requesting method. | `ret = 0x11`<br>returns `0x11` |  | `0x00497ec0` |
| 35 | Requested house affordable? | automatic | `(price - funds) * 4 < price` | Ask for a loan | Less than a quarter of the price is missing, so the actor tries to borrow the difference. | `shortfall = price - funds` |  | `0x00497ec0` |
| 36 | Requested house affordable? | automatic |  | Rejected (returns 0) | Too much money is missing for a loan to make sense. | returns `0` |  | `0x00497ec0` |
| 37 | Ask for a loan | automatic | `loan_ret != 0` | Selected (returns 0x11 or 0x33) | A lender offers enough. The actor takes the loan (method 0x33) this turn and builds later. | `ret = loan_ret` | `ai_StartKreditNehmen` | `0x00497ec0` |
| 38 | Ask for a loan | automatic |  | Rejected (returns 0) | No lender covers the shortfall. | returns `0` |  | `0x00497ec0` |
| 39 | Upgrade or new construction? | automatic | `order_type == 4` | Executed | Message 0x1e (building upgrade) is sent for the home and the actor pays 30% of the new type's value from its account in the active town. | `run_ret = 0x11`<br>returns `0x11` | `cm_SendLogAction` `cm_RequestMoveCredits` `gm_GetTypeProductValue` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunWohnsitzBauen.c:26` |
| 40 | Upgrade or new construction? | automatic | `build_ok` | Executed | The shared construction routine starts the new house on the prepared site. | `run_ret = 0x11`<br>returns `0x11` | `amt_ExecGebaeudeBauen` | `ai_RunWohnsitzBauen.c:46` |
| 41 | Upgrade or new construction? | automatic |  | Run failed (returns 0) | The construction routine refused the order, for example because the site is no longer free. | `run_ret = 0`<br>returns `0` |  | `ai_RunWohnsitzBauen.c:46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartWohnsitzBauen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunWohnsitzBauen() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind3` | input | bool | 0 |  | Entity kind byte (+2) is 3. |
| `phase` | input | int | 0 | 0..4 | Third argument (request code): 0 top-level, 1 request from another method. |
| `req_type` | input | int | 0 | 0..7 | Type byte of the incoming first record: 0 none, 5 build this building type, 4 building reference. |
| `build_active` | input | bool | 0 |  | An active action 0xd (building in progress) of the actor exists. |
| `owns_residence` | input | bool | 1 |  | One of the 256 building records belongs to the actor and has a class inside gm_ResidenceBuildingMask. |
| `has_home` | input | bool | 1 |  | The home building pointer at actor+0x170 is set. |
| `home_type` | input | int | 4 | 0..255 | Building type id of the home (houses: 4 House, 5 Townhouse, 6 Villa, 7 Palace). |
| `home_is_house` | input | bool | 1 |  | The home's prototype class byte is 2. |
| `home_busy` | input | bool | 0 |  | Flag bits 0x41 at home+0x5a are set (burning or under construction). |
| `home_level` | input | int | 1 | 0..5 | Prototype byte +0x247 of the home type (1 House, 2 Townhouse, 3 Villa, 4 Palace). |
| `req_building` | input | int | 5 | 0..255 | Building type id in the incoming request (request+4). |
| `req_is_house` | input | bool | 1 |  | The requested type's prototype class byte is 2. |
| `kind5` | input | bool | 1 |  | Entity kind byte (+2) is 5. |
| `site_ok` | input | bool | 1 |  | ai_PrepareBuildSite succeeds for the first plan (upgrade, type 6, or the request). |
| `price` | input | int | 10000 |  | Price of the first plan: gm_CalcBuildingCost, or 0.3 * gm_GetTypeProductValue for a requested upgrade. |
| `site4_ok` | input | bool | 1 |  | ai_PrepareBuildSite succeeds for a new type 4 house. |
| `price4` | input | int | 5000 |  | gm_CalcBuildingCost(actor, 4). |
| `funds` | input | int | 20000 |  | 0.66 * gm_GetSeasonTreasury(actor, active town). |
| `loan_ret` | input | int | 51 |  | Return value of ai_StartKreditNehmen(0x11, actor, phase, ...). |
| `order_type` | input | int | 4 | 0..7 | Type byte of the stored second record when the run callback is called: 4 = existing building (upgrade). |
| `build_ok` | input | bool | 1 |  | amt_ExecGebaeudeBauen returns nonzero. |
| `shortfall` | output | int | 0 |  | Amount written to the loan request (type 0x12). |
| `plan` | output | int | 0 | 0 = nothing, 1 = enlarge home, 2 = new house type 6, 3 = new house type 4, 4 = requested upgrade, 5 = requested new house | What the pick callback settled on. |
| `ret` | output | int | 0 |  | Return value of ai_StartWohnsitzBauen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunWohnsitzBauen. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartWohnsitzBauen` | native disassembly | RELOC | GOLDTL `0x00497ec0` | [`ai_StartWohnsitzBauen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartWohnsitzBauen.c) |
| `ai_RunWohnsitzBauen` | C source | RELOC | GOLDTL `0x00498470` | [`ai_RunWohnsitzBauen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunWohnsitzBauen.c) |

## Notes

- ai_StartWohnsitzBauen was SIZE_MISMATCH at the time in GOLDTL and GOLDDETL. Its transitions were read from the GOLDTL decompile at 0x00497ec0. The C body agrees except for the successor loop at ai_StartWohnsitzBauen.c:100..107, where the native is the reference: successors are 4 to 5, 5 to 6, 6 to 7.
- ai_RunWohnsitzBauen (GOLDTL 0x00498470, RELOC) was read from C.
- When the type 6 plan has a site but more than a quarter of the price is missing, the callback does not reject: it goes on to the type 4 plan.
- The upgrade branch for the actor's own decision prices the enlargement with gm_CalcBuildingCost, the requested upgrade with 0.3 * gm_GetTypeProductValue. The run callback always charges 0.3 * gm_GetTypeProductValue.
- House types in A_Geb.dat (lpGebaeudePROT, 0x24d bytes per type, read by gm_InitGameData.c:60) with name text id*14+0x48e from Text_D_Gebaeude.res: 4 Haus "House" (0x4c6), 5 Buergerhaus "Townhouse" (0x4d4), 6 Villa "Villa" (0x4e2), 7 Palazzo "Palace" (0x4f0). The level byte at prototype +0x247 is 1, 2, 3 and 4 for these types.
