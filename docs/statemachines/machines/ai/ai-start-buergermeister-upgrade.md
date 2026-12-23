# AI method 0x30 Buergermeister upgrade (pick)

Generated from [`data/ai/ai-start-buergermeister-upgrade.json`](../../data/ai/ai-start-buergermeister-upgrade.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x30 for the mayor (Buergermeister, office code 0xf) that upgrades a public building. It tries up to four times to find a building through the favor filter with a missing upgrade and a sub-method that buys it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-buergermeister-upgrade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x30 Buergermeister upgrade (pick)](../../svg/ai/ai-start-buergermeister-upgrade.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Mayor with empty request?" as s2
    state "Nested call only with drive 6 or 9?" as s3
    state "Try a building" as s4
    state "Selected (returns sub-method id)" as s5
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s5 --> s2: start
    s2 --> s1: [busy != 0 || office != 0xf || out1_type != 0]
    s2 --> s3
    s3 --> s1: [kind != 0 && drive != 6 && drive != 9]
    s3 --> s4
    s4 --> s5: [try_ok && sub_ret != 0]
    s4 --> s4: [tries ＞ 1]
    s4 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Mayor with empty request? |  | choice | Only the mayor (office code 0xf) acts here, and only when no request was preset. |  |
| Nested call only with drive 6 or 9? |  | choice | When another method asks, the mayor only cooperates while drive 6 or 9 is the current one. The drive names are not established. |  |
| Try a building |  | choice | Request {type 2, item, 1} and {type 1 container or type 4 building, 1, f 0.44}. |  |
| Selected (returns sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Mayor with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBuergermeisterUpgrade.c:37` |
| 1 | Rejected (returns 0) | start |  | Mayor with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBuergermeisterUpgrade.c:37` |
| 2 | Selected (returns sub-method id) | start |  | Mayor with empty request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBuergermeisterUpgrade.c:37` |
| 3 | Mayor with empty request? | automatic | `busy != 0 \|\| office != 0xf \|\| out1_type != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartBuergermeisterUpgrade.c:48` |
| 4 | Mayor with empty request? | automatic |  | Nested call only with drive 6 or 9? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartBuergermeisterUpgrade.c:48` |
| 5 | Nested call only with drive 6 or 9? | automatic | `kind != 0 && drive != 6 && drive != 9` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartBuergermeisterUpgrade.c:51` |
| 6 | Nested call only with drive 6 or 9? | automatic |  | Try a building | This test is passed and the evaluation moves on to the next question. | `tries = 4` |  | `ai_StartBuergermeisterUpgrade.c:55` |
| 7 | Try a building | automatic | `try_ok && sub_ret != 0` | Selected (returns sub-method id) | A category 1 building (filter kind 2: any owner, mask 2) lacks an upgrade and a method can buy it. | `ret = sub_ret` | `ai_FindEntityInFavorRange` `gm_ResolveEntityById` `ai_FindMissingBuildingUpgrade` `ai_SelectBestMethod` | `ai_StartBuergermeisterUpgrade.c:78` |
| 8 | Try a building | automatic | `tries > 1` | Try a building | This attempt found nothing, so another building is tried. | `tries--` | `ai_FindEntityInFavorRange` `gm_ResolveEntityById` `ai_FindMissingBuildingUpgrade` `ai_SelectBestMethod` | `ai_StartBuergermeisterUpgrade.c:86` |
| 9 | Try a building | automatic |  | Rejected (returns 0) | Four attempts found nothing to buy. | returns `0` | `ai_FindEntityInFavorRange` `gm_ResolveEntityById` `ai_FindMissingBuildingUpgrade` `ai_SelectBestMethod` | `ai_StartBuergermeisterUpgrade.c:87` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBuergermeisterUpgrade() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `office` | input | int | 15 |  | Entity byte +0x166. Must be 0xf. |
| `out1_type` | input | int | 0 |  | Type byte of the incoming first record. Must be 0. |
| `kind` | input | int | 0 |  | First argument (parent method id). |
| `drive` | input | int | 6 |  | entity.current_drive_id. |
| `try_ok` | input | bool | 0 |  | In the current try: a building is found (kind 2, filter 2/0), resolves, has a missing upgrade, and ai_SelectBestMethod(0x15, ..., 1) returns nonzero. |
| `sub_ret` | input | int | 11 |  | Sub-method id returned in the successful try. |
| `tries` | internal | int | 0 |  | Loop counter, starts at 4. |
| `ret` | output | int | 0 |  | Return value of ai_StartBuergermeisterUpgrade. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBuergermeisterUpgrade` | C source | RELOC | GOLDTL `0x0049d7c0` | [`ai_StartBuergermeisterUpgrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBuergermeisterUpgrade.c) |

## Notes

- In the simulator try_ok is constant during one call, so a failing call runs all four tries. In the game each try calls ai_FindEntityInFavorRange again and can return a different building.
- The callback is registered as method 0x30 (am_RegisterGameMethods.c:2675) and never returns its own id.
