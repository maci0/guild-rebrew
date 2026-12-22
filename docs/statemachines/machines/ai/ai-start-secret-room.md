# AI method 0x41 Secret Room (pick)

Generated from [`data/ai/ai-start-secret-room.json`](../../data/ai/ai-start-secret-room.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x41: use the secret room of the actor's building of category 0x1e (not the residence at +0x170). It needs that building, buys object 0x266 for it when missing, and otherwise draws one of four secret room actions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-secret-room)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x41 Secret Room (pick)](../../svg/ai/ai-start-secret-room.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level, not kind 3?" as s2
    state "Category 0x1e building?" as s3
    state "Object 0x266 present?" as s4
    state "Delegate∶ buy object 0x266" as s5
    state "Action 0x99 already running?" as s6
    state "switch (gm_RandomMod(4))" as s7
    state "Setup succeeded?" as s8
    state "Selected (returns 0x41 or sub-method id)" as s9
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s9 --> s2: start
    s2 --> s1: [kind3 || busy != 0 || (kind != 0x41 && kind != …]
    s2 --> s3
    s3 --> s1: [!building_found]
    s3 --> s4
    s4 --> s5: [!has_0x266]
    s4 --> s6
    s5 --> s9: [sub_ret != 0]
    s5 --> s1
    s6 --> s1: [action_active]
    s6 --> s7
    s7 --> s8: [rnd4 == 0]
    s7 --> s8: [rnd4 == 1]
    s7 --> s8: [rnd4 == 2]
    s7 --> s8: [rnd4 == 3]
    s7 --> s1
    s8 --> s1: [setup_ret == 0]
    s8 --> s9
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level, not kind 3? |  | choice | The secret room serves only itself and is not available to entity kind 3 (meaning of kind 3 not established). |  |
| Category 0x1e building? |  | choice | The secret room belongs to the actor's own building of category 0x1e, found by the same search as in ai_StartCannonTower. It is not the residence at +0x170. |  |
| Object 0x266 present? |  | choice | Object 0x266 is the secret room itself. Without it the actor first has to buy it. |  |
| Delegate: buy object 0x266 |  | choice | a={type 2, 0x266, 1, f 0.22}, b={type 4, building id, 1}, request code 1. |  |
| Action 0x99 already running? |  | choice | Only one secret room action (action 0x99) can run for the building at a time. |  |
| switch (gm_RandomMod(4)) |  | choice | One of four secret room actions is drawn at random. Each has its own setup routine that checks whether the actor can afford it. | [Secret room mode setup (modes 1 to 3)](ai-secret-room-mode-setup.md) |
| Setup succeeded? |  | choice | The drawn setup routine reports whether its conditions were met. |  |
| Selected (returns 0x41 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level, not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSecretRoom.c:29` |
| 1 | Rejected (returns 0) | start |  | Top-level, not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSecretRoom.c:29` |
| 2 | Selected (returns 0x41 or sub-method id) | start |  | Top-level, not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartSecretRoom.c:29` |
| 3 | Top-level, not kind 3? | automatic | `kind3 \|\| busy != 0 \|\| (kind != 0x41 && kind != 0)` | Rejected (returns 0) | Wrong caller or wrong kind of entity. | returns `0` |  | `ai_StartSecretRoom.c:36` |
| 4 | Top-level, not kind 3? | automatic |  | Category 0x1e building? | The actor may use a secret room. It needs the building first. |  |  | `ai_StartSecretRoom.c:36` |
| 5 | Category 0x1e building? | automatic | `!building_found` | Rejected (returns 0) | The actor does not own the building this action needs. | returns `0` | `gm_StartFilteredEntitySearch` | `ai_StartSecretRoom.c:40` |
| 6 | Category 0x1e building? | automatic |  | Object 0x266 present? | The building exists. Does it have the secret room object? |  |  | `ai_StartSecretRoom.c:43` |
| 7 | Object 0x266 present? | automatic | `!has_0x266` | Delegate: buy object 0x266 | The secret room is not built yet, so the actor plans to buy it. |  | `gm_QueryEntities` | `ai_StartSecretRoom.c:44` |
| 8 | Object 0x266 present? | automatic |  | Action 0x99 already running? | The secret room exists. Is it free? |  |  | `ai_StartSecretRoom.c:58` |
| 9 | Delegate: buy object 0x266 | automatic | `sub_ret != 0` | Selected (returns 0x41 or sub-method id) | Another method can provide the prerequisite. That method and its request records are returned in place of this one. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartSecretRoom.c:51` |
| 10 | Delegate: buy object 0x266 | automatic |  | Rejected (returns 0) | No method can obtain the missing object right now, so the plan is dropped for this turn. | returns `0` |  | `ai_StartSecretRoom.c:56` |
| 11 | Action 0x99 already running? | automatic | `action_active` | Rejected (returns 0) | A secret room action is already running there. | returns `0` | `he_HasActiveAction0x99` | `ai_StartSecretRoom.c:59` |
| 12 | Action 0x99 already running? | automatic |  | switch (gm_RandomMod(4)) | The room is free, so an action is drawn. |  | `gm_RandomMod` | `ai_StartSecretRoom.c:61` |
| 13 | switch (gm_RandomMod(4)) | automatic | `rnd4 == 0` | Setup succeeded? | Action 0 is drawn (prepared by ai_PrepareSecretRoomAction0, not covered by this machine). |  | `ai_PrepareSecretRoomAction0` | `ai_StartSecretRoom.c:63` |
| 14 | switch (gm_RandomMod(4)) | automatic | `rnd4 == 1` | Setup succeeded? | Action 1 is drawn: it targets a rival and is paid from the actor's action points (+0x194). |  | `ai_SetupSecretRoomMode1` | `ai_StartSecretRoom.c:66` |
| 15 | switch (gm_RandomMod(4)) | automatic | `rnd4 == 2` | Setup succeeded? | Action 2 is drawn: it targets a rival and is priced from both parties' wealth. |  | `ai_SetupSecretRoomMode2` | `ai_StartSecretRoom.c:69` |
| 16 | switch (gm_RandomMod(4)) | automatic | `rnd4 == 3` | Setup succeeded? | Action 3 is drawn: it has no target and is priced from the actor's wealth. |  | `ai_SetupSecretRoomMode3` | `ai_StartSecretRoom.c:72` |
| 17 | switch (gm_RandomMod(4)) | automatic |  | Rejected (returns 0) | Default case. gm_RandomMod(4) cannot produce it. | returns `0` |  | `ai_StartSecretRoom.c:75` |
| 18 | Setup succeeded? | automatic | `setup_ret == 0` | Rejected (returns 0) | The actor cannot meet the conditions of the drawn action. | returns `0` |  | `ai_StartSecretRoom.c:78` |
| 19 | Setup succeeded? | automatic |  | Selected (returns 0x41 or sub-method id) | out1 = a, out2 = b, out1.c = building id. | `ret = 0x41`<br>returns `0x41` |  | `ai_StartSecretRoom.c:80` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartSecretRoom() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `kind` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x41. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(2, 5, 0x1e, 4, entity) finds the building. |
| `has_0x266` | input | bool | 1 |  | The building already contains object 0x266. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod(0x41, entity, 1, ...). |
| `action_active` | input | bool | 0 |  | he_HasActiveAction0x99(building id) != 0. |
| `rnd4` | input | int | 0 | 0..3 | gm_RandomMod(4). |
| `setup_ret` | input | int | 1 |  | Return value of the drawn setup routine. |
| `ret` | output | int | 0 |  | Return value of ai_StartSecretRoom. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartSecretRoom` | C source | RELOC | GOLDTL `0x0048da10` | [`ai_StartSecretRoom.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartSecretRoom.c) |
| `ai_SetupSecretRoomMode1` | C source | RELOC | GOLDTL `0x0048dcd0` | [`ai_SetupSecretRoomMode1.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SetupSecretRoomMode1.c) |
| `ai_SetupSecretRoomMode2` | C source | RELOC | GOLDTL `0x0048ddd0` | [`ai_SetupSecretRoomMode2.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SetupSecretRoomMode2.c) |
| `ai_SetupSecretRoomMode3` | C source | RELOC | GOLDTL `0x0048df90` | [`ai_SetupSecretRoomMode3.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SetupSecretRoomMode3.c) |

## Sub-machines

- [Secret room mode setup (modes 1 to 3)](ai-secret-room-mode-setup.md): Three setup routines for secret room actions. Each picks a tier 0..2 from thresholds and writes the mode number (1, 2 or 3) to the first record at +0x10 and the tier to the second record at +0x10.

## Notes

- The run callback is ai_RunSecretRoom, registered in ai_RegisterDomizilMethods.c and outside this slice part.
