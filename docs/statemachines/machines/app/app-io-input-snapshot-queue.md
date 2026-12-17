# Queued mouse snapshots

Generated from [`data/app/app-io-input-snapshot-queue.json`](../../data/app/app-io-input-snapshot-queue.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Per-frame input polling order](app-io-input-frame-poll.md)

A table of 32 mouse state records (0x4c bytes each, base 0x14ce980, pending flag at +0x48). io_UpdateMouseClickState appends a copy of the device-side state whenever a button, click, drag or wheel field differs from the last published copy. io_PopQueuedInputState hands the oldest record to the game once per frame. New records go behind the highest pending slot and slot 0 is never written, so at most 31 records wait.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-input-snapshot-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Queued mouse snapshots](../../svg/app/app-io-input-snapshot-queue.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "Snapshots waiting" as s1
    state "Slot 31 pending" as s2
    state "After pop" as s3
    [*] --> s0
    s0 --> s0: publish [!changed]
    s0 --> s1: publish
    s1 --> s1: publish [!changed]
    s1 --> s2: publish [hi == 30]
    s1 --> s1: publish
    s2 --> s2: publish [changed]
    s2 --> s2: publish
    s0 --> s0: pop
    s1 --> s3: pop
    s2 --> s3: pop
    s3 --> s0: [lo ＞ hi]
    s3 --> s2: [hi == 31]
    s3 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty |  | initial | No snapshot waits. A frame that pops now keeps the previous button levels with the one-frame edges cleared. |  |
| Snapshots waiting |  | normal | One or more mouse states wait to be shown to the game, one per frame. |  |
| Slot 31 pending |  | normal | The last slot is in use. Further changes are not queued until the queue has drained completely. |  |
| After pop |  | choice | Checks whether the popped record was the last pending one. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty | publish | `!changed` | Empty | Nothing the game cares about changed, so nothing is queued. The last published copy is still refreshed. |  |  | `0x00411f16` |
| 1 | Empty | publish |  | Snapshots waiting | First change: with no pending slot the code stores into slot 1. | `lo = 1`<br>`hi = 1` |  | `0x00411f7e` |
| 2 | Snapshots waiting | publish | `!changed` | Snapshots waiting | Nothing changed, so nothing is queued. |  |  | `0x00411f16` |
| 3 | Snapshots waiting | publish | `hi == 30` | Slot 31 pending | The change takes the last slot. | `hi = 31` |  | `0x00411f42` |
| 4 | Snapshots waiting | publish |  | Snapshots waiting | The change is stored behind the newest waiting record. | `hi++` |  | `0x00411f42` |
| 5 | Slot 31 pending | publish | `changed` | Slot 31 pending | The queue is full; this mouse state is lost to the game. | `dropped++` |  | `0x00411f25` |
| 6 | Slot 31 pending | publish |  | Slot 31 pending | Nothing changed, so nothing is queued. |  |  | `0x00411f16` |
| 7 | Empty | pop |  | Empty | No snapshot: the frame only gets its click, press and release edges cleared. |  | `io_PollKeyboardInput` | `client_state.c:103` |
| 8 | Snapshots waiting | pop |  | After pop | The oldest record is copied into the published mouse state and its pending flag is cleared. | `delivered++`<br>`lo++` | `io_PollKeyboardInput` | `client_state.c:78` |
| 9 | Slot 31 pending | pop |  | After pop | The oldest record is delivered. Slot 31 stays pending, so the queue still refuses new records. | `delivered++`<br>`lo++` | `io_PollKeyboardInput` | `client_state.c:78` |
| 10 | After pop | automatic | `lo > hi` | Empty | The game has seen every waiting mouse state; that was the last record. | `lo = 0`<br>`hi = 0` |  | `client_state.c:98` |
| 11 | After pop | automatic | `hi == 31` | Slot 31 pending | Slot 31 still waits, so the queue counts as full and new mouse changes are not recorded yet. |  |  | `client_state.c:98` |
| 12 | After pop | automatic |  | Snapshots waiting | More records wait for later frames. |  |  | `client_state.c:98` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `publish` | io_UpdateMouseClickState ends | The click detector finished an update and offers the resulting mouse state to the queue. |
| `pop` | io_PopQueuedInputState | The frame loop takes the oldest queued mouse state and makes it the one the game reads. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `changed` | input | bool | 1 |  | One of the twelve compared fields differs from the last published state at 0x14cf900. |
| `lo` | internal | int | 0 | 0..31 | Lowest pending slot, 0 when empty. |
| `hi` | internal | int | 0 | 0..31 | Highest pending slot, 0 when empty. |
| `dropped` | output | int | 0 |  | State changes that found slot 31 pending and were not queued. |
| `delivered` | output | int | 0 |  | Snapshots handed to a frame. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_UpdateMouseClickState` | native disassembly | RELOC | GOLDTL `0x00411b80` | [`io_UpdateMouseClickState.c`](../../../../src/Develop/DieGildeAddOn/game/io_UpdateMouseClickState.c) |
| `io_PopQueuedInputState` | C source | RELOC | GOLDTL `0x00412630` | [`client_state.c`](../../../../src/Develop/DieGildeAddOn/game/client_state.c) |
| `io_PollInputSnapshots` | C source | UNKNOWN | GOLD `0x00411440` | [`io_PollInputSnapshots.c`](../../../../src/Develop/DieGildeAddOn/game/io_PollInputSnapshots.c) |

## Notes

- The append logic was read from the GoldTL bytes of io_UpdateMouseClickState (SIZE_MISMATCH), 0x411e7e to 0x411f80. It scans pending flags from slot 31 down, stores into the slot after the first pending one found, and into slot 1 when none is pending.
- The compared fields are state indices 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16 and 17 (left released, held, drag, double click; right released, held, drag; middle released, held, drag; wheel up and down). Cursor movement alone queues nothing.
- io_PopQueuedInputState copies indices 3 to 17 and the three shorts at +6, +8 and +10 (movement deltas). The cursor position is taken from the polled state only when CursorOsBypass is set.
- Gold's io_PollInputSnapshots (0x411440) is the same pop on Gold addresses (table at 0x1467440).
- If io_InputSuspended (0x6b5c90) is nonzero io_UpdateMouseClickState returns at once and nothing is queued or published.
