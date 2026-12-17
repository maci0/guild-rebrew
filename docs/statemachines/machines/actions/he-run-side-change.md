# Side change of city entities

Generated from [`data/actions/he-run-side-change.json`](../../data/actions/he-run-side-change.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 129. Each pass flips the side byte (+0xc) of city entities of type 0 to 4 from side f_b4 to 1 - f_b4, starting at a random slot. A full pass schedules the next one 0x18 hours later, a short pass ends the action. Read from native code because the C body is SIZE_MISMATCH.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-side-change)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 6 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Side change of city entities](../../svg/actions/he-run-side-change.svg)

```mermaid
stateDiagram-v2
    state "0 Pass due" as s0
    state "-1/-2 Cancel requested" as s1
    state "Freed" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: cancel
    s1 --> s2: step
    s0 --> s2: step [passes ≤ 0 || remaining ≤ 0]
    s0 --> s0: step [hold]
    s0 --> s1: step [candidates ＜ remaining]
    s0 --> s0: step
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Pass due | `0` | initial | City entities are waiting to be moved to the other side. he_StartSideChange copies the start time to the due time and sends state 0 unless the hold flag is set. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state and is handled on the next call. Any negative action_state frees the record on the next call. |  |
| Freed |  | final | The action is over: he_FreeAction released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1/-2 Cancel requested | Someone outside the handler asks the action to stop: the game cancels it (-1) or the entity's actions are cleared (-2). |  |  | `0x0055a947` |
| 1 | -1/-2 Cancel requested | step |  | Freed | The side change is over or was cancelled; the record is released. |  | `he_FreeAction` | `0x0055ab2a` |
| 2 | 0 Pass due | step | `passes <= 0 \|\| remaining <= 0` | Freed | No passes or no entities are left to convert, so the side change is complete. |  | `he_FreeAction` | `0x0055a955` |
| 3 | 0 Pass due | step | `hold` | 0 Pass due | The side change is on hold, so nobody changes sides in this call. What sets the hold flag was not traced. |  |  | `0x0055a971` |
| 4 | 0 Pass due | step | `candidates < remaining` | -1/-2 Cancel requested | Fewer candidates than the target: every candidate is changed, then cm_SendSetHE(-1) with a due time five minutes ahead ends the action. | `changed = candidates` | `gm_RandomMod` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `gm_AddTime` `cm_SendSetHE` | `0x0055aaa9` |
| 5 | 0 Pass due | step |  | 0 Pass due | Target reached: f_b0 decrements, f_ac drops by the target, cm_SendSetHE(0) with a due time 0x18 hours ahead. | `changed = remaining`<br>`passes--`<br>`remaining = 0` | `gm_RandomMod` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `gm_AddTime` `cm_SendSetHE` | `0x0055ab13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunSideChange() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `passes` | internal | int | 1 | 0.. | f_b0, passes left. |
| `remaining` | internal | int | 3 | 0.. | f_ac, entities still to change. |
| `candidates` | input | int | 3 | 0..768 | Entities in the 0x300 slots with a valid index, type <= 4 and side == f_b4. |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78. |
| `changed` | output | int | 0 |  | Entities changed in the last pass. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSideChange` | native disassembly | NEAR_MATCHING | GOLDTL `0x0055a920` | [`he_RunSideChange.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSideChange.c) |
| `he_StartSideChange` | C source | RELOC | GOLDTL `0x0055a8e0` | [`he_StartSideChange.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartSideChange.c) |

## Notes

- The per-pass target is computed at 0x0055a977 to 0x0055a9d0 as: f_ac if ceil(f_ac + f_b0) > f_ac, otherwise ceil(f_ac + f_b0). The guard before it requires f_b0 > 0, so the target always equals f_ac and the first full pass sets f_ac to 0. The next call then frees the record. The C body at he_RunSideChange.c:46 writes the same comparison.
- The function is SIZE_MISMATCH in GOLD, GOLDTL and GOLDDETL (538 bytes each). Only the GoldTL bytes were read.
- The field delta written per entity is one byte at offset 0xc with the value 1 - f_b4.
