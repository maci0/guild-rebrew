# Time base tick

Generated from [`data/runtime/runtime-tb-timer-tick.json`](../../data/runtime/runtime-tb-timer-tick.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Time base timer lifecycle](runtime-tb-timer-lifecycle.md)

One run of the multimedia timer callback. A busy flag drops overlapping ticks. A tick always counts the raw timer ticks. Unless the time base is paused it runs the registered callbacks, advances the animation and half rate counters and advances the game tick, which in slow motion happens only on every 20th tick.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-tb-timer-tick)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 9 | `tb_TimerInCallback` |

Reviewed: a second reader compared every transition with the code.

![Time base tick](../../svg/runtime/runtime-tb-timer-tick.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "In callback" as s1
    state "Advance game tick" as s2
    state "Rearm" as s3
    [*] --> s0
    s0 --> s0: tick [busy]
    s0 --> s1: tick
    s1 --> s3: [paused]
    s1 --> s2
    s2 --> s3: [slow_motion && ((sub_ticks + 1) % 20) == 0]
    s2 --> s3: [slow_motion]
    s2 --> s3
    s3 --> s0: [oneshot]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle | `tb_TimerInCallback == 0` | initial | Between two clock ticks. No timer code is running. |  |
| In callback | `tb_TimerInCallback == 1` | choice | A tick is being processed. The busy flag makes an overlapping tick give up. | [Time base callback slot](runtime-tb-callback-slots.md) |
| Advance game tick |  | choice | The registered game callbacks have run. Now the game time itself moves forward, or stands still in slow motion. |  |
| Rearm |  | choice | The tick is finished. In one-shot mode the next tick has to be requested by hand. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | tick | `busy` | Idle | Dropped: a tick is still running. |  |  | `tb_TimerCallback.c:40` |
| 1 | Idle | tick |  | In callback | A clock tick arrives and is counted, whether the game is paused or not. | `timer_ticks++`<br>`rearmed = 0` |  | `tb_TimerCallback.c:45` |
| 2 | In callback | automatic | `paused` | Rearm | The game is paused (pause menu, modal message box, lost window focus): no callbacks run and game time stands still. |  |  | `tb_TimerCallback.c:46` |
| 3 | In callback | automatic |  | Advance game tick | Everything in the game that runs on time is called. This covers every slot of tb_TimerCallbacks whose function is set, whose period divides gm_GameTicks and that is not paused. Then the animation tick is counted on every third game tick and the half rate tick on odd game ticks. | `anim_ticks += (game_ticks % 3) == 0`<br>`half_ticks += game_ticks & 1` |  | `tb_TimerCallback.c:47` |
| 4 | Advance game tick | automatic | `slow_motion && ((sub_ticks + 1) % 20) == 0` | Rearm | Slow motion: game time moves one step on every 20th clock tick, so the game runs at one twentieth of normal speed. | `sub_ticks++`<br>`game_ticks++` |  | `tb_TimerCallback.c:63` |
| 5 | Advance game tick | automatic | `slow_motion` | Rearm | Slow motion between two steps: the clock tick is counted but game time does not move. | `sub_ticks++` |  | `tb_TimerCallback.c:61` |
| 6 | Advance game tick | automatic |  | Rearm | Normal speed: game time moves one step per clock tick. | `game_ticks++` |  | `tb_TimerCallback.c:67` |
| 7 | Rearm | automatic | `oneshot` | Idle | One-shot clock: the callback requests the next tick itself. | `rearmed = 1` | `timeSetEvent` | `tb_TimerCallback.c:71` |
| 8 | Rearm | automatic |  | Idle | Periodic clock: Windows delivers the next tick on its own. |  |  | `tb_TimerCallback.c:73` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | tb_TimerCallback() | Timer expiry on the multimedia timer thread. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | bool | 0 |  | tb_TimerInCallback is set by a tick that has not returned yet. |
| `paused` | input | bool | 0 |  | tb_TimerPaused. Set by the pause menu, modal message boxes, tutorial cues and window deactivation. |
| `slow_motion` | input | bool | 0 |  | tb_SlowMotionEnabled. |
| `oneshot` | input | bool | 0 |  | tb_TimerOneshot. |
| `timer_ticks` | internal | int | 0 |  | tb_TimerTicks. |
| `game_ticks` | internal | int | 0 |  | gm_GameTicks. |
| `anim_ticks` | internal | int | 0 |  | tb_AnimationTicks. |
| `half_ticks` | internal | int | 0 |  | tb_HalfRateTicks. |
| `sub_ticks` | internal | int | 0 |  | tb_SlowMotionSubTicks. |
| `rearmed` | output | bool | 0 |  | The callback armed the next one-shot event. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `tb_TimerCallback` | C source | RELOC | GOLDTL `0x0042dcd0` | [`tb_TimerCallback.c`](../../../../src/Develop/Units/m_alloc/tb_TimerCallback.c) |

## Sub-machines

- [Time base callback slot](runtime-tb-callback-slots.md): One of the 32 entries of tb_TimerCallbacks (funktion, periode, pausiert: function, period, paused). tb_OpenFunction fills the first empty entry, tb_CloseFunction clears it, tb_SetCallbackPaused toggles its pause flag and the timer tick calls it when the game tick is a multiple of its period.

## Notes

- While the game tick stands still in slow motion, the callbacks and the animation and half rate tests keep seeing the same gm_GameTicks value on each timer tick.
- The busy input stands for a second timer thread entering while tb_TimerInCallback is 1. In the model a tick completes at once, so the flag is an input.
