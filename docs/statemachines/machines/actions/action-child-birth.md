# Child birth cycle (kind 0x5d)

Generated from [`data/actions/action-child-birth.json`](../../data/actions/action-child-birth.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs the recurring pregnancy cycle of a married entity, kind 0x5d. In state 0 each dispatch raises a conception value (float at +0xac) and rolls against it; the chance shrinks with the number of living children and stops at 5. In state 1 a counter in the same float runs to 3, then a child is requested with cm_RequestAllocSpieler and the cycle restarts. The record ends when either spouse is missing or dead. Kind 0x5d is HE_NACHWUCHS (offspring) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-child-birth)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Child birth cycle (kind 0x5d)](../../svg/actions/action-child-birth.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Trying to conceive" as s1
    state "1 Pregnant" as s2
    state "-1 Cancelled (not handled)" as s3
    state "-2 Owner invalid" as s4
    state "Record freed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    any_state --> s4: cancel
    any_state --> s3: abort
    any_state --> s5: tick [!couple_ok]
    s4 --> s5: tick
    s3 --> s3: tick
    s1 --> s5: tick [children == 5]
    s1 --> s2: tick [conceive_roll]
    s1 --> s1: tick
    s2 --> s2: tick [gestation ＜ 3]
    s2 --> s1: tick
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Trying to conceive | `0` | normal | The couple is trying for a child. Each dispatch the chance grows a little and is rolled. |  |
| 1 Pregnant | `1` | normal | The wife is pregnant. After three more steps the child is born. | [Pregnancy counter (+0xac in state 1)](action-child-birth-gestation.md) |
| -1 Cancelled (not handled) | `-1` | normal | Only -2, 0 and 1 are tested. A record in state -1 is freed only when the couple check fails. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Trying to conceive | A couple starts trying for a child, with no chance built up yet. action_state = 0, +0xac = 0. | `gestation = 0` |  | `he_InitAction0x5d:3` |
| 1 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x5d is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | any state | abort |  | -1 Cancelled (not handled) | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 3 | any state | tick | `!couple_ok` | Record freed | Checks at 0x00551413, 0x0055141e and 0x00551429 jump to he_FreeAction at 0x0055163b. |  | `gm_LookupEntityRecordById` `he_FreeAction` | `0x00551413` |
| 4 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `he_FreeAction` | `0x00551435` |
| 5 | -1 Cancelled (not handled) | tick |  | -1 Cancelled (not handled) | The cancelled cycle brings no more children, but its record stays while both spouses live. The handler returns without freeing. |  |  | `0x00551446` |
| 6 | 0 Trying to conceive | tick | `children == 5` | Record freed | The family already has five living children, the maximum. The cycle ends for good. |  | `he_FreeAction` | `0x005515ad` |
| 7 | 0 Trying to conceive | tick | `conceive_roll` | 1 Pregnant | The wife becomes pregnant. action_state = 1, day field of the due time (+0x52) += 1, +0xac = 0. | `gestation = 0` | `gm_RandomFloat01` | `0x005515fd` |
| 8 | 0 Trying to conceive | tick |  | 0 Trying to conceive | No pregnancy this time, but the chance grows for the next try. +0xac += f * 0.1. The due time is not changed. |  | `gm_RandomFloat01` | `0x0055161a` |
| 9 | 1 Pregnant | tick | `gestation < 3` | 1 Pregnant | The pregnancy goes on for another day. +0xac += 1.0 and day field of the due time += 1. | `gestation++` |  | `0x00551559` |
| 10 | 1 Pregnant | tick |  | 0 Trying to conceive | The child is born and the couple can try again after 1 to 8 days. For an owner with entity state 6 a birth packet (byte 8 = 7, byte 0x26 = 0x20, both parents) is staged. The game time is copied to packet+0x18, but gm_AddTime adds the 30 minutes to the 14 bytes at packet+0x14, whose first int is -1, so the staged time is not now + 30 minutes (0x005514be to 0x005514d4, he_RunChildBirth:44-48). +0xac = 0. cm_RequestAllocSpieler(8, parent ids ordered by the owner's byte +9 (gender), 0, id of the owner's building at +0x170 or -1, 0, 0, 2). action_state = 0, day field of the due time += gm_RandomMod(8) + 1. | `gestation = 0`<br>`births++` | `cm_EnqueueStagedPacket` `cm_RequestAllocSpieler` `gm_RandomMod` | `0x0055152f` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest | The create handler runs once when the record is allocated, with action_state = 0. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler. he_RunDueActions calls it when the record's due time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | Before a dispatch the framework sets action_state = -2 and due time = now when the owner entity slot no longer matches, is type 0xf, or (for listed kinds) has health <= 0. |
| `abort` | cm_SendSetHE(-1) from another function | Another function sets action_state = -1 through cm_SendSetHE(-1, rec) or a direct write (he_AssignActionSlot). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `couple_ok` | input | bool | 1 |  | The spouse (owner slot's spouse id) exists, and health (+8) of both spouse and owner is not 0. |
| `children` | input | int | 0 | 0..5 | Living children among the 5 ids at owner+0x68. |
| `conceive_roll` | input | bool | 0 |  | (1 - f) + gm_RandomFloat01() < f * (+0xac), with f = (0.2 * (5 - children)) squared. |
| `owner_is_player` | input | bool | 0 |  | Owner entity state byte (+2) == 6. |
| `gestation` | internal | int | 0 | 0..3 | Float at +0xac while in state 1, counted 0 to 3. |
| `births` | output | int | 0 |  | Number of cm_RequestAllocSpieler(8, ...) requests sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunChildBirth` | native disassembly | RELOC | GOLDTL `0x005513d0` | [`he_RunChildBirth.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunChildBirth.c) |
| `he_InitAction0x5d` | C source | EXACT | GOLDTL `0x005513c0` | [`he_InitAction0x5d.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x5d.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Sub-machines

- [Pregnancy counter (+0xac in state 1)](action-child-birth-gestation.md): Counts the dispatches of the pregnant state of action kind 0x5d in the float at +0xac. Each dispatch below 3.0 adds 1.0; the dispatch that finds 3.0 or more requests the child and resets the value. Kind 0x5d is HE_NACHWUCHS (offspring) in he_ActionNames.

## Notes

- The machine was read from GoldTL 0x005513d0 and agrees with he_RunChildBirth in every branch and state write.
- Native constants, read from the GOLDTL image, agree with the C source: [0x00662930] double 3.0 (birth when +0xac is not below it, 0x00551452), [0x006629c8] double 1.0 (counter step, 0x0055155f), [0x00662a98] float 5.0 and [0x006629d0] float 0.2 (child factor, 0x005515b7), [0x006628a0] float 1.0 (0x005515e0) and [0x006629f8] double 0.1 (rise of the conception value, 0x0055161e). Conception happens when (1 - f) + gm_RandomFloat01() is below the threshold (fcomp at 0x005515ec).
- The due time field at +0x52 is the day, so a pregnancy step in state 1 lasts one day.
- GOLDDETL 0x00537780 (639 bytes) was disassembled and has the same instructions as GOLDTL apart from absolute addresses, including the 0x1e minute argument at the staged packet. Addresses: GOLD 0x00549370, GOLDDE 0x00549120, GOLDTL 0x005513d0 and GOLDDETL 0x00537780.
- All state changes are direct writes; no cm_SendSetHE and no replica check.
