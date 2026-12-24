# AI method 0x2f Baumeister (pick)

Generated from [`data/ai/ai-start-baumeister.json`](../../data/ai/ai-start-baumeister.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x2f: the town master builder (Baumeister, office code 0xa at +0x166) spends town funds. It repairs a damaged category 3 town building through sub-method 0xf, or with a 1 in 8 chance has a town building raised to type 9 or 10 or prepares a site for a new type 8 building. The run callback (ai_RunBaumeister) logs these as upgr_brunnen and bau_brunnen, so the buildings are the town wells (Brunnen).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-baumeister)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x2f Baumeister (pick)](../../svg/ai/ai-start-baumeister.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Baumeister at top level, time ≥ 4?" as s2
    state "Hall found?" as s3
    state "Funds ≥ (rnd + 1000) * 32?" as s4
    state "Scan 0x100 buildings" as s5
    state "1 in 8 roll" as s6
    state "Selected (returns 0x2f or sub-method id)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [game_time ＜ 4 || busy != 0 || office != 0xa || …]
    s2 --> s3
    s3 --> s1: [!hall_found]
    s3 --> s4
    s4 --> s1: [funds ＜ (rnd3000 + 1000) * 32]
    s4 --> s5
    s5 --> s7: [damaged && sub_ret != 0]
    s5 --> s6
    s6 --> s1: [rnd8 != 0]
    s6 --> s7: [free_other]
    s6 --> s7: [free_type9]
    s6 --> s7: [site_ok]
    s6 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Baumeister at top level, time >= 4? |  | choice | Only the town's master builder (office code 0xa) acts here, from time unit 4 on and only from the top-level loop. |  |
| Hall found? |  | choice | The town funds are kept in object 0x115 of the hall returned by gm_GetGuildHall(1). |  |
| Funds >= (rnd + 1000) * 32? |  | choice | The Baumeister only spends when the town funds exceed a random reserve between 32000 and 128000. |  |
| Scan 0x100 buildings |  | choice | For every damaged building the repair request is tried: b1 = {type 4, building id, 1, d 50, 30 or 10 by condition < 0x21, < 0x42, else}, b2 = {type 1, fund object id, funds, d 1}. |  |
| 1 in 8 roll |  | choice | Beyond repairs the Baumeister starts a building project only one time in eight. |  |
| Selected (returns 0x2f or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Baumeister at top level, time >= 4? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBaumeister.c:34` |
| 1 | Rejected (returns 0) | start |  | Baumeister at top level, time >= 4? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBaumeister.c:34` |
| 2 | Selected (returns 0x2f or sub-method id) | start |  | Baumeister at top level, time >= 4? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBaumeister.c:34` |
| 3 | Baumeister at top level, time >= 4? | automatic | `game_time < 4 \|\| busy != 0 \|\| office != 0xa \|\| a1 != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartBaumeister.c:48` |
| 4 | Baumeister at top level, time >= 4? | automatic |  | Hall found? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartBaumeister.c:48` |
| 5 | Hall found? | automatic | `!hall_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetGuildHall` | `ai_StartBaumeister.c:52` |
| 6 | Hall found? | automatic |  | Funds >= (rnd + 1000) * 32? | This test is passed and the evaluation moves on to the next question. |  | `gm_GetGuildHall` | `ai_StartBaumeister.c:52` |
| 7 | Funds >= (rnd + 1000) * 32? | automatic | `funds < (rnd3000 + 1000) * 32` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_QueryEntities` `gm_SumQueryEntryValues` `gm_RandomMod` | `ai_StartBaumeister.c:57` |
| 8 | Funds >= (rnd + 1000) * 32? | automatic |  | Scan 0x100 buildings | The funds are sufficient. The town buildings are inspected. |  | `gm_QueryEntities` `gm_SumQueryEntryValues` `gm_RandomMod` | `ai_StartBaumeister.c:61` |
| 9 | Scan 0x100 buildings | automatic | `damaged && sub_ret != 0` | Selected (returns 0x2f or sub-method id) | First building whose repair sub-method is accepted ends the scan. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartBaumeister.c:81` |
| 10 | Scan 0x100 buildings | automatic |  | 1 in 8 roll | This test is passed and the evaluation moves on to the next question. |  | `gm_RandomMod` `ai_SelectBestMethod` | `ai_StartBaumeister.c:105` |
| 11 | 1 in 8 roll | automatic | `rnd8 != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartBaumeister.c:106` |
| 12 | 1 in 8 roll | automatic | `free_other` | Selected (returns 0x2f or sub-method id) | The master builder will have a category 3 building of a type other than 9 or 10 (a well, by the run callback's log tag) raised to type 9. out2 names the last such building found. | `upgrade_to = 9`<br>`ret = 0x2f`<br>returns `0x2f` |  | `ai_StartBaumeister.c:109` |
| 13 | 1 in 8 roll | automatic | `free_type9` | Selected (returns 0x2f or sub-method id) | No other building is free but a type 9 building is: it is upgraded to type 10. | `upgrade_to = 10`<br>`ret = 0x2f`<br>returns `0x2f` |  | `ai_StartBaumeister.c:118` |
| 14 | 1 in 8 roll | automatic | `site_ok` | Selected (returns 0x2f or sub-method id) | Nothing can be upgraded, but a site for a new type 8 building was found. | `upgrade_to = 8`<br>`ret = 0x2f`<br>returns `0x2f` | `ai_PrepareBuildSite` | `ai_StartBaumeister.c:135` |
| 15 | 1 in 8 roll | automatic |  | Rejected (returns 0) | Nothing to upgrade and no site for a new building. | returns `0` |  | `ai_StartBaumeister.c:141` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBaumeister() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `game_time` | input | int | 4 |  | gm_GameTime.a. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `office` | input | int | 10 |  | Entity byte +0x166. Must be 0xa. |
| `a1` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `hall_found` | input | bool | 1 |  | gm_GetGuildHall(1) returns a building. |
| `funds` | input | int | 200000 |  | gm_SumQueryEntryValues over object 0x115 of that building. |
| `rnd3000` | input | int | 0 | 0..2999 | gm_RandomMod(3000). |
| `damaged` | input | bool | 0 |  | A category 3 building without flag 4 at +0x5a has condition byte +0x5c below gm_RandomMod(0x40)+0x25. |
| `sub_ret` | input | int | 15 |  | Return value of ai_SelectBestMethod(0xf, entity, 0, ...) for that building. |
| `rnd8` | input | int | 0 | 0..7 | gm_RandomMod(8). |
| `free_other` | input | bool | 0 |  | A category 3 building of a type other than 9 and 10 exists with flag bits 0x41 clear. |
| `free_type9` | input | bool | 0 |  | A type 9 building exists with flag bits 0x41 clear. |
| `site_ok` | input | bool | 1 |  | ai_PrepareBuildSite(0, entity, 1, {a 8, b 1}, ..., 1) returns nonzero. |
| `upgrade_to` | output | int | 0 | 8 = 8 new site, 9 = 9, 10 = 10 | Value written to out1.a on the 0x2f paths. |
| `ret` | output | int | 0 |  | Return value of ai_StartBaumeister. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBaumeister` | C source | RELOC | GOLDTL `0x0049e1e0` | [`ai_StartBaumeister.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBaumeister.c) |

## Notes

- ai_StartBaumeister: GOLD 0x0049e7a0, GOLDDE 0x0049e7a0, GOLDTL 0x0049e1e0 and GOLDDETL 0x0048cc10.
- The build site request leaves b1.kind unwritten in the code (comment at ai_StartBaumeister.c:28).
- The building type meanings (9, 10, 8) are not named in the code.
