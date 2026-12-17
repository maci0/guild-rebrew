# Walk rotation (ch_WalkOnPathRotation)

Generated from [`data/characters/ch-walk-rotation.json`](../../data/characters/ch-walk-rotation.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md) / [Walk on path action (kind 45)](ch-walk-on-path.md)

The sign of the yaw field (+0x108) of a walk entry selects the turn direction toward the current waypoint. At zero the character walks straight and the function only checks whether it overshot the waypoint.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-walk-rotation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Walk rotation (ch_WalkOnPathRotation)](../../svg/characters/ch-walk-rotation.svg)

```mermaid
stateDiagram-v2
    state "Straight (+0x108 == 0)" as s0
    state "Turning, yaw negative (+0x108 ＜ 0)" as s1
    state "Turning, yaw positive (+0x108 ＞ 0)" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: new-waypoint [yaw_mrad ＜ 0]
    any_state --> s2: new-waypoint [yaw_mrad ＞ 0]
    any_state --> s0: new-waypoint
    s1 --> s0: rotate [abs(yaw_mrad) ≤ 40]
    s1 --> s0: rotate [clamped]
    s1 --> s2: rotate [yaw_mrad ＞ 0]
    s1 --> s1: rotate
    s2 --> s0: rotate [abs(yaw_mrad) ≤ 40]
    s2 --> s0: rotate [clamped]
    s2 --> s1: rotate [yaw_mrad ＜ 0]
    s2 --> s2: rotate
    s0 --> s0: rotate [missed && last_waypoint]
    s0 --> s0: rotate [missed]
    s0 --> s0: rotate
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Straight (+0x108 == 0) | `0` | initial | The character already faces its waypoint and walks straight. |  |
| Turning, yaw negative (+0x108 < 0) | `< 0` | normal | The character still has to turn in the negative yaw direction to face its waypoint. |  |
| Turning, yaw positive (+0x108 > 0) | `> 0` | normal | The character still has to turn in the positive yaw direction to face its waypoint. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | new-waypoint | `yaw_mrad < 0` | Turning, yaw negative (+0x108 < 0) | Also the exact end retarget, which stores -1.0 (ch_UpdateWalkOnPath.c:180). |  |  | `ch_UpdateWalkOnPath.c:219` |
| 1 | any state | new-waypoint | `yaw_mrad > 0` | Turning, yaw positive (+0x108 > 0) | The new waypoint lies on the positive side of the character's heading. |  |  | `ch_UpdateWalkOnPath.c:219` |
| 2 | any state | new-waypoint |  | Straight (+0x108 == 0) | The new waypoint lies straight ahead. |  |  | `ch_UpdateWalkOnPath.c:219` |
| 3 | Turning, yaw negative (+0x108 < 0) | rotate | `abs(yaw_mrad) <= 40` | Straight (+0x108 == 0) | The remaining angle is small enough to snap the character onto the waypoint heading. |  | `d3_SetObjectEulerRotation` | `ch_WalkOnPathRotation.c:34` |
| 4 | Turning, yaw negative (+0x108 < 0) | rotate | `clamped` | Straight (+0x108 == 0) | The turn step of this frame covers the rest of the angle, so the turn ends. | `slow_ramp = abs(yaw_mrad) > 2094` | `d3_SetObjectEulerRotation` | `ch_WalkOnPathRotation.c:67` |
| 5 | Turning, yaw negative (+0x108 < 0) | rotate | `yaw_mrad > 0` | Turning, yaw positive (+0x108 > 0) | The fresh yaw overwrites +0x108, sign included. | `slow_ramp = abs(yaw_mrad) > 2094` | `d3_SetObjectEulerRotation` | `ch_WalkOnPathRotation.c:31` |
| 6 | Turning, yaw negative (+0x108 < 0) | rotate |  | Turning, yaw negative (+0x108 < 0) | The character turns one more step and still does not face the waypoint. | `slow_ramp = abs(yaw_mrad) > 2094` | `d3_SetObjectEulerRotation` | `ch_WalkOnPathRotation.c:60` |
| 7 | Turning, yaw positive (+0x108 > 0) | rotate | `abs(yaw_mrad) <= 40` | Straight (+0x108 == 0) | The remaining angle is small enough to snap the character onto the waypoint heading. |  | `d3_SetObjectEulerRotation` | `ch_WalkOnPathRotation.c:80` |
| 8 | Turning, yaw positive (+0x108 > 0) | rotate | `clamped` | Straight (+0x108 == 0) | The turn step of this frame covers the rest of the angle, so the turn ends. | `slow_ramp = abs(yaw_mrad) > 2094` | `d3_SetObjectEulerRotation` | `ch_WalkOnPathRotation.c:113` |
| 9 | Turning, yaw positive (+0x108 > 0) | rotate | `yaw_mrad < 0` | Turning, yaw negative (+0x108 < 0) | The turn step went past the waypoint heading, so the character now has to turn back the other way. | `slow_ramp = abs(yaw_mrad) > 2094` | `d3_SetObjectEulerRotation` | `ch_WalkOnPathRotation.c:77` |
| 10 | Turning, yaw positive (+0x108 > 0) | rotate |  | Turning, yaw positive (+0x108 > 0) | The character turns one more step and still does not face the waypoint. | `slow_ramp = abs(yaw_mrad) > 2094` | `d3_SetObjectEulerRotation` | `ch_WalkOnPathRotation.c:106` |
| 11 | Straight (+0x108 == 0) | rotate | `missed && last_waypoint` | Straight (+0x108 == 0) | The character is placed on the waypoint. | `forced_arrival = 1` | `ch_SetPosition` | `ch_WalkOnPathRotation.c:129` |
| 12 | Straight (+0x108 == 0) | rotate | `missed` | Straight (+0x108 == 0) | The character walked past the waypoint without touching it, so the waypoint counts as reached. | `forced_arrival = 1` |  | `ch_WalkOnPathRotation.c:133` |
| 13 | Straight (+0x108 == 0) | rotate |  | Straight (+0x108 == 0) | The character walks straight toward the waypoint and has not passed it. | `forced_arrival = 0` |  | `ch_WalkOnPathRotation.c:126` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `new-waypoint` | waypoint loaded | ch_UpdateWalkOnPath stored a new yaw. |
| `rotate` | ch_WalkOnPathRotation() | A walk frame asks to turn the character a little further toward its current waypoint. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `yaw_mrad` | input | int | 0 |  | Yaw to the waypoint from d3_ComputeYawToTarget, in thousandths of a radian. |
| `clamped` | input | bool | 0 |  | The stepped angle passed the target angle and was clamped to it. |
| `missed` | input | bool | 0 |  | Distance to the waypoint exceeds 1.4 times the segment length (+0x10c). |
| `last_waypoint` | input | bool | 0 |  | Waypoint index is at count - 1 or beyond. |
| `slow_ramp` | output | bool | 0 |  | Speed ramp (+0x1a4) was set to 0.4 for a turn above 120 degrees. |
| `forced_arrival` | output | bool | 0 |  | Bit 0x8 at +0x74 of the animation was set by the missed threshold check. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_WalkOnPathRotation` | C source | RELOC | GOLDTL `0x0040a200` | [`ch_WalkOnPathRotation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_WalkOnPathRotation.c) |
| `ch_UpdateWalkOnPath` | C source | RELOC | GOLDTL `0x00409c90` | [`ch_UpdateWalkOnPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateWalkOnPath.c) |

## Notes

- Turn step per call: elapsed ticks * 0.909, times 0.4 for slow walkers (flag 0x8 at +4), times 1.4 (negative turn) or 0.8 (positive turn) for flag 0x10, times 0.2, 0.14, 0.06 or 0.04 for yaw above 90, 60, 30 degrees or less.
- The 0.4 speed ramp is skipped for slow walkers (flag 0x8 at +4).
- The slow_ramp action also runs on the clamped path in the code, as modeled.
