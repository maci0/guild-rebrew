# Objekt Reparatur (object repair) action

Generated from [`data/actions/action-objekt-reparatur.json`](../../data/actions/action-objekt-reparatur.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x10. Repairs one object in steps: while the object's condition byte (+0x12) is below the target in f_b4 it adds condition in proportion to the elapsed minutes and reschedules; then it writes the target condition, clears the object's busy bit 0x20 (field 0x13) and frees itself. Kind 0x10 is HE_REPARATUR (repair) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-objekt-reparatur)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 9 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Objekt Reparatur (object repair) action](../../svg/actions/action-objekt-reparatur.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Repairing" as s1
    state "1 Finish" as s2
    state "-1 / -2 Cancelled" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s4: start [object_found && already_busy]
    s0 --> s1: start
    s1 --> s4: tick [!object_found]
    s1 --> s1: tick [condition ＜ target]
    s1 --> s2: tick [condition ≥ target]
    s2 --> s4: tick
    s3 --> s4: tick
    s1 --> s3: cancel
    s2 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | A repair of one object has been ordered but not started yet. |  |
| 0 Repairing | `0` | normal | Each tick: gm_ChangeObjektZustand(id, elapsed minutes / f_b8), next tick in 2 * f_b8 minutes. |  |
| 1 Finish | `1` | normal | The object has reached the planned condition. The next tick reports the repair and releases the object. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The repair is finished or was dropped. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `object_found && already_busy` | Freed | The object is already under repair. |  | `gm_ResolveEntityById` `he_FreeAction` | `he_StartReparatur.c:36` |
| 1 | Created | start |  | 0 Repairing | The repair begins and the object is reserved for it. The busy bit and the target condition are set (the simulator uses 10 for f_b0). End time +0xc0 = start + f_b8 * f_b0 minutes. | `busy_bit = object_found`<br>`target = min(condition + 10, 100)` | `gm_AddTime` `gm_ResolveEntityById` `cm_RequestChangeBits` | `he_StartReparatur.c:14` |
| 2 | 0 Repairing | tick | `!object_found` | Freed | The object being repaired no longer exists, so the repair is dropped. |  | `gm_QueryEntities` `he_FreeAction` | `he_RunObjektReparatur.c:42` |
| 3 | 0 Repairing | tick | `condition < target` | 0 Repairing | The repair goes on: the object's condition improves by the time worked since the last tick. |  | `gm_GetElapsedMinutes` `gm_ChangeObjektZustand` `gm_AddTime` | `he_RunObjektReparatur.c:46` |
| 4 | 0 Repairing | tick | `condition >= target` | 1 Finish | The object has reached the planned condition, so the work stops and the repair is wrapped up next. |  |  | `he_RunObjektReparatur.c:51` |
| 5 | 1 Finish | tick |  | Freed | The repair is finished: the object has its planned condition and can be used again. Byte +0xb4 is written as the condition and the busy bit 0x20 cleared. If f_d8 is set the house is told with text 0x1c49. | `message_sent = notify`<br>`busy_bit = 0` | `gm_ResolveEntityById` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestChangeBits` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `he_FreeAction` | `he_RunObjektReparatur.c:95` |
| 6 | -1 / -2 Cancelled | tick |  | Freed | The repair was called off, so the object can be used again with the condition it has reached. The busy bit is cleared if the object still exists. | `busy_bit = 0` | `gm_ResolveEntityById` `cm_RequestChangeBits` `he_FreeAction` | `he_RunObjektReparatur.c:103` |
| 7 | 0 Repairing | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunObjektReparatur.c:97` |
| 8 | 1 Finish | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunObjektReparatur.c:97` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartReparatur(action) | The start handler registered for this action kind runs once when the record is created. |
| `tick` | he_RunObjektReparatur(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `object_found` | input | bool | 1 |  | The object named by +0xac resolves (gm_ResolveEntityById in the start handler, gm_QueryEntities(0, 2, 7, 1, id) in state 0). |
| `already_busy` | input | bool | 0 |  | Start handler: bit 0x20 of the object's byte +0x13 is already set. |
| `condition` | input | int | 50 | 0..100 | Object condition byte +0x12. |
| `target` | internal | int | 100 | 0..100 | f_b4: min(condition at start + f_b0, 100). |
| `notify` | input | bool | 1 |  | f_d8 is nonzero: send the completion message. |
| `busy_bit` | output | bool | 0 |  | Bit 0x20 of object field 0x13, as last requested through cm_RequestChangeBits. |
| `message_sent` | output | bool | 0 |  | he_MessageBoxQuickjump with text 0x1c49 and sound _NACHRICHTEN_HS_55. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunObjektReparatur` | C source | RELOC | GOLDTL `0x0055f300` | [`he_RunObjektReparatur.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunObjektReparatur.c) |
| `he_StartReparatur` | C source | RELOC | GOLDTL `0x0055f1f0` | [`he_StartReparatur.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartReparatur.c) |

## Notes

- he_StartReparatur dereferences the object pointer for the target computation even when the lookup failed (C body, status RELOC).
- State 1 does not check the result of gm_ResolveEntityById.
- The start handler lives in he_StartReparatur.c and is registered for kind 0x10 in he_RegisterActionHandlers.c.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- he_RunObjektReparatur: GOLD 0x00557120, GOLDDE 0x00556ed0, GOLDTL 0x0055f300 and GOLDDETL 0x00545510, 656 bytes each.
