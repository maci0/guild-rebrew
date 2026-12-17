# Fights and movement

Generated from [`data/game-rules/map-game-rules-combat.json`](../../data/game-rules/map-game-rules-combat.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md)

Fights and movement: the 4 machines of this part of the game and what activates them. A fight or a movement order runs, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-game-rules-combat)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 8 |  |

![Fights and movement](../../svg/game-rules/map-game-rules-combat.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Rules waiting" as s0
    state "Cannon aim input" as s1
    state "Cannon shot solution cache" as s2
    state "Grid path search" as s3
    state "Tactical combat unit task" as s4
    [*] --> s0
    s0 --> s1: to-cannon-aim-input
    s1 --> s0: done
    s0 --> s2: to-cannon-shot-solution
    s2 --> s0: done
    s0 --> s3: to-grid-path-search
    s3 --> s0: done
    s0 --> s4: to-combat-unit-task
    s4 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rules waiting |  | initial | No rule is being applied. The world waits for a tick, a round end or an order. |  |
| Cannon aim input |  | normal | Per-call aim handler (GOLDTL 0x00536740) with no caller: no call and no stored pointer to it exists in the GOLDTL program, so the game never runs it. | [Cannon aim input](cannon-aim-input.md) |
| Cannon shot solution cache |  | normal | gm_ComputeCannonShot works out whether a Kanone (cannon) building can hit a target and stores the firing solution in globals keyed by gunner and building. Every call first invalidates the stored solution; only a call that passes all checks leaves one behind. | [Cannon shot solution cache](cannon-shot-solution.md) |
| Grid path search |  | normal | RunBidirectionalPathSearch finds a walking route for a character on the town path grid. It expands one node from the start side and one from the goal side in turn until the two fronts meet, one side reaches the other end, or a side runs out of nodes. | [Grid path search](grid-path-search.md) |
| Tactical combat unit task |  | normal | In a tactical battle (building raid, duel of bands) each side has up to 16 unit task records. gm_UpdateTaskProgress steps every record once per battle frame: it waits for the last command of the unit, then walks, attacks, hides, captures the flag or carries loot according to the task state, and reports the task as finished by sending the record back with state 0. | [Tactical combat unit task](combat-unit-task.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Rules waiting | to-cannon-aim-input |  | Cannon aim input | A fight or a movement order runs. |  |  |  |
| 1 | Cannon aim input | done |  | Rules waiting | Cannon aim input has finished its step and control returns to the caller. |  |  |  |
| 2 | Rules waiting | to-cannon-shot-solution |  | Cannon shot solution cache | A fight or a movement order runs. |  |  |  |
| 3 | Cannon shot solution cache | done |  | Rules waiting | Cannon shot solution cache has finished its step and control returns to the caller. |  |  |  |
| 4 | Rules waiting | to-grid-path-search |  | Grid path search | A fight or a movement order runs. |  |  |  |
| 5 | Grid path search | done |  | Rules waiting | Grid path search has finished its step and control returns to the caller. |  |  |  |
| 6 | Rules waiting | to-combat-unit-task |  | Tactical combat unit task | A fight or a movement order runs. |  |  |  |
| 7 | Tactical combat unit task | done |  | Rules waiting | Tactical combat unit task has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-cannon-aim-input` | Cannon aim input | A fight or a movement order runs: Cannon aim input. |
| `to-cannon-shot-solution` | Cannon shot solution cache | A fight or a movement order runs: Cannon shot solution cache. |
| `to-grid-path-search` | Grid path search | A fight or a movement order runs: Grid path search. |
| `to-combat-unit-task` | Tactical combat unit task | A fight or a movement order runs: Tactical combat unit task. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleCannonAimInput` | C source | RELOC | GOLDTL `0x00536740` | [`gm_HandleCannonAimInput.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleCannonAimInput.c) |
| `gm_ComputeCannonShot` | C source | RELOC | GOLDTL `0x004a6210` | [`gm_ComputeCannonShot.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ComputeCannonShot.c) |
| `RunBidirectionalPathSearch` | C source | RELOC | GOLDTL `0x004214c0` | [`RunBidirectionalPathSearch.c`](../../../../src/Develop/DieGildeAddOn/game/RunBidirectionalPathSearch.c) |
| `gm_UpdateTaskProgress` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d8d00` | [`gm_UpdateTaskProgress.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateTaskProgress.c) |

## Sub-machines

- [Cannon aim input](cannon-aim-input.md): Per-call aim handler (GOLDTL 0x00536740) with no caller: no call and no stored pointer to it exists in the GOLDTL program, so the game never runs it. When called, it updates active bombs; while Right Shift is held it sets the aiming cursor, a left click fires at the character under the mouse and a right click drops a bomb on the ground point under the mouse.
- [Cannon shot solution cache](cannon-shot-solution.md): gm_ComputeCannonShot works out whether a Kanone (cannon) building can hit a target and stores the firing solution in globals keyed by gunner and building. Every call first invalidates the stored solution; only a call that passes all checks leaves one behind.
- [Grid path search](grid-path-search.md): RunBidirectionalPathSearch finds a walking route for a character on the town path grid. It expands one node from the start side and one from the goal side in turn until the two fronts meet, one side reaches the other end, or a side runs out of nodes.
- [Tactical combat unit task](combat-unit-task.md): In a tactical battle (building raid, duel of bands) each side has up to 16 unit task records. gm_UpdateTaskProgress steps every record once per battle frame: it waits for the last command of the unit, then walks, attacks, hides, captures the flag or carries loot according to the task state, and reports the task as finished by sending the record back with state 0.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
