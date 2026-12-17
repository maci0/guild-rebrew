# Starting figures and bonus distribution

Generated from [`data/commands/cm-distribute-starting-wares.json`](../../data/commands/cm-distribute-starting-wares.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Creates the starting figures of a new game in two command batches. Batch one allocates each figure and moves its starting credits. Batch two adjusts the five skill bytes of figures whose bonus choice is not the neutral one. Each batch is waited for through the completion window.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-distribute-starting-wares)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Starting figures and bonus distribution](../../svg/commands/cm-distribute-starting-wares.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Batch 1 queued∶ figures and credits" as s1
    state "Waiting for batch 1" as s2
    state "Batch 2 queued∶ skill adjustments" as s3
    state "Waiting for batch 2" as s4
    state "Done" as s5
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: tick
    s2 --> s2: tick [!done]
    s2 --> s3: tick
    s3 --> s4: tick
    s4 --> s4: tick [!done]
    s4 --> s5: tick
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | A new game has not created its starting characters yet. |  |
| Batch 1 queued: figures and credits |  | normal | The starting characters are requested, each with starting money that depends on the chosen bonus. Per figure: cm_RequestAllocSpieler(5, ...) with a face drawn from the face list, then cm_RequestMoveCredits to placeholder -2 (the figure just created) of 500, 750, 1000, 20000 or 40000 units by bonus choice, plus 5000 to 9999 more when gm_BonusStartEnabled is set. |  |
| Waiting for batch 1 |  | normal | The game start pauses until the characters exist on the server. |  |
| Batch 2 queued: skill adjustments |  | normal | The chosen bonus is applied to the five skills of each character. Per figure whose choice is not 2: five one byte fields, each skill plus -31, -21, 0, 42 or 84, clamped to 0..252, sent as a SET_ATTRIBUTE packet. |  |
| Waiting for batch 2 |  | normal | The game start pauses until the skill changes have been applied. |  |
| Done |  | final | All starting characters exist with their money and skills. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | Batch 1 queued: figures and credits | The new game setup creates the starting characters. |  | `cm_BeginCommandSync` `cm_RequestAllocSpieler` `cm_RequestMoveCredits` `cm_EndCommandSync` | `cm_DistributeStartingWares.c:59` |
| 1 | Batch 1 queued: figures and credits | tick |  | Waiting for batch 1 | The first batch is out. Wait for it. |  |  | `cm_DistributeStartingWares.c:88` |
| 2 | Waiting for batch 1 | tick | `!done` | Waiting for batch 1 | Not all characters have been confirmed yet. Keep pumping the network. |  | `cm_FlushCommandQueue` `cm_PollCommandQueue` `cm_ExecCommand` | `cm_DistributeStartingWares.c:89` |
| 3 | Waiting for batch 1 | tick |  | Batch 2 queued: skill adjustments | All characters exist, so their records can be read and the skill changes sent. |  | `cm_BeginCommandSync` `cm_GetCommandResult` `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `cm_EndCommandSync` | `cm_DistributeStartingWares.c:93` |
| 4 | Batch 2 queued: skill adjustments | tick |  | Waiting for batch 2 | The second batch is out. Wait for it. |  |  | `cm_DistributeStartingWares.c:110` |
| 5 | Waiting for batch 2 | tick | `!done` | Waiting for batch 2 | Not all skill changes have been confirmed yet. |  | `cm_FlushCommandQueue` `cm_PollCommandQueue` `cm_ExecCommand` | `cm_DistributeStartingWares.c:111` |
| 6 | Waiting for batch 2 | tick |  | Done | Everything is confirmed. Game start continues. |  |  | `cm_DistributeStartingWares.c:115` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | cm_DistributeStartingWares(count, size, faces) | A new game creates its starting characters. |
| `tick` | one pass of the wait loop | One round of the wait loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 3 | 1..8 | Figures to create. |
| `done` | input | bool | 1 |  | cm_AreQueuedCommandsDone() != 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_DistributeStartingWares` | C source | RELOC | GOLDTL `0x00511900` | [`cm_DistributeStartingWares.c`](../../../../src/Develop/DieGildeAddOn/command/cm_DistributeStartingWares.c) |

## Notes

- The wait loops call cm_FlushCommandQueue, cm_PollCommandQueue and cm_ExecCommand (0x004c4b00, call sites 0x00511a6e and 0x00511b55). cm_ExecCommand runs the handlers of the received commands during the wait.
- The loop treats -1 (a failed command) the same as 1 and moves on.
