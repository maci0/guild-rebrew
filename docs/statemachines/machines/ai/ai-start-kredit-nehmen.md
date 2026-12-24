# AI method 0x33 Kredit Nehmen (pick)

Generated from [`data/ai/ai-start-kredit-nehmen.json`](../../data/ai/ai-start-kredit-nehmen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x33: take a loan (Kredit nehmen). At top level it looks for an own workshop whose AI budget is below a threshold that shrinks during the day. As a sub-method of 0x13, 0x10 or 0x11 it covers a stated shortfall. Both paths pick a lender building of category 5 and the best scored offer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-kredit-nehmen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x33 Kredit Nehmen (pick)](../../svg/ai/ai-start-kredit-nehmen.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Not kind 3?" as s2
    state "Parent id allowed?" as s3
    state "Roll against active loans?" as s4
    state "Top-level or shortfall?" as s5
    state "Building below budget threshold?" as s6
    state "Lender and offers?" as s7
    state "Lender and offers?" as s8
    state "Selected (returns 0x33)" as s9
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s9 --> s2: start
    s2 --> s1: [kind3]
    s2 --> s3
    s3 --> s1: [code != 0x33 && code != 0x13 && code != 0x10 &&…]
    s3 --> s4
    s4 --> s1: [rnd10 ＜ active_loans + 1]
    s4 --> s5
    s5 --> s6: [code == 0x33]
    s5 --> s1: [out1_kind != 0x12]
    s5 --> s8
    s6 --> s1: [!needy_building]
    s6 --> s7
    s7 --> s1: [!lender_found]
    s7 --> s1: [offers ≤ 0]
    s7 --> s9
    s8 --> s1: [!lender_found]
    s8 --> s1: [offers ≤ 0]
    s8 --> s1: [best_offer ＜ 0 || best_offer ＞ 2]
    s8 --> s9
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Not kind 3? |  | choice | Loans are not available to entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead). |  |
| Parent id allowed? |  | choice | A loan is taken for itself (0x33) or to fund a residence purchase (0x10), a residence (0x11) or a workshop (0x13) to be built. |  |
| Roll against active loans? |  | choice | Each active action 0x23 lowers the chance by one tenth. |  |
| Top-level or shortfall? |  | choice | At top level the actor borrows for a workshop that is short of working capital. As a helper it borrows to cover the shortfall named by the caller. |  |
| Building below budget threshold? |  | choice | Thresholds are three floats scaled by ((10 - clamp(hour - 8, 0, 10)) * 0.1) squared. The table walk starts at a random index and steps by ai_SmallCellSearchSteps[gm_RandomMod(0x10)]. |  |
| Lender and offers? |  | choice | A money lender (building category 5) of another owner is needed, and it must make at least one offer. |  |
| Lender and offers? |  | choice | A money lender (building category 5) of another owner is needed, and one of its offers must exceed the shortfall. |  |
| Selected (returns 0x33) | `0x33` | normal | out1 = {type 4, lender id, target id}, out2 = {type 0x14, principal, days, rate}. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartKreditNehmen.c:37` |
| 1 | Rejected (returns 0) | start |  | Not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartKreditNehmen.c:37` |
| 2 | Selected (returns 0x33) | start |  | Not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartKreditNehmen.c:37` |
| 3 | Not kind 3? | automatic | `kind3` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_RandomMod` | `ai_StartKreditNehmen.c:56` |
| 4 | Not kind 3? | automatic |  | Parent id allowed? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartKreditNehmen.c:56` |
| 5 | Parent id allowed? | automatic | `code != 0x33 && code != 0x13 && code != 0x10 && code != 0x11` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartKreditNehmen.c:59` |
| 6 | Parent id allowed? | automatic |  | Roll against active loans? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartKreditNehmen.c:59` |
| 7 | Roll against active loans? | automatic | `rnd10 < active_loans + 1` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_RandomMod` | `ai_StartKreditNehmen.c:68` |
| 8 | Roll against active loans? | automatic |  | Top-level or shortfall? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartKreditNehmen.c:71` |
| 9 | Top-level or shortfall? | automatic | `code == 0x33` | Building below budget threshold? | The actor decides on its own and looks for a workshop that needs money. |  |  | `ai_StartKreditNehmen.c:72` |
| 10 | Top-level or shortfall? | automatic | `out1_kind != 0x12` | Rejected (returns 0) | The caller did not pass a money shortfall record (type 0x12). | returns `0` |  | `ai_StartKreditNehmen.c:141` |
| 11 | Top-level or shortfall? | automatic |  | Lender and offers? | The caller named a shortfall to be covered by a loan. |  |  | `ai_StartKreditNehmen.c:143` |
| 12 | Building below budget threshold? | automatic | `!needy_building` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartKreditNehmen.c:91` |
| 13 | Building below budget threshold? | automatic |  | Lender and offers? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartKreditNehmen.c:94` |
| 14 | Lender and offers? | automatic | `!lender_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartKreditNehmen.c:105` |
| 15 | Lender and offers? | automatic | `offers <= 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GenerateLoanOffers` | `ai_StartKreditNehmen.c:110` |
| 16 | Lender and offers? | automatic |  | Selected (returns 0x33) | Score per offer: (law 0xe value - 2) / rate * (days * scale) * principal. The bounds check at lines 136..140 never rejects. | `loan_target = 1`<br>`ret = 0x33`<br>returns `0x33` | `gm_GetLawEntry` | `ai_StartKreditNehmen.c:131` |
| 17 | Lender and offers? | automatic | `!lender_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartKreditNehmen.c:154` |
| 18 | Lender and offers? | automatic | `offers <= 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GenerateLoanOffers` | `ai_StartKreditNehmen.c:159` |
| 19 | Lender and offers? | automatic | `best_offer < 0 \|\| best_offer > 2` | Rejected (returns 0) | Offers whose principal does not exceed the shortfall score -1. | returns `0` | `gm_GetLawEntry` | `ai_StartKreditNehmen.c:181` |
| 20 | Lender and offers? | automatic |  | Selected (returns 0x33) | An offer covers the shortfall. The loan is requested without a target building. | `loan_target = 0`<br>`ret = 0x33`<br>returns `0x33` |  | `ai_StartKreditNehmen.c:183` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartKreditNehmen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `code` | input | int | 51 | 16 = 0x10, 17 = 0x11, 19 = 0x13, 51 = 0x33 | First argument (parent method id). Must be 0x33, 0x13, 0x10 or 0x11. |
| `active_loans` | input | int | 0 | 0.. | Number of active actions 0x23 of the entity. |
| `rnd10` | input | int | 9 | 0..9 | gm_RandomMod(10). |
| `needy_building` | input | bool | 1 |  | Top-level path: an own building with category bit in 0x7d4390 has ai_budget_allowance below the threshold for its level. |
| `out1_kind` | input | int | 18 |  | Sub-method path: type byte of the incoming request. Must be 0x12. |
| `lender_found` | input | bool | 1 |  | A building of category 5 with another owner exists. |
| `offers` | input | int | 3 | 0..3 | gm_GenerateLoanOffers(lender, entity, 3, ...) result. |
| `best_offer` | input | int | 0 | -1..2 | Index of the offer with the highest positive score, -1 when no score is above 0. |
| `loan_target` | output | int | 0 |  | 1 when out1 names the needy building, 0 when it is -1 (shortfall path). |
| `ret` | output | int | 0 |  | Return value of ai_StartKreditNehmen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartKreditNehmen` | C source | RELOC | GOLDTL `0x0049e900` | [`ai_StartKreditNehmen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartKreditNehmen.c) |

## Notes

- ai_StartKreditNehmen: GOLD 0x0049eec0, GOLDDE 0x0049eec0, GOLDTL 0x0049e900 and GOLDDETL 0x0048d330.
- On the top-level path best_offer can stay -1 when no offer scores above 0; the code then reads offer_terms[-3..-1] (lines 136..147).
