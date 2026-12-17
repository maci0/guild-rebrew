# AI method 0x32 Dunkle Ecke (pick)

Generated from [`data/ai/ai-start-dunkle-ecke.json`](../../data/ai/ai-start-dunkle-ecke.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x32: do business in the dark corner (Dunkle Ecke) of a tavern. With stat 4 at a rank above 2 it accepts a preset request or sends an informant out from an own tavern; otherwise, or when that fails, it looks for crime evidence on sale in another owner's tavern.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-dunkle-ecke)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x32 Dunkle Ecke (pick)](../../svg/ai/ai-start-dunkle-ecke.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Parent 0, 0x25 or 0x32 and busy == 0?" as s2
    state "Skilled enough for an own informant?" as s3
    state "Evidence on sale?" as s4
    state "Selected (returns 0x32)" as s5
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s5 --> s2: start
    s2 --> s1: [(action != 0x32 && action != 0x25 && action != …]
    s2 --> s3
    s3 --> s5: [stat_level != 0 && rank ＞ 2 && first_type == 4 …]
    s3 --> s5: [stat_level != 0 && rank ＞ 2 && target_ok]
    s3 --> s4
    s4 --> s5: [crime_ok]
    s4 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Parent 0, 0x25 or 0x32 and busy == 0? |  | choice | The method serves itself, Spionage (0x25) and the top-level loop. |  |
| Skilled enough for an own informant? |  | choice | Sending an informant needs stat 4 at a rank above 2. ai_FindDunkleEckeTarget looks for an own tavern (category 0x16, level 2 or more) with a dark corner (objects 0x120 and 0x12c) and no running action 0x74. |  |
| Evidence on sale? |  | choice | An actor without an informant looks, from hour 21 on and not twice per round, for a tavern of another owner whose dark corner offers evidence of a crime at 5% of its wealth or less. |  |
| Selected (returns 0x32) | `0x32` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Parent 0, 0x25 or 0x32 and busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDunkleEcke.c:7` |
| 1 | Rejected (returns 0) | start |  | Parent 0, 0x25 or 0x32 and busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDunkleEcke.c:7` |
| 2 | Selected (returns 0x32) | start |  | Parent 0, 0x25 or 0x32 and busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartDunkleEcke.c:7` |
| 3 | Parent 0, 0x25 or 0x32 and busy == 0? | automatic | `(action != 0x32 && action != 0x25 && action != 0) \|\| busy != 0` | Rejected (returns 0) | The parent method is not 0 (the top-level loop), 0x25 (Spionage) or 0x32 (this method), or a request code is pending. The method is not offered. | returns `0` | `gm_CheckStatLevel` | `ai_StartDunkleEcke.c:20` |
| 4 | Parent 0, 0x25 or 0x32 and busy == 0? | automatic |  | Skilled enough for an own informant? | The parent method is 0, 0x25 or 0x32 and no request code is pending, so the stat checks follow. |  | `gm_GetOppositeStatIndex` | `ai_StartDunkleEcke.c:23` |
| 5 | Skilled enough for an own informant? | automatic | `stat_level != 0 && rank > 2 && first_type == 4 && second_type == 1` | Selected (returns 0x32) | Preset request is accepted unchanged. | `ret = 0x32`<br>returns `0x32` |  | `ai_StartDunkleEcke.c:25` |
| 6 | Skilled enough for an own informant? | automatic | `stat_level != 0 && rank > 2 && target_ok` | Selected (returns 0x32) | The actor is skilled and can send an informant out from its own tavern. | `ret = 0x32`<br>returns `0x32` | `ai_FindDunkleEckeTarget` | `ai_StartDunkleEcke.c:28` |
| 7 | Skilled enough for an own informant? | automatic |  | Evidence on sale? | No informant can be sent, so the actor looks for evidence on sale instead. |  |  | `ai_StartDunkleEcke.c:33` |
| 8 | Evidence on sale? | automatic | `crime_ok` | Selected (returns 0x32) | The character found a Dunkle Ecke (dark corner) in somebody else's tavern. Half of the time it will buy the evidence of a crime offered there, otherwise it only notes the visit. | `ret = 0x32`<br>returns `0x32` | `ai_FindDunkleEckeStraftat` | `ai_StartDunkleEcke.c:34` |
| 9 | Evidence on sale? | automatic |  | Rejected (returns 0) | Neither an informant nor evidence on sale is available. | returns `0` |  | `ai_StartDunkleEcke.c:39` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartDunkleEcke() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action` | input | int | 0 |  | First argument (parent method id). Must be 0, 0x25 or 0x32. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `stat_level` | input | int | 1 |  | gm_CheckStatLevel(actor, 4). |
| `rank` | input | int | 3 |  | gm_GetOppositeStatIndex(stat_level). |
| `first_type` | input | int | 0 |  | Type byte of the incoming first record. |
| `second_type` | input | int | 0 |  | Type byte of the incoming second record. |
| `target_ok` | input | bool | 1 |  | ai_FindDunkleEckeTarget returns nonzero. |
| `crime_ok` | input | bool | 0 |  | ai_FindDunkleEckeStraftat returns nonzero. |
| `ret` | output | int | 0 |  | Return value of ai_StartDunkleEcke. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartDunkleEcke` | C source | RELOC | GOLDTL `0x0049e750` | [`ai_StartDunkleEcke.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartDunkleEcke.c) |

## Notes

- The C file annotates only GOLDDETL; functions.tsv lists GOLD 0x0049ed10 and GOLDTL 0x0049e750 with status RELOC.
