# Pamphlet: create decision (kind 0x35)

Generated from [`data/actions/he-start-pamphlet.json`](../../data/actions/he-start-pamphlet.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Action 0x35 (HE_PAMPHLET) smear campaign](action-0x35-pamphlet.md)

Create handler of the pamphlet (smear) action. It rejects a missing target, a fifth concurrent pamphlet and a protected target; otherwise it charges the actor, records the crime and arms the record. Kind 0x35 is HE_PAMPHLET (pamphlet) in he_ActionNames. Create step of the parent machine action-0x35-pamphlet.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-pamphlet)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 5 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Pamphlet: create decision (kind 0x35)](../../svg/actions/he-start-pamphlet.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 Untouched (hold flag)" as s1
    state "-1 Cancel requested" as s2
    state "0 Requested∶ pamphlet running" as s3
    [*] --> s0
    s0 --> s1: create [hold]
    s0 --> s2: create [!target_found]
    s0 --> s2: create [active_count ＞ 4]
    s0 --> s2: create [target_protected]
    s0 --> s3: create
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 Untouched (hold flag) | `0` | final | The record is on hold (a copy that must not decide for itself), so the handler leaves it alone and nothing happens in the game. |  |
| -1 Cancel requested | `-1` | final | The pamphlet campaign does not run. Depending on the branch the actor is told about the limit or about the target's protection. Due time now. |  |
| 0 Requested: pamphlet running | `0` | final | The pamphlet is in circulation for one day; the per-step handler will walk through the town's characters and lower their opinion of the target. Due time now + 1 minute; stamp +0xac = now + 24 hours; +0xc4 = random slot index below 0x300, +0xc8 = random entry of ai_SlotSearchStepTable, +0xd0 = actor skill 4, +0xcc = 0x300. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `hold` | 0 Untouched (hold flag) | The record is flagged as on hold, so this side skips the whole setup. |  |  | `he_StartPamphlet.c:33` |
| 1 | Record filled, action_state 0 | create | `!target_found` | -1 Cancel requested | The character to be smeared no longer exists, so the campaign is cancelled. | `requested_state = -1` | `gm_LookupEntityRecordById` `cm_SendSetHE` | `he_StartPamphlet.c:38` |
| 2 | Record filled, action_state 0 | create | `active_count > 4` | -1 Cancel requested | Too many pamphlet campaigns are active at once; this one is cancelled and the actor is notified. | `requested_state = -1` | `gm_LookupEntityRecordById` `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendSetHE` `he_NotifyObjektMessage` | `he_StartPamphlet.c:49` |
| 3 | Record filled, action_state 0 | create | `target_protected` | -1 Cancel requested | The target owns an item that protects against pamphlets. The actor has already paid and committed the crime, but the campaign is cancelled and both sides are notified. | `charged = 1`<br>`requested_state = -1` | `gm_LookupEntityRecordById` `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` `gm_ModifyHealth` `gm_TryRecordCrime` `gm_RandomMod` `gm_GetEntitySkill` `gm_HasActiveSpecialObject` `cm_SendSetHE` `he_NotifyAction0x35Blocked` | `he_StartPamphlet.c:91` |
| 4 | Record filled, action_state 0 | create |  | 0 Requested: pamphlet running | The actor pays 1 action point, the smear is logged as a crime and the campaign starts with a random starting point for its walk through the characters. | `charged = 1`<br>`requested_state = 0` | `gm_LookupEntityRecordById` `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` `gm_ModifyHealth` `gm_TryRecordCrime` `gm_RandomMod` `gm_GetEntitySkill` `gm_HasActiveSpecialObject` `he_NotifyAction0x35Success` `cm_SendSetHE` | `he_StartPamphlet.c:98` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78 of the action record. The handler returns at once when it is set. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xbc) returned a record. |
| `active_count` | input | int | 1 | 0..8 | Number of kind 0x35 records found by he_StartHandlungSearch, the new record included. |
| `target_protected` | input | bool | 0 |  | gm_HasActiveSpecialObject(target, 0x15c) != 0. |
| `charged` | output | bool | 0 |  | 1 when gm_ModifyHealth(actor, -1) and crime type 3 were applied. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartPamphlet` | C source | RELOC | GOLDTL `0x0054c240` | [`he_StartPamphlet.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartPamphlet.c) |

## Notes

- Create handler registered for action kind 0x35; the per-step handler is he_RunAction53, which owns the states after this decision.
- What special object 0x15c is has not been checked in this slice.
