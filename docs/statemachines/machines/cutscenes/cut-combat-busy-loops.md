# Waiting for battle effects

Generated from [`data/cutscenes/cut-combat-busy-loops.json`](../../data/cutscenes/cut-combat-busy-loops.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md)

Two small waiting loops for a battle. One runs until all movements, bombs and pot grenades have finished. The other runs for a fixed time and can be ended with a right click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-busy-loops)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Waiting for battle effects](../../svg/cutscenes/cut-combat-busy-loops.svg)

```mermaid
stateDiagram-v2
    state "No waiting" as s0
    state "Waiting for quiet" as s1
    state "Waiting a fixed time" as s2
    [*] --> s0
    s0 --> s1: settle [cancelled == 0]
    s0 --> s0: settle
    s0 --> s2: wait
    s1 --> s0: frame [busy == 0 || cancelled]
    s1 --> s1: frame
    s2 --> s0: frame [left ≤ 1]
    s2 --> s2: frame
    s2 --> s0: right-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No waiting |  | initial | The code is not in one of these loops. |  |
| Waiting for quiet |  | normal | The player watches the last blows and explosions. |  |
| Waiting a fixed time |  | normal | The player can look around the map. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No waiting | settle | `cancelled == 0` | Waiting for quiet | The last effects have to play out. |  |  | `cut_RunBattleFrameLoop.c:24` |
| 1 | No waiting | settle |  | No waiting | The fight is already lost, so nobody waits. |  |  | `cut_RunBattleFrameLoop.c:24` |
| 2 | No waiting | wait |  | Waiting a fixed time | A pause of fixed length begins. | `left = duration` |  | `cut_RunCombatTickLoop.c:16` |
| 3 | Waiting for quiet | frame | `busy == 0 \|\| cancelled` | No waiting | Everything has come to rest, or a side gave up. |  |  | `cut_RunBattleFrameLoop.c:44` |
| 4 | Waiting for quiet | frame |  | Waiting for quiet | Something still moves or burns. |  | `main_RunFrameLoop` `d3_UpdateCameraAtScreenEdges` `gm_LookupEntityRecordIn32SlotTable` `cut_UpdateActiveBombs` `d3_UpdateMineExplosions` `cut_UpdateCombatEffects` | `cut_RunBattleFrameLoop.c:37` |
| 5 | Waiting a fixed time | frame | `left <= 1` | No waiting | The time is over. |  |  | `cut_RunCombatTickLoop.c:23` |
| 6 | Waiting a fixed time | frame |  | Waiting a fixed time | Time passes; bombs, pot grenades and battle effects keep updating. | `left = left - 1` | `main_RunFrameLoop` `d3_UpdateCameraAtScreenEdges` `cut_UpdateCombatHoverTarget` `cut_UpdateActiveBombs` `d3_UpdateMineExplosions` `cut_UpdateCombatEffects` | `cut_RunCombatTickLoop.c:19` |
| 7 | Waiting a fixed time | right-click |  | No waiting | The player skips the rest of the pause. |  |  | `cut_RunCombatTickLoop.c:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `settle` | Wait for quiet | The battle waits until all effects are over. |
| `wait` | Wait for a time | The battle waits a fixed time. |
| `frame` | Next frame | One picture is drawn. |
| `right-click` | Right click | The player wants to go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | bool | 0 |  | A fighter is still moving, or a bomb or pot grenade is still active. |
| `cancelled` | input | bool | 0 |  | One side has already lost. |
| `left` | internal | int | 0 | 0..10000 | Ticks left in the timed loop. |
| `duration` | input | int | 3 | 0..10000 | Requested waiting time in ticks. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunBattleFrameLoop` | C source | RELOC | GOLDTL `0x004d4640` | [`cut_RunBattleFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunBattleFrameLoop.c) |
| `cut_RunCombatTickLoop` | C source | RELOC | GOLDTL `0x004d45c0` | [`cut_RunCombatTickLoop.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunCombatTickLoop.c) |

## Notes

- Neither loop has a caller: a byte scan of GoldTL finds no call, jump or pointer to 0x004d45c0 or 0x004d4640 outside the functions themselves (each only refers to itself), so both are probably unused.
- The timed loop does not count frames: it stores cut_CurrentTick at entry and stops once cut_CurrentTick >= start + dur (cut_RunCombatTickLoop.c:16,23). The model counts one tick per frame. Ending sets d2_DialogCloseRequested, so the loop leaves on the next main_RunFrameLoop call.
