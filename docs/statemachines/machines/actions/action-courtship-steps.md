# Courtship step counter

Generated from [`data/actions/action-courtship-steps.json`](../../data/actions/action-courtship-steps.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Werbung (courtship) action 0x41](action-courtship.md)

Counter pair at +0xb8 (completed) and +0xb9 (required) of the courtship record. Each daily check may add steps; the courtship leaves state 0 once completed >= required. Kind 0x41 is HE_WERBUNG (courtship) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-courtship-steps)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 | `action_record[0xb8] >= action_record[0xb9]` |

Not yet reviewed by a second reader.

![Courtship step counter](../../svg/actions/action-courtship-steps.svg)

```mermaid
stateDiagram-v2
    state "completed ＜ required" as s0
    state "completed ≥ required" as s1
    [*] --> s0
    s0 --> s0: reset
    s0 --> s1: daily-check [elig ? steps_done + 1 ≥ calc_steps ∶ steps_don…]
    s0 --> s0: daily-check
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| completed < required |  | initial | The suitor has not yet made enough courtship steps. The daily checks continue. |  |
| completed >= required |  | final | The suitor has done enough to win the other person, and the engagement can follow. he_RunCourtship sends cm_SendSetHE(1). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | completed < required | reset |  | completed < required | A new courtship starts with zero completed steps and the number of steps the target demands. | `steps_done = 0`<br>`steps_required = calc_steps` |  | `he_StartCourtship.c:63` |
| 1 | completed < required | daily-check | `elig ? steps_done + 1 >= calc_steps : steps_done >= steps_required` | completed >= required | Signed byte compare at 0x0054cfe3 (jl). | `steps_required = elig ? calc_steps : steps_required`<br>`steps_done += elig` |  | `0x0054d01e` |
| 2 | completed < required | daily-check |  | completed < required | Bonus written at 0x0054d0c5 (entity_state 5) or 0x0054d0dc (1 in 4 chance). | `steps_required = elig ? calc_steps : steps_required`<br>`steps_done += elig`<br>`steps_done += bonus_steps` |  | `0x0054d0b1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset` | he_StartCourtship() | Create handler: +0xb8 = 0, +0xb9 = gm_CalcWerbungSteps. |
| `daily-check` | state 0 dispatch | One daily call of he_RunCourtship in action_state 0 that passed the eligibility tests. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elig` | input | bool | 1 |  | gm_CanCourtEntity returned 1. Only then is +0xb9 recalculated and +0xb8 incremented. |
| `calc_steps` | input | int | 5 | 0..127 | gm_CalcWerbungSteps result. |
| `bonus_steps` | input | int | 0 | 0..2 | Random bonus applied after a failed comparison: 1 or 2 for suitor entity_state 5, 0 or 1 for other states, always 0 for entity_state 6. |
| `steps_done` | internal | int | 0 |  | +0xb8 (signed char). |
| `steps_required` | internal | int | 5 |  | +0xb9 (signed char). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunCourtship` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0054ca10` | [`he_RunCourtship.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunCourtship.c) |
| `he_StartCourtship` | C source | RELOC | GOLDTL `0x0054c800` | [`he_StartCourtship.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartCourtship.c) |

## Notes

- The bonus is added after the comparison, so it only counts at the next daily check.
