# Heilen (healing) action

Generated from [`data/actions/action-heilen.json`](../../data/actions/action-heilen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x6c, Heilen (heal a character in a building). State 0 heals the patient in steps proportional to elapsed time until the budget at +0xb0 is used up or health would reach 100 percent. State 1 releases the patient, posts the result message and frees the record. Kind 0x6c is HE_HEILEN (heal) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-heilen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 8 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Heilen (healing) action](../../svg/actions/action-heilen.svg)

```mermaid
stateDiagram-v2
    state "0 Healing" as s0
    state "1 Finish" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s3: tick [!patient_found]
    s0 --> s0: tick [patient_found && budget ＞ 0 && step + health ＜ …]
    s0 --> s1: tick [patient_found && (budget ≤ 0 || step + health …]
    s1 --> s3: tick [!patient_found || !building_found]
    s1 --> s3: tick [patient_found && building_found]
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Healing | `0` | initial | The patient is being treated and recovers step by step. he_StartHeilen assigned the patient to the action slot, set +0xb0 = 200 and stored now in +0x44, +0x52, +0x60 and now + 400 minutes in +0xb4. |  |
| 1 Finish | `1` | normal | Healing is over. The next call releases the patient and tells the house. |  |
| -1 / -2 Cancelled | `-1` | normal | The treatment was broken off, and the next call lets the patient go without a message. Set from outside this function. |  |
| Freed |  | final | The treatment has ended and the patient is free to go. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Healing | tick | `!patient_found` | Freed | The patient no longer exists, so the treatment is dropped without a message. |  | `gm_LookupEntityRecordById` `he_FreeAction` | `he_RunHeilen.c:31` |
| 1 | 0 Healing | tick | `patient_found && budget > 0 && step + health < 100` | 0 Healing | Heal, reduce the budget, schedule the next call 10 minutes later and store now in +0x60. | `health += step`<br>`budget -= step` | `gm_GetElapsedMinutes` `gm_GetEntityHealthRatio` `gm_ApplyEntityHealthDelta` `gm_AddTime` | `he_RunHeilen.c:37` |
| 2 | 0 Healing | tick | `patient_found && (budget <= 0 \|\| step + health >= 100)` | 1 Finish | Budget used up or patient would be fully healed: action_state++. No heal is applied in this call. |  |  | `he_RunHeilen.c:43` |
| 3 | 1 Finish | tick | `!patient_found \|\| !building_found` | Freed | The patient or the building is gone, so the record is freed without the result message. |  | `gm_LookupEntityRecordById` `gm_SearchTable67` `he_FreeAction` | `he_RunHeilen.c:51` |
| 4 | 1 Finish | tick | `patient_found && building_found` | Freed | The treatment is over, the patient may leave and the house is told. he_AssignActionSlot(building, 0, patient, 0) releases the patient from the action; message 0x5f2; free. | `message_shown = 1` | `he_AssignActionSlot` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunHeilen.c:66` |
| 5 | -1 / -2 Cancelled | tick |  | Freed | If the patient exists, he_AssignActionSlot(0, 0, patient, 0) clears its action slot; then free. |  | `gm_LookupEntityRecordById` `he_AssignActionSlot` `he_FreeAction` | `he_RunHeilen.c:78` |
| 6 | 0 Healing | cancel |  | -1 / -2 Cancelled | The treatment is broken off; the health gained so far stays. Other code writes -1 or -2. |  |  | `he_RunHeilen.c:68` |
| 7 | 1 Finish | cancel |  | -1 / -2 Cancelled | The finished treatment is cancelled before the house is told. Other code writes -1 or -2. |  |  | `he_RunHeilen.c:68` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunHeilen(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `patient_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) finds the patient. |
| `building_found` | input | bool | 1 |  | gm_SearchTable67(+0x10) finds the building. Read in state 1 only. |
| `step` | input | int | 5 | 0..100 | Heal amount for this call: elapsed minutes since +0x60 * 0.1 * 5.0 (a float in the code). |
| `health` | internal | int | 50 | 0..100 | gm_GetEntityHealthRatio(patient) * 100. Raised by gm_ApplyEntityHealthDelta; 50 is a simulator default. |
| `budget` | internal | int | 200 |  | +0xb0 read as unsigned. he_StartHeilen sets it to 200. |
| `message_shown` | output | bool | 0 |  | Message 0x5f2 with text 0x1a18 (sound _NACHRICHTEN_HS_80) was shown to the house entity. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHeilen` | C source | RELOC | GOLDTL `0x0056dc30` | [`he_RunHeilen.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHeilen.c) |
| `he_StartHeilen` | C source | RELOC | GOLDTL `0x0056db10` | [`he_StartHeilen.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartHeilen.c) |

## Notes

- The time now + 400 that he_StartHeilen stores at +0xb4 is not read by he_RunHeilen.
- The budget is compared as unsigned and reduced by a float step, so it can wrap below zero in the native code; the simulator uses signed arithmetic and treats budget <= 0 as used up.
- Other action_state values return without effect (he_RunHeilen.c:75).
- he_RunHeilen.c carries only the GOLDDETL address annotation; functions.tsv lists GOLD 0x005658c0, GOLDDETL 0x00553c30 and GOLDTL 0x0056dc30, all RELOC.
