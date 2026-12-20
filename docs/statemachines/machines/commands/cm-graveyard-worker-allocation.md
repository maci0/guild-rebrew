# Graveyard worker allocation result

Generated from [`data/commands/cm-graveyard-worker-allocation.json`](../../data/commands/cm-graveyard-worker-allocation.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md) / [Command ids 0x60 to 0x69](cm-command-dispatch-60-69.md)

GoldTL command 0x62 calls the graveyard worker allocator and interprets its return value. It recognizes 0xffff as failure, while negative allocator errors fall through as successful slot indices.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-graveyard-worker-allocation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Graveyard worker allocation result](../../svg/commands/cm-graveyard-worker-allocation.svg)

```mermaid
stateDiagram-v2
    state "Hire request" as s0
    state "Check allocator result" as s1
    state "Failure reported" as s2
    state "Success reported" as s3
    state "Error reported as success" as s4
    [*] --> s0
    s0 --> s1: execute
    s1 --> s2: [allocation == 1]
    s1 --> s4: [allocation == 2 && has_result]
    s1 --> s4: [allocation == 2 && !has_result]
    s1 --> s3: [allocation == 0]
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Hire request |  | initial | The handler prepares the random seed and asks the allocator to create the worker. |  |
| Check allocator result |  | choice | The allocator has returned a slot or an error. |  |
| Failure reported |  | final | The allocator returned 0xffff and the command returns -1. |  |
| Success reported |  | final | The command returns success, with a valid worker pointer if requested. |  |
| Error reported as success |  | final | No worker was allocated, but the command returns success. A requested result pointer lies before the person table. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Hire request | execute |  | Check allocator result | The handler seeds the random generator and requests a worker. |  | `srv_SeedRandom` `gv_ExAllocGraveyardWorker` | `0x004cdad2` |
| 1 | Check allocator result | automatic | `allocation == 1` | Failure reported | Only the special 0xffff value is rejected. | `reported = 1` |  | `0x004cdae0` |
| 2 | Check allocator result | automatic | `allocation == 2 && has_result` | Error reported as success | A negative error is multiplied by the slot stride and returned as a pointer before the table. | `reported = 3` |  | `0x004cdaf1` |
| 3 | Check allocator result | automatic | `allocation == 2 && !has_result` | Error reported as success | Without a result buffer, the same error still returns success. | `reported = 2` |  | `0x004cdb0b` |
| 4 | Check allocator result | automatic | `allocation == 0` | Success reported | A valid slot is reported as a successful hire. | `reported = 2` |  | `0x004cdb01` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `execute` | Execute command 0x62 | The client processes a request to create a graveyard worker. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `allocation` | input | int | 0 | 0 = worker allocated, 1 = allocator returned 0xffff, 2 = allocator returned a negative error | The allocator's result: a valid person slot, the special 0xffff failure value, or a negative validation error. |
| `has_result` | input | bool | 1 |  | The caller supplied a result buffer for the worker pointer and status. |
| `reported` | output | int | 0 | 0 = not reported, 1 = failure, 2 = success, 3 = success with invalid pointer | The command's reported outcome; a negative error yields an invalid pointer only when a result buffer is present. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExAllocGraveyardWorker` | native disassembly | RELOC | GOLDTL `0x004cda90` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `gv_ExAllocGraveyardWorker` | native disassembly | NEAR_MATCHING | GOLDTL `0x004f3310` | [`friedhof_logic.c`](../../../../src/Develop/DieGildeAddOn/game/friedhof_logic.c) |

## Notes

- The GoldTL allocator returns -6, -1, -2, -3 or -4 for validation failures, and 0xffff for selected allocation failures. The handler compares the full 32-bit result with 0xffff (0x004cdae0).
- This diagram covers the client handler. A separate server handler also tests only 0xffff.
