# Missions, scripts and debug keys

Generated from [`data/game-rules/map-game-rules-missions.json`](../../data/game-rules/map-game-rules-missions.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md)

Missions, scripts and debug keys: the 4 machines of this part of the game and what activates them. A mission, a script command or a debug key is checked, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-game-rules-missions)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 8 |  |

![Missions, scripts and debug keys](../../svg/game-rules/map-game-rules-missions.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Rules waiting" as s0
    state "Debug key mode" as s1
    state "Mission condition check" as s2
    state "Mission deed counter" as s3
    state "Script command AttachAnim wait" as s4
    [*] --> s0
    s0 --> s1: to-debug-key-mode
    s1 --> s0: done
    s0 --> s2: to-mission-condition-check
    s2 --> s0: done
    s0 --> s3: to-mission-action-counter
    s3 --> s0: done
    s0 --> s4: to-script-attach-anim-wait
    s4 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rules waiting |  | initial | No rule is being applied. The world waits for a tick, a round end or an order. |  |
| Debug key mode |  | normal | gm_DispatchDebugMode (GoldTL) routes a pressed key to one of three sets of developer hotkeys. Numpad 0, 1 and 2 select the set, and the choice is kept in gm_CachedDebugMode for later keys. | [Debug key mode](debug-key-mode.md) |
| Mission condition check |  | normal | gm_CheckMissionCondition decides whether one victory condition of a mission is fulfilled. The condition number selects one of 24 tests on the player, the dynasty, its buildings or the town. | [Mission condition check](mission-condition-check.md) |
| Mission deed counter |  | normal | Campaign missions of five kinds count deeds of the player: gm_IncrementMissionActionCount adds one to the counter of the active mission when the deed kind matches the mission kind. Other mission kinds are checked from game state and ignore this call. | [Mission deed counter](mission-action-counter.md) |
| Script command AttachAnim wait |  | normal | The scene script commands AttachAnim and AttachAnimLooped start an animation on a character. In blocking script mode the script then sleeps and the same function is called again as a poll until none of the character's three animation slots is busy. | [Script command AttachAnim wait](script-attach-anim-wait.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Rules waiting | to-debug-key-mode |  | Debug key mode | A mission, a script command or a debug key is checked. |  |  |  |
| 1 | Debug key mode | done |  | Rules waiting | Debug key mode has finished its step and control returns to the caller. |  |  |  |
| 2 | Rules waiting | to-mission-condition-check |  | Mission condition check | A mission, a script command or a debug key is checked. |  |  |  |
| 3 | Mission condition check | done |  | Rules waiting | Mission condition check has finished its step and control returns to the caller. |  |  |  |
| 4 | Rules waiting | to-mission-action-counter |  | Mission deed counter | A mission, a script command or a debug key is checked. |  |  |  |
| 5 | Mission deed counter | done |  | Rules waiting | Mission deed counter has finished its step and control returns to the caller. |  |  |  |
| 6 | Rules waiting | to-script-attach-anim-wait |  | Script command AttachAnim wait | A mission, a script command or a debug key is checked. |  |  |  |
| 7 | Script command AttachAnim wait | done |  | Rules waiting | Script command AttachAnim wait has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-debug-key-mode` | Debug key mode | A mission, a script command or a debug key is checked: Debug key mode. |
| `to-mission-condition-check` | Mission condition check | A mission, a script command or a debug key is checked: Mission condition check. |
| `to-mission-action-counter` | Mission deed counter | A mission, a script command or a debug key is checked: Mission deed counter. |
| `to-script-attach-anim-wait` | Script command AttachAnim wait | A mission, a script command or a debug key is checked: Script command AttachAnim wait. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DispatchDebugMode` | C source | RELOC | GOLDTL `0x005365d0` | [`gm_DispatchDebugMode.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DispatchDebugMode.c) |
| `gm_CheckMissionCondition` | C source | RELOC | GOLDTL `0x004b5070` | [`gm_CheckMissionCondition.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CheckMissionCondition.c) |
| `gm_IncrementMissionActionCount` | C source | RELOC | GOLDTL `0x004b4650` | [`gm_IncrementMissionActionCount.c`](../../../../src/Develop/DieGildeAddOn/game/gm_IncrementMissionActionCount.c) |
| `AttachAnim` | C source | RELOC | GOLDTL `0x0040ed40` | [`AttachAnim.c`](../../../../src/Develop/DieGildeAddOn/game/AttachAnim.c) |

## Sub-machines

- [Debug key mode](debug-key-mode.md): gm_DispatchDebugMode (GoldTL) routes a pressed key to one of three sets of developer hotkeys. Numpad 0, 1 and 2 select the set, and the choice is kept in gm_CachedDebugMode for later keys.
- [Mission condition check](mission-condition-check.md): gm_CheckMissionCondition decides whether one victory condition of a mission is fulfilled. The condition number selects one of 24 tests on the player, the dynasty, its buildings or the town.
- [Mission deed counter](mission-action-counter.md): Campaign missions of five kinds count deeds of the player: gm_IncrementMissionActionCount adds one to the counter of the active mission when the deed kind matches the mission kind. Other mission kinds are checked from game state and ignore this call.
- [Script command AttachAnim wait](script-attach-anim-wait.md): The scene script commands AttachAnim and AttachAnimLooped start an animation on a character. In blocking script mode the script then sleeps and the same function is called again as a poll until none of the character's three animation slots is busy.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
