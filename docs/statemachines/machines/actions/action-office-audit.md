# Office audit event (action 125)

Generated from [`data/actions/action-office-audit.json`](../../data/actions/action-office-audit.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 125. Announces an audit of the city's offices to all player houses, then works through the six office kinds in a shuffled order, one kind per hour. For each office holder every character that depends on the holder loses favor toward the holder; in audit kind 1 holders of role rank 6 or 9 can also be removed from office.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-office-audit)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 16 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Office audit event (action 125)](../../svg/actions/action-office-audit.svg)

```mermaid
stateDiagram-v2
    state "12 Announce" as s0
    state "0 Audit office group 1" as s1
    state "1 Audit office group 2" as s2
    state "2 Audit office group 3" as s3
    state "3 Audit office group 4" as s4
    state "4 Audit office group 5" as s5
    state "5 Audit office group 6" as s6
    state "6 Done" as s7
    state "-1 / -2 or other value" as s8
    state "Freed" as s9
    [*] --> s0
    s0 --> s1: tick
    s1 --> s2: tick
    s2 --> s3: tick
    s3 --> s4: tick
    s4 --> s5: tick
    s5 --> s6: tick
    s6 --> s7: tick
    s7 --> s9: tick
    s8 --> s9: tick
    s0 --> s8: cancel
    s1 --> s8: cancel
    s2 --> s8: cancel
    s3 --> s8: cancel
    s4 --> s8: cancel
    s5 --> s8: cancel
    s6 --> s8: cancel
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 12 Announce | `12` | initial | An audit of the city's offices is planned and the players have not been told yet. he_InitOfficeAudit set this state, a shuffled order of the six office kinds in +0xb0..+0xc4 and the due hour 9. |  |
| 0 Audit office group 1 | `0` | normal | The audit reaches the next office kind in its shuffled order. Its holders lose standing with the characters who depend on them. |  |
| 1 Audit office group 2 | `1` | normal | The audit reaches the next office kind in its shuffled order. Its holders lose standing with the characters who depend on them. |  |
| 2 Audit office group 3 | `2` | normal | The audit reaches the next office kind in its shuffled order. Its holders lose standing with the characters who depend on them. |  |
| 3 Audit office group 4 | `3` | normal | The audit reaches the next office kind in its shuffled order. Its holders lose standing with the characters who depend on them. |  |
| 4 Audit office group 5 | `4` | normal | The audit reaches the next office kind in its shuffled order. Its holders lose standing with the characters who depend on them. |  |
| 5 Audit office group 6 | `5` | normal | The audit reaches the next office kind in its shuffled order. Its holders lose standing with the characters who depend on them. |  |
| 6 Done | `6` | normal | No branch handles 6: the next tick frees the record. |  |
| -1 / -2 or other value | `-1` | normal | Any state outside 0..5 and 12 frees the record. |  |
| Freed |  | final | The audit is over or was called off. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 12 Announce | tick |  | 0 Audit office group 1 | Text 0x10bc (audit_kind 0) or 0x10be goes to every house of kind 6 or 7. Next tick one hour later. | `announced = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` | `he_RunOfficeAudit.c:61` |
| 1 | 0 Audit office group 1 | tick |  | 1 Audit office group 2 | Audits up to 6 holders of office kind +0xb0[0]. Next tick one hour later. | `groups_done++` | `amt_FindOfficeSlotsByKind` `gm_LookupEntityRecordById` `amt_GetRoleTemplate` `gm_RandomMod` `amt_SendOfficeCommand` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` | `he_RunOfficeAudit.c:113` |
| 2 | 1 Audit office group 2 | tick |  | 2 Audit office group 3 | Audits up to 6 holders of office kind +0xb0[1]. Next tick one hour later. | `groups_done++` | `amt_FindOfficeSlotsByKind` `gm_LookupEntityRecordById` `amt_GetRoleTemplate` `gm_RandomMod` `amt_SendOfficeCommand` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` | `he_RunOfficeAudit.c:113` |
| 3 | 2 Audit office group 3 | tick |  | 3 Audit office group 4 | Audits up to 6 holders of office kind +0xb0[2]. Next tick one hour later. | `groups_done++` | `amt_FindOfficeSlotsByKind` `gm_LookupEntityRecordById` `amt_GetRoleTemplate` `gm_RandomMod` `amt_SendOfficeCommand` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` | `he_RunOfficeAudit.c:113` |
| 4 | 3 Audit office group 4 | tick |  | 4 Audit office group 5 | Audits up to 6 holders of office kind +0xb0[3]. Next tick one hour later. | `groups_done++` | `amt_FindOfficeSlotsByKind` `gm_LookupEntityRecordById` `amt_GetRoleTemplate` `gm_RandomMod` `amt_SendOfficeCommand` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` | `he_RunOfficeAudit.c:113` |
| 5 | 4 Audit office group 5 | tick |  | 5 Audit office group 6 | Audits up to 6 holders of office kind +0xb0[4]. Next tick one hour later. | `groups_done++` | `amt_FindOfficeSlotsByKind` `gm_LookupEntityRecordById` `amt_GetRoleTemplate` `gm_RandomMod` `amt_SendOfficeCommand` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` | `he_RunOfficeAudit.c:113` |
| 6 | 5 Audit office group 6 | tick |  | 6 Done | Audits up to 6 holders of office kind +0xb0[5]. Next tick one hour later. | `groups_done++` | `amt_FindOfficeSlotsByKind` `gm_LookupEntityRecordById` `amt_GetRoleTemplate` `gm_RandomMod` `amt_SendOfficeCommand` `cm_RequestCopyEntityData` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_AddTime` | `he_RunOfficeAudit.c:113` |
| 7 | 6 Done | tick |  | Freed | All six office kinds have been audited. The event is over and its record is released. |  | `he_FreeAction` | `he_RunOfficeAudit.c:117` |
| 8 | -1 / -2 or other value | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeAction` | `he_RunOfficeAudit.c:117` |
| 9 | 12 Announce | cancel |  | -1 / -2 or other value | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunOfficeAudit.c:66` |
| 10 | 0 Audit office group 1 | cancel |  | -1 / -2 or other value | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunOfficeAudit.c:66` |
| 11 | 1 Audit office group 2 | cancel |  | -1 / -2 or other value | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunOfficeAudit.c:66` |
| 12 | 2 Audit office group 3 | cancel |  | -1 / -2 or other value | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunOfficeAudit.c:66` |
| 13 | 3 Audit office group 4 | cancel |  | -1 / -2 or other value | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunOfficeAudit.c:66` |
| 14 | 4 Audit office group 5 | cancel |  | -1 / -2 or other value | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunOfficeAudit.c:66` |
| 15 | 5 Audit office group 6 | cancel |  | -1 / -2 or other value | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunOfficeAudit.c:66` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunOfficeAudit(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `audit_kind` | input | int | 0 | 0..1 | f_ac: 0 or 1. Selects the announcement text (0x10bc / 0x10be), the holder message (0x10bd / 0x10bf) and, when 1, a 2 in 3 chance of amt_SendOfficeCommand(slot, 0, 0, 4, 0xff) for role ranks 6 and 9. |
| `announced` | output | bool | 0 |  | The audit announcement was posted. |
| `groups_done` | output | int | 0 | 0..6 | Office kinds processed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunOfficeAudit` | C source | RELOC | GOLDTL `0x0055a0b0` | [`he_RunOfficeAudit.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunOfficeAudit.c) |
| `he_InitOfficeAudit` | C source | RELOC | GOLDTL `0x0055a040` | [`he_InitOfficeAudit.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitOfficeAudit.c) |

## Notes

- Per holder (not modeled as states): skipped when the holder record or its role template is missing; the audit kind 1 removal roll runs before the entity_state check, so it also applies to a holder in entity_state 3; the rest is skipped when the holder's entity_state is 3; each entity whose +0x168 record points at the holder gets cm_RequestCopyEntityData(holder, entity, -(random(3 * rank) + 3 * rank), 1); a holder of kind 6 or 7 with at least one such entity gets message 0x10bd or 0x10bf.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x00551fc0 and GOLDDETL 0x005403f0 have the same size (715 bytes).
