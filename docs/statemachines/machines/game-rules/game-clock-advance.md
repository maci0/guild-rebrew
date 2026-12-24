# Game clock advance

Generated from [`data/game-rules/game-clock-advance.json`](../../data/game-rules/game-clock-advance.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

gm_AdvanceGameClock is the timer callback that moves the game time forward during a round. It stops adding time once the clock reaches hour 23, which holds the day at its end until the round update starts a new one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/game-clock-advance)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 4 | `gm_GameTimeHour, gm_LastGameTimeHour` |

![Game clock advance](../../svg/game-rules/game-clock-advance.svg)

```mermaid
stateDiagram-v2
    state "Day running" as s0
    state "Held at hour 23" as s1
    [*] --> s0
    s0 --> s0: tick [(last_hour ＜ 23 && hour ＜ 23) || endless]
    s0 --> s1: tick
    s1 --> s0: tick [(last_hour ＜ 23 && hour ＜ 23) || endless]
    s1 --> s1: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Day running |  | initial | Game time advances on every tick, faster with a higher game speed. |  |
| Held at hour 23 |  | normal | The day has reached its last hour. The clock stands still until the next round resets the hour. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Day running | tick | `(last_hour < 23 && hour < 23) \|\| endless` | Day running | The synchronised game time gains (speed * 0.00625 + 0.5) * gm_BaseGameSpeedStep seconds, split into hours, minutes and seconds. |  | `gm_AddTime` | `gm_AdvanceGameClock.c:24` |
| 1 | Day running | tick |  | Held at hour 23 | The current or the previous hour is 23, so no more time is added today. |  |  | `gm_AdvanceGameClock.c:20` |
| 2 | Held at hour 23 | tick | `(last_hour < 23 && hour < 23) \|\| endless` | Day running | A new day has begun and both hour values are below 23 again, so the clock runs. |  | `gm_AddTime` | `gm_AdvanceGameClock.c:24` |
| 3 | Held at hour 23 | tick |  | Held at hour 23 | Still the end of the day. Nothing is added. |  |  | `gm_AdvanceGameClock.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | gm_AdvanceGameClock() | The timer callback fires. tb_SetCallbackPaused can suspend it, as gm_BeginPlayerTurn does while the round scroll is shown. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 8 | 0..23 | gm_GameTimeHour, the current hour of the game day. |
| `last_hour` | input | int | 8 | 0..23 | gm_LastGameTimeHour (word at GoldTL 0x007e1f74), the hour of the game time last set by the host: the set-time system message and the savegame loaders copy the 14 byte game time into the snapshot at 0x007e1f70. |
| `endless` | input | bool | 0 |  | Bit 0x80 of gm_ClientModeFlags. With it the clock never stops at hour 23. The mode it belongs to was not established. |
| `speed` | input | int | 80 | 0..160 | io_OptGameSpeed, the game speed option. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AdvanceGameClock` | C source | RELOC | GOLDTL `0x00538060` | [`gm_AdvanceGameClock.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceGameClock.c) |

## Notes

- The function has no state of its own. The two states are the two outcomes of its test on the hour globals.
- The file lists only the GoldDETL address; functions.tsv has GoldTL 0x00538060 and Gold 0x005315f0 with status RELOC.
- gm_LastGameTimeHour has three writers in GoldTL (rebrew binary xrefs): cm_ExSysMessage case 3, the host's set-time message, which pauses this callback, overwrites gm_GameTime from the packet and copies it into the snapshot at 0x007e1f70 (0x004c966d, command.c:10404-10411); ls_LoadSavegame (0x00521aa6) and ls_WaitAndLoadNetSave (0x00525cc9). The local clock therefore stops at hour 23 until the host sends a time from a new day.
