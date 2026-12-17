# AI Ehrerbietung (pick)

Generated from [`data/ai/ai-start-ehrerbietung.json`](../../data/ai/ai-start-ehrerbietung.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of the computer player method Ehrerbietung (pay homage). It needs an owned category 0x1f building holding object 0x276 and a ranked target, and stakes 2 to 7 of the actor's action points (+0x194).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-ehrerbietung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI Ehrerbietung (pick)](../../svg/ai/ai-start-ehrerbietung.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Flag 0x20 clear?" as s2
    state "2 action points?" as s3
    state "Parent 0 or 0x47?" as s4
    state "Top-level, has stat 0xe, not kind 3?" as s5
    state "Building with object 0x276?" as s6
    state "Target found?" as s7
    state "Selected (returns 0x45)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [flag_20]
    s2 --> s3
    s3 --> s1: [x194 ＜ 2]
    s3 --> s4
    s4 --> s1: [a1 != 0x47 && a1 != 0]
    s4 --> s5
    s5 --> s1: [busy != 0 || stat_level == 0 || kind3]
    s5 --> s6
    s6 --> s1: [!building_found]
    s6 --> s7
    s7 --> s1: [!target_found]
    s7 --> s8
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Flag 0x20 clear? |  | choice | Mask 0x20 at +0x1cc marks that the actor has already paid homage: ai_RunEhrerbietung.c:17 sets it through cm_RequestChangeBits. No code that clears it was found by grep. |  |
| 2 action points? |  | choice | Paying homage costs at least 2 action points (+0x194). |  |
| Parent 0 or 0x47? |  | choice | The method serves only itself (0x47) and the top-level loop. |  |
| Top-level, has stat 0xe, not kind 3? |  | choice | The actor needs skill 0xe and must not be entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead). |  |
| Building with object 0x276? |  | choice | Homage is paid from an own category 0x1f building that holds object 0x276. |  |
| Target found? |  | choice | The recipient is drawn from the ranked relations of the actor. |  |
| Selected (returns 0x45) | `0x45` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Flag 0x20 clear? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartEhrerbietung.c:18` |
| 1 | Rejected (returns 0) | start |  | Flag 0x20 clear? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartEhrerbietung.c:18` |
| 2 | Selected (returns 0x45) | start |  | Flag 0x20 clear? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartEhrerbietung.c:18` |
| 3 | Flag 0x20 clear? | automatic | `flag_20` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CheckStatLevel` | `ai_StartEhrerbietung.c:30` |
| 4 | Flag 0x20 clear? | automatic |  | 2 action points? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartEhrerbietung.c:30` |
| 5 | 2 action points? | automatic | `x194 < 2` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartEhrerbietung.c:33` |
| 6 | 2 action points? | automatic |  | Parent 0 or 0x47? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartEhrerbietung.c:33` |
| 7 | Parent 0 or 0x47? | automatic | `a1 != 0x47 && a1 != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartEhrerbietung.c:36` |
| 8 | Parent 0 or 0x47? | automatic |  | Top-level, has stat 0xe, not kind 3? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartEhrerbietung.c:36` |
| 9 | Top-level, has stat 0xe, not kind 3? | automatic | `busy != 0 \|\| stat_level == 0 \|\| kind3` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartEhrerbietung.c:39` |
| 10 | Top-level, has stat 0xe, not kind 3? | automatic |  | Building with object 0x276? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartEhrerbietung.c:39` |
| 11 | Building with object 0x276? | automatic | `!building_found` | Rejected (returns 0) | The actor does not own the building this action needs. | returns `0` | `gm_QueryEntities` | `ai_StartEhrerbietung.c:67` |
| 12 | Building with object 0x276? | automatic |  | Target found? | A suitable building exists and a recipient is looked for. |  |  | `ai_StartEhrerbietung.c:67` |
| 13 | Target found? | automatic | `!target_found` | Rejected (returns 0) | No suitable target exists among the entities the actor knows, so the plan is dropped. | returns `0` | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartEhrerbietung.c:48` |
| 14 | Target found? | automatic |  | Selected (returns 0x45) | The character will pay homage to the chosen person and stake some of its points. result = {type 7, +4 target id, +0xc 0, +0x10 stake}. | `stake = max(rnd, 2)`<br>`ret = 0x45` | `gm_RandomMod` | `ai_StartEhrerbietung.c:60` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartEhrerbietung() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flag_20` | input | bool | 0 |  | Mask 0x20 of the byte at entity+0x1cc, set by ai_RunEhrerbietung after homage was paid. |
| `x194` | input | int | 6 |  | Action points of the actor (field +0x194). |
| `a1` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x47. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `stat_level` | input | int | 1 |  | gm_CheckStatLevel(entity, 0xe). |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `building_found` | input | bool | 1 |  | An owned category 0x1f building holds object 0x276. |
| `target_found` | input | bool | 1 |  | ai_SelectRankedCandidates(mask 0xf00500, gm_RandomMod(0x20)+25) finds a target. |
| `rnd` | input | int | 0 | 0..7 | gm_RandomMod(min(action points, 8)). |
| `stake` | output | int | 0 |  | Value written to result+0x10: max(rnd, 2). |
| `ret` | output | int | 0 |  | Return value of ai_StartEhrerbietung. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartEhrerbietung` | C source | RELOC | GOLDTL `0x004abe20` | [`ai_StartEhrerbietung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartEhrerbietung.c) |

## Notes

- The callback returns 0x45, the id of Verfluchen, while it accepts parent id 0x47 (line 36 against line 64). It is registered in ai_RegisterSocialMethods.c:155 with ai_RunEhrerbietung. With saved_method 0x45 ai_RunSelectedMethod would call the run callback of method 0x45. This is what the matched code does.
- The target search runs for the first matching building only; a failed search returns 0 without trying other buildings.
