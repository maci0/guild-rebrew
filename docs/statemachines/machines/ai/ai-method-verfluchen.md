# AI method 0x45 Verfluchen

Generated from [`data/ai/ai-method-verfluchen.json`](../../data/ai/ai-method-verfluchen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x45: curse a rival (Verfluchen). The pick callback needs an owned building of category 0x1f that holds object 0x28a, picks a disliked rival and a curse strength the actor can pay. The run callback sets the cursed-this-turn flag, pays and sends action 0x9d.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-verfluchen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 12 | 20 | `entity+0x1cc bit 0x10` |

Reviewed: a second reader compared every transition with the code.

![AI method 0x45 Verfluchen](../../svg/ai/ai-method-verfluchen.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Already cursed?" as s2
    state "action is 0 or 0x45?" as s3
    state "Top-level, has stat 0xe, not kind 3?" as s4
    state "Building with object 0x28a?" as s5
    state "Rival found?" as s6
    state "Lower tier until affordable" as s7
    state "Roll final strength" as s8
    state "Selected (returns 0x45)" as s9
    state "Execute curse" as s10
    state "Executed" as s11
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s9 --> s2: start
    s11 --> s2: start
    s9 --> s10: run
    s2 --> s1: [flag_0x10]
    s2 --> s3
    s3 --> s1: [action != 0x45 && action != 0]
    s3 --> s4
    s4 --> s1: [busy != 0 || stat_level == 0 || kind3]
    s4 --> s5
    s5 --> s1: [capacity == 0]
    s5 --> s6
    s6 --> s1: [!rival_found]
    s6 --> s7
    s7 --> s1: [n ≤ 0]
    s7 --> s8: [money ＞ max(n, 1) * 32000]
    s7 --> s7
    s8 --> s9
    s10 --> s11
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Already cursed? |  | choice | An entity may curse only once per round. Mask 0x10 of +0x1cc marks that it has already cursed in this round. |  |
| action is 0 or 0x45? |  | choice | The curse method serves only itself: the caller must be the decision loop or method 0x45. |  |
| Top-level, has stat 0xe, not kind 3? |  | choice | The actor needs stat 0xe (the skill that also gates Blutrache, Theater and Ehrerbietung) and must not be entity kind 3 (meaning of kind 3 not established). |  |
| Building with object 0x28a? |  | choice | Scans all 0x100 building instances for the best capacity. |  |
| Rival found? |  | choice | The actor picks whom to curse from the entities it dislikes most. |  |
| Lower tier until affordable |  | choice | Loop: stop at the first n with money > max(n,1) * 32000. |  |
| Roll final strength |  | choice | The final curse strength is rolled between 0 and the affordable tier. |  |
| Selected (returns 0x45) | `0x45` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| Execute curse |  | choice | The curse is cast: the actor is flagged, pays the price and the curse action is sent to the game. |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Already cursed? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartVerfluchen.c:26` |
| 1 | Rejected (returns 0) | start |  | Already cursed? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartVerfluchen.c:26` |
| 2 | Selected (returns 0x45) | start |  | Already cursed? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartVerfluchen.c:26` |
| 3 | Executed | start |  | Already cursed? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartVerfluchen.c:26` |
| 4 | Selected (returns 0x45) | run |  | Execute curse | The decision loop executes the stored method for the entity. |  |  | `ai_RunVerfluchen.c:55` |
| 5 | Already cursed? | automatic | `flag_0x10` | Rejected (returns 0) | The actor has already cursed someone this round, so it cannot curse again until the round changes. | returns `0` |  | `ai_StartVerfluchen.c:44` |
| 6 | Already cursed? | automatic |  | action is 0 or 0x45? | No curse is running, so the actor may consider one. |  |  | `ai_StartVerfluchen.c:44` |
| 7 | action is 0 or 0x45? | automatic | `action != 0x45 && action != 0` | Rejected (returns 0) | Another method asked, and cursing serves no other method. | returns `0` |  | `ai_StartVerfluchen.c:47` |
| 8 | action is 0 or 0x45? | automatic |  | Top-level, has stat 0xe, not kind 3? | The character thinks of cursing someone on its own account, not for another method, so its own abilities are checked next. |  |  | `ai_StartVerfluchen.c:47` |
| 9 | Top-level, has stat 0xe, not kind 3? | automatic | `busy != 0 \|\| stat_level == 0 \|\| kind3` | Rejected (returns 0) | The actor lacks the skill, is the wrong kind of entity or was asked on behalf of another method. | returns `0` | `gm_CheckStatLevel` | `ai_StartVerfluchen.c:50` |
| 10 | Top-level, has stat 0xe, not kind 3? | automatic |  | Building with object 0x28a? | The actor is able to curse. It now needs a place to do it. |  | `gm_CheckStatLevel` | `ai_StartVerfluchen.c:50` |
| 11 | Building with object 0x28a? | automatic | `capacity == 0` | Rejected (returns 0) | The actor owns no building with the curse object 0x28a, so it cannot curse. | returns `0` | `gm_QueryEntities` `gm_GetBuildingSlotCapacity` | `ai_StartVerfluchen.c:71` |
| 12 | Building with object 0x28a? | automatic |  | Rival found? | A suitable building exists. Its slot capacity limits the curse strength. |  | `gm_QueryEntities` `gm_GetBuildingSlotCapacity` | `ai_StartVerfluchen.c:71` |
| 13 | Rival found? | automatic | `!rival_found` | Rejected (returns 0) | No suitable target exists among the entities the actor knows, so the plan is dropped. | returns `0` | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartVerfluchen.c:75` |
| 14 | Rival found? | automatic |  | Lower tier until affordable | A victim is chosen. The strength is now lowered until the actor can pay for it. | `n = capacity - 1` | `ai_SelectRankedCandidates` `gm_RandomMod` `gm_SumQueryEntryValues` `gm_CalcPersonWealth` | `ai_StartVerfluchen.c:81` |
| 15 | Lower tier until affordable | automatic | `n <= 0` | Rejected (returns 0) | Even the weakest curse is too expensive, so the plan is dropped. | returns `0` |  | `ai_StartVerfluchen.c:87` |
| 16 | Lower tier until affordable | automatic | `money > max(n, 1) * 32000` | Roll final strength | A quarter of the actor's stock value covers this strength (32000 per tier). |  |  | `ai_StartVerfluchen.c:82` |
| 17 | Lower tier until affordable | automatic |  | Lower tier until affordable | Too expensive at this strength, so the actor tries one tier lower. | `n--` |  | `ai_StartVerfluchen.c:81` |
| 18 | Roll final strength | automatic |  | Selected (returns 0x45) | Victim, strength and price of the curse are fixed, so the curse can be cast. out = {type 7, +4 target entity id, +0xc n, +0x10 cost}. | `n = min(rnd, n)`<br>`cost = max(n, 1) * 32`<br>`ret = 0x45`<br>returns `0x45` | `gm_RandomMod` | `ai_StartVerfluchen.c:89` |
| 19 | Execute curse | automatic |  | Executed | Requests bit 0x10 at +0x1cc, transfers -action[0x10] currency and sends message 0x9d with subtype 2. | `flag_0x10 = 1`<br>`run_ret = 0x45`<br>returns `0x45` | `cm_RequestChangeBits` `cm_RequestTransferCurrencyNoKill` `cm_SendCopyEntityData` | `ai_RunVerfluchen.c:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartVerfluchen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunVerfluchen() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flag_0x10` | input | bool | 0 |  | Mask 0x10 of the byte at entity+0x1cc: the entity has already cursed this round. Requested by the run callback and cleared at every round change. |
| `action` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x45. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `stat_level` | input | int | 1 |  | gm_CheckStatLevel(entity, 0xe). |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `capacity` | input | int | 3 | 0..40 | Largest gm_GetBuildingSlotCapacity over the entity's category 0x1f buildings that contain object 0x28a. 0 when there is no such building. |
| `rival_found` | input | bool | 1 |  | ai_SelectRankedCandidates(mask 0xf00500, threshold gm_RandomMod(0x20)+25) finds a target. |
| `money` | input | int | 100000 |  | 0.25 * gm_SumQueryEntryValues(entity+0x178, active town). |
| `rnd` | input | int | 1 | 0.. | gm_RandomMod(n + 1) for the final strength. |
| `n` | internal | int | 0 |  | Curse strength tier. |
| `cost` | output | int | 0 |  | Value written to out+0x10: max(n,1) * 32. |
| `ret` | output | int | 0 |  | Return value of ai_StartVerfluchen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunVerfluchen. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartVerfluchen` | C source | RELOC | GOLDTL `0x004ab910` | [`ai_StartVerfluchen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartVerfluchen.c) |
| `ai_RunVerfluchen` | C source | RELOC | GOLDTL `0x004abb10` | [`ai_RunVerfluchen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunVerfluchen.c) |

## Notes

- The run callback has no failure path: it always returns 0x45.
- ai_RunVerfluchen: GOLD 0x004ab9f0, GOLDDE 0x004ab9f0, GOLDTL 0x004abb10 and GOLDDETL 0x00499e50.
- The bit (0x10 of +0x1cc) is requested through cm_RequestChangeBits, so the local flag changes when the server applies the request. It is cleared at every round change: gm_RunRoundUpdate (RELOC, gm_RunRoundUpdate.c:114) masks +0x1cc with 0x3d31ffc7, which drops bit 0x10 (see game-rules/round-entity-flag-reset). ai_StartVerfluchen tests it at ai_StartVerfluchen.c:44, so a character curses at most once per round.
