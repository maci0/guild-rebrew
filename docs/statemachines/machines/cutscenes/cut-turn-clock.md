# Turn clock of a cutscene

Generated from [`data/cutscenes/cut-turn-clock.json`](../../data/cutscenes/cut-turn-clock.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md) / [Playing one cutscene](cut-execute-cutscene.md) / [Turn round of a cutscene](cut-combat-turn-round.md)

Counts the time a player may take for a decision during a cutscene. A timer calls it every tick while a cutscene is shown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-turn-clock)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 5 | `cut_ClockExpired` |

Reviewed: a second reader compared every transition with the code.

![Turn clock of a cutscene](../../svg/cutscenes/cut-turn-clock.svg)

```mermaid
stateDiagram-v2
    state "Time left" as s0
    state "Time is up" as s1
    [*] --> s0
    s0 --> s1: tick [tick ＞ deadline]
    s0 --> s0: tick
    s1 --> s1: tick
    s1 --> s0: turn-start
    s0 --> s0: turn-start
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Time left | `0` | initial | The player may still decide. |  |
| Time is up | `1` | normal | The turn has run out. The battle screen closes itself when it sees this. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Time left | tick | `tick > deadline` | Time is up | The last moment of the turn has passed. | `tick++` |  | `cut_UpdateClock.c:10` |
| 1 | Time left | tick |  | Time left | Another moment passes. | `tick++` |  | `cut_UpdateClock.c:11` |
| 2 | Time is up | tick |  | Time is up | Time goes on although the turn is over. | `tick++` |  | `cut_UpdateClock.c:10` |
| 3 | Time is up | turn-start |  | Time left | The next decision gets a fresh time limit. | `deadline = tick + turn_ticks` |  | `0x004e52e8` |
| 4 | Time left | turn-start |  | Time left | The next decision gets a fresh time limit before the old one ran out. | `deadline = tick + turn_ticks` |  | `0x004e52e8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | Timer tick | The multimedia timer fires. |
| `turn-start` | A player begins a turn | The turn round hands the next decision to a player and grants a full turn of time. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tick` | internal | int | 0 | 0..1000000 | cut_CurrentTick, the running count of the cutscene timer. |
| `deadline` | internal | int | 5 | 0..1000000 | cut_ClockDeadline, the tick at which the turn of the player ends. |
| `turn_ticks` | input | int | 5 | 1..100000 | cut_TurnDurationTicks, the length of one turn. The value here is only an example. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_UpdateClock` | C source | RELOC | GOLDTL `0x004e4a60` | [`cut_UpdateClock.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateClock.c) |
| `cut_RunTurnRound` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e51d0` | [`cut_RunTurnRound.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunTurnRound.c) |

## Notes

- cut_RunTurnRound writes the deadline (0x772f34) and clears the expired flag at three places, each right before the command's f0 handler runs for a participant: in the first participant loop for an entity of type 6 (0x004e52e8), for the local player's own slot after the loop (0x004e5567), and in the wait loop when the local player's turn comes after the previous active slot is done (0x004e5732). All three are the turn-start event here.
