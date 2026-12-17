# Wait action (kind 59)

Generated from [`data/characters/ch-wait-action.json`](../../data/characters/ch-wait-action.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 59 (0x3b). The first call stores gm_GameTicks in the entry, later calls remove the entry once the duration parameter has passed or the entry was cancelled.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-wait-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Wait action (kind 59)](../../svg/characters/ch-wait-action.svg)

```mermaid
stateDiagram-v2
    state "New entry (call counter 0)" as s0
    state "Waiting" as s1
    state "Entry removed" as s2
    [*] --> s0
    s0 --> s2: tick [cancel]
    s0 --> s1: tick
    s1 --> s2: tick [elapsed || cancel]
    s1 --> s1: tick
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New entry (call counter 0) | `zustand 0` | initial | The wait was queued and its start time is not stored yet. |  |
| Waiting |  | normal | The character does nothing until the wait time has passed. |  |
| Entry removed |  | final | The wait is over and the action left the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | New entry (call counter 0) | tick | `cancel` | Entry removed | The wait was cancelled before it started. |  | `ch_RemoveQueueEntry` | `ch_UpdateWait.c:14` |
| 1 | New entry (call counter 0) | tick |  | Waiting | The wait starts and remembers the current game time. |  |  | `ch_UpdateWait.c:11` |
| 2 | Waiting | tick | `elapsed \|\| cancel` | Entry removed | The wait time has passed or the wait was cancelled, so the next action can run. |  | `ch_RemoveQueueEntry` | `ch_UpdateWait.c:13` |
| 3 | Waiting | tick |  | Waiting | The wait time has not passed yet. |  |  | `ch_UpdateWait.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ch_UpdateWait() | The per frame run of this action while it is the head of the character's queue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | bool | 0 |  | gm_GameTicks is greater than start (+0x34) plus duration (+0x30). |
| `cancel` | input | bool | 0 |  | cancel_requested byte (+0x190). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_UpdateWait` | C source | RELOC | GOLDTL `0x0040bd80` | [`ch_UpdateWait.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateWait.c) |

## Notes

- The comparison is unsigned and strict, so a duration of 0 still waits one tick.
- ch_UpdateFade inserts this action with a duration of 0x4b (75) ticks.
