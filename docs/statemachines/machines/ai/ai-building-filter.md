# Building filter for AI searches

Generated from [`data/ai/ai-building-filter.json`](../../data/ai/ai-building-filter.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

ai_MatchesBuildingFilter decides whether a building suits an AI search. The filter holds a 64 bit set of building categories, an ownership rule (0 to 7) and an optional list of four excluded owners. ai_CollectMatchingBuildings and ai_FindEntityInFavorRange build such a filter and probe the 256 building slots from a random start with a random step.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-building-filter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Building filter for AI searches](../../svg/ai/ai-building-filter.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not tested" as s0
    state "Building matches" as s1
    state "Building rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: test [!has_filter]
    any_state --> s2: test [!has_building]
    any_state --> s1: test [mask_empty && mode == 0]
    any_state --> s2: test [usable_only && !usable]
    any_state --> s2: test [!category_hit]
    any_state --> s2: test [owner_excluded]
    any_state --> s1: test [mode == 0]
    any_state --> s1: test [mode == 1 && owner_rule_ok]
    any_state --> s1: test [mode == 2 && owner_rule_ok]
    any_state --> s1: test [mode == 3 && owner_rule_ok]
    any_state --> s1: test [mode == 4 && owner_rule_ok]
    any_state --> s1: test [mode == 5 && owner_rule_ok]
    any_state --> s1: test [mode == 6 && owner_rule_ok]
    any_state --> s1: test [mode == 7 && owner_rule_ok]
    any_state --> s2: test
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not tested |  | initial | No building has been tested yet. |  |
| Building matches |  | normal | The search helper takes the building (after its own favor window test). |  |
| Building rejected |  | normal | The search helper moves on to the next slot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | test | `!has_filter` | Building matches | No filter at all means every building is acceptable. | `ret = 1`<br>returns `1` |  | `0x005cfb0b` |
| 1 | any state | test | `!has_building` | Building rejected | A filter without a building or requester matches nothing. | `ret = 0`<br>returns `0` |  | `0x005cfb1e` |
| 2 | any state | test | `mask_empty && mode == 0` | Building matches | An empty filter (no category mask, no ownership mode) accepts every building. | `ret = 1`<br>returns `1` |  | `0x005cfb30` |
| 3 | any state | test | `usable_only && !usable` | Building rejected | The filter asks for usable buildings only (top bit of the high mask) and this one is disabled (bit value 1 at +0x5a) or has no scene object. | `ret = 0`<br>returns `0` |  | `0x005cfb92` |
| 4 | any state | test | `!category_hit` | Building rejected | The building's category is not in the wanted set. | `ret = 0`<br>returns `0` |  | `0x005cfbbd` |
| 5 | any state | test | `owner_excluded` | Building rejected | The owner is one of the four excluded owners listed in the filter. | `ret = 0`<br>returns `0` |  | `0x005cfc89` |
| 6 | any state | test | `mode == 0` | Building matches | No ownership rule is set, so the category match decides. | `ret = 1`<br>returns `1` |  | `0x005cfbd5` |
| 7 | any state | test | `mode == 1 && owner_rule_ok` | Building matches | Ownership rule 1 wants: the building has no owner. This building qualifies. | `ret = 1`<br>returns `1` |  | `0x005cfbf9` |
| 8 | any state | test | `mode == 2 && owner_rule_ok` | Building matches | Ownership rule 2 wants: the building has an owner. This building qualifies. | `ret = 1`<br>returns `1` |  | `0x005cfc09` |
| 9 | any state | test | `mode == 3 && owner_rule_ok` | Building matches | Ownership rule 3 wants: the building belongs to the requester or to nobody. This building qualifies. | `ret = 1`<br>returns `1` |  | `0x005cfc16` |
| 10 | any state | test | `mode == 4 && owner_rule_ok` | Building matches | Ownership rule 4 wants: the building belongs to the requester. This building qualifies. | `ret = 1`<br>returns `1` |  | `0x005cfc2f` |
| 11 | any state | test | `mode == 5 && owner_rule_ok` | Building matches | Ownership rule 5 wants: the building does not belong to the requester. This building qualifies. | `ret = 1`<br>returns `1` |  | `0x005cfc44` |
| 12 | any state | test | `mode == 6 && owner_rule_ok` | Building matches | Ownership rule 6 wants: the building belongs to somebody else (owned, and not by the requester). This building qualifies. | `ret = 1`<br>returns `1` |  | `0x005cfc59` |
| 13 | any state | test | `mode == 7 && owner_rule_ok` | Building matches | Ownership rule 7 wants: the building belongs to a private rival (not the requester, not the town, not ownerless). This building qualifies. | `ret = 1`<br>returns `1` |  | `0x005cfc63` |
| 14 | any state | test |  | Building rejected | The ownership rule is not met, or the mode number is above 7 (then nothing is accepted). | `ret = 0`<br>returns `0` |  | `0x005cfcc1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `test` | ai_MatchesBuildingFilter(requester, filter, building) | One building is tested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_filter` | input | bool | 1 |  | A filter record was passed. |
| `has_building` | input | bool | 1 |  | Building and requester pointers are present. |
| `mask_empty` | input | bool | 0 |  | Both category mask words are zero. |
| `usable_only` | input | bool | 1 |  | The high mask word is negative (bit 0x80000000). Both search helpers always set it. |
| `usable` | input | bool | 1 |  | The building is not disabled and has a scene object. |
| `category_hit` | input | bool | 1 |  | The bit of the building type's category is set in the mask. |
| `mode` | input | int | 0 | 0 = 0 any, 1 = 1 ownerless, 2 = 2 owned, 3 = 3 mine or ownerless, 4 = 4 mine, 5 = 5 not mine, 6 = 6 foreign, 7 = 7 private rival | Ownership rule, filter word 4. |
| `owner_rule_ok` | input | bool | 1 |  | The building's owner slot (+0x27, 0xffff for none) satisfies the selected rule. |
| `owner_excluded` | input | bool | 0 |  | Filter flag value 1 at +0x14 is set and the owner is one of the four ids at +0x1c. |
| `ret` | output | bool | 0 |  | 1 when the building matches. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MatchesBuildingFilter` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005cfb00` | [`ai_MatchesBuildingFilter.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MatchesBuildingFilter.c) |
| `ai_CollectMatchingBuildings` | C source | RELOC | GOLDTL `0x004a5fe0` | [`ai_CollectMatchingBuildings.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectMatchingBuildings.c) |
| `ai_FindEntityInFavorRange` | C source | RELOC | GOLDTL `0x004a5e60` | [`ai_FindEntityInFavorRange.c`](../../../../src/Develop/DieGildeAddOn/game/ai_FindEntityInFavorRange.c) |

## Notes

- ai_MatchesBuildingFilter is SIZE_MISMATCH in all editions (GOLD 0x005c38f0, GOLDTL 0x005cfb00, GOLDDETL 0x005b1520). The whole GOLDTL body (512 bytes, jump table at 0x005cfce0) was read and agrees with the C reconstruction.
- Natively the three results (category, ownership, exclusion) are computed in that order and combined at the end; the model tests them in an order that gives the same result.
- Rule 7 compares the owner against the first word of *gm_CityEntity, the town entity's own id (0x005cfc70-0x005cfc76).
- Both search helpers compare the favor against the same float, filter word 17, for the lower and upper bound (ai_CollectMatchingBuildings.c:60, ai_FindEntityInFavorRange.c:48; GOLDTL 0x004a6102 and 0x004a6110 both read [esp+0x5c] with the filter at esp+0x18). Neither helper writes that word, so it holds stale stack data; the minimum and maximum arguments only decide whether the test runs. With a favor window active only a favor equal to that stale value passes. Both helpers are RELOC matched.
- ai_CollectMatchingBuildings returns up to maxCount building ids; ai_FindEntityInFavorRange stops at the first. About 27 routines call them, among them he_StartDeathPact, he_RunAssassinAction, he_InitSpionage, the secret room run routines and many ai_Start* action planners.
