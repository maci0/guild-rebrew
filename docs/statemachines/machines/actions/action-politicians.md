# Politicians simulation (action 122)

Generated from [`data/actions/action-politicians.json`](../../data/actions/action-politicians.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 122. A permanent action that runs every 5 minutes over ten politician job slots at +0xac (16 bytes each). Before 17:00 it simulates each slot and dispatches at most one NPC action per tick; from 17:00 on it only calls the politicians back, and once none is still on the way it moves its due time to the next day. action_state stays 0; the phase is the hour word of the due time (+0x56), read after the tick has set the due time to now + 5 minutes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-politicians)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 11 | `action_state (always 0) and the due hour ((HE_ACTION_RECORD*) u)->f_56` |

Reviewed: a second reader compared every transition with the code.

![Politicians simulation (action 122)](../../svg/actions/action-politicians.svg)

```mermaid
stateDiagram-v2
    state "0 Daytime simulation (hour ＜ 0x11)" as s0
    state "0 Evening recall (hour ≥ 0x11)" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick [suspended || cmd_pending]
    s1 --> s1: tick [suspended || cmd_pending]
    s0 --> s1: tick [hour ≥ 0x11 && returning ＞ 0]
    s0 --> s0: tick [hour ≥ 0x11]
    s0 --> s0: tick
    s1 --> s1: tick [hour ≥ 0x11 && returning ＞ 0]
    s1 --> s0: tick [hour ≥ 0x11]
    s1 --> s0: tick
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Daytime simulation (hour < 0x11) | `0` | initial | Slots with flag 4 are called back, the others go through gm_SimulatePoliticians. |  |
| 0 Evening recall (hour >= 0x11) | `0` | normal | It is 17:00 or later. The politicians are called back from their errands and no new ones are sent out. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The politicians are no longer simulated by this action. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Daytime simulation (hour < 0x11) | tick | `suspended \|\| cmd_pending` | 0 Daytime simulation (hour < 0x11) | The action is on hold (hold flag set, or its last command has not been confirmed yet), so nothing happens this tick. What sets the hold flag was not traced. |  |  | `he_RunPoliticians.c:29` |
| 1 | 0 Evening recall (hour >= 0x11) | tick | `suspended \|\| cmd_pending` | 0 Evening recall (hour >= 0x11) | The action is on hold (hold flag set, or its last command has not been confirmed yet), so nothing happens this tick. What sets the hold flag was not traced. |  |  | `he_RunPoliticians.c:29` |
| 2 | 0 Daytime simulation (hour < 0x11) | tick | `hour >= 0x11 && returning > 0` | 0 Evening recall (hour >= 0x11) | The working day is over. The politicians are called back, and some are still on the way. | `next_tick_minutes = 5` | `gm_AddTime` `he_ReturnPoliticianFromJob` `cm_SendSetHE` | `he_RunPoliticians.c:40` |
| 3 | 0 Daytime simulation (hour < 0x11) | tick | `hour >= 0x11` | 0 Daytime simulation (hour < 0x11) | The working day is over and no politician is out, so the simulation rests until the next day. Hour = 0 and day (f_52) + 1. | `next_tick_minutes = 0` | `he_ReturnPoliticianFromJob` `cm_SendSetHE` | `he_RunPoliticians.c:48` |
| 4 | 0 Daytime simulation (hour < 0x11) | tick |  | 0 Daytime simulation (hour < 0x11) | The count of slots with flag 1 is passed to he_TryDispatchNpcAction; the first slot that yields a command stops the loop and its id becomes pending_command_id. | `next_tick_minutes = dispatched ? 1 : 5` | `he_ReturnPoliticianFromJob` `gm_SimulatePoliticians` `he_TryDispatchNpcAction` `gm_AddTime` `cm_SendSetHE` | `he_RunPoliticians.c:66` |
| 5 | 0 Evening recall (hour >= 0x11) | tick | `hour >= 0x11 && returning > 0` | 0 Evening recall (hour >= 0x11) | Some politicians are still on their way back, so the action keeps calling them in. | `next_tick_minutes = 5` | `he_ReturnPoliticianFromJob` `cm_SendSetHE` | `he_RunPoliticians.c:40` |
| 6 | 0 Evening recall (hour >= 0x11) | tick | `hour >= 0x11` | 0 Daytime simulation (hour < 0x11) | The last politicians have come back, so the simulation rests until the next day. Hour = 0 and day (f_52) + 1. | `next_tick_minutes = 0` | `he_ReturnPoliticianFromJob` `cm_SendSetHE` | `he_RunPoliticians.c:48` |
| 7 | 0 Evening recall (hour >= 0x11) | tick |  | 0 Daytime simulation (hour < 0x11) | The due hour is before 17:00 again, so the normal daytime simulation of the politicians resumes. | `next_tick_minutes = dispatched ? 1 : 5` | `gm_SimulatePoliticians` `he_TryDispatchNpcAction` `cm_SendSetHE` | `he_RunPoliticians.c:66` |
| 8 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeAction` | `he_RunPoliticians.c:76` |
| 9 | 0 Daytime simulation (hour < 0x11) | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPoliticians.c:28` |
| 10 | 0 Evening recall (hour >= 0x11) | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPoliticians.c:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunPoliticians(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suspended` | input | bool | 0 |  | Mask 4 (bit 2) of the flags byte at +0x78 is set. The function returns without doing anything. |
| `cmd_pending` | input | bool | 0 |  | pending_command_id (+0x84) is not -1 and cm_GetCommandStatus still returns 0. The function waits. |
| `hour` | input | int | 11 | 0..23 | f_56 (+0x56), the hour word of the due time after the tick has reset it to now + 5 minutes, so it is the hour 5 minutes after the current time. he_InitPoliticians sets it to 0xb. |
| `returning` | input | int | 0 | 0..10 | Slots for which he_ReturnPoliticianFromJob returned 2 in the evening pass. |
| `dispatched` | input | bool | 0 |  | he_TryDispatchNpcAction returned a command id for one of the slots. |
| `next_tick_minutes` | output | int | 5 | 0 = next day, hour 0, minute left as set by now + 5 minutes, 1 = 1 (after a dispatch), 5 = 5 | Minutes from now to the next due time. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunPoliticians` | C source | RELOC | GOLDTL `0x00559e90` | [`he_RunPoliticians.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunPoliticians.c) |
| `he_InitPoliticians` | C source | RELOC | GOLDTL `0x005595e0` | [`he_InitPoliticians.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitPoliticians.c) |

## Notes

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files). Here every tick ends with cm_SendSetHE(0), which also carries the changed due time and slot payload.
- The two working states are one native state (action_state 0); they differ in the test f_56 >= 0x11.
- The per-slot behavior is in gm_SimulatePoliticians.c and he_ReturnPoliticianFromJob.c, which were not modeled here.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x00551dc0 and GOLDDETL 0x005401f0 have the same size (396 bytes).
