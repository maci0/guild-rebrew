# Time base callback slot

Generated from [`data/runtime/runtime-tb-callback-slots.json`](../../data/runtime/runtime-tb-callback-slots.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Time base timer lifecycle](runtime-tb-timer-lifecycle.md) / [Time base tick](runtime-tb-timer-tick.md)

One of the 32 entries of tb_TimerCallbacks (funktion, periode, pausiert: function, period, paused). tb_OpenFunction fills the first empty entry, tb_CloseFunction clears it, tb_SetCallbackPaused toggles its pause flag and the timer tick calls it when the game tick is a multiple of its period.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-tb-callback-slots)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 16 | `tb_TimerCallbacks[i]` |

Reviewed: a second reader compared every transition with the code.

![Time base callback slot](../../svg/runtime/runtime-tb-callback-slots.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "Registered" as s1
    state "Registered, paused" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: open [table_full]
    s2 --> s1: open [table_full]
    s1 --> s0: close
    s2 --> s0: close
    s0 --> s0: close
    s1 --> s2: pause
    s2 --> s1: resume
    s2 --> s2: pause
    s1 --> s1: resume
    s0 --> s0: pause
    s0 --> s0: resume
    s1 --> s1: tick [(game_ticks % period) == 0]
    s1 --> s1: tick
    s2 --> s2: tick
    s0 --> s0: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty | `funktion == 0` | initial | The table entry is unused and can take a new timed routine. |  |
| Registered | `funktion != 0, pausiert == 0` | normal | A game routine is registered and is called on every game tick that is a multiple of its period. |  |
| Registered, paused | `funktion != 0, pausiert != 0` | normal | The routine stays registered but is skipped until it is resumed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty | open |  | Registered | First entry whose function is 0. Period stored, pause flag cleared. | `ret = 1` |  | `tb_OpenFunction.c:18` |
| 1 | Registered | open | `table_full` | Registered | With no empty entry the search index ends at 32, the error test i > 32 is false and entry 31 is overwritten. | `ret = 1` |  | `tb_OpenFunction.c:17` |
| 2 | Registered, paused | open | `table_full` | Registered | Same overflow case for a paused entry: the new routine replaces it and runs unpaused. | `ret = 1` |  | `tb_OpenFunction.c:20` |
| 3 | Registered | close |  | Empty | Only the function pointer is cleared. | `ret = 1` |  | `tb_CloseFunction.c:13` |
| 4 | Registered, paused | close |  | Empty | A paused routine is removed from the table. | `ret = 1` |  | `tb_CloseFunction.c:13` |
| 5 | Empty | close |  | Empty | The routine to stop was not registered, so nothing changes. | `ret = 0` |  | `tb_CloseFunction.c:17` |
| 6 | Registered | pause |  | Registered, paused | The owner suspends its routine without giving up the table entry. | `ret = 1` |  | `tb_SetCallbackPaused.c:12` |
| 7 | Registered, paused | resume |  | Registered | The owner lets its routine run again. | `ret = 1` |  | `tb_SetCallbackPaused.c:12` |
| 8 | Registered, paused | pause |  | Registered, paused | Pausing a routine that is already paused stores the flag again and reports success. | `ret = 1` |  | `tb_SetCallbackPaused.c:12` |
| 9 | Registered | resume |  | Registered | Resuming a routine that is not paused stores the flag again and reports success. | `ret = 1` |  | `tb_SetCallbackPaused.c:12` |
| 10 | Empty | pause |  | Empty | The routine is not registered, so nothing is paused and the call returns 0. | `ret = 0` |  | `tb_SetCallbackPaused.c:16` |
| 11 | Empty | resume |  | Empty | The routine is not registered, so nothing is resumed and the call returns 0. | `ret = 0` |  | `tb_SetCallbackPaused.c:16` |
| 12 | Registered | tick | `(game_ticks % period) == 0` | Registered | The game tick is a multiple of the routine's period, so the routine runs now. | `called = 1` |  | `tb_TimerCallback.c:50` |
| 13 | Registered | tick |  | Registered | Not this routine's turn: the game tick is not a multiple of its period. | `called = 0` |  | `tb_TimerCallback.c:48` |
| 14 | Registered, paused | tick |  | Registered, paused | A paused routine is skipped on every tick. | `called = 0` |  | `tb_TimerCallback.c:49` |
| 15 | Empty | tick |  | Empty | An unused entry is skipped on every tick. | `called = 0` |  | `tb_TimerCallback.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | tb_OpenFunction(fn, period) | Game code registers a routine to be called every `period` game ticks. |
| `close` | tb_CloseFunction(fn) | Game code removes its routine from the table. |
| `pause` | tb_SetCallbackPaused(fn, 1) | Game code suspends its routine. |
| `resume` | tb_SetCallbackPaused(fn, 0) | Game code lets its suspended routine run again. |
| `tick` | tb_TimerCallback() | A tick while the time base is not paused. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `period` | input | int | 1 | 1.. | periode argument of tb_OpenFunction. |
| `game_ticks` | input | int | 0 | 0.. | gm_GameTicks at the tick. |
| `table_full` | input | bool | 0 |  | All 32 entries hold a function, and this entry is index 31. |
| `called` | output | bool | 0 |  | The tick called the function. |
| `ret` | output | int | 0 |  | Return value of the last table call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `tb_OpenFunction` | C source | RELOC | GOLDTL `0x0042de90` | [`tb_OpenFunction.c`](../../../../src/Develop/Units/m_alloc/tb_OpenFunction.c) |
| `tb_CloseFunction` | C source | RELOC | GOLDTL `0x0042def0` | [`tb_CloseFunction.c`](../../../../src/Develop/DieGildeAddOn/game/tb_CloseFunction.c) |
| `tb_SetCallbackPaused` | C source | RELOC | GOLDTL `0x0042df30` | [`tb_SetCallbackPaused.c`](../../../../src/Develop/DieGildeAddOn/game/tb_SetCallbackPaused.c) |
| `tb_IsCallbackPaused` | C source | RELOC | GOLDTL `0x0042df70` | [`tb_IsCallbackPaused.c`](../../../../src/Develop/Units/m_alloc/tb_IsCallbackPaused.c) |
| `tb_TimerCallback` | C source | RELOC | GOLDTL `0x0042dcd0` | [`tb_TimerCallback.c`](../../../../src/Develop/Units/m_alloc/tb_TimerCallback.c) |

## Notes

- The message "tb_OpenFunction: Too many TimeBaseProcs" cannot be reached: the loop stops at i == 32 and the test is i > 32 (tb_OpenFunction.c:11 to tb_OpenFunction.c:13).
- tb_CloseFunction leaves the pause flag as it is. tb_OpenFunction clears it when the entry is reused.
- tb_OpenFunction.c carries only a GOLDDETL address annotation. functions.tsv lists the GOLDTL copy at 0x0042de90 with status RELOC.
- tb_CloseFunction.c and tb_SetCallbackPaused.c live under DieGildeAddOn/game and are used here because they write the same table.
