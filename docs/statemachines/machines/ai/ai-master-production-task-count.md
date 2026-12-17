# Task and worker count for dispatch

Generated from [`data/ai/ai-master-production-task-count.json`](../../data/ai/ai-master-production-task-count.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

Before dispatching, both passes count free workers and marked plan rows, clamp the task count to the worker count and store both in the action context ([5] and [6]). If either is 0 the dispatch loop is skipped and only the trade pass runs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-master-production-task-count)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 5 | `actionCtx[5], actionCtx[6]` |

Reviewed: a second reader compared every transition with the code.

![Task and worker count for dispatch](../../svg/ai/ai-master-production-task-count.svg)

```mermaid
stateDiagram-v2
    state "Not counted" as s0
    state "Counts taken" as s1
    state "Context ready" as s2
    state "Nothing to dispatch" as s3
    [*] --> s0
    s0 --> s1: count
    s1 --> s3: [ctx6 == 0 || ctx5 == 0]
    s1 --> s2
    s2 --> s0: done
    s3 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not counted |  | initial | No count is valid. The context lives on the stack of the pass and is rebuilt every time. |  |
| Counts taken |  | choice | Workers and tasks are counted and clamped. |  |
| Context ready |  | normal | The dispatch loop runs with this context. ai_DispatchMeisterAction uses [5] and [6] to spread workers over tasks. |  |
| Nothing to dispatch |  | normal | There is no worker or no task, so no action is dispatched in this pass. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not counted | count |  | Counts taken | Workers are counted from the entity slot table and tasks from the flag words. The debug view copy of the worker count (ai_MeisterHelperCount) is updated when this building is shown. | `ctx6 = free_workers`<br>`ctx5 = min(marks_8 + (category_b ? 0 : marks_10), free_workers)`<br>`ctx7 = 0`<br>`ctx8 = 0` | `he_AssignActionSlot` | `0x00483db6` |
| 1 | Counts taken | automatic | `ctx6 == 0 \|\| ctx5 == 0` | Nothing to dispatch | Every worker is busy or no good is marked for work, so nobody gets a job. One of the two counts in the context is 0. |  |  | `0x00483ddc` |
| 2 | Counts taken | automatic |  | Context ready | Both counts are positive. The counters [7] and [8] are set to 0. |  |  | `0x00483df8` |
| 3 | Context ready | done |  | Not counted | The dispatch loop and the trade pass are done. |  |  | `0x00483eda` |
| 4 | Nothing to dispatch | done |  | Not counted | The carts have been handled although no worker got a job. The pass ends and the counts are dropped. |  |  | `0x00483ef9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `count` | count phase | The pass has pruned its marks and counts. |
| `done` | pass ends | The pass has finished dispatching or trading. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `marks_8` | input | int | 1 | 0..32 | Plan rows with flag 8. |
| `marks_10` | input | int | 0 | 0..32 | Plan rows with flag 0x10. |
| `category_b` | input | bool | 0 |  | Resource pass in a category 0xb building, where flag 0x10 rows are not counted. |
| `free_workers` | input | int | 2 | 0..32 | Workers released with he_AssignActionSlot during the count. |
| `ctx5` | output | int | 0 |  | actionCtx[5]: tasks to hand out. |
| `ctx6` | output | int | 0 |  | actionCtx[6]: free workers. |
| `ctx7` | output | int | 0 |  | actionCtx[7]: counter owned by ai_DispatchMeisterAction, started at 0. |
| `ctx8` | output | int | 0 |  | actionCtx[8]: counter owned by ai_DispatchMeisterAction, started at 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_PlanMasterProduction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483480` | [`ai_PlanMasterProduction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c) |
| `ai_RunResourceMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047f6b0` | [`ai_RunResourceMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c) |

## Notes

- Addresses in the transitions are from ai_PlanMasterProduction. The same steps in ai_RunResourceMaster: count 0x0047ff26, clamp 0x0047ff64, gate 0x0047ff6e, counters 0x0047ffa3, trade only 0x00480303.
- Worker rule in the graveyard pass: entity of this building with a worker role, idle or on a kind 4 action (0x00483d50). In the resource pass: not on a kind 0x28 action, and not the Meister himself when he holds a kind 9 action (0x0047feb4, 0x0047fec4).
- How [7] and [8] advance is part of ai-meister-action-dispatch.
