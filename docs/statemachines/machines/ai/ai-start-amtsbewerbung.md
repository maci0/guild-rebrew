# AI method 0xa Amtsbewerbung (pick)

Generated from [`data/ai/ai-start-amtsbewerbung.json`](../../data/ai/ai-start-amtsbewerbung.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0xa: apply for an office (Amtsbewerbung). Entities below title level 2 first delegate to a sub-method that raises the title. Others apply for a random candidate office or, with none open, sometimes use privilege action 0x12 (Absetzen, removing an office holder).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-amtsbewerbung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 22 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0xa Amtsbewerbung (pick)](../../svg/ai/ai-start-amtsbewerbung.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "busy == 0?" as s2
    state "Title level below 2?" as s3
    state "Delegate∶ raise title" as s4
    state "Hour ≥ 13?" as s5
    state "Byte +0x168 clear?" as s6
    state "At least 3 years to live?" as s7
    state "Office candidates?" as s8
    state "Privilege action 0x12" as s9
    state "Office type in 1..0x1b?" as s10
    state "Selected (returns 0xa, 0x27 or sub-method id)" as s11
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s11 --> s2: start
    s2 --> s1: [busy != 0]
    s2 --> s3
    s3 --> s4: [xd ＜ 2]
    s3 --> s5
    s4 --> s11: [sub_ret != 0]
    s4 --> s1
    s5 --> s1: [hour ＜ 0xd]
    s5 --> s6
    s6 --> s1: [x168 != 0]
    s6 --> s7
    s7 --> s1: [years_left ＜ 3]
    s7 --> s8
    s8 --> s10: [candidates != 0]
    s8 --> s1: [rnd4 != 0]
    s8 --> s9
    s9 --> s11: [priv_ok]
    s9 --> s1
    s10 --> s11: [office_type != 0 && office_type ≤ 0x1b]
    s10 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| busy == 0? |  | choice | Entry test: a nonzero request code (third argument) is refused. The first argument (parent method id) is not tested by this callback. |  |
| Title level below 2? |  | choice | Offices require a minimum title (byte +0xd of at least 2). Below that the actor first works on its title. |  |
| Delegate: raise title |  | choice | Request {type 0xd, a 2, b 1, f 0.44} with a zeroed second record and request code 1. |  |
| Hour >= 13? |  | choice | Applications are only considered from hour 13 on. |  |
| Byte +0x168 clear? |  | choice | A person can apply for only one office at a time. Byte +0x168 holds the office the actor already applies for, so a nonzero value blocks a new application. |  |
| At least 3 years to live? |  | choice | An actor expected to die within three years does not apply. |  |
| Office candidates? |  | choice | The office system lists up to two offices the actor could apply for. |  |
| Privilege action 0x12 |  | choice | With no open office the actor may use privilege action 0x12 instead (Absetzen, removing an office holder). | [Privilege action selection](ai-select-privilege-action.md) |
| Office type in 1..0x1b? |  | choice | A random candidate office is taken. Its type must be a regular office (1 to 0x1b). |  |
| Selected (returns 0xa, 0x27 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAmtsbewerbung.c:35` |
| 1 | Rejected (returns 0) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAmtsbewerbung.c:35` |
| 2 | Selected (returns 0xa, 0x27 or sub-method id) | start |  | busy == 0? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAmtsbewerbung.c:35` |
| 3 | busy == 0? | automatic | `busy != 0` | Rejected (returns 0) | The callback was asked on behalf of another method (non-zero request code), which it does not serve. | returns `0` |  | `ai_StartAmtsbewerbung.c:46` |
| 4 | busy == 0? | automatic |  | Title level below 2? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartAmtsbewerbung.c:48` |
| 5 | Title level below 2? | automatic | `xd < 2` | Delegate: raise title | The title is too low, so the actor asks for a method that raises it (request type 0xd). |  |  | `ai_StartAmtsbewerbung.c:50` |
| 6 | Title level below 2? | automatic |  | Hour >= 13? | The title is sufficient for an office. |  |  | `ai_StartAmtsbewerbung.c:107` |
| 7 | Delegate: raise title | automatic | `sub_ret != 0` | Selected (returns 0xa, 0x27 or sub-method id) | Another method can provide the prerequisite. That method and its request records are returned in place of this one. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartAmtsbewerbung.c:102` |
| 8 | Delegate: raise title | automatic |  | Rejected (returns 0) | No method can provide the prerequisite right now, so the plan is dropped for this turn. | returns `0` |  | `ai_StartAmtsbewerbung.c:105` |
| 9 | Hour >= 13? | automatic | `hour < 0xd` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAmtsbewerbung.c:107` |
| 10 | Hour >= 13? | automatic |  | Byte +0x168 clear? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartAmtsbewerbung.c:107` |
| 11 | Byte +0x168 clear? | automatic | `x168 != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAmtsbewerbung.c:110` |
| 12 | Byte +0x168 clear? | automatic |  | At least 3 years to live? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartAmtsbewerbung.c:110` |
| 13 | At least 3 years to live? | automatic | `years_left < 3` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_EstimateEntityDeathAge` | `ai_StartAmtsbewerbung.c:113` |
| 14 | At least 3 years to live? | automatic |  | Office candidates? | This test is passed and the evaluation moves on to the next question. |  | `amt_SelectOfficeCandidates` | `ai_StartAmtsbewerbung.c:116` |
| 15 | Office candidates? | automatic | `candidates != 0` | Office type in 1..0x1b? | At least one office is open to the actor. |  | `gm_RandomMod` | `ai_StartAmtsbewerbung.c:131` |
| 16 | Office candidates? | automatic | `rnd4 != 0` | Rejected (returns 0) | No office is open and the one in four roll for the privilege fallback failed. | returns `0` | `gm_RandomMod` | `ai_StartAmtsbewerbung.c:119` |
| 17 | Office candidates? | automatic |  | Privilege action 0x12 | No office is open and the roll allows the privilege fallback. |  |  | `ai_StartAmtsbewerbung.c:121` |
| 18 | Privilege action 0x12 | automatic | `priv_ok` | Selected (returns 0xa, 0x27 or sub-method id) | The privilege action is possible. The actor will run method 0x27 (UseAmt) with it. | `ret = 0x27`<br>returns `0x27` | `ai_SelectPrivilegeAction` | `ai_StartAmtsbewerbung.c:127` |
| 19 | Privilege action 0x12 | automatic |  | Rejected (returns 0) | The privilege action is not possible either. | returns `0` |  | `ai_StartAmtsbewerbung.c:138` |
| 20 | Office type in 1..0x1b? | automatic | `office_type != 0 && office_type <= 0x1b` | Selected (returns 0xa, 0x27 or sub-method id) | The character will apply for the office that was drawn. out1 = {type 10, a office type}. | `ret = 10`<br>returns `10` |  | `ai_StartAmtsbewerbung.c:135` |
| 21 | Office type in 1..0x1b? | automatic |  | Rejected (returns 0) | The drawn candidate is not a regular office. | returns `0` |  | `ai_StartAmtsbewerbung.c:138` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartAmtsbewerbung() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `xd` | input | int | 2 |  | Entity byte +0xd (title level). |
| `sub_ret` | input | int | 25 |  | Return value of ai_SelectBestMethod(10, entity, 1, ...). |
| `hour` | input | int | 14 |  | gm_GameTimeHour. |
| `x168` | input | int | 0 |  | Entity byte +0x168. Nonzero rejects. |
| `years_left` | input | int | 20 |  | gm_EstimateEntityDeathAge(actor) - age at +0xa. |
| `candidates` | input | int | 1 | 0..2 | amt_SelectOfficeCandidates(actor, 2, ...) result count. |
| `rnd4` | input | int | 0 | 0..3 | gm_RandomMod(4), read when there is no candidate. |
| `priv_ok` | input | bool | 1 |  | ai_SelectPrivilegeAction with preset id 0x12 returns nonzero. |
| `office_type` | input | int | 5 |  | Type of the randomly drawn candidate office. |
| `ret` | output | int | 0 |  | Return value of ai_StartAmtsbewerbung. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartAmtsbewerbung` | C source | RELOC | GOLDTL `0x00496e60` | [`ai_StartAmtsbewerbung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartAmtsbewerbung.c) |

## Notes

- The privilege fallback returns method id 0x27, not 0xa.
