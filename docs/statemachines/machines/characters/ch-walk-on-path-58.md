# Walk on path action, variant 58

Generated from [`data/characters/ch-walk-on-path-58.json`](../../data/characters/ch-walk-on-path-58.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 58 (0x3a). It allocates a zero filled buffer of 256 waypoints instead of searching a path, attaches the walk animation and then steps through the non-zero waypoints with its own inlined turn, footstep and speed code. Read from the native body because the C body is SIZE_MISMATCH in every edition.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-walk-on-path-58)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 17 |  |

Reviewed: a second reader compared every transition with the code.

![Walk on path action, variant 58](../../svg/characters/ch-walk-on-path-58.svg)

```mermaid
stateDiagram-v2
    state "New entry (call counter 0)" as s0
    state "Buffer ready, animation not started" as s1
    state "Walking" as s2
    state "No waypoint ahead, animation flagged as arrived" as s3
    state "Blocked, waiting 200 ticks" as s4
    state "Entry removed" as s5
    [*] --> s0
    s4 --> s4: tick [!block_elapsed]
    s4 --> s2: tick
    s0 --> s5: tick [!ctx_match]
    s0 --> s1: tick
    s1 --> s5: tick [!foreign_clip && !attach_ok]
    s1 --> s5: tick [cancel]
    s1 --> s1: tick [foreign_clip]
    s1 --> s2: tick
    s2 --> s5: tick [cancel]
    s3 --> s5: tick [cancel]
    s2 --> s2: tick [index != 0 && !anim_arrived]
    s2 --> s3: tick [!has_waypoint]
    s2 --> s5: tick [index + 1 ≥ count]
    s2 --> s2: tick
    s3 --> s2: tick [has_waypoint && index + 1 ＜ count]
    s3 --> s3: tick
    s2 --> s4: block
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New entry (call counter 0) | `zustand 0` | initial | The scripted walk was queued and has no waypoint buffer yet. |  |
| Buffer ready, animation not started | `+0x104 = 0` | normal | The waypoint buffer exists and the walk animation still has to be attached. |  |
| Walking | `+0x104 = 1` | normal | The character walks toward its current waypoint. |  |
| No waypoint ahead, animation flagged as arrived |  | normal | The next waypoint slot is empty, so the character holds its place until one is filled in. |  |
| Blocked, waiting 200 ticks | `+0x154 != -1` | normal | The walk is paused for a short time after it was blocked. |  |
| Entry removed |  | final | The scripted walk ended or was cancelled and the action left the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Blocked, waiting 200 ticks | tick | `!block_elapsed` | Blocked, waiting 200 ticks | The pause after a block is not over yet. |  |  | `0x0040aa21` |
| 1 | Blocked, waiting 200 ticks | tick |  | Walking | Animation speed (+0x60) back to 1.0, time stamp back to -1, then the call continues. |  |  | `0x0040aa53` |
| 2 | New entry (call counter 0) | tick | `!ctx_match` | Entry removed | The character is no longer in the scene context the walk was queued for, so the walk is dropped. Its morph and animation slots, flag 0x8 and blocker cache were already cleared before this test. |  | `d3_RemoveObjectAnimation` `d3_RemoveObjectAnim` `d3_GetContextIndex` `ch_RemoveQueueEntry` | `0x0040ab0a` |
| 3 | New entry (call counter 0) | tick |  | Buffer ready, animation not started | Morph, pending and current animation slots are cleared, the speed ramp (+0x1a4) is set to 1.0, flag 0x8 is cleared, the blocker cache is zeroed and the target cell (+0x30, +0x34) is converted to the world position at +0x124. | `index = 0`<br>`count = 256`<br>`started = 0` | `d3_RemoveObjectAnim` `m_alloc` `d3_GridPointToWorld` | `0x0040abac` |
| 4 | Buffer ready, animation not started | tick | `!foreign_clip && !attach_ok` | Entry removed | The walk animation could not be attached, so the buffer is freed and the walk is dropped. |  | `ch_AttachAni` `m_FreeTracked` `ch_RemoveQueueEntry` | `0x0040acad` |
| 5 | Buffer ready, animation not started | tick | `cancel` | Entry removed | The walk was cancelled before the first step. The cancel test comes after the walk clip was attached, so that clip is removed again, the character is put on the ground, the buffer is freed and the action removed. |  | `ch_AttachAni` `d3_RemoveObjectAnimation` `ch_AdjustHeightToGround` `m_FreeTracked` `ch_RemoveQueueEntry` | `0x0040ad63` |
| 6 | Buffer ready, animation not started | tick | `foreign_clip` | Buffer ready, animation not started | Another clip is still playing in +0x70 and has not finished, so the walk waits without attaching its own clip. A cancel request still removes the entry first. |  |  | `0x0040ae02` |
| 7 | Buffer ready, animation not started | tick |  | Walking | Target speed (+0x5c) 30, 60 or 15 by walker class. The first walking step follows in the same call. | `started = 1` | `ch_EnsureCharacterMeshes` `ch_AttachAni` | `0x0040ad59` |
| 8 | Walking | tick | `cancel` | Entry removed | The walk was cancelled. The animation stops, the character is put on the ground and the buffer is freed. |  | `d3_RemoveObjectAnimation` `ch_AdjustHeightToGround` `m_FreeTracked` `ch_RemoveQueueEntry` | `0x0040ad63` |
| 9 | No waypoint ahead, animation flagged as arrived | tick | `cancel` | Entry removed | The walk was cancelled while the character held its place. |  | `d3_RemoveObjectAnimation` `ch_AdjustHeightToGround` `m_FreeTracked` `ch_RemoveQueueEntry` | `0x0040ad63` |
| 10 | Walking | tick | `index != 0 && !anim_arrived` | Walking | Still moving to the current waypoint: footstep, turn and speed only. |  | `ch_AdjustHeightToGround` `d3_ComputeYawToTarget` `d3_SetObjectEulerRotation` | `0x0040b241` |
| 11 | Walking | tick | `!has_waypoint` | No waypoint ahead, animation flagged as arrived | All of the next 32 entries are zero. Animation bits: +0x74 loses 0x2 and gains 0x8, +0x6d gains 0x20. |  |  | `0x0040b011` |
| 12 | Walking | tick | `index + 1 >= count` | Entry removed | The last waypoint is reached, so the animation ends and the action is removed. | `index++` | `ch_FinishAni` `m_FreeTracked` `ch_RemoveQueueEntry` | `0x0040b09e` |
| 13 | Walking | tick |  | Walking | Zero entries are skipped first (0x0040b07e). The next waypoint goes to +0x124, yaw to +0x108, segment length to +0x10c. | `index++` | `d3_GridPointToWorld` `d3_ComputeYawToTarget` | `0x0040b093` |
| 14 | No waypoint ahead, animation flagged as arrived | tick | `has_waypoint && index + 1 < count` | Walking | A waypoint was filled in, so the character turns toward it and walks on. | `index++` | `d3_GridPointToWorld` `d3_ComputeYawToTarget` | `0x0040b093` |
| 15 | No waypoint ahead, animation flagged as arrived | tick |  | No waypoint ahead, animation flagged as arrived | The character keeps standing where it is, because it still has no waypoint to walk to. |  |  | `0x0040b011` |
| 16 | Walking | block |  | Blocked, waiting 200 ticks | The walk gets blocked and the block time is stored. |  |  | `0x0040aa21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ch_WalkOnPath58() | One handler call per ch_Update pass. |
| `block` | +0x154 set | The block time stamp is written outside this function. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ctx_match` | input | bool | 1 |  | Context index of the character's scene equals the entry parameter at +0x38. |
| `attach_ok` | input | bool | 1 |  | ch_AttachAni returned bewegung/gehen or bewegung/karren_ziehen. |
| `foreign_clip` | input | bool | 0 |  | A clip other than the walk clip is in +0x70 and has not finished (+0x6d mask 0x20 clear) while +0x104 is 0. |
| `cancel` | input | bool | 0 |  | cancel_requested byte (+0x190). |
| `block_elapsed` | input | bool | 0 |  | ch_UpdateTime reached the block time stamp (+0x154) plus 200. |
| `anim_arrived` | input | bool | 0 |  | Bit 0x8 at +0x74 of the walk animation. |
| `has_waypoint` | input | bool | 0 |  | A non-zero waypoint exists within the next 32 buffer entries. |
| `index` | internal | int | 0 | 0.. | Waypoint index (+0xf8). |
| `count` | internal | int | 256 |  | Waypoint count (+0xf0), set to 0x100. |
| `started` | internal | bool | 0 |  | Field +0x104. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_WalkOnPath58` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0040aa00` | [`ch_WalkOnPath58.c`](../../../../src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c) |
| `ch_WalkOnPath58` | native disassembly | SIZE_MISMATCH | GOLD `0x00409bd0` | [`ch_WalkOnPath58.c`](../../../../src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c) |
| `ch_WalkOnPath58` | native disassembly | SIZE_MISMATCH | GOLDDETL `0x00409900` | [`ch_WalkOnPath58.c`](../../../../src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c) |

## Notes

- Native evidence: GOLDTL 0x0040aa00, 3370 bytes, read from the decompiler output and the disassembly. The C body in ch_WalkOnPath58.c agrees with it on every branch used here.
- Nothing in this function writes a non-zero waypoint into the buffer at +0xf4, and no other writer was found in the reconstructed C. With an all-zero buffer the entry goes from walking to holding and stays there until it is cancelled. Whether another function fills the buffer is unverified.
- No writer of the block time stamp (+0x154) for kind 58 was found. ch_ReplanBlockedPath only accepts kind 0x2d.
- The missed waypoint check uses 1.2 times the segment length here, 1.4 in ch_WalkOnPathRotation.
- Unverified remainder: the float constants of the inlined turn and speed code (0x0040b241 to 0x0040b6ff) were compared structurally with the C body, not value by value.
- GOLD (0x00409bd0) and GOLDDETL (0x00409900) have the same 3370 byte size; only the GOLDTL body was read.
