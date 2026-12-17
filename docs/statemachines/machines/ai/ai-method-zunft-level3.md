# AI method 0x38 Zunft Level 3

Generated from [`data/ai/ai-method-zunft-level3.json`](../../data/ai/ai-method-zunft-level3.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x38: use a high guild office (Zunft level 3). The pick callback routes on the office code at entity+0x169 to one of three target pickers. The run callback forwards to amt_HandleOfficeAction.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-zunft-level3)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 10 | 19 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x38 Zunft Level 3](../../svg/ai/ai-method-zunft-level3.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "High office eligible?" as s3
    state "Office code at +0x169" as s4
    state "Picker returned a target?" as s5
    state "Selected (returns 0x38)" as s6
    state "Record type 7 or 0x16?" as s7
    state "Executed" as s8
    state "Run failed (returns 0)" as s9
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s6 --> s2: start
    s8 --> s2: start
    s9 --> s2: start
    s6 --> s7: run
    s2 --> s1: [busy != 0 || a1 != 0]
    s2 --> s3
    s3 --> s1: [!eligible]
    s3 --> s4
    s4 --> s1: [office == 0x1e && picker_ret == 0]
    s4 --> s6: [office == 0x1e]
    s4 --> s5: [office == 0x20]
    s4 --> s5: [office == 0x1f || office == 0x21]
    s4 --> s1
    s5 --> s1: [picker_ret == 0]
    s5 --> s6
    s7 --> s9: [rec_type != 7 && rec_type != 0x16]
    s7 --> s8
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| High office eligible? |  | choice | Only holders of a high guild office may use these actions. |  |
| Office code at +0x169 |  | choice | The office code at +0x169 decides which action is available: 0x1e acts against an office rival, 0x20 and 0x1f/0x21 use guild privileges. The office names are not established. |  |
| Picker returned a target? |  | choice | The privilege pickers return the id of the entity to act on, or 0. |  |
| Selected (returns 0x38) | `0x38` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| Record type 7 or 0x16? |  | choice | The stored request must be one of the two record types the pick callback writes: a rival entity (7) or a privilege target (0x16). |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftLevel3.c:11` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftLevel3.c:11` |
| 2 | Selected (returns 0x38) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftLevel3.c:11` |
| 3 | Executed | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftLevel3.c:11` |
| 4 | Run failed (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftLevel3.c:11` |
| 5 | Selected (returns 0x38) | run |  | Record type 7 or 0x16? | The decision loop executes the stored method for the entity. |  |  | `ai_RunZunftLevel3.c:6` |
| 6 | Top-level call? | automatic | `busy != 0 \|\| a1 != 0` | Rejected (returns 0) | Only the top-level decision loop may start this method. A nested request from another method is refused. | returns `0` |  | `ai_StartZunftLevel3.c:17` |
| 7 | Top-level call? | automatic |  | High office eligible? | The call is top-level, so eligibility is checked. |  |  | `ai_StartZunftLevel3.c:17` |
| 8 | High office eligible? | automatic | `!eligible` | Rejected (returns 0) | The actor holds no high guild office. | returns `0` | `amt_CheckHighOfficeEligibility` | `ai_StartZunftLevel3.c:23` |
| 9 | High office eligible? | automatic |  | Office code at +0x169 | The actor is eligible. Its office decides the action. |  | `amt_CheckHighOfficeEligibility` | `ai_StartZunftLevel3.c:26` |
| 10 | Office code at +0x169 | automatic | `office == 0x1e && picker_ret == 0` | Rejected (returns 0) | Office 0x1e has no rival to act against. | returns `0` | `ai_PickOfficeRival` | `ai_StartZunftLevel3.c:30` |
| 11 | Office code at +0x169 | automatic | `office == 0x1e` | Selected (returns 0x38) | Office 0x1e found a rival: the action targets that entity with mode 1. | `out_type = 7`<br>`out_mode = 1`<br>`ret = 0x38`<br>returns `0x38` | `ai_PickOfficeRival` | `ai_StartZunftLevel3.c:32` |
| 12 | Office code at +0x169 | automatic | `office == 0x20` | Picker returned a target? | Office 0x20 uses its own privilege picker. |  | `ai_SelectZunftPrivilege0x20Target` | `ai_StartZunftLevel3.c:38` |
| 13 | Office code at +0x169 | automatic | `office == 0x1f \|\| office == 0x21` | Picker returned a target? | Offices 0x1f and 0x21 share the group privilege picker. |  | `ai_SelectZunftPrivilegeGroup` | `ai_StartZunftLevel3.c:41` |
| 14 | Office code at +0x169 | automatic |  | Rejected (returns 0) | The office code has no high guild action. | returns `0` |  | `ai_StartZunftLevel3.c:44` |
| 15 | Picker returned a target? | automatic | `picker_ret == 0` | Rejected (returns 0) | The picker found nobody to act on. | returns `0` |  | `ai_StartZunftLevel3.c:47` |
| 16 | Picker returned a target? | automatic |  | Selected (returns 0x38) | The picker found a target: the action is stored with mode 4. | `out_type = 0x16`<br>`out_mode = 4`<br>`ret = 0x38`<br>returns `0x38` |  | `ai_StartZunftLevel3.c:49` |
| 17 | Record type 7 or 0x16? | automatic | `rec_type != 7 && rec_type != 0x16` | Run failed (returns 0) | The stored request is not a guild office action, so nothing is done. | returns `0` |  | `ai_RunZunftLevel3.c:11` |
| 18 | Record type 7 or 0x16? | automatic |  | Executed | Message {out+0x10, out+4, 0}. | `run_ret = 0x38`<br>returns `0x38` | `amt_HandleOfficeAction` | `ai_RunZunftLevel3.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartZunftLevel3() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunZunftLevel3() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `a1` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `eligible` | input | bool | 1 |  | amt_CheckHighOfficeEligibility(entity) == 1: byte +0x169 is 0x1e..0x21, the matching building (kind 0x17..0x1a) exists, is not flagged (mask 1 at +0x5a) and has level 3 or more, the actor has no mask 0x10000000 at +0x1c8, and its value at +0x194 is at least 8. The results 0, -1 and -2 all reject. |
| `office` | input | int | 30 | 30 = 0x1e, 31 = 0x1f, 32 = 0x20, 33 = 0x21 | Byte at entity+0x169. |
| `picker_ret` | input | int | 1 |  | Result of the picker for this office (rival record or target id). 0 means none. |
| `rec_type` | input | int | 7 |  | First byte of the stored argument record at run time. |
| `out_type` | output | int | 0 | 7 = rival entity, 22 = 0x16 privilege target | Record type written to out[0]. |
| `out_mode` | output | int | 0 |  | Value written to out+0x10. |
| `ret` | output | int | 0 |  | Return value of ai_StartZunftLevel3. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunZunftLevel3. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartZunftLevel3` | C source | RELOC | GOLDTL `0x004a02d0` | [`ai_StartZunftLevel3.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartZunftLevel3.c) |
| `ai_RunZunftLevel3` | C source | RELOC | GOLDTL `0x004a0380` | [`ai_RunZunftLevel3.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunZunftLevel3.c) |
