# Studium (university study): day counter (+0xba)

Generated from [`data/actions/action-ap-trait-rounds.json`](../../data/actions/action-ap-trait-rounds.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Studium (university study), kind 0x5f (HE_UNI)](action-ap-trait.md)

Counts the days of study of action kind 0x5f (HE_UNI, university) in the byte at +0xba. he_AllocApTraitAction clears it, each state 0 dispatch increments it, and the fifth increment moves the action to state 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-ap-trait-rounds)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 6 | 5 | `action[0xba]` |

Reviewed: a second reader compared every transition with the code.

![Studium (university study): day counter (+0xba)](../../svg/actions/action-ap-trait-rounds.svg)

```mermaid
stateDiagram-v2
    state "0 rounds" as s0
    state "1 round" as s1
    state "2 rounds" as s2
    state "3 rounds" as s3
    state "4 rounds" as s4
    state "5 rounds, action_state = 1" as s5
    [*] --> s0
    s0 --> s1: round [payer_found]
    s1 --> s2: round [payer_found]
    s2 --> s3: round [payer_found]
    s3 --> s4: round [payer_found]
    s4 --> s5: round [payer_found]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 rounds | `0` | initial | 0 daily skill gains have been applied so far. |  |
| 1 round | `1` | normal | 1 daily skill gains have been applied so far. |  |
| 2 rounds | `2` | normal | 2 daily skill gains have been applied so far. |  |
| 3 rounds | `3` | normal | 3 daily skill gains have been applied so far. |  |
| 4 rounds | `4` | normal | 4 daily skill gains have been applied so far. |  |
| 5 rounds, action_state = 1 | `5` | final | All five daily gains are done. The action moves on to its closing message. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 rounds | round | `payer_found` | 1 round | One more day has passed: the student's two skills are raised and the round is counted. |  |  | `he_RunApTraitAction.c:58` |
| 1 | 1 round | round | `payer_found` | 2 rounds | One more day has passed: the student's two skills are raised and the round is counted. |  |  | `he_RunApTraitAction.c:58` |
| 2 | 2 rounds | round | `payer_found` | 3 rounds | One more day has passed: the student's two skills are raised and the round is counted. |  |  | `he_RunApTraitAction.c:58` |
| 3 | 3 rounds | round | `payer_found` | 4 rounds | One more day has passed: the student's two skills are raised and the round is counted. |  |  | `he_RunApTraitAction.c:58` |
| 4 | 4 rounds | round | `payer_found` | 5 rounds, action_state = 1 | One more day has passed: the student's two skills are raised and the round is counted. |  |  | `he_RunApTraitAction.c:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `round` | state 0 dispatch | One dispatch of he_RunApTraitAction in action_state 0 that passes the replica and pending command checks. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `payer_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the person who pays for the study. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunApTraitAction` | C source | RELOC | GOLDTL `0x00551a20` | [`he_RunApTraitAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunApTraitAction.c) |
| `he_AllocApTraitAction` | C source | RELOC | GOLDTL `0x005519a0` | [`he_AllocApTraitAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocApTraitAction.c) |

## Notes

- When the payer is missing the counter is not touched and the action cancels itself.
