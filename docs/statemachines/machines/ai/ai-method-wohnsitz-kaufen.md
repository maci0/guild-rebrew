# AI method 0x10 Wohnsitz kaufen

Generated from [`data/ai/ai-method-wohnsitz-kaufen.json`](../../data/ai/ai-method-wohnsitz-kaufen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x10: buy a house that is offered for sale. The pick callback needs an existing residence and no running action 0xd, takes 66% of the season treasury as budget, allows house types 4 to 7 by privilege and drops the types up to the level of the current home. It then looks for a matching building with a sale offer (action 0x1b): an affordable one becomes a purchase order, an unaffordable one triggers a loan request when the missing share is small enough. The run callback buys the ordered building at the offered price.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-wohnsitz-kaufen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x10 Wohnsitz kaufen](../../svg/ai/ai-method-wohnsitz-kaufen.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Rejected (0)" as s1
    state "Preconditions" as s2
    state "Search offers" as s3
    state "Compare price" as s4
    state "Purchase order written (0x10)" as s5
    state "Loan requested" as s6
    state "Bought" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s5 --> s2: start
    s6 --> s2: start
    s7 --> s2: start
    s2 --> s1: [kind3 || (phase == 0 && msg_kind != 0) || (phas…]
    s2 --> s1: [msg_kind != 0 && (msg_kind != 5 || !type_allowe…]
    s2 --> s3
    s3 --> s4: [offer_found]
    s3 --> s1: [!offer_found]
    s4 --> s5: [budget ≥ price]
    s4 --> s6: [budget ＜ price && loan_ok]
    s4 --> s1: [budget ＜ price && !loan_ok]
    s5 --> s7: run [msg_kind == 4 && offer_found]
    s5 --> s1: run [msg_kind != 4 || !offer_found]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The method has not been evaluated for this entity in the current cycle. |  |
| Rejected (0) |  | normal | The method does not act; it returned 0. |  |
| Preconditions |  | choice | Entity kind, decision message kind, running action 0xd and residence ownership are checked. |  |
| Search offers |  | choice | Buildings are walked with gm_StartFilteredEntitySearch(1, 6) until one with an allowed type and a sale offer is found. |  |
| Compare price |  | choice | The asking price is compared with the budget. |  |
| Purchase order written (0x10) |  | normal | The message holds kind 4, the building id and 1; the method returned 0x10. |  |
| Loan requested |  | normal | The message holds kind 0x12 and the shortfall; the loan method's pick result was returned. |  |
| Bought |  | normal | gm_BuyBuilding was called and the run callback returned 0x10. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | Preconditions | A new evaluation starts. | `ret = 0`<br>`run_ret = 0` |  | `0x00497990` |
| 1 | Rejected (0) | start |  | Preconditions | A new evaluation starts after a rejection. | `ret = 0`<br>`run_ret = 0` |  | `0x00497990` |
| 2 | Purchase order written (0x10) | start |  | Preconditions | A new evaluation starts while an older order was not run. | `ret = 0`<br>`run_ret = 0` |  | `0x00497990` |
| 3 | Loan requested | start |  | Preconditions | A new evaluation starts after a loan request. | `ret = 0`<br>`run_ret = 0` |  | `0x00497990` |
| 4 | Bought | start |  | Preconditions | A new evaluation starts after a purchase. | `ret = 0`<br>`run_ret = 0` |  | `0x00497990` |
| 5 | Preconditions | automatic | `kind3 \|\| (phase == 0 && msg_kind != 0) \|\| (phase == 1 && msg_kind != 4 && msg_kind != 5) \|\| action_0xd \|\| !owns_residence` | Rejected (0) | Entities of kind 3, a message of the wrong kind for the phase, a running action 0xd or no residence end the evaluation with 0. |  | `he_StartHandlungSearch` | `0x004979d1` |
| 6 | Preconditions | automatic | `msg_kind != 0 && (msg_kind != 5 \|\| !type_allowed)` | Rejected (0) | A served request must be kind 5 and name a house type the actor may buy; otherwise 0. A kind 4 message passes the phase test but fails here. |  |  | `0x00497d1e` |
| 7 | Preconditions | automatic |  | Search offers | The budget and the allowed house types are fixed and the building search starts. |  | `gm_GetSeasonTreasury` `gm_CheckPrivilege` `gm_StartFilteredEntitySearch` | `0x00497b9e` |
| 8 | Search offers | automatic | `offer_found` | Compare price | A building that fits (own decision: category 2, mask 2 set in byte +0x5a and an allowed type 4 to 7; request: category equal to the requested type) has a sale offer. |  | `he_StartHandlungSearch` `he_fn_Handlung` | `0x00497c40` |
| 9 | Search offers | automatic | `!offer_found` | Rejected (0) | No building with a sale offer fits, so the method returns 0. |  | `gm_FindNextFilteredEntity` | `0x00497d06` |
| 10 | Compare price | automatic | `budget >= price` | Purchase order written (0x10) | The house is affordable: the purchase order with the building id is written and 0x10 returned. | `msg_kind = 4`<br>`ret = 0x10` |  | `0x00497c52` |
| 11 | Compare price | automatic | `budget < price && loan_ok` | Loan requested | The missing share of the price is below 25% minus half the relative amount by which the price exceeds the building's value, so the more overpriced the house, the less may be borrowed. The shortfall goes to the loan method (code 0x10) and its result is returned. | `msg_kind = 18` | `gm_CalculateGebaeudeValue` `ai_StartKreditNehmen` | `0x00497cf3` |
| 12 | Compare price | automatic | `budget < price && !loan_ok` | Rejected (0) | Too much money is missing, so the method returns 0 without trying further buildings. |  | `gm_CalculateGebaeudeValue` | `0x00497ccc` |
| 13 | Purchase order written (0x10) | run | `msg_kind == 4 && offer_found` | Bought | The sale offer for the ordered building is still there, so the building is bought at the offered price. | `run_ret = 0x10` | `he_StartHandlungSearch` `gm_BuyBuilding` | `ai_wohnsitz_kaufen.c:212` |
| 14 | Purchase order written (0x10) | run | `msg_kind != 4 \|\| !offer_found` | Rejected (0) | The order is not a purchase or the offer has gone, so nothing is bought. | `run_ret = 0` |  | `ai_wohnsitz_kaufen.c:210` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartWohnsitzKaufen() | The decision cycle asks this method whether it wants to act. |
| `run` | ai_RunWohnsitzKaufen() | The decision cycle executes the order the pick callback wrote. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind3` | input | bool | 0 |  | Entity kind byte (+2) is 3. |
| `phase` | input | int | 0 | 0..1 | phaseFlag argument: 0 for the actor's own decision, 1 when another method's request is served. |
| `msg_kind` | input | int | 0 | 0 = empty order, 4 = purchase order, 5 = house request from another method, 18 = loan request (0x12) | First byte of the decision message. |
| `action_0xd` | input | bool | 0 |  | he_StartHandlungSearch finds a running action 0xd for the entity. |
| `owns_residence` | input | bool | 1 |  | One of the entity's buildings has a category in gm_ResidenceBuildingMask. |
| `type_allowed` | input | bool | 1 |  | The house type in question (4, 5, 6 or 7) has its privilege (1, 5, 9 or 0xc) answered with 2 or 4 and is above the level of the current home. |
| `offer_found` | input | bool | 1 |  | A candidate building has a sale offer (action 0x1b whose +0xac is the building id). |
| `budget` | input | int | 0 |  | A: 66% of gm_GetSeasonTreasury for the active town. |
| `price` | input | int | 0 |  | B: asking price of the offer (+0xb0). |
| `loan_ok` | input | bool | 0 |  | (B - A) / B < (B - v) / v * -0.5 + 0.25, with v the value from gm_CalculateGebaeudeValue. |
| `ret` | output | int | 0 |  | Result of the pick callback: 0x10 with a purchase order, the loan method's result, or 0. |
| `run_ret` | output | int | 0 |  | Result of the run callback: 0x10 after a purchase, else 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartWohnsitzKaufen` | native disassembly | RELOC | GOLDTL `0x00497990` | [`ai_wohnsitz_kaufen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_wohnsitz_kaufen.c) |
| `ai_RunWohnsitzKaufen` | C source | RELOC | GOLDTL `0x00497e60` | [`ai_wohnsitz_kaufen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_wohnsitz_kaufen.c) |

## Notes

- ai_StartWohnsitzKaufen was SIZE_MISMATCH when this was read. Its transitions were read from the GOLDTL disassembly at 0x00497990 (1232 bytes); the branches agree with ai_wohnsitz_kaufen.c.
- Native evidence for the loan test: fcompp at 0x00497cc3 with mask 0x4100 jumps to the 0 return unless (B - v) / v * -0.5 + 0.25 is greater than (B - A) / B. The factors are read from 0x00664178, 0x00664158 and 0x006628bc, at the places where the C file uses flt_0_66, flt_neg_0_5 and flt_0_25. Read from the GOLDTL image they are 0.66, -0.5 and 0.25. The divisions were checked at 0x00497c8e to 0x00497cb3: (B - A) / B against (B - v) / v, as in the C file.
- The privilege answers are cleared for slots 0 up to the level byte (prototype +0x247) of the building at entity +0x170 minus one, so a household only buys a house of a higher level than its current home.
- For a served request the search compares the building's prototype category with the requested type value (0x00497da9), while the own decision checks category 2 and the building kind 4 to 7. Native has the same comparison as the C file.
- ai_RunWohnsitzKaufen passes the actor's id (a1 + 4), the offer price (+0xb0) and the offer record to gm_BuyBuilding.
