# Raubritter (robber knight) event timer, kind 0x51 (HE_EVT_RAUBRITTER)

Generated from [`data/actions/he-step-action-timer.json`](../../data/actions/he-step-action-timer.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Run handler of kind 0x51 (81), HE_EVT_RAUBRITTER (robber knight event) in he_ActionNames. he_StartRaubritter makes the first call due 24 hours after creation. While action_state is 0 each call decrements the byte counter at +0xac. The record is freed when the counter is used up or when action_state is -2. The handler never moves the due time, so once the 24 hours are over he_RunDueActions calls it on every pass and the counter runs out within +0xac + 1 passes. The record therefore lasts about 24 hours whatever the counter holds, and the handler does nothing else.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-step-action-timer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 4 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Raubritter (robber knight) event timer, kind 0x51 (HE_EVT_RAUBRITTER)](../../svg/actions/he-step-action-timer.svg)

```mermaid
stateDiagram-v2
    state "0 Counting down" as s0
    state "-2 Abort requested" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: step [ticks ≤ 0]
    s0 --> s0: step
    s0 --> s1: abort
    s1 --> s2: step
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Counting down | `0` | initial | The robber knight event is running. Each handler call takes one off the counter that came with the request; after the first due time the calls follow on consecutive dispatch passes. What the robber knight does in this time is not visible in this function. |  |
| -2 Abort requested | `-2` | normal | The game asked for the action to be dropped before its counter ran out. |  |
| Freed |  | final | The countdown has ended or was aborted. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Counting down | step | `ticks <= 0` | Freed | The time set for this action is over, so it ends. The counter at +0xac is used up. |  | `he_FreeAction` | `he_StepActionTimer.c:19` |
| 1 | 0 Counting down | step |  | 0 Counting down | The counter goes down by one. No new due time is set, so the next dispatch pass of he_RunDueActions calls the handler again at once; the counter measures dispatch passes, not game time. | `ticks--`<br>`ret = ticks` |  | `he_StepActionTimer.c:23` |
| 2 | 0 Counting down | abort |  | -2 Abort requested | The action is aborted from outside, for example because its owner is gone. |  |  | `he_StepActionTimer.c:19` |
| 3 | -2 Abort requested | step |  | Freed | The aborted action is removed. |  | `he_FreeAction` | `he_StepActionTimer.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `abort` | abort (-2) | action_state is set to -2 from outside. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ticks` | internal | int | 3 | 0..255 | Unsigned byte at +0xac: calls left. Set by the request, not by the start handler; 3 is a placeholder. |
| `ret` | output | int | 0 |  | Return value of the call: the new counter value while counting. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StepActionTimer` | C source | RELOC | GOLDTL `0x005504c0` | [`he_StepActionTimer.c`](../../../../src/Develop/DieGildeAddOn/game/he_StepActionTimer.c) |

## Notes

- Any other action_state value (including -1) makes the function return that value and do nothing. No code in this file writes such a value.
- Registered in he_RegisterEventHandlers.c:205 as the run handler of kind 81 with he_StartRaubritter as start handler.
- he_RunDueActions (RELOC) dispatches every used record whose due time has passed, on each of its calls; he_StepActionTimer writes no due time, so a due record is stepped on every pass.
