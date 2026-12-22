# AI method 0x9 Bestechung (pick)

Generated from [`data/ai/ai-start-bestechung.json`](../../data/ai/ai-start-bestechung.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x9: bribe someone (Bestechung). Without a residence it delegates to a sub-method, without object 0x14 in the residence it buys one, otherwise it picks a bribe target (office rival with the lowest favor, or a ranked candidate) and an amount within a third of the treasury.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-bestechung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 11 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x9 Bestechung (pick)](../../svg/ai/ai-start-bestechung.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "mode == 0?" as s2
    state "Has residence or is kind 3?" as s3
    state "Delegate to sub-method" as s4
    state "Target source" as s5
    state "Office rival found?" as s6
    state "Ranked candidate found?" as s7
    state "Minimum within strength?" as s8
    state "Preset target valid?" as s9
    state "Selected (returns 9 or sub-method id)" as s10
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s10 --> s2: start
    s2 --> s1: [mode != 0]
    s2 --> s3
    s3 --> s4: [!has_home && !kind3]
    s3 --> s1: [flag_400 && rnd8 != 0]
    s3 --> s1: [kind3 && !flag_2]
    s3 --> s4: [!kind3 && !has_0x14]
    s3 --> s5
    s4 --> s10: [sub_ret != 0]
    s4 --> s1
    s5 --> s9: [out1_kind == 7]
    s5 --> s1: [out1_kind != 0]
    s5 --> s6: [office != 0]
    s5 --> s1: [flags_1c000]
    s5 --> s7
    s6 --> s1: [!rival_found]
    s6 --> s8
    s7 --> s1: [!ranked_found]
    s7 --> s8
    s8 --> s1: [minimum ＞ strength]
    s8 --> s10
    s9 --> s1: [!preset_ok]
    s9 --> s10
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| mode == 0? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Has residence or is kind 3? |  | choice | Bribing is done from the residence with object 0x14. Actors without a residence get one first; entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead) needs mask 2 instead. |  |
| Delegate to sub-method |  | choice | The actor lacks a prerequisite, so the callback asks the method table for another method that provides it. |  |
| Target source |  | choice | The victim is either named by the calling method (record type 7) or chosen here. |  |
| Office rival found? |  | choice | An actor applying for an office bribes the competing candidate who likes it least, never its feud target. |  |
| Ranked candidate found? |  | choice | Without an application the actor bribes a highly ranked candidate from its relations. |  |
| Minimum within strength? |  | choice | out1 = {type 7, target entity id, 1}. |  |
| Preset target valid? |  | choice | The entity named by the caller must exist and must not be the feud target. |  |
| Selected (returns 9 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | mode == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBestechung.c:22` |
| 1 | Rejected (returns 0) | start |  | mode == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBestechung.c:22` |
| 2 | Selected (returns 9 or sub-method id) | start |  | mode == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBestechung.c:22` |
| 3 | mode == 0? | automatic | `mode != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartBestechung.c:39` |
| 4 | mode == 0? | automatic |  | Has residence or is kind 3? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartBestechung.c:41` |
| 5 | Has residence or is kind 3? | automatic | `!has_home && !kind3` | Delegate to sub-method | Bribes are paid from a residence, and the character has none, so it first tries to get one. It asks the other methods with an empty request and f = 0.66 (0x3f28f5c3). |  |  | `ai_StartBestechung.c:49` |
| 6 | Has residence or is kind 3? | automatic | `flag_400 && rnd8 != 0` | Rejected (returns 0) | Flag 0x400 at +0x1e8 is set (meaning not established) and the one in eight roll failed. | returns `0` | `gm_RandomMod` | `ai_StartBestechung.c:53` |
| 7 | Has residence or is kind 3? | automatic | `kind3 && !flag_2` | Rejected (returns 0) | A kind 3 entity without mask 2 at +0x1e8 cannot bribe. | returns `0` |  | `ai_StartBestechung.c:57` |
| 8 | Has residence or is kind 3? | automatic | `!kind3 && !has_0x14` | Delegate to sub-method | Buy request {type 2, object 0x14, 1, f 0.22 (0x3e6147ae)} for the residence {type 4, building id}. |  | `gm_QueryEntities` | `ai_StartBestechung.c:68` |
| 9 | Has residence or is kind 3? | automatic |  | Target source | The actor is equipped. A third of its treasury is the most it will offer. |  | `gm_GetSeasonTreasury` `gm_RandomMod` `gm_QueryEntities` | `ai_StartBestechung.c:71` |
| 10 | Delegate to sub-method | automatic | `sub_ret != 0` | Selected (returns 9 or sub-method id) | Another method can provide the prerequisite. That method and its request records are returned in place of this one. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartBestechung.c:171` |
| 11 | Delegate to sub-method | automatic |  | Rejected (returns 0) | No method can provide the prerequisite right now, so the plan is dropped for this turn. | returns `0` | `ai_SelectBestMethod` | `ai_StartBestechung.c:175` |
| 12 | Target source | automatic | `out1_kind == 7` | Preset target valid? | The calling method named the person to bribe. |  | `gm_LookupEntityRecordById` | `ai_StartBestechung.c:151` |
| 13 | Target source | automatic | `out1_kind != 0` | Rejected (returns 0) | The caller passed a request this method does not understand. | returns `0` |  | `ai_StartBestechung.c:149` |
| 14 | Target source | automatic | `office != 0` | Office rival found? | The actor is applying for an office and looks at its competitors. |  | `amt_CollectOfficeCandidates` `gm_CalcEntityFavor` | `ai_StartBestechung.c:77` |
| 15 | Target source | automatic | `flags_1c000` | Rejected (returns 0) | Flag bits 0x1c000 at +0x1cc are set (meaning not established), which forbids a free bribe. | returns `0` |  | `ai_StartBestechung.c:100` |
| 16 | Target source | automatic |  | Ranked candidate found? | No application is running. A candidate is chosen from the actor's relations. |  | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartBestechung.c:103` |
| 17 | Office rival found? | automatic | `!rival_found` | Rejected (returns 0) | amt_CollectOfficeCandidates returned no candidate, or every candidate is the feud target or has a favor value of 100 or more, so the plan is dropped. | returns `0` |  | `ai_StartBestechung.c:92` |
| 18 | Office rival found? | automatic |  | Minimum within strength? | A competitor is chosen. Next is the amount. |  |  | `ai_StartBestechung.c:118` |
| 19 | Ranked candidate found? | automatic | `!ranked_found` | Rejected (returns 0) | No suitable target exists among the entities the actor knows, so the plan is dropped. | returns `0` |  | `ai_StartBestechung.c:111` |
| 20 | Ranked candidate found? | automatic |  | Minimum within strength? | A candidate is chosen. Next is the amount. |  |  | `ai_StartBestechung.c:118` |
| 21 | Minimum within strength? | automatic | `minimum > strength` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CalcPersonWealth` | `ai_StartBestechung.c:133` |
| 22 | Minimum within strength? | automatic |  | Selected (returns 9 or sub-method id) | The character will bribe the chosen person, with a larger sum when its treasury is full. out2 = {type 0x12, 0, amount, f4 = amount * 500 / combined wealth}. | `lo = minimum`<br>`hi = min(strength, minimum + 320000)`<br>`ret = 9`<br>returns `9` | `gm_RandomFloat01` `gm_CalcPersonWealth` | `ai_StartBestechung.c:139` |
| 23 | Preset target valid? | automatic | `!preset_ok` | Rejected (returns 0) | The named person is gone or is the feud target. | returns `0` |  | `ai_StartBestechung.c:153` |
| 24 | Preset target valid? | automatic |  | Selected (returns 9 or sub-method id) | The amount is drawn between 1% (at least 3200) and 15% (at most 160000) of the bribe budget. No check against the treasury is made on this path: when 15% of the budget is below 3200 the amount is drawn between that value and 3200. | `lo = max(strength / 100, 3200)`<br>`hi = min(strength * 15 / 100, 160000)`<br>`ret = 9`<br>returns `9` | `gm_RandomFloat01` `gm_CalcPersonWealth` | `ai_StartBestechung.c:161` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBestechung() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `has_home` | input | bool | 1 |  | entity+0x170 is set. |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `flag_400` | input | bool | 0 |  | Mask 0x400 of entity+0x1e8. |
| `rnd8` | input | int | 0 | 0..7 | gm_RandomMod(8), read when bit 0x400 is set. |
| `flag_2` | input | bool | 0 |  | Mask 2 of the byte at entity+0x1e8 (kind 3 entities need it). |
| `has_0x14` | input | bool | 1 |  | The residence contains object 0x14. |
| `sub_ret` | input | int | 16 |  | Return value of ai_SelectBestMethod(9, entity, 1, ...). |
| `out1_kind` | input | int | 0 | 0 = none, 7 = entity preset | Type byte of the incoming first record: 0 = choose target, 7 = target preset. |
| `office` | input | int | 0 |  | Entity byte +0x168 (office applied for). |
| `rival_found` | input | bool | 1 |  | With an office: amt_CollectOfficeCandidates(office, 6) has a candidate other than the feud target; the lowest favor below 100 wins. |
| `flags_1c000` | input | bool | 0 |  | Bits 0x1c000 of entity+0x1cc. |
| `ranked_found` | input | bool | 1 |  | Without an office: ai_SelectRankedCandidates(mask 0x10000500, gm_RandomMod(0x19)+10) finds a target. |
| `preset_ok` | input | bool | 1 |  | Preset target resolves and is not the feud target. |
| `strength` | input | int | 20000 |  | 0.33 * gm_GetSeasonTreasury(entity, active town). |
| `minimum` | input | int | 1600 |  | max(\|wealth(actor) + wealth(target)\| * 0.0007843137, 1600). |
| `lo` | output | int | 0 |  | Lower bound of the bribe amount. |
| `hi` | output | int | 0 |  | Upper bound of the bribe amount. The amount is lo + gm_RandomFloat01() * (hi - lo). |
| `ret` | output | int | 0 |  | Return value of ai_StartBestechung. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBestechung` | C source | RELOC | GOLDTL `0x00496810` | [`ai_StartBestechung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBestechung.c) |

## Notes

- GOLDDETL status is NEAR_MATCHING; GOLD and GOLDTL match the C body, which is the evidence used here.
- c-rival and c-ranked leave the scan of candidates and the loop over the office list as single inputs (rival_found, ranked_found).
