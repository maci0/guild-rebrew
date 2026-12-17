# Turn 90 start (direction choice)

Generated from [`data/characters/ch-turn90-start.json`](../../data/characters/ch-turn90-start.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

ch_StartTurn90Animation picks the turn clip from the sign of the requested angle, then creates a two key transform animation (+0x78) that rotates the character by the angle. Read from the native body because the C body is SIZE_MISMATCH and has the two clips swapped.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-turn90-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 5 |  |

![Turn 90 start (direction choice)](../../svg/characters/ch-turn90-start.svg)

```mermaid
stateDiagram-v2
    state "No turn started" as s0
    state "bewegung/dreh_90_links attached" as s1
    state "bewegung/dreh_90_rechts attached" as s2
    state "Rotation timed by the existing clip" as s3
    state "Rotation only, no clip" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: call [angle_mrad ≥ 200 && attach_ok]
    any_state --> s2: call [angle_mrad ＜ -200 && attach_ok]
    any_state --> s4: call [angle_mrad ≥ 200 || angle_mrad ＜ -200]
    any_state --> s3: call [cur_anim]
    any_state --> s4: call
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No turn started |  | initial | No turn has been started. |  |
| bewegung/dreh_90_links attached | `angle >= 0.2` | normal | The character plays the quarter turn left clip while it rotates. |  |
| bewegung/dreh_90_rechts attached | `angle < -0.2` | normal | The character plays the quarter turn right clip while it rotates. |  |
| Rotation timed by the existing clip | `-0.2 <= angle < 0.2` | normal | The character rotates while it keeps playing the clip it already had. |  |
| Rotation only, no clip |  | normal | The character rotates without any clip. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | call | `angle_mrad >= 200 && attach_ok` | bewegung/dreh_90_links attached | The angle is clearly positive, so the left turn clip accompanies the rotation. | `ret = 1` | `ch_AttachAni` `d3_CreateObjectAnimation` | `0x0040930f` |
| 1 | any state | call | `angle_mrad < -200 && attach_ok` | bewegung/dreh_90_rechts attached | The angle is clearly negative, so the right turn clip accompanies the rotation. | `ret = 1` | `ch_AttachAni` `d3_CreateObjectAnimation` | `0x00409306` |
| 2 | any state | call | `angle_mrad >= 200 \|\| angle_mrad < -200` | Rotation only, no clip | The character rotates without a turn clip, because the clip could not be attached. ch_AttachAni failed and +0x70 is null. | `ret = 1` | `ch_AttachAni` `d3_CreateObjectAnimation` | `0x004093e4` |
| 3 | any state | call | `cur_anim` | Rotation timed by the existing clip | No clip is attached in the dead zone. The clip already in +0x70 supplies the key time. | `ret = 1` | `d3_CreateObjectAnimation` | `0x00409322` |
| 4 | any state | call |  | Rotation only, no clip | The angle is too small for a turn clip and nothing else plays, so the character just rotates. | `ret = 1` | `d3_CreateObjectAnimation` | `0x004093e4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ch_StartTurn90Animation() | A turn action asks to start turning the character by a given angle. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `angle_mrad` | input | int | 0 |  | Requested angle in thousandths of a radian. |
| `attach_ok` | input | bool | 1 |  | ch_AttachAni returned a clip. |
| `cur_anim` | input | bool | 0 |  | Clip already present in +0x70 before the call. |
| `ret` | output | int | 0 |  | Return value, always 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_StartTurn90Animation` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004092d0` | [`ch_StartTurn90Animation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StartTurn90Animation.c) |

## Findings

Native code differs from the recovered C source here.

- src/Develop/DieGildeAddOn/game/ch_StartTurn90Animation.c:28 and :32 attach dreh_90_links for angles below -0.2 and dreh_90_rechts for angles of 0.2 and above, while native GOLDTL 0x004092d0 pushes dreh_90_links at 0x00409311 for angles of 0.2 and above and dreh_90_rechts at 0x00409308 for angles below -0.2.

## Notes

- Native evidence: GOLDTL 0x004092d0, 485 bytes, full disassembly read. The thresholds are the doubles 0.2 at 0x006628f0 and -0.2 at 0x006628e8, read from the image.
- With a clip the second key's time is the last clip frame's time minus 30 and its rotation is the angle minus the rotation stored in that frame; without a clip the key time is 8 and the rotation is the angle.
- The function exists as a separate symbol only in GOLDTL. ch_ExecuteTurn90 (action kind 7, NEAR_MATCHING) is outside this slice's candidate list.
