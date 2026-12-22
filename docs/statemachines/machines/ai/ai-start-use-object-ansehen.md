# AI method 0x1c UseObject (Ansehen) (pick)

Generated from [`data/ai/ai-start-use-object-ansehen.json`](../../data/ai/ai-start-use-object-ansehen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x1c: use an object that raises reputation (Ansehen). Twelve objects are candidates. An owned one is used, with a person of the fitting gender as target for slots 9 and 10; otherwise one matching the actor's office level is bought.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-use-object-ansehen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x1c UseObject (Ansehen) (pick)](../../svg/ai/ai-start-use-object-ansehen.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Inventory usable?" as s3
    state "Owns a reputation object?" as s4
    state "Which object to buy?" as s5
    state "Delegate∶ buy the object" as s6
    state "Target by slot" as s7
    state "Selected (returns 0x1c or sub-method id)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [busy != 0 || kind != 0]
    s2 --> s3
    s3 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s3 --> s4
    s4 --> s7: [cnt_free != 0]
    s4 --> s1: [cnt_total ≥ 6]
    s4 --> s5
    s5 --> s6: [!has_role]
    s5 --> s6: [role_level ＜ 4]
    s5 --> s6: [role_level ＜ 7]
    s5 --> s6
    s6 --> s8: [sub_ret != 0]
    s6 --> s1
    s7 --> s1: [(idx == 9 || idx == 10) && !person_found]
    s7 --> s8: [idx == 9 || idx == 10]
    s7 --> s8: [idx == 8 && sub_ret != 0]
    s7 --> s1: [idx == 8]
    s7 --> s8
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Only the top-level decision loop may start this method. A nested request from another method is refused. |  |
| Inventory usable? |  | choice | The inventory has six slots. The method is pointless when it is full without one of these objects, or when every one of them is blocked. |  |
| Owns a reputation object? |  | choice | An owned object is used. Otherwise the actor buys one when a slot is free. |  |
| Which object to buy? |  | choice | The office level picks where in the list the search starts: more valuable objects for higher offices, slot 7 for actors without an office. |  |
| Delegate: buy the object |  | choice | b = {type 2, object id, 1, f 0.05}, a = {type 7, actor id, 1}, request code 2. |  |
| Target by slot |  | choice | Most objects are used on the actor itself. Slot 9 (0x167) and slot 10 (0x229) need another person, slot 8 (0x170) goes through a sub-method. |  |
| Selected (returns 0x1c or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectAnsehen.c:55` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectAnsehen.c:55` |
| 2 | Selected (returns 0x1c or sub-method id) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectAnsehen.c:55` |
| 3 | Top-level call? | automatic | `busy != 0 \|\| kind != 0` | Rejected (returns 0) | The callback was reached as a nested request (nonzero request code or parent method id), so the method is refused. | returns `0` |  | `ai_StartUseObjectAnsehen.c:72` |
| 4 | Top-level call? | automatic |  | Inventory usable? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartUseObjectAnsehen.c:72` |
| 5 | Inventory usable? | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == 12` | Rejected (returns 0) | The inventory is full without one of the twelve objects, or every one of them is blocked, so the method is refused. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectAnsehen.c:91` |
| 6 | Inventory usable? | automatic |  | Owns a reputation object? | This test is passed and the evaluation moves on to the next question. |  | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectAnsehen.c:97` |
| 7 | Owns a reputation object? | automatic | `cnt_free != 0` | Target by slot | The actor owns at least one and picks one at random. |  | `gm_RandomMod` | `ai_StartUseObjectAnsehen.c:141` |
| 8 | Owns a reputation object? | automatic | `cnt_total >= 6` | Rejected (returns 0) | No free slot for a purchase. | returns `0` |  | `ai_StartUseObjectAnsehen.c:106` |
| 9 | Owns a reputation object? | automatic |  | Which object to buy? | The actor owns none and decides which one to buy. |  | `amt_GetRoleTemplate` | `ai_StartUseObjectAnsehen.c:109` |
| 10 | Which object to buy? | automatic | `!has_role` | Delegate: buy the object | No office: start at object 0x16b. | `buy_from = 7` |  | `ai_StartUseObjectAnsehen.c:110` |
| 11 | Which object to buy? | automatic | `role_level < 4` | Delegate: buy the object | Low office: start at object 0x155. | `buy_from = 0` |  | `ai_StartUseObjectAnsehen.c:114` |
| 12 | Which object to buy? | automatic | `role_level < 7` | Delegate: buy the object | Middle office: start at object 0x157. | `buy_from = 2` |  | `ai_StartUseObjectAnsehen.c:117` |
| 13 | Which object to buy? | automatic |  | Delegate: buy the object | High office: start at object 0x159. | `buy_from = 4` |  | `ai_StartUseObjectAnsehen.c:120` |
| 14 | Delegate: buy the object | automatic | `sub_ret != 0` | Selected (returns 0x1c or sub-method id) | A purchase method takes the request and is returned in place of 0x1c. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseObjectAnsehen.c:133` |
| 15 | Delegate: buy the object | automatic |  | Rejected (returns 0) | No method can buy the object now. | returns `0` | `ai_SelectBestMethod` | `ai_StartUseObjectAnsehen.c:138` |
| 16 | Target by slot | automatic | `(idx == 9 \|\| idx == 10) && !person_found` | Rejected (returns 0) | Nobody of the wanted gender is liked enough. | returns `0` | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartUseObjectAnsehen.c:157` |
| 17 | Target by slot | automatic | `idx == 9 \|\| idx == 10` | Selected (returns 0x1c or sub-method id) | The object is used on the chosen person. Slot 9 filters by the actor's gender byte, slot 10 by the opposite test (lines 154 and 165). | `ret = 0x1c`<br>returns `0x1c` | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartUseObjectAnsehen.c:159` |
| 18 | Target by slot | automatic | `idx == 8 && sub_ret != 0` | Selected (returns 0x1c or sub-method id) | Object 0x170 is offered to the method table with request code 3 and a method takes it. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseObjectAnsehen.c:175` |
| 19 | Target by slot | automatic | `idx == 8` | Rejected (returns 0) | No method takes the use request for object 0x170. | returns `0` | `ai_SelectBestMethod` | `ai_StartUseObjectAnsehen.c:180` |
| 20 | Target by slot | automatic |  | Selected (returns 0x1c or sub-method id) | The object is used on the actor itself. | `ret = 0x1c`<br>returns `0x1c` |  | `ai_StartUseObjectAnsehen.c:182` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseObjectAnsehen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total. |
| `cnt_blocked` | input | int | 0 | 0..12 | Counts.blocked over the 12 slots. |
| `cnt_free` | input | int | 1 |  | Counts.free: owned usable objects. |
| `has_role` | input | bool | 0 |  | amt_GetRoleTemplate finds the actor's role template. |
| `role_level` | input | int | 0 | 0.. | Role level from the template. |
| `idx` | input | int | 0 | 0..11 | Use path: slot index of the owned object reached from the random start. |
| `person_found` | input | bool | 1 |  | Slots 9 and 10: ai_SelectRankedCandidates(score 10..gm_RandomMod(0x20)+40) finds a person of the wanted gender. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod. |
| `buy_from` | output | int | 0 | 0 = 0 (role level below 4), 2 = 2 (role level 4..6), 4 = 4 (role level 7 and above), 7 = 7 (no role) | Buy path: slot index the linear probe starts at. |
| `ret` | output | int | 0 |  | Return value of ai_StartUseObjectAnsehen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseObjectAnsehen` | C source | RELOC | GOLDTL `0x0049a0c0` | [`ai_StartUseObjectAnsehen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseObjectAnsehen.c) |

## Notes

- ai_StartUseObjectAnsehen has addresses in GOLD, GOLDTL and GOLDDETL (functions.tsv); the C file annotates GOLDTL and GOLDDETL.
- Slot order: 0x155, 0x15d, 0x157, 0x15f, 0x159, 0x165, 0x166, 0x16b, 0x170, 0x167, 0x229, 0x2b6.
