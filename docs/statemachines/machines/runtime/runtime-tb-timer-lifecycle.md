# Time base timer lifecycle

Generated from [`data/runtime/runtime-tb-timer-lifecycle.json`](../../data/runtime/runtime-tb-timer-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md)

The time base is a Windows multimedia timer. tb_StartTimer raises the timer resolution, arms a periodic or one-shot event that calls tb_TimerCallback and seeds the random generator. tb_ShutdownTimer kills the event and restores the resolution.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-tb-timer-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 6 | `tb_TimerId` |

Reviewed: a second reader compared every transition with the code.

![Time base timer lifecycle](../../svg/runtime/runtime-tb-timer-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No timer event" as s0
    state "Timer event armed" as s1
    [*] --> s0
    s0 --> s0: start [delay ＜ min_period]
    s0 --> s0: start [!set_event_ok]
    s0 --> s1: start
    s1 --> s0: shutdown [kill_ok]
    s1 --> s1: shutdown
    s0 --> s0: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No timer event | `tb_TimerId == 0` | initial | The game clock is not running. Game ticks do not advance and no timed callback is called. |  |
| Timer event armed | `tb_TimerId != 0` | normal | Each expiry runs tb_TimerCallback. | [Time base tick](runtime-tb-timer-tick.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No timer event | start | `delay < min_period` | No timer event | The resolution was already raised to min_period + 5. | `ret = 0` | `timeGetDevCaps` `timeBeginPeriod` | `tb_StartTimer.c:23` |
| 1 | No timer event | start | `!set_event_ok` | No timer event | Windows refused to create the timer event. The game would run without a clock. | `ret = 0` | `timeGetDevCaps` `timeBeginPeriod` `timeSetEvent` | `tb_StartTimer.c:34` |
| 2 | No timer event | start |  | Timer event armed | The game clock starts to tick and the random numbers get a new start value. Stores delay and the one-shot flag, arms the event with resolution min_period + 5 and type 0 (one-shot) or 1 (periodic), then calls srand(timeGetTime()). | `ret = 1` | `timeGetDevCaps` `timeBeginPeriod` `timeSetEvent` `timeGetTime` `srand` | `tb_StartTimer.c:29` |
| 3 | Timer event armed | shutdown | `kill_ok` | No timer event | The id is overwritten with the 0 result of timeKillEvent. |  | `timeKillEvent` `timeEndPeriod` | `tb_ShutdownTimer.c:14` |
| 4 | Timer event armed | shutdown |  | Timer event armed | timeKillEvent failed. The id is kept and timeEndPeriod still runs. |  | `timeKillEvent` `timeEndPeriod` | `tb_ShutdownTimer.c:17` |
| 5 | No timer event | shutdown |  | No timer event | Shutdown without a running clock only restores the Windows timer resolution. |  | `timeEndPeriod` | `tb_ShutdownTimer.c:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | tb_StartTimer(delay, oneshot) | Client start asks for a 14 ms periodic clock. |
| `shutdown` | tb_ShutdownTimer() | Client exit stops the clock before the other services are torn down. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `delay` | input | int | 14 | 0.. | Period in ms. The client passes 0xe. |
| `min_period` | input | int | 1 |  | tb_TimeCaps[0], the smallest period the device supports. |
| `oneshot` | input | bool | 0 |  | Second argument. The client passes 0 (periodic). |
| `set_event_ok` | input | bool | 1 |  | timeSetEvent returns a nonzero id. |
| `kill_ok` | input | bool | 1 |  | timeKillEvent returns 0. |
| `ret` | output | int | 0 |  | Return value of tb_StartTimer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `tb_StartTimer` | C source | RELOC | GOLDTL `0x0042dde0` | [`tb_StartTimer.c`](../../../../src/Develop/Units/m_alloc/tb_StartTimer.c) |
| `tb_ShutdownTimer` | C source | RELOC | GOLDTL `0x0042de60` | [`tb_ShutdownTimer.c`](../../../../src/Develop/Units/m_alloc/tb_ShutdownTimer.c) |

## Sub-machines

- [Time base tick](runtime-tb-timer-tick.md): One run of the multimedia timer callback. A busy flag drops overlapping ticks. A tick always counts the raw timer ticks. Unless the time base is paused it runs the registered callbacks, advances the animation and half rate counters and advances the game tick, which in slow motion happens only on every 20th tick.

## Notes

- tb_StartTimer has no guard against a second start. It would arm another event and overwrite the id.
- In one-shot mode tb_TimerCallback arms the next event itself and stores the new id in tb_TimerId (tb_TimerCallback.c:71). If timeSetEvent fails there the id becomes 0 and the clock stops; the client starts the timer periodic (main_InitRuntime.c:34), so this path is not used.
- tb_StartTimer.c carries only a GOLDDETL address annotation. functions.tsv lists the GOLDTL copy at 0x0042dde0 with status RELOC.
