# Geldstrafe (fine), kind 0x5b (HE_GELDSTRAFE): daily payments

Generated from [`data/actions/action-periodic-stipend.json`](../../data/actions/action-periodic-stipend.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

A convicted house pays a fine in daily instalments. Kind 0x5b (91), HE_GELDSTRAFE (fine) in he_ActionNames. Every 24 hours it takes f_ac credits from the house, f_b0 times, then frees itself. cm_RequestMoveCredits(-1, house, town, f_ac) names nobody as receiver, so the money leaves the game. The first payment is due 5 minutes after creation.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-periodic-stipend)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 4 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Geldstrafe (fine), kind 0x5b (HE_GELDSTRAFE): daily payments](../../svg/actions/action-periodic-stipend.svg)

```mermaid
stateDiagram-v2
    state "0 Repeating" as s0
    state "-1 / -2 Cancelled" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: tick [repeats_left == 1]
    s0 --> s0: tick [repeats_left != 1]
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Repeating | `0` | initial | The fine is being paid off. One instalment is taken per day. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The fine has been paid or was called off. he_FreeHandlungsEinheit released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Repeating | tick | `repeats_left == 1` | Freed | The house pays the last instalment, settling the fine. f_ac credits are taken once more and the counter f_b0 is used up. | `repeats_left--`<br>`payments++` | `cm_RequestMoveCredits` `he_FreeHandlungsEinheit` | `he_RunPeriodicStipend:12` |
| 1 | 0 Repeating | tick | `repeats_left != 1` | 0 Repeating | The house pays f_ac credits and the next instalment follows: due time = now + 24 hours. | `repeats_left--`<br>`payments++` | `cm_RequestMoveCredits` `gm_AddTime` | `he_RunPeriodicStipend:16` |
| 2 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeHandlungsEinheit` | `he_RunPeriodicStipend:12` |
| 3 | 0 Repeating | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPeriodicStipend:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunPeriodicStipend(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `repeats_left` | internal | int | 3 |  | f_b0: remaining repetitions. Set by the creator of the action; 3 is a simulator default. |
| `payments` | output | int | 0 |  | Instalments taken from the house so far. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunPeriodicStipend` | C source | EXACT | GOLDTL `0x00551250` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |
| `he_StartPeriodicStipend` | C source | EXACT | GOLDTL `0x00551210` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |

## Notes

- German DirectDraw places the recurring callback before its initializer. Their native entries are 0x00548fa0 and 0x00549040.
- The loop ends when the decremented counter equals 0, so a start value of 0 or less never ends by itself.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x00549230 and GOLDDETL 0x00537640 have the same size (159 bytes).
- cm_RequestMoveCredits takes the receiver first. The call passes -1 as receiver and the house as payer, so the name he_RunPeriodicStipend is wrong.
