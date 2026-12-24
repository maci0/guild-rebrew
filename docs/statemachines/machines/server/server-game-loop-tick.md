# Server game loop pass (sync and clock)

Generated from [`data/server/server-game-loop-tick.json`](../../data/server/server-game-loop-tick.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md)

One pass of the server game loop. It forwards held sync commands once every connected slot has one, starts the clock when every slot reported ready, advances the game clock by one minute per tick interval, sends the clock to all clients, ends the round at hour 23 and then moves network data and executes queued commands.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-game-loop-tick)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 8 | 19 | `srv_AllPlayersSynced, srv_NextSimulationTickTime` |

Reviewed: a second reader compared every transition with the code.

![Server game loop pass (sync and clock)](../../svg/server/server-game-loop-tick.svg)

```mermaid
stateDiagram-v2
    state "Waiting for all players" as s0
    state "Clock running" as s1
    state "Held sync commands" as s2
    state "Tick due?" as s3
    state "Advance clock" as s4
    state "Network and commands" as s5
    state "Returned" as s6
    state "cleanup_and_exit" as s7
    [*] --> s0
    s0 --> s6: pass [shutdown]
    s1 --> s6: pass [shutdown]
    s0 --> s2: pass
    s1 --> s2: pass
    s2 --> s3: [any_sync_held && !all_sync_held]
    s2 --> s7: [any_sync_held && !put_ok]
    s2 --> s3: [any_sync_held]
    s2 --> s3
    s3 --> s5: [!synced && hold]
    s3 --> s5: [!synced && !all_ready]
    s3 --> s4: [!synced]
    s3 --> s5: [hold || next_tick ＞ now]
    s3 --> s4
    s4 --> s7: [!put_ok]
    s4 --> s5: [hour ≥ 0x17]
    s4 --> s5
    s5 --> s7: [io_fail]
    s5 --> s1: [synced]
    s5 --> s0
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for all players | `0` | initial | The game time stands still until every player is ready for the new round. srv_AllPlayersSynced is 0. |  |
| Clock running | `1` | normal | The day goes on for all players. srv_AllPlayersSynced is 1. |  |
| Held sync commands |  | choice | The server looks at which clients have reached a common sync point. |  |
| Tick due? |  | choice | The server decides whether the game clock may move in this pass. |  |
| Advance clock |  | choice | One more minute passes in the game, and every player is told the new time. Calls sim_AdvanceGameClock(&gm_CurrentYear, 0, 1, 0), then sends command 0x1e with the 14 byte clock to every connected slot. Entry: `minutes++`. |  |
| Network and commands |  | choice | The server receives what the players did, sends out what is waiting and carries out the commands. Calls srv_LoadBuf, ProcessSendData and cm_ProcessCommandQueue. | [Server command queue processing](../commands/cm-server-process-command-queue.md) |
| Returned |  | final | The server has followed the request to stop and the game loop is over. srv_ShutdownRequested was cleared. |  |
| cleanup_and_exit |  | final | A command could not be queued or a client connection failed, which ends the server thread. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for all players | pass | `shutdown` | Returned | The host game asked the server to stop, and the thread ends. |  |  | `ServerMainThread:423` |
| 1 | Clock running | pass | `shutdown` | Returned | The host game asked the server to stop, and the thread ends. |  |  | `ServerMainThread:423` |
| 2 | Waiting for all players | pass |  | Held sync commands | A new pass starts while the clock is stopped. |  |  | `ServerMainThread:432` |
| 3 | Clock running | pass |  | Held sync commands | A new pass starts while the clock runs. |  |  | `ServerMainThread:432` |
| 4 | Held sync commands | automatic | `any_sync_held && !all_sync_held` | Tick due? | Only some clients have reached the sync point, so the clock is held until the rest arrive. | `hold = 1` |  | `ServerMainThread:448` |
| 5 | Held sync commands | automatic | `any_sync_held && !put_ok` | cleanup_and_exit | A held sync command could not be returned to its client. |  |  | `ServerMainThread:461` |
| 6 | Held sync commands | automatic | `any_sync_held` | Tick due? | Log "Usefull Sync". Flag 0x40 is cleared and the command stored at slot + 0x264154 is queued back to its own slot. | `hold = 0`<br>`forwards++`<br>`any_sync_held = 0`<br>`all_sync_held = 0` | `srv_PutConnSCommand` | `ServerMainThread:458` |
| 7 | Held sync commands | automatic |  | Tick due? | No client waits at a sync point. | `hold = 0` |  | `ServerMainThread:442` |
| 8 | Tick due? | automatic | `!synced && hold` | Network and commands | The clock stays stopped while some clients still wait at a sync point. |  |  | `ServerMainThread:470` |
| 9 | Tick due? | automatic | `!synced && !all_ready` | Network and commands | The clock stays stopped until every client reported ready for the round. |  |  | `ServerMainThread:483` |
| 10 | Tick due? | automatic | `!synced` | Advance clock | Flag 0x20 is cleared on every connected slot. | `synced = 1`<br>`all_ready = 0`<br>`next_tick = now` |  | `ServerMainThread:487` |
| 11 | Tick due? | automatic | `hold \|\| next_tick > now` | Network and commands | It is not yet time for the next game minute, or clients wait at a sync point. |  |  | `ServerMainThread:496` |
| 12 | Tick due? | automatic |  | Advance clock | The tick interval has passed and one game minute goes by. |  |  | `ServerMainThread:500` |
| 13 | Advance clock | automatic | `!put_ok` | cleanup_and_exit | The new clock time could not be queued to a client. |  |  | `ServerMainThread:520` |
| 14 | Advance clock | automatic | `hour >= 0x17` | Network and commands | Round end. Every connected slot gets command 0x20 sub 2. The dword at +0x11 is 1 for the first connected slot and 0 for the others. gm_CurrentYear is incremented and sim_SetSyncParams(&gm_CurrentYear, 6, 0, 0) sets the hour word to 6. | `synced = 0`<br>`year++`<br>`next_tick += tick_ms` | `srv_PutConnSCommand` `sim_SetSyncParams` | `ServerMainThread:527` |
| 15 | Advance clock | automatic |  | Network and commands | A normal minute within the day. The next tick is scheduled. | `next_tick += tick_ms` |  | `ServerMainThread:557` |
| 16 | Network and commands | automatic | `io_fail` | cleanup_and_exit | Network transfer or command execution failed. |  | `srv_LoadBuf` `ProcessSendData` `cm_ProcessCommandQueue` | `ServerMainThread:560` |
| 17 | Network and commands | automatic | `synced` | Clock running | The pass ends with the clock running. |  | `srv_LoadBuf` `ProcessSendData` `cm_ProcessCommandQueue` | `ServerMainThread:580` |
| 18 | Network and commands | automatic |  | Waiting for all players | The pass ends with the clock stopped until all clients are ready. |  | `srv_LoadBuf` `ProcessSendData` `cm_ProcessCommandQueue` | `ServerMainThread:580` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | Game loop pass | After Sleep(0x1e). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `shutdown` | input | bool | 0 |  | srv_ShutdownRequested. |
| `any_sync_held` | input | bool | 0 |  | At least one connected slot has flag 0x40. |
| `all_sync_held` | input | bool | 0 |  | Every connected slot has flag 0x40. |
| `all_ready` | input | bool | 0 |  | Every connected slot has flag 0x20. |
| `now` | input | int | 0 |  | GetTickCount() in ms. |
| `hour` | input | int | 6 | 0..23 | Low word of gm_CurrentHour after the advance. |
| `tick_ms` | input | int | 770 |  | cm_SimulationTickIntervalMs. System message 0x12 selects it from cm_GameSpeedTickMs. |
| `put_ok` | input | bool | 1 |  | srv_PutConnSCommand did not return -1. |
| `io_fail` | input | bool | 0 |  | srv_LoadBuf, ProcessSendData or cm_ProcessCommandQueue returned -1. |
| `hold` | internal | bool | 0 |  | Local phase_complete: some but not all slots hold a sync command. |
| `synced` | internal | bool | 0 |  | srv_AllPlayersSynced. |
| `next_tick` | internal | int | 0 |  | srv_NextSimulationTickTime. |
| `minutes` | output | int | 0 |  | Clock advances since the start. |
| `year` | output | int | 0 |  | Increments of gm_CurrentYear. |
| `forwards` | output | int | 0 |  | Passes that sent held sync commands back. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `sim_AdvanceGameClock` | C source | EXACT | SERVER `0x100155c0` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `sim_SetSyncParams` | C source | EXACT | SERVER `0x10015690` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `cm_ExSysMessage` | C source | RELOC | SERVER `0x1000efb0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Flag 0x20 is set by system message sub command 1 and flag 0x40 by sub command 0xe (SERVER.cm_ExSysMessage:5, SERVER.cm_ExSysMessage:9).
- The tick time comparison is unsigned in the code. The simulator compares signed 32 bit values.
- After a round end srv_AllPlayersSynced is 0 again, so the next round starts only when every slot sent system message 1 again.
- The client reads the dword of command 0x20 sub 2 to set bit 8 or bit 0x10 of nt_NetSyncFlags (cm_ExSysMessage:40). See ls-net-sync-flags in the loadsave slice.
- SERVERDE sleeps 15 ms per pass.
