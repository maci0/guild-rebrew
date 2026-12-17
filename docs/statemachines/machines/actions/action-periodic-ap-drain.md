# Pranger (pillory), kind 0x5c (HE_PRANGER): daily loss of action points

Generated from [`data/actions/action-periodic-ap-drain.json`](../../data/actions/action-periodic-ap-drain.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A convicted character stands in the pillory and has fewer action points every day. Kind 0x5c (92), HE_PRANGER (pillory) in he_ActionNames. Every 24 hours he_RegisterApEvent books a loss of f_ac action points for the house, f_b0 times, then the record is freed. The first loss comes 5 minutes after creation.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-periodic-ap-drain)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 4 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Pranger (pillory), kind 0x5c (HE_PRANGER): daily loss of action points](../../svg/actions/action-periodic-ap-drain.svg)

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
| 0 Repeating | `0` | initial | The sentence is being served. One loss of action points is booked per day. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The sentence has been served or was called off. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Repeating | tick | `repeats_left == 1` | Freed | The character suffers the last of the daily losses and the sentence ends. One more loss of f_ac action points is booked and the counter f_b0 is used up. | `repeats_left--`<br>`losses++` | `he_RegisterApEvent` `he_FreeAction` | `he_RunPeriodicApDrain.c:18` |
| 1 | 0 Repeating | tick | `repeats_left != 1` | 0 Repeating | The character loses f_ac action points and the next day follows: due time = now + 24 hours. | `repeats_left--`<br>`losses++` | `he_RegisterApEvent` `gm_AddTime` | `he_RunPeriodicApDrain.c:27` |
| 2 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeAction` | `he_RunPeriodicApDrain.c:6` |
| 3 | 0 Repeating | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPeriodicApDrain.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunPeriodicApDrain(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `repeats_left` | internal | int | 3 |  | f_b0: remaining repetitions. Set by the creator of the action; 3 is a simulator default. |
| `losses` | output | int | 0 |  | Losses of action points booked so far. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunPeriodicApDrain` | C source | RELOC | GOLDTL `0x00551330` | [`he_RunPeriodicApDrain.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunPeriodicApDrain.c) |
| `he_StartPeriodicApDrain` | C source | RELOC | GOLDTL `0x005512f0` | [`he_StartPeriodicApDrain.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartPeriodicApDrain.c) |

## Notes

- The loop ends when the decremented counter equals 0, so a start value of 0 or less never ends by itself.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x005492d0 and GOLDDETL 0x005376e0 have the same size (137 bytes).
- The third argument of he_RegisterApEvent is the change of action points, the fourth the money. This handler passes (-f_ac, 0), so the pillory costs no money. The sum is applied at the start of the round (main_RundenBeginn.c:145).
