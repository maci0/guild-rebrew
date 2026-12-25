# Erpressung (blackmail), kind 0x45 (HE_ERPRESSUNG)

Generated from [`data/actions/action-duell-challenge.json`](../../data/actions/action-duell-challenge.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A blackmailer (+0xac) puts a victim (+0xb0) under pressure for a limited time. Kind 0x45, HE_ERPRESSUNG (blackmail) in he_ActionNames; the code calls the handlers Duell challenge, but no duel follows. amt_SendAction0x45 creates it with a mode. In mode 0 the victim's favor toward the blackmailer rises by 52 for 96 hours and then falls by 104, the crime goes on record and up to three pieces of the blackmailer's evidence are used up. Modes 1 and 2 come from the Verhoer (interrogation) dialogs and last 24 hours. The create handler also costs the blackmailer action points, sets bit 0x100 on him and bit 0x200 on the victim in entity field +0x1c8 and parks the record in state 2. When due, the driving peer clears both bits, posts the follow-up messages of the mode and ends the action with cm_SendSetHE(-1).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-duell-challenge)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 9 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Erpressung (blackmail), kind 0x45 (HE_ERPRESSUNG)](../../svg/actions/action-duell-challenge.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "2 Pressure until due" as s1
    state "-1 Ended" as s2
    state "-2 Cancelled by framework" as s3
    state "Record freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [!authority]
    s0 --> s2: create [!actor_found || actor_marked || !target_found |…]
    s0 --> s1: create [mode != 0]
    s0 --> s1: create [mode == 0]
    s1 --> s2: tick [authority]
    s1 --> s1: tick [!authority]
    s2 --> s4: tick
    s3 --> s4: tick
    any_state --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The blackmail has just been ordered and nothing has taken effect yet. he_CreateEventFromRequest has filled the record with action_state 0. The create handler overwrites it with 2 at once. |  |
| 2 Pressure until due | `2` | normal | The victim is under pressure. Bits 0x100 and 0x200 mark the pair and nothing else happens until due_time. Peers without flags & 2 stay here until cm_ExSetHE delivers -1. |  |
| -1 Ended | `-1` | normal | The blackmail is over or was rejected at the start. Set by cm_SendSetHE(-1). On the next dispatch the driving peer clears bit 0x100 on the blackmailer and 0x200 on the victim and frees the record. After a rejection those bits belong to the other kind 0x45 action that caused it, so that action loses its marks while it keeps running. |  |
| -2 Cancelled by framework | `-2` | normal | The blackmailer stopped being valid while the pair was marked. Handled like a normal end: marks removed, record freed. |  |
| Record freed |  | final | The action is over. The record slot is zeroed and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!authority` | 2 Pressure until due | This peer does not drive the blackmail (kind 0x45 is HE_ERPRESSUNG, blackmail, in he_ActionNames), so it marks nobody and posts nothing. Only due_time = now and action_state = 2 are written. |  |  | `he_StartDuellChallenge:14` |
| 1 | Record allocated | create | `!actor_found \|\| actor_marked \|\| !target_found \|\| target_marked` | -1 Ended | Rejected: due_time = now + 2 minutes, cm_SendSetHE(-1). |  | `gm_LookupEntityRecordById` `gm_AddTime` `cm_SendSetHE` | `he_StartDuellChallenge:24` |
| 2 | Record allocated | create | `mode != 0` | 2 Pressure until due | The interrogation puts pressure on the victim for 24 hours. Message 0x1e18 to a player victim, then the common tail sets the bits and takes 4 action points from the actor. | `delay_hours = 24`<br>`actor_ap_delta = -4`<br>`bits_set = 1` | `gm_LookupEntityRecordById` `gm_AddTime` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_RequestChangeBits` `cm_RequestModifyHealth` | `he_StartDuellChallenge:27` |
| 3 | Record allocated | create | `mode == 0` | 2 Pressure until due | The blackmail begins and lasts 96 hours. Message 0x1d5b to a player victim, crime 0x16 recorded, cm_RequestCopyEntityData(actor, target, 0x34, 1) raises the victim's favor toward the blackmailer by 52, up to three evidence links the blackmailer holds against the victim are cleared (gs_CollectEvidenceForTarget, cm_RequestClearEvidenceLink), mission counter 0xb for a player actor (entity_state 6), 2 action points spent. | `delay_hours = 96`<br>`actor_ap_delta = -2`<br>`bits_set = 1` | `gm_LookupEntityRecordById` `gm_AddTime` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_TryRecordCrime` `cm_RequestCopyEntityData` `gs_CollectEvidenceForTarget` `gm_GenerateShuffledIndices` `cm_RequestClearEvidenceLink` `gm_IncrementMissionActionCount` `cm_RequestChangeBits` `cm_RequestModifyHealth` | `he_StartDuellChallenge:37` |
| 4 | 2 Pressure until due | tick | `authority` | -1 Ended | The waiting time is over, the pair is free again and the victim learns that the pressure has ended. Clears 0x100 on the actor and 0x200 on the target when found. With both found: mode 1 posts text 0x1e19 and mode 2 text 0x1e20 to a player victim; any other mode lowers the victim's favor toward the blackmailer by 104 with cm_RequestCopyEntityData(actor, target, -0x68, 1) and posts 0x1d5d and 0x1d5c. Then due_time = now + 2 minutes and cm_SendSetHE(-1). | `bits_set = 0` | `gm_LookupEntityRecordById` `cm_RequestChangeBits` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` `cm_SendSetHE` | `he_RunDuellChallenge:22` |
| 5 | 2 Pressure until due | tick | `!authority` | 2 Pressure until due | This peer leaves the pair alone and waits for the driving peer to end the blackmail. There is no work without flags & 2. |  |  | `he_RunDuellChallenge:23` |
| 6 | -1 Ended | tick |  | Record freed | With flags & 2 bit 0x100 is cleared on the blackmailer and 0x200 on the victim, whoever set them, then he_FreeAction. When this record was rejected at creation it never set the bits, so this removes the marks of the running action that blocked it, and the pair can be pressed again. | `bits_set = 0` | `gm_LookupEntityRecordById` `cm_RequestChangeBits` `he_FreeAction` | `he_RunDuellChallenge:9` |
| 7 | -2 Cancelled by framework | tick |  | Record freed | Cleanup after a framework cancel: the driving peer removes the pair's marker bits so both can take part in a new kind 0x45 action, then the record is freed. | `bits_set = 0` | `gm_LookupEntityRecordById` `cm_RequestChangeBits` `he_FreeAction` | `he_RunDuellChallenge:8` |
| 8 | any state | cancel |  | -2 Cancelled by framework | The framework found the action's owner gone or dead and marked the record cancelled so the handler cleans up on its next call. |  |  | `he_CancelInvalidBuildingAction:41` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartDuellChallenge() | Create handler, called once from he_CreateEventFromRequest. |
| `tick` | he_RunDuellChallenge() | Dispatch call from he_RunDueActions once due_time has passed. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner entity is gone or dead (kind 0x45 is in its list). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `authority` | input | bool | 1 |  | flags & 2 (+0x78): this peer created and drives the action. Set only on the peer that issued the create request. Requesters put bit 2 in the request (for example amt_SendAction0x45:13); cm_ExCreateEvent:19-22 replaces it by bit 4 (replica) on a networked client that runs the create command without a status cell, and cm_ExecCommand passes a status cell only for commands this client queued itself (cm_ExecCommand:77-82). Without a network socket (cm_ExCreateEvent:10) the bit stays as requested. Peers without the bit only free the record. |
| `actor_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the blackmailer. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb0) found the victim. |
| `actor_marked` | input | bool | 0 |  | The blackmailer already has bit 0x100 in entity field +0x1c8 at creation (another kind 0x45 action of his is running). |
| `target_marked` | input | bool | 0 |  | The victim already has bit 0x200 in entity field +0x1c8 at creation: somebody is already pressing it. |
| `mode` | input | int | 0 | 0 = blackmail, 96 hours, 1 = interrogation, 24 hours, text 0x1e19, 2 = interrogation, 24 hours, text 0x1e20 | Request field +0xb4. 0 is blackmail: it records crime 0x16 and lasts 96 hours. 1 is sent by d2_OpenVerhoerDialog and 2 by gm_HandleVerhoerMode2 (Verhoer: interrogation); both last 24 hours and differ only in the final message text (0x1e19 or 0x1e20). |
| `bits_set` | output | bool | 0 |  | Bits 0x100 (blackmailer) and 0x200 (victim) are set in entity field +0x1c8. |
| `delay_hours` | output | int | 0 |  | Hours added to due_time by the create handler. |
| `actor_ap_delta` | output | int | 0 |  | Change of the blackmailer's action points, passed to cm_RequestModifyHealth. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartDuellChallenge` | C source | RELOC | GOLDTL `0x0054ee10` | [`he_StartDuellChallenge.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartDuellChallenge.c) |
| `he_RunDuellChallenge` | C source | RELOC | GOLDTL `0x0054f0c0` | [`he_RunDuellChallenge.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDuellChallenge.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- No code path from this action creates the duel action (kind 0x47) or its prompt (kind 0x46); the only creator found is amt_SendAction0x45. The name Duell in the function names does not fit the kind.
- States 0 and 1 are not handled by he_RunDuellChallenge: the switch has cases -2, -1 and 2 only.
- The handler does not use pending_command_id as a gate; it only stores the cm_SendSetHE result there.
- In mode 0 the follow-up message for a player actor (text 0x1d5c) is posted to the target's entity id, as written in he_RunDuellChallenge:53.
- cm_RequestModifyHealth changes entity field +0x194, the action points (0 to 50, main_RundenBeginn adds 4 plus a personal bonus each round), not the life of the character; the word Health in its name is wrong.
- Create handler registered for action kind 0x45; the per-step handler is he_RunDuellChallenge, which owns the states after this decision.
- Both armed outcomes set bit 0x100 on the first entity and bit 0x200 on the second (he_StartDuellChallenge:65,66). The state value 2 is written directly at he_StartDuellChallenge:14, not sent with cm_SendSetHE.
