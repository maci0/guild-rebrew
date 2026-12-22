# Sensenmann (grim reaper) flight step

Generated from [`data/actions/he-step-sensenmann-move.json`](../../data/actions/he-step-sensenmann-move.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Movement step of the Sensenmann plague event (kind 120). EvtSensenmann calls it in action_state 0; the return value tells the caller whether the figure is still flying (1), has reached the target building (2) or is not ready (0). Each moving call advances the 3D node toward the target by the game ticks elapsed since the previous call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-step-sensenmann-move)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Sensenmann (grim reaper) flight step](../../svg/actions/he-step-sensenmann-move.svg)

```mermaid
stateDiagram-v2
    state "Not called yet" as s0
    state "Not ready" as s1
    state "Waiting on object" as s2
    state "Flying" as s3
    state "Arrived" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: step [!ready]
    any_state --> s2: step [busy]
    any_state --> s4: step [dist ＜ 45]
    any_state --> s3: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called yet |  | initial | The Sensenmann (grim reaper figure of the plague event) has not been moved in this action yet. |  |
| Not ready | `0` | normal | Returns 0 and changes nothing. |  |
| Waiting on object | `1` | normal | Stores gm_GameTicks in +0xec so the wait does not count as flight time. |  |
| Flying | `1` | normal | The figure is gliding toward the next building it visits. The caller checks again a short time later. |  |
| Arrived | `2` | normal | Closer than 45 units: +0xc4 is cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | step | `!ready` | Not ready | The reaper model or the target building is not loaded in the 3D scene, so the figure cannot be moved. The caller treats 0 as nothing to do. | `ret = 0` |  | `0x005589b9` |
| 1 | any state | step | `busy` | Waiting on object | The reaper object is busy (field +0x1d0, meaning unknown, probably a running animation). The flight pauses and the pause is not counted as travel time. | `ret = 1` |  | `0x00558726` |
| 2 | any state | step | `dist < 45` | Arrived | The figure has reached the target building. The caller then picks the next target or ends the event. | `ret = 2` |  | `0x0055880a` |
| 3 | any state | step |  | Flying | Step length is (ticks since +0xec) * (game speed * 0.25 + 0.5). The step aims at a point 80 units above the terrain at the target. When the new point would be lower than the terrain under it plus 80 (0x005588f6 to 0x0055890a), the figure instead climbs by step * 0.978 and its horizontal move is cut to a tenth (constants [0x665ea8] and [0x662a3c] in native code), so it rises over obstacles rather than being held at 80 units. The old node position is saved in +0xe0..+0xe8 and the new one in +0xd0..+0xd8. | `ret = 1` | `d3sm_3D2SuperMap` `gm_GetGameSpeedSetting` `d3_NormalizeVector` `d3_SetNodePosition` | `0x005589a7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_StepSensenmannMove() | One call from EvtSensenmann. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ready` | input | bool | 1 |  | The Sensenmann object (+0xc8) and the target building's scene object (from +0xb4) both exist and their model blocks (+0x1cc) have a nonzero field +0x318. |
| `busy` | input | bool | 0 |  | Field +0x1d0 of the Sensenmann object is nonzero. |
| `dist` | input | int | 100 | 0..100000 | Horizontal distance from the figure to the target. |
| `ret` | output | int | 0 | 0 = not ready, 1 = moving or waiting, 2 = arrived | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StepSensenmannMove` | native disassembly | RELOC | GOLDTL `0x00558680` | [`he_StepSensenmannMove.c`](../../../../src/Develop/DieGildeAddOn/game/he_StepSensenmannMove.c) |

## Notes

- he_StepSensenmannMove was NEAR_MATCHING at the time in all three editions. The branches and return values were read from the GOLDTL disassembly at 0x00558680; the C body shows the same control flow.
- The function keeps no state variable of its own; the states here are the four outcomes of a call. The caller EvtSensenmann (src/Develop/Units/d3/EvtSensenmann.c) owns action_state and is outside this chunk, so this machine is not linked from it.
- GOLD tests model field +0x10 instead of +0x318 (SENSEN_MODEL_READY_OFF).
