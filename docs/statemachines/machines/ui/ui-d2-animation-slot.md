# 2D animation slot playback

Generated from [`data/ui/ui-d2-animation-slot.json`](../../data/ui/ui-d2-animation-slot.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Advances the 48 animation slots of the 2D UI (animated buttons, cursors, overlays). A slot steps one frame every two animation ticks, forward or backward, and at the end of the strip loops, stops or frees itself depending on the animation's end mode.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-animation-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 11 | `d2_AnimationSlots[i].frame` |

Reviewed: a second reader compared every transition with the code.

![2D animation slot playback](../../svg/ui/ui-d2-animation-slot.svg)

```mermaid
stateDiagram-v2
    state "Slot empty" as s0
    state "Playing" as s1
    state "Stopped" as s2
    [*] --> s0
    s0 --> s1: assign
    s1 --> s1: tick [tick + 1 ≤ 1]
    s1 --> s1: tick [dir == 0 && frame + 1 ≥ frame_count && end_mod…]
    s1 --> s2: tick [dir == 0 && frame + 1 ≥ frame_count && end_mod…]
    s1 --> s0: tick [dir == 0 && frame + 1 ≥ frame_count && end_mod…]
    s1 --> s1: tick [dir == 1 && frame - 1 ＜ 0 && end_mode == 0]
    s1 --> s2: tick [dir == 1 && frame - 1 ＜ 0 && end_mode == 1]
    s1 --> s0: tick [dir == 1 && frame - 1 ＜ 0 && end_mode == 3]
    s1 --> s2: tick [dir == 1 && frame - 1 ＜ 0]
    s1 --> s1: tick
    s2 --> s2: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Slot empty |  | initial | No animation object is bound to the slot. |  |
| Playing |  | normal | The slot shows frame after frame. |  |
| Stopped |  | normal | The frame index is negative. The slot keeps its animation but is skipped. In GOLDTL the stop branches reset the shown frame to 0, so the first picture of the strip stays on screen. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Slot empty | assign |  | Playing | An animation starts at its first frame. | `frame = 0`<br>`tick = 0` |  | `d2_UpdateAnimations.c:117` |
| 1 | Playing | tick | `tick + 1 <= 1` | Playing | Less than two ticks have passed since the last frame change, so the picture stays. | `tick++` |  | `d2_UpdateAnimations.c:122` |
| 2 | Playing | tick | `dir == 0 && frame + 1 >= frame_count && end_mode == 0` | Playing | Forward, loop mode: after the last frame the animation starts again at frame 0. | `frame = 0`<br>`tick = 0` |  | `d2_UpdateAnimations.c:136` |
| 3 | Playing | tick | `dir == 0 && frame + 1 >= frame_count && end_mode == 1` | Stopped | Forward, stop mode: after the last frame the slot stops. | `frame = -1`<br>`tick = 0` |  | `d2_UpdateAnimations.c:140` |
| 4 | Playing | tick | `dir == 0 && frame + 1 >= frame_count && end_mode == 3` | Slot empty | Forward, play once mode: after the last frame the slot is freed for reuse. | `frame = 0`<br>`tick = 0` | `d2_ClearAnimationSlot` | `d2_UpdateAnimations.c:144` |
| 5 | Playing | tick | `dir == 1 && frame - 1 < 0 && end_mode == 0` | Playing | Backward, loop mode: before the first frame the animation jumps to frame count minus 2. | `frame = frame_count - 2`<br>`tick = 0` |  | `d2_UpdateAnimations.c:152` |
| 6 | Playing | tick | `dir == 1 && frame - 1 < 0 && end_mode == 1` | Stopped | Backward, stop mode: before the first frame the slot stops. | `frame = -1`<br>`tick = 0` |  | `d2_UpdateAnimations.c:156` |
| 7 | Playing | tick | `dir == 1 && frame - 1 < 0 && end_mode == 3` | Slot empty | Backward, play once mode: before the first frame the slot is freed. | `frame = 0`<br>`tick = 0` | `d2_ClearAnimationSlot` | `d2_UpdateAnimations.c:160` |
| 8 | Playing | tick | `dir == 1 && frame - 1 < 0` | Stopped | Backward with an end mode that has no branch (2 or above 3): the index stays at -1, so from the next call the slot is skipped like a stopped one. | `frame = -1`<br>`tick = 0` |  | `d2_UpdateAnimations.c:151` |
| 9 | Playing | tick |  | Playing | The next frame in the slot's direction is shown. | `frame = dir == 0 ? frame + 1 : frame - 1`<br>`tick = 0` |  | `d2_UpdateAnimations.c:125` |
| 10 | Stopped | tick |  | Stopped | The animation has ended and its picture stands still. Stopped slots are skipped by the update. |  |  | `d2_UpdateAnimations.c:118` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | d2_UpdateAnimations() | Called every frame; acts when tb_AnimationTicks moved since the last call. |
| `assign` | slot assigned | Code elsewhere binds an animation to the slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `dir` | input | int | 0 | 0..1 | Slot direction byte: 0 forward, 1 backward. |
| `end_mode` | input | int | 0 | 0 = loop, 1 = stop, 3 = once | Animation byte +0x14 (+0x42 in GOLD): 0 loop, 1 stop, 3 play once and free the slot. |
| `frame_count` | input | int | 4 | 1..64 | Number of frames of the animation. |
| `frame` | output | int | 0 |  | Current frame index. -1 marks a stopped slot. |
| `tick` | internal | int | 0 |  | Ticks since the last frame change. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateAnimations` | C source | RELOC | GOLDTL `0x0047a090` | [`d2_UpdateAnimations.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateAnimations.c) |

## Notes

- tick adds the elapsed animation ticks, at least 1 per call; the model adds 1.
- End mode 2 has no branch: a forward animation then runs past its last frame, and only the shown frame is clamped to count minus 1.
- GOLD (0x0047cb80) holds a per frame duration table: a frame is shown until the slot tick exceeds that frame's duration, and the shown picture id comes from the table. The loop and free rules are the same; a forward stop shows the last picture there (frames[count * 8 - 8]) where GOLDTL shows frame 0.
- An odd no-op in GOLDTL (frame == 0x19 assigns 0x19) is kept in the C and has no effect.
- How slots are bound and restarted is in d2_SetControlAnimationState and related functions (see ui-d2-control-animation-state).
- The flag that lets a slot copy its new frame index to the shown frame is cleared for the rest of the call once any slot reaches the end of its strip (d2_UpdateAnimations.c:149, 165). Slots later in the 48 slot scan then advance their index but keep their old picture until the next call.
