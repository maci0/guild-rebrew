# AI method 0x39 Upgrade Zunft (pick)

Generated from [`data/ai/ai-start-upgrade-zunft.json`](../../data/ai/ai-start-upgrade-zunft.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x39: a guild master looks after the guild house (Zunfthaus). In order it tries a repair, a missing furnishing, and an extension to the next building type. The guild's own funds (object 0x142) pay a repair or an extension first; when they fall short the master donates from his treasury above a reserve of 80000. For a furnishing the test is the other way round: the purchase is delegated when the price reaches the fund value, and the master donates when the price is below it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-upgrade-zunft)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 23 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x39 Upgrade Zunft (pick)](../../svg/ai/ai-start-upgrade-zunft.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call with empty request?" as s2
    state "Guild house found?" as s3
    state "Repair needed?" as s4
    state "Missing furnishing?" as s5
    state "Enlarge the guild house?" as s6
    state "Donate for repair or furnishing?" as s7
    state "Selected (returns 0x39 or sub-method id)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [item_id != 0 || order1_kind != 0 || container_i…]
    s2 --> s3
    s3 --> s1: [!hall_found]
    s3 --> s4
    s4 --> s8: [needs_repair && repair_ret != 0]
    s4 --> s7: [needs_repair && repair_cost ＞ funds]
    s4 --> s5
    s5 --> s6: [!upgrade_found]
    s5 --> s7: [item_price ＜ funds]
    s5 --> s8: [sub_ret != 0]
    s5 --> s1
    s6 --> s1: [flags_45]
    s6 --> s1: [at_max_level]
    s6 --> s8: [extend_price ＜ funds]
    s6 --> s1: [treasury ＜ 80000]
    s6 --> s1: [(treasury - 80000) / 2 ＜ extend_price + 0x20]
    s6 --> s8
    s7 --> s1: [treasury ＜ 80000]
    s7 --> s1: [(treasury - 80000) / 4 ＜ need + 0x20]
    s7 --> s8
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call with empty request? |  | choice | Only the top-level decision loop may start this method. A nested request from another method is refused. |  |
| Guild house found? |  | choice | The office code picks one of four guild house categories (0x17 to 0x1a). The guild names are not established. |  |
| Repair needed? |  | choice | A guild house in poor condition is repaired first: 50% for condition below 0x21, 30% below 0x42, else 10%. |  |
| Missing furnishing? |  | choice | The guild house is searched for an upgrade it still lacks. |  |
| Enlarge the guild house? |  | choice | The building can grow to the next type when it is not blocked and not at its level limit. The extension costs 40% of the next type's value. |  |
| Donate for repair or furnishing? |  | choice | The master donates only from what his treasury holds above 80000, and at most a quarter of that. |  |
| Selected (returns 0x39 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUpgradeZunft.c:42` |
| 1 | Rejected (returns 0) | start |  | Top-level call with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUpgradeZunft.c:42` |
| 2 | Selected (returns 0x39 or sub-method id) | start |  | Top-level call with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUpgradeZunft.c:42` |
| 3 | Top-level call with empty request? | automatic | `item_id != 0 \|\| order1_kind != 0 \|\| container_id != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartUpgradeZunft.c:60` |
| 4 | Top-level call with empty request? | automatic |  | Guild house found? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartUpgradeZunft.c:60` |
| 5 | Guild house found? | automatic | `!hall_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_StartFilteredEntitySearch` | `ai_StartUpgradeZunft.c:80` |
| 6 | Guild house found? | automatic |  | Repair needed? | This test is passed and the evaluation moves on to the next question. |  | `gm_QueryEntities` `gm_SumQueryEntryValues` | `ai_StartUpgradeZunft.c:83` |
| 7 | Repair needed? | automatic | `needs_repair && repair_ret != 0` | Selected (returns 0x39 or sub-method id) | The repair method accepts the job, paid from the guild fund. | `action = 1`<br>`ret = repair_ret` | `ai_SelectBestMethod` | `ai_StartUpgradeZunft.c:101` |
| 8 | Repair needed? | automatic | `needs_repair && repair_cost > funds` | Donate for repair or furnishing? | The guild fund cannot pay the repair, so the master considers donating the amount. | `need = repair_cost` | `gm_CalcBuildingRepairCost` | `ai_StartUpgradeZunft.c:108` |
| 9 | Repair needed? | automatic |  | Missing furnishing? | No repair is needed, or it could not be arranged. The master looks at the furnishings. |  | `ai_FindMissingBuildingUpgrade` | `ai_StartUpgradeZunft.c:128` |
| 10 | Missing furnishing? | automatic | `!upgrade_found` | Enlarge the guild house? | Nothing is missing, so the master considers enlarging the guild house. |  |  | `ai_StartUpgradeZunft.c:160` |
| 11 | Missing furnishing? | automatic | `item_price < funds` | Donate for repair or furnishing? | The code donates when the item price is below the fund value (comparison t >= price at line 150 fails). This is the branch as matched; the intent looks inverted. | `need = item_price` | `gm_GetSeasonPrice` | `ai_StartUpgradeZunft.c:158` |
| 12 | Missing furnishing? | automatic | `sub_ret != 0` | Selected (returns 0x39 or sub-method id) | A purchase method takes the request for the missing furnishing. | `action = 2`<br>`ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUpgradeZunft.c:150` |
| 13 | Missing furnishing? | automatic |  | Rejected (returns 0) | No method can buy the furnishing now. | returns `0` |  | `ai_StartUpgradeZunft.c:152` |
| 14 | Enlarge the guild house? | automatic | `flags_45` | Rejected (returns 0) | A bit of mask 0x45 is set in the building's state flags at +0x5a (meaning of these bits not established). | returns `0` |  | `ai_StartUpgradeZunft.c:163` |
| 15 | Enlarge the guild house? | automatic | `at_max_level` | Rejected (returns 0) | The guild house is already at its largest size. | returns `0` |  | `ai_StartUpgradeZunft.c:166` |
| 16 | Enlarge the guild house? | automatic | `extend_price < funds` | Selected (returns 0x39 or sub-method id) | The guild fund covers the extension, so it is ordered. | `action = 3`<br>`ret = 0x39`<br>returns `0x39` | `gm_GetTypeProductValue` | `ai_StartUpgradeZunft.c:171` |
| 17 | Enlarge the guild house? | automatic | `treasury < 80000` | Rejected (returns 0) | The master keeps a personal reserve of 80000 and will not donate below it. | returns `0` | `gm_GetSeasonTreasury` | `ai_StartUpgradeZunft.c:182` |
| 18 | Enlarge the guild house? | automatic | `(treasury - 80000) / 2 < extend_price + 0x20` | Rejected (returns 0) | Half of what exceeds the reserve does not cover the extension. | returns `0` |  | `ai_StartUpgradeZunft.c:185` |
| 19 | Enlarge the guild house? | automatic |  | Selected (returns 0x39 or sub-method id) | The master donates the extension price to the guild fund. | `donation = extend_price + 0x20`<br>`action = 4`<br>`ret = 0x39`<br>returns `0x39` |  | `ai_StartUpgradeZunft.c:187` |
| 20 | Donate for repair or furnishing? | automatic | `treasury < 80000` | Rejected (returns 0) | The master's treasury is below his reserve. | returns `0` | `gm_GetSeasonTreasury` | `ai_StartUpgradeZunft.c:114` |
| 21 | Donate for repair or furnishing? | automatic | `(treasury - 80000) / 4 < need + 0x20` | Rejected (returns 0) | A quarter of the surplus does not cover the amount. | returns `0` |  | `ai_StartUpgradeZunft.c:118` |
| 22 | Donate for repair or furnishing? | automatic |  | Selected (returns 0x39 or sub-method id) | The master donates the missing amount to the guild fund (order {type 1, fund object}, {type 0x12, amount}). | `donation = need + 0x20`<br>`action = 4`<br>`ret = 0x39`<br>returns `0x39` |  | `ai_StartUpgradeZunft.c:120` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUpgradeZunft() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `item_id` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `order1_kind` | input | int | 0 |  | Type byte of the incoming first record. Must be 0. |
| `container_id` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `guild_type` | input | int | 30 | 30 = 0x1e, 31 = 0x1f, 32 = 0x20, 33 = 0x21 | Office code at entity+0x169: 0x1e..0x21 select guild house category 0x17..0x1a. |
| `hall_found` | input | bool | 1 |  | A building of the guild's category exists. |
| `funds` | input | int | 50000 |  | Value of the guild fund object 0x142 in the building. |
| `needs_repair` | input | bool | 0 |  | Condition is below gm_RandomMod(0x10)+0x32 percent and flag 4 at +0x5a is clear. |
| `repair_ret` | input | int | 0 |  | Return value of ai_SelectBestMethod(0xf, entity, 0, ...). |
| `repair_cost` | input | int | 1000 |  | gm_CalcBuildingRepairCost(building, percent). |
| `upgrade_found` | input | bool | 0 |  | ai_FindMissingBuildingUpgrade returns nonzero. |
| `item_price` | input | int | 1000 |  | gm_GetSeasonPrice(missing item, active town). |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod(0x39, entity, 1, ...). |
| `flags_45` | input | bool | 0 |  | Building flag bits 0x45 at +0x5a. |
| `at_max_level` | input | bool | 0 |  | Prototype level >= level limit. |
| `extend_price` | input | int | 20000 |  | 0.4 * gm_GetTypeProductValue(next building type). |
| `treasury` | input | int | 200000 |  | gm_GetSeasonTreasury(entity, active town). |
| `need` | internal | int | 0 |  | Amount the guild fund lacks. |
| `donation` | output | int | 0 |  | Amount written to order2.b on the donation paths (need + 0x20). |
| `action` | output | int | 0 | 1 = repair through sub-method, 2 = buy furnishing through sub-method, 3 = extend building, 4 = donate to the guild fund | What the returned request does. |
| `ret` | output | int | 0 |  | Return value of ai_StartUpgradeZunft. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUpgradeZunft` | C source | RELOC | GOLDTL `0x004a04b0` | [`ai_StartUpgradeZunft.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUpgradeZunft.c) |

## Notes

- GOLD status is NEAR_MATCHING; GOLDTL and GOLDDETL match the C body used here.
- The range test at line 65 (guild_type < 0x1e && guild_type > 0x21) can never be true, so any other office code falls into the 0x1a category branch.
- On the donation path reached from the repair branch the d field of order1 is 1; from the furnishing branch it is also 1 (flag).
