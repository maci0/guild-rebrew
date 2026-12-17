# Object path animation playback

Generated from [`data/engine3d/d3-path-anim-playback.json`](../../data/engine3d/d3-path-anim-playback.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene update cycle (d3_UpdateScene)](d3-scene-update-cycle.md)

Playback of the keyframe path attached to a scene object at object+0x1d0 (records of 0x58 bytes: duration, position, rotation, tangents). Each scene update places the object between the current and next record (Hermite spline when bit 0x04 of state+0x2d is set, else linear), advances the clock, and at a path end stops, turns around or wraps. A finished path is freed or kept frozen.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-path-anim-playback)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 11 | `state+0x2d, state+0x34` |

![Object path animation playback](../../svg/engine3d/d3-path-anim-playback.svg)

```mermaid
stateDiagram-v2
    state "Moving forward" as s0
    state "Moving backward" as s1
    state "Finish" as s2
    state "Finished, kept" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s1: segment-end [cur + 1 ≥ count - 1 && pingpong]
    s0 --> s0: segment-end [cur ＜ count - 1 && (cur + 1 ＜ count - 1 || !hol…]
    s0 --> s2: segment-end [hold]
    s0 --> s0: segment-end
    s1 --> s2: clock-underflow [next ＞ 0 && cur - 1 == 0 && hold]
    s1 --> s1: clock-underflow [next ＞ 0]
    s1 --> s2: clock-underflow [hold]
    s1 --> s0: clock-underflow [pingpong]
    s1 --> s1: clock-underflow
    s2 --> s3: [keep]
    s2 --> s4
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Moving forward |  | initial | The object travels along its path from the first point towards the last. Bit 0x02 of state+0x34 set, bit 0x02 of state+0x2d clear. |  |
| Moving backward |  | normal | The object travels along its path back towards the first point. Bit 0x02 of state+0x2d set. |  |
| Finish |  | choice | The path ended. The object is put exactly on the end point. Position and rotation are set to record[next] plus the base offsets at state+0x14 and state+0x20. |  |
| Finished, kept |  | normal | The object rests at the end point and its path is kept. state+0x34 &= ~0x02, state+0x2d \|= 0x20. Later updates return early. |  |
| Freed |  | final | The path is gone. The object stays where it was put. d3_FreeObjectAnimation(object). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Moving forward | segment-end | `cur + 1 >= count - 1 && pingpong` | Moving backward | A back-and-forth path reached its last point and the object turns around. Sets bit 0x02 of state+0x2d. Clock = duration of the old record - play bit - 1. | `cur = next`<br>`next = cur > 0 ? cur - 1 : 1` | `d3_StepAnimFrame` | `0x00433534` |
| 1 | Moving forward | segment-end | `cur < count - 1 && (cur + 1 < count - 1 \|\| !hold)` | Moving forward | The object passed a path point and heads for the next one. d3_ComputeSplineTangents runs first when bit 0x10 of state+0x34 is set, bits 0x11 of state+0x2d are clear and bit 0x04 is set. It then clears bit 0x10 of state+0x34. | `cur++`<br>`next = cur >= count - 1 ? (hold ? min(cur + 1, count - 1) : (pingpong ? cur - 1 : 0)) : cur + 1` | `d3_ComputeSplineTangents` `d3_StepAnimFrame` | `0x00433568` |
| 2 | Moving forward | segment-end | `hold` | Finish | A one-shot path reached its last point and ends. The record count is decremented, the cursor moves to the new count and the clock to that record's duration minus 1. | `count--`<br>`cur = count`<br>`next = min(cur + 1, count - 1)` | `d3_StepAnimFrame` | `0x004335c1` |
| 3 | Moving forward | segment-end |  | Moving forward | A looping path reached its last point and the object jumps back to the first. Wrap to record 0. The old record duration is subtracted from the clock. | `cur = 0`<br>`loops = loops > 0 ? loops - 1 : 0`<br>`hold = loops == 1 ? 1 : hold`<br>`next = cur >= count - 1 ? (hold ? min(cur + 1, count - 1) : (pingpong ? cur - 1 : 0)) : cur + 1` | `d3_StepAnimFrame` | `0x004335e3` |
| 4 | Moving backward | clock-underflow | `next > 0 && cur - 1 == 0 && hold` | Finish | A one-shot path played backward arrives at its first point and ends there. | `cur = 0`<br>`next = cur > 0 ? cur - 1 : 1` | `d3_StepAnimFrame` | `0x004334a6` |
| 5 | Moving backward | clock-underflow | `next > 0` | Moving backward | Travelling backward, the object passed a path point and heads for the one before it. Adds record[next].duration to the clock and clears bit 0x10 of state+0x34. | `cur--`<br>`next = cur > 0 ? cur - 1 : 1` | `d3_StepAnimFrame` | `0x004334b3` |
| 6 | Moving backward | clock-underflow | `hold` | Finish | A one-shot path played backward has run past its first point and ends there. | `cur = 0`<br>`next = cur > 0 ? cur - 1 : 1` | `d3_StepAnimFrame` | `0x00433437` |
| 7 | Moving backward | clock-underflow | `pingpong` | Moving forward | A back-and-forth path reached its first point and the object moves forward again. Clock is negated. Clears bit 0x02 of state+0x2d and bit 0x10 of state+0x34. | `cur = 0`<br>`loops = loops > 0 ? loops - 1 : 0`<br>`hold = loops == 1 ? 1 : hold`<br>`next = cur >= count - 1 ? (hold ? min(cur + 1, count - 1) : (pingpong ? cur - 1 : 0)) : cur + 1` | `d3_StepAnimFrame` | `0x0043344b` |
| 8 | Moving backward | clock-underflow |  | Moving backward | A looping backward path reached its first point and the object jumps to the last. Wrap to the last record. | `cur = count - 1`<br>`loops = loops > 0 ? loops - 1 : 0`<br>`hold = loops == 1 ? 1 : hold`<br>`next = cur > 0 ? cur - 1 : 1` | `d3_StepAnimFrame` | `0x00433479` |
| 9 | Finish | automatic | `keep` | Finished, kept | The object stays at the end point with its path kept, so the movement can be reused. |  | `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00433757` |
| 10 | Finish | automatic |  | Freed | The object stays at the end point and the path data is thrown away. |  | `d3_SetNodePosition` `d3_SetObjectRotation` `d3_FreeObjectAnimation` | `0x004336f5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `segment-end` | clock passed the record duration | Forward play: state+0x0c reached record[cur].duration. |
| `clock-underflow` | clock fell below zero | Reverse play. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 4 | 2.. | Record count at state+0x00. |
| `pingpong` | input | bool | 0 |  | Bit 0x01 of state+0x2d. |
| `keep` | input | bool | 0 |  | Bit 0x08 of state+0x2d. |
| `hold` | internal | bool | 1 |  | Bit 0x10 of state+0x2d: stop at the path end. |
| `loops` | internal | int | 0 | 0..255 | Loop counter byte at state+0x2c. |
| `cur` | internal | int | 0 |  | Current record index at state+0x04. |
| `next` | internal | int | 1 |  | Next record index at state+0x08. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSceneObjectAnimCallback` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00432480` | [`d3_UpdateSceneObjectAnimCallback.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneObjectAnimCallback.c) |
| `d3_StepAnimFrame` | C source | EXACT | GOLDTL `0x004321a0` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |

## Findings

Native code differs from the recovered C source here.

- C and native disagree at the last test of the loop: the native code returns when the clock is below record[next].duration (0x0043373b jl) and otherwise loops again only in reverse play. The C text at d3_UpdateSceneObjectAnimCallback.c:838 returns on the opposite comparison. The native reading is used.

## Notes

- Read from GoldTL 0x00432cc8 to 0x00433771 (second half of the callback, C status SIZE_MISMATCH).
- The callback returns before this half when object+0x1d0 is null or bit 0x02 of state+0x34 is clear (0x00432cd8, 0x00432ce0).
- Once per path, with bits 0x04 and 0x10 set, bit 0x01 clear and cur < count - 1, bit 0x20 of state+0x34 is set and the tangent fields of the last records are zeroed (0x0043310d to 0x004331ff). The exact record offsets written there were not re-derived from the native code.
- Rotation is only written for objects whose kind at object+0x218 is below 5.
- The creator of the path state and a path that starts in reverse are not covered by this machine. The machine starts at forward play.
- The loop counter at state+0x2c works like the slot counter: reaching 1 sets bit 0x10.
