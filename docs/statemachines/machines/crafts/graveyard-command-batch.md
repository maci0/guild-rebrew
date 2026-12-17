# Graveyard upkeep command throttle

Generated from [`data/crafts/graveyard-command-batch.json`](../../data/crafts/graveyard-command-batch.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md)

The upkeep pass counts the commands it sends. Before handling a plot with 0x40 or more commands outstanding it waits until the last sent command has been executed, pumping the command queue itself, and then starts counting again.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/graveyard-command-batch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `locals n and handle of gv_UpdateGraveyardPlots` |

Reviewed: a second reader compared every transition with the code.

![Graveyard upkeep command throttle](../../svg/crafts/graveyard-command-batch.svg)

```mermaid
stateDiagram-v2
    state "Sending freely" as s0
    state "Waiting for the queue" as s1
    [*] --> s0
    s0 --> s0: send
    s0 --> s1: next-plot [n ≥ 0x40 && handle]
    s0 --> s0: next-plot
    s1 --> s1: pump [!last_done]
    s1 --> s0: pump
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Sending freely |  | initial | Fewer than 0x40 commands were sent since the last wait. |  |
| Waiting for the queue |  | normal | The pass blocks and runs cm_FlushCommandQueue, cm_PollCommandQueue and cm_ExecCommand until the last command reports a status. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Sending freely | send |  | Sending freely | A command was queued for a plot. Its handle replaces the remembered one. | `n++`<br>`handle = 1` |  | `0x004f4313` |
| 1 | Sending freely | next-plot | `n >= 0x40 && handle` | Waiting for the queue | 64 or more commands are outstanding. The pass stops to let the queue drain so it does not overflow. |  |  | `0x004f3f6b` |
| 2 | Sending freely | next-plot |  | Sending freely | The batch is not full yet. The next plot is handled at once. |  |  | `0x004f3f70` |
| 3 | Waiting for the queue | pump | `!last_done` | Waiting for the queue | The last command is still pending. The queue is flushed, polled and executed once more. |  | `cm_FlushCommandQueue` `cm_PollCommandQueue` `cm_ExecCommand` | `0x004f3f84` |
| 4 | Waiting for the queue | pump |  | Sending freely | The last command of the batch was executed. Counting restarts. | `n = 0`<br>`handle = 0`<br>`waits++` | `cm_GetCommandStatus` | `0x004f3f95` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `send` | a plot sends a command | Any of the decay, penalty, extend, release or message commands. |
| `next-plot` | loop top | The upkeep pass of the round moves on to the next grave plot. |
| `pump` | wait loop pass | One turn of waiting in which queued commands are carried out. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | internal | int | 0 | 0.. | Commands sent to the queue since the last wait. |
| `handle` | internal | bool | 0 |  | A command handle is remembered (not -1). |
| `last_done` | input | bool | 0 |  | cm_GetCommandStatus(handle) is nonzero. |
| `waits` | output | int | 0 |  | How often the update waited for the queue to empty. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gv_UpdateGraveyardPlots` | native disassembly | NEAR_MATCHING | GOLDTL `0x004f3ef0` | [`gv_UpdateGraveyardPlots.c`](../../../../src/Develop/DieGildeAddOn/game/gv_UpdateGraveyardPlots.c) |

## Notes

- Read from GOLDTL 0x004f3f6b to 0x004f3fa0.
- Not every send increments n in the C body (the free extension for the owner's own plot and the paid extension count differently). The simulator counts every send.
