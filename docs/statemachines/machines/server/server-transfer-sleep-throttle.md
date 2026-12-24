# Transfer loop sleep throttle (German server)

Generated from [`data/server/server-transfer-sleep-throttle.json`](../../data/server/server-transfer-sleep-throttle.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md) / [Savegame relay to one client](server-save-relay.md)

In server_de.dll the receive, send and allocation loops call Sleep(15) only when a pass counter is a multiple of 16. The English server.dll sleeps 30 ms on every pass and has no counter.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-transfer-sleep-throttle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `sleep_count (local of ServerMainThread, SERVERDE only)` |

Reviewed: a second reader compared every transition with the code.

![Transfer loop sleep throttle (German server)](../../svg/server/server-transfer-sleep-throttle.svg)

```mermaid
stateDiagram-v2
    state "Pass with sleep" as s0
    state "Pass without sleep" as s1
    [*] --> s0
    s0 --> s0: pass [count % 0x10 == 0]
    s0 --> s1: pass
    s1 --> s0: pass [count % 0x10 == 0]
    s1 --> s1: pass
    s0 --> s0: reset
    s1 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Pass with sleep |  | initial | The loop paused 15 ms in this pass. |  |
| Pass without sleep |  | normal | The loop ran this pass without a pause to move data faster. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Pass with sleep | pass | `count % 0x10 == 0` | Pass with sleep | Every sixteenth pass the loop pauses. | `count++`<br>`sleeps++` |  | `SERVERDE.SRV_TRANSFER_SLEEP:2` |
| 1 | Pass with sleep | pass |  | Pass without sleep | The other fifteen passes run without a pause. | `count++` |  | `SERVERDE.SRV_TRANSFER_SLEEP:2` |
| 2 | Pass without sleep | pass | `count % 0x10 == 0` | Pass with sleep | Every sixteenth pass the loop pauses. | `count++`<br>`sleeps++` |  | `SERVERDE.SRV_TRANSFER_SLEEP:2` |
| 3 | Pass without sleep | pass |  | Pass without sleep | The other fifteen passes run without a pause. | `count++` |  | `SERVERDE.SRV_TRANSFER_SLEEP:2` |
| 4 | Pass with sleep | reset |  | Pass with sleep | A new transfer phase starts counting from zero. | `count = 0` |  | `ServerMainThread:253` |
| 5 | Pass without sleep | reset |  | Pass with sleep | A new transfer phase starts counting from zero. | `count = 0` |  | `ServerMainThread:253` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | Transfer loop pass | One pass of a transfer loop ends. |
| `reset` | sleep_count = 0 | Before the receive loop and again after srv_RecvGame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 |  | sleep_count. |
| `sleeps` | output | int | 0 |  | Sleep(15) calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ServerMainThread` | C source | EXACT | SERVERDE `0x10008d20` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- The counter is not reset between the send loop and the allocation loop.
- English server.dll: SRV_TRANSFER_SLEEP is Sleep(0x1e) (SRV_TRANSFER_SLEEP:1).
