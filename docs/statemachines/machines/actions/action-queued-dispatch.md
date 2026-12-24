# Active action list dispatch (he_RunQueuedActions)

Generated from [`data/actions/action-queued-dispatch.json`](../../data/actions/action-queued-dispatch.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Called from main_RunFrameLoop on each frame whose flags have bit 0 set while main_ExitGameLoopFlag is 0. Walks the he_ActiveActions pointer list (at most 0x100 entries, up to he_MaxActiveEventIndex) and, for each record whose kind is below 0xa7, first lets he_CancelInvalidBuildingAction cancel it and then calls the run handler registered for its kind in he_EventDispatchHandlers. Unlike he_RunDueActions it does not test the record's due time.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-queued-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Active action list dispatch (he_RunQueuedActions)](../../svg/actions/action-queued-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Scan entry i" as s1
    state "Loop test" as s2
    [*] --> s0
    s0 --> s2: frame
    s2 --> s1: [i ≤ max_index && i ＜ 0x100]
    s2 --> s0: [!(i ≤ max_index && i ＜ 0x100)]
    s1 --> s2: next [slot_used && kind ＜ 0xa7]
    s1 --> s2: next [!(slot_used && kind ＜ 0xa7)]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | Between frames. Nothing is dispatched until the frame loop calls again. |  |
| Scan entry i |  | normal | The loop looks at one entry of the active action list and decides whether its handler runs. |  |
| Loop test |  | choice | Loop condition: continue while the index is within the used part of the list and below 256. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | frame |  | Loop test | A new frame starts a fresh pass over the active action list. | `i = 0`<br>`dispatched = 0` |  | `he_RunQueuedActions.c:14` |
| 1 | Loop test | automatic | `i <= max_index && i < 0x100` | Scan entry i | There are more entries to look at in this frame. |  |  | `he_RunQueuedActions.c:14` |
| 2 | Loop test | automatic | `!(i <= max_index && i < 0x100)` | Idle | All used entries have been visited; the pass ends until the next frame. |  |  | `he_RunQueuedActions.c:14` |
| 3 | Scan entry i | next | `slot_used && kind < 0xa7` | Loop test | The action gets its step for this frame, after a check that its owner still exists. he_CancelInvalidBuildingAction may write -2 into action_state, then the kind's run handler is called with the record. | `dispatched++`<br>`i++` | `he_CancelInvalidBuildingAction` `he_EventDispatchHandlers[kind]` | `he_RunQueuedActions.c:18` |
| 4 | Scan entry i | next | `!(slot_used && kind < 0xa7)` | Loop test | Empty entry or kind out of range: skipped. | `i++` |  | `he_RunQueuedActions.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | he_RunQueuedActions() | Call from main_RunFrameLoop (main_RunFrameLoop.c:329), made only when the frame flags have bit 0 set and main_ExitGameLoopFlag is 0. |
| `next` | next list entry | One loop iteration. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `max_index` | input | int | 3 | -1..255 | he_MaxActiveEventIndex. |
| `slot_used` | input | bool | 1 |  | he_ActiveActions[i] is not null. |
| `kind` | input | int | 4 | 0..255 | First byte of the record (action kind). |
| `i` | internal | int | 0 | 0..256 | Position in the active action list during this frame's pass. At most 0x100 entries are visited. |
| `dispatched` | output | int | 0 |  | Handlers called in this pass. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunQueuedActions` | C source | RELOC | GOLDTL `0x00546d90` | [`he_RunQueuedActions.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunQueuedActions.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- he_ActiveActions is filled by he_CreateEventFromRequest (he_CreateEventFromRequest.c:93) and cleared by he_FreeAction (he_FreeAction.c:51); both belong to other machines of this slice.
- The file carries only the GOLDDETL address annotation; functions.tsv lists GOLD 0x0053f050, GOLDDETL 0x0052d410 and GOLDTL 0x00546d90, all 71 bytes, status RELOC.
