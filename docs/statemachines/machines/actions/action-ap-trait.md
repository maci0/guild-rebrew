# Studium (university study), kind 0x5f (HE_UNI)

Generated from [`data/actions/action-ap-trait.json`](../../data/actions/action-ap-trait.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A character studies at the university for five days. Kind 0x5f, HE_UNI (university) in he_ActionNames. Once per 24 hours two skills of the student (the house of the record, skill ids at +0xb8 and +0xb9) go up and the fee at +0xb4 is booked as a money entry for the person at +0xac. After 5 rounds it posts a closing message to that person and cancels itself with cm_SendSetHE(-1).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-ap-trait)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 14 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Studium (university study), kind 0x5f (HE_UNI)](../../svg/actions/action-ap-trait.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Daily skill gain" as s1
    state "1 Closing message" as s2
    state "-1 Cancelled" as s3
    state "-2 Owner invalid" as s4
    state "Record freed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s3: create [duplicate]
    s0 --> s1: create
    any_state --> s4: cancel
    s3 --> s5: tick
    s4 --> s5: tick
    s1 --> s1: tick [replica]
    s1 --> s1: tick [!cmd_done]
    s1 --> s3: tick [!payer_found]
    s1 --> s2: tick [rounds ≥ 4]
    s1 --> s1: tick
    s2 --> s2: tick [replica]
    s2 --> s2: tick [!cmd_done]
    s2 --> s3: tick [!payer_found]
    s2 --> s3: tick
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The course of study has been booked but not set up yet. he_CreateEventFromRequest has filled the record and calls he_AllocApTraitAction. |  |
| 0 Daily skill gain | `0` | normal | The daily phase: once per day the student's two skills go up and the fee is booked for the payer. Lasts five days. | [Studium (university study): day counter (+0xba)](action-ap-trait-rounds.md) |
| 1 Closing message | `1` | normal | The five days are over. The payer gets the closing message next. |  |
| -1 Cancelled | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone, replaced or dead and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `duplicate` | -1 Cancelled | A second record for the same house cancels itself: due time = now, cm_SendSetHE(-1). |  | `he_StartHandlungSearch` `cm_SendSetHE` | `he_AllocApTraitAction:9` |
| 1 | Record allocated | create |  | 0 Daily skill gain | First record of this kind for the house: the five day run starts with a cleared counter. | `rounds = 0` |  | `he_AllocApTraitAction:13` |
| 2 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists, was replaced or is dead. The framework marks the record so the handler removes it on this dispatch. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | -1 Cancelled | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunApTraitAction:9` |
| 4 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `he_RunApTraitAction:9` |
| 5 | 0 Daily skill gain | tick | `replica` | 0 Daily skill gain | This peer only holds a copy of the course of study (kind 0x5f is HE_UNI, university, in he_ActionNames). The driving peer raises the skills, so the handler returns. |  |  | `he_RunApTraitAction:13` |
| 6 | 0 Daily skill gain | tick | `!cmd_done` | 0 Daily skill gain | Pending command not finished: return. |  |  | `he_RunApTraitAction:17` |
| 7 | 0 Daily skill gain | tick | `!payer_found` | -1 Cancelled | The person who pays is gone, so the study ends. Due time = now, cm_SendSetHE(-1). |  | `cm_SendSetHE` | `he_RunApTraitAction:26` |
| 8 | 0 Daily skill gain | tick | `rounds >= 4` | 1 Closing message | The fifth and last day of study: the skills go up once more and the closing message is next. action_state = (++counter >= 5) = 1. Due hour field +0x56 += 0x18. | `rounds++` | `gm_IncreaseEntitySkill` `he_RegisterApEvent` | `he_RunApTraitAction:32` |
| 9 | 0 Daily skill gain | tick |  | 0 Daily skill gain | One more day of study. The student gets better in two skills and the person at +0xac pays the fee. Raises both skills, formats text 0x1a9e and registers an event with -(+0xb4) as the money change. Due hour field +0x56 += 0x18 (24 hours). | `rounds++` | `gm_IncreaseEntitySkill` `he_RegisterApEvent` | `he_RunApTraitAction:32` |
| 10 | 1 Closing message | tick | `replica` | 1 Closing message | This peer only mirrors the action. The driving peer does the work, so nothing happens here. |  |  | `he_RunApTraitAction:13` |
| 11 | 1 Closing message | tick | `!cmd_done` | 1 Closing message | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunApTraitAction:17` |
| 12 | 1 Closing message | tick | `!payer_found` | -1 Cancelled | The person who should receive the closing message is gone, so the action ends without it. |  | `cm_SendSetHE` | `he_RunApTraitAction:41` |
| 13 | 1 Closing message | tick |  | -1 Cancelled | The study is finished and the payer is told. Posts text 0x1a9f, increments f_64 of the payer's table entry, then cm_SendSetHE(-1). | `closing_message = 1` | `he_PostEntityMessage` `gm_GetEntityTableEntry` `cm_SendSetHE` | `he_RunApTraitAction:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest | The create handler runs once when the record is allocated, with action_state = 0. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler. he_RunDueActions calls it when the record's due time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | Before a dispatch the framework sets action_state = -2 and due time = now when the owner entity slot no longer matches, is type 0xf, or (for listed kinds) has health <= 0. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (action+0x78): this peer holds a copy of the record and does not drive it. |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or cm_GetCommandStatus(pending_command_id) != 0. |
| `duplicate` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, 0x5f, 2, house) finds another kind 0x5f record of the same house. |
| `payer_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the person who pays for the study. |
| `rounds` | internal | int | 0 | 0..5 | Byte at +0xba: finished rounds. |
| `closing_message` | output | bool | 0 |  | Text 0x1a9f was posted and the payer's table entry counter f_64 was incremented. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunApTraitAction` | C source | RELOC | GOLDTL `0x00551a20` | [`he_RunApTraitAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunApTraitAction.c) |
| `he_AllocApTraitAction` | C source | RELOC | GOLDTL `0x005519a0` | [`he_AllocApTraitAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocApTraitAction.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Studium (university study): day counter (+0xba)](action-ap-trait-rounds.md): Counts the days of study of action kind 0x5f (HE_UNI, university) in the byte at +0xba. he_AllocApTraitAction clears it, each state 0 dispatch increments it, and the fifth increment moves the action to state 1.

## Notes

- States 0 and 1 are written directly into the record (he_RunApTraitAction:32); only the cancel value -1 goes through cm_SendSetHE.
- The return value of cm_SendSetHE(-1) is not stored in the run handler, so the next dispatch is not gated on that command.
- The study dialogs d2_RunStudiumDialog and d2_RunStudiumOfferDialog create the record: the student is the owner, +0xac the local player, +0xb4 the fee and +0xb8 and +0xb9 the two chosen skills.
