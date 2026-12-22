# Model animation slot playback

Generated from [`data/engine3d/d3-anim-slot-playback.json`](../../data/engine3d/d3-anim-slot-playback.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene update cycle (d3_UpdateScene)](d3-scene-update-cycle.md)

Playback state of one animation slot (0x7c bytes, three per draw part) of a scene object. d3_AttachAnimationToContext fills a free slot. On every scene update the callback advances the slot clock, moves the frame cursor forward or backward, and at the range end either stops, turns around (ping-pong), or wraps. A stopped slot is removed or kept frozen.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-anim-slot-playback)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 29 | `slot+0x6d, slot+0x74` |

Reviewed: a second reader compared every transition with the code.

![Model animation slot playback](../../svg/engine3d/d3-anim-slot-playback.svg)

```mermaid
stateDiagram-v2
    state "Free slot" as s0
    state "Attach" as s1
    state "Attached, not playing" as s2
    state "Playing forward" as s3
    state "Playing backward" as s4
    state "Stop" as s5
    state "Finished, kept" as s6
    [*] --> s0
    s0 --> s1: attach
    s1 --> s2: [!opt_play]
    s1 --> s4: [opt_reverse]
    s1 --> s3
    s3 --> s3: frame-end [frame + 1 ＜ (hold ? count - 1 ∶ last)]
    s3 --> s5: frame-end [hold]
    s3 --> s4: frame-end [pingpong]
    s3 --> s3: frame-end
    s4 --> s4: clock-underflow [next ＞ first]
    s4 --> s3: clock-underflow [pingpong]
    s4 --> s4: clock-underflow
    s3 --> s5: fade-out-done
    s4 --> s5: fade-out-done
    s3 --> s5: target-reached
    s4 --> s5: target-reached
    s5 --> s6: [keep]
    s5 --> s0
    s2 --> s2: set-frame
    s6 --> s6: set-frame
    s2 --> s0: release
    s6 --> s0: release
    s3 --> s0: release
    s4 --> s0: release
    s2 --> s4: walk-resume [opt_reverse]
    s2 --> s3: walk-resume
    s6 --> s4: walk-resume [opt_reverse]
    s6 --> s3: walk-resume
    s3 --> s6: walk-stop
    s4 --> s6: walk-stop
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free slot |  | initial | No animation is bound to this slot of the model. Animation pointer at slot+0x68 is null. |  |
| Attach |  | choice | A new animation was bound to the model. The options decide whether it starts playing and in which direction. |  |
| Attached, not playing |  | normal | An animation is bound but stands still on its current frame. Bit 0x02 of slot+0x74 is clear and bit 0x20 of slot+0x6d is clear. |  |
| Playing forward |  | normal | The model plays the animation from lower to higher frames, blending between the cursor frame and the next one. | [Animation slot blend weight fade](d3-anim-slot-weight-fade.md) |
| Playing backward |  | normal | The model plays the animation from higher to lower frames. Bit 0x02 of slot+0x6d is set. | [Animation slot node follow window](d3-anim-slot-node-follow.md) |
| Stop |  | choice | The animation ended in this update. What happens to the slot depends on the keep option. Local stop flag set for this update (0x00432c03). |  |
| Finished, kept |  | normal | The animation is over and the model stays frozen in its final pose. Bit 0x02 of slot+0x74 cleared and bit 0x20 of slot+0x6d set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free slot | attach |  | Attach | A named animation is bound to the first free slot of the model part. Needs a free slot among the three, a found animation and a matching vertex count. Otherwise the call returns 0 and nothing changes. | `hold = opt_once`<br>`frame = opt_reverse ? count - 1 : 0`<br>`next = opt_reverse ? (frame > first ? frame - 1 : first + 1) : 1` | `d3_FindAnimByName` `d3_CalculateAnimNormals` `d3_StepAnimFrame` `d3_BindAnimTrackNodes` `d3_UpdateObjectAnimPose` | `d3_anim_frames.c:270` |
| 1 | Attach | automatic | `!opt_play` | Attached, not playing | The animation is bound but its play flag is off, so the model shows the first frame and waits. |  |  | `d3_anim_frames.c:289` |
| 2 | Attach | automatic | `opt_reverse` | Playing backward | The animation was requested backward, so it starts at its last frame. |  |  | `d3_anim_frames.c:309` |
| 3 | Attach | automatic |  | Playing forward | Normal case: the animation starts at frame 0 and plays forward. |  |  | `d3_anim_frames.c:320` |
| 4 | Playing forward | frame-end | `frame + 1 < (hold ? count - 1 : last)` | Playing forward | The current frame is over and more frames follow, so the cursor moves to the next frame. | `hi = hold ? count - 1 : last`<br>`frame++`<br>`next = frame >= hi ? (hold ? min(frame + 1, count - 1) : (pingpong ? frame - 1 : first)) : frame + 1` | `d3_StepAnimFrame` | `0x004328ce` |
| 5 | Playing forward | frame-end | `hold` | Stop | A one-shot animation reached its last frame and ends there. Clock is set to the frame duration minus 1 and the stop flag is raised. |  | `d3_StepAnimFrame` | `0x00432816` |
| 6 | Playing forward | frame-end | `pingpong` | Playing backward | A back-and-forth animation reached its end and turns around. Sets bit 0x02 of slot+0x6d. The clock restarts at duration - 1 - play bit. | `hi = last`<br>`frame = next`<br>`loops = loops > 0 ? loops - 1 : 0`<br>`hold = loops == 1 ? 1 : hold`<br>`next = frame > first ? frame - 1 : first + 1` | `d3_StepAnimFrame` | `0x00432830` |
| 7 | Playing forward | frame-end |  | Playing forward | A looping animation reached its end and starts over at its first frame. Wrap to first_frame. Clears bit 0x10 of slot+0x74. d3_ApplyAnimDelta runs when anim+0x169 is 0. | `hi = last`<br>`frame = first`<br>`loops = loops > 0 ? loops - 1 : 0`<br>`hold = loops == 1 ? 1 : hold`<br>`next = frame >= hi ? first : frame + 1` | `d3_ApplyAnimDelta` `d3_StepAnimFrame` | `0x0043286b` |
| 8 | Playing backward | clock-underflow | `next > first` | Playing backward | Backward play reached the start of the current frame, so the cursor moves one frame down. | `frame--`<br>`next = frame > first ? frame - 1 : first + 1` | `d3_StepAnimFrame` | `0x00432796` |
| 9 | Playing backward | clock-underflow | `pingpong` | Playing forward | A back-and-forth animation reached its start and plays forward again. Clears bit 0x02 of slot+0x6d and bit 0x10 of slot+0x74. The clock becomes its own negation. | `hi = hold ? count - 1 : last`<br>`frame = first`<br>`loops = loops > 0 ? loops - 1 : 0`<br>`next = frame >= hi ? (hold ? min(frame + 1, count - 1) : frame - 1) : frame + 1`<br>`hold = loops == 1 ? 1 : hold` | `d3_StepAnimFrame` | `0x004326e0` |
| 10 | Playing backward | clock-underflow |  | Playing backward | A looping backward animation reached its start and jumps to its end. Wrap to the upper bound. The duration of that frame is added to the clock. | `hi = hold ? count - 1 : last`<br>`loops = loops > 0 ? loops - 1 : 0`<br>`hold = loops == 1 ? 1 : hold`<br>`frame = hi`<br>`next = frame > first ? frame - 1 : first + 1` | `d3_StepAnimFrame` | `0x00432741` |
| 11 | Playing forward | fade-out-done |  | Stop | The animation was blended out to zero weight, so it no longer affects the model and is stopped. |  |  | `0x0043260c` |
| 12 | Playing backward | fade-out-done |  | Stop | The animation was blended out to zero weight while playing backward, so it is stopped. |  |  | `0x0043260c` |
| 13 | Playing forward | target-reached |  | Stop | The moving model arrived at the position it was sent to, so the animation ends. Sets bit 0x08 of slot+0x74. |  |  | `0x004329e1` |
| 14 | Playing backward | target-reached |  | Stop | The moving model arrived at the position it was sent to while playing backward, so the animation ends. Sets bit 0x08 of slot+0x74. |  |  | `0x004329e1` |
| 15 | Stop | automatic | `keep` | Finished, kept | The finished animation is kept so the model holds its last pose. slot+0x74 &= ~0x02, slot+0x6d \|= 0x20. |  |  | `0x00432c71` |
| 16 | Stop | automatic |  | Free slot | The finished animation is removed from the model and the slot becomes free. slot+0x74 &= ~0x02. d3_ApplyAnimDelta runs when anim+0x169 is 0. |  | `d3_ApplyAnimDelta` `d3_RemoveObjectAnimation` | `0x00432c67` |
| 17 | Attached, not playing | set-frame |  | Attached, not playing | Code pins a waiting animation to a chosen frame, for example to show a specific pose. Index is clamped to frame_count - 1. The clock is 0, or the frame duration minus 1 on the last frame. |  | `d3_StepAnimFrame` `d3_InvalidateSubTreeFlags` | `d3_anim_frames.c:372` |
| 18 | Finished, kept | set-frame |  | Finished, kept | Code pins a finished animation to a chosen frame, for example to show a specific pose. |  | `d3_StepAnimFrame` `d3_InvalidateSubTreeFlags` | `d3_anim_frames.c:372` |
| 19 | Attached, not playing | release |  | Free slot | The model is torn down, so its waiting animation is given back. |  | `d3_ReleaseAnim` | `d3_object.c:201` |
| 20 | Finished, kept | release |  | Free slot | The model is torn down, so its frozen animation is given back. |  | `d3_ReleaseAnim` | `d3_object.c:201` |
| 21 | Playing forward | release |  | Free slot | The model is torn down while the animation plays. The slot is emptied. |  | `d3_ReleaseAnim` | `d3_object.c:201` |
| 22 | Playing backward | release |  | Free slot | The model is torn down while the animation plays backward. The slot is emptied. |  | `d3_ReleaseAnim` | `d3_object.c:201` |
| 23 | Attached, not playing | walk-resume | `opt_reverse` | Playing backward | A walking character starts moving again and its walk animation plays backward from where it stood. |  |  | `0x0040ad32` |
| 24 | Attached, not playing | walk-resume |  | Playing forward | A walking character starts moving again and its walk animation plays on from where it stood. |  |  | `0x0040b227` |
| 25 | Finished, kept | walk-resume | `opt_reverse` | Playing backward | A walking character starts moving again and its walk animation plays backward from where it stood. |  |  | `0x0040ad32` |
| 26 | Finished, kept | walk-resume |  | Playing forward | A walking character starts moving again and its walk animation plays on from where it stood. |  |  | `0x0040b227` |
| 27 | Playing forward | walk-stop |  | Finished, kept | The walk code stops the character's walk animation and keeps it frozen in its current pose. |  |  | `0x0040b0eb` |
| 28 | Playing backward | walk-stop |  | Finished, kept | The walk code stops the character's walk animation and keeps it frozen in its current pose. |  |  | `0x0040b0eb` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `attach` | d3_AttachAnimationToContext | Game code starts a named animation on a model (walk, work, door, flag and so on). |
| `frame-end` | clock passed the frame duration | Forward play: slot+0x08 reached the duration of the current frame (frame_data + frame * 0xc0 + 4). |
| `clock-underflow` | clock fell below zero | Reverse play: slot+0x08 is negative. |
| `fade-out-done` | blend weight reached a zero target | See d3-anim-slot-weight-fade. |
| `target-reached` | target position reached | Bit 0x04 of slot+0x74 is set and the evaluated position is within slot+0x5c of slot+0x4c and slot+0x54 on x and z. |
| `set-frame` | d3_SetAnimFrame | Game code jumps the animation to a given frame. |
| `release` | d3_ReleaseObjectResources | The owning model's resources are released. |
| `walk-resume` | ch_WalkOnPath58 sets play bit | The character walk code sends the walk animation slot (character instance +0x70) towards a new path point: it stores the target in slot+0x4c to +0x54, sets bit 0x02 and clears bit 0x08 of slot+0x74 and clears bit 0x20 of slot+0x6d. |
| `walk-stop` | ch_WalkOnPath58 stops the slot | The character walk code ends the walk animation: it clears bit 0x02 and sets bit 0x08 of slot+0x74 and sets bit 0x20 of slot+0x6d. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opt_play` | input | bool | 1 |  | Bit 0x02 of option byte 8, copied to slot+0x74. The callback skips slots without it. |
| `opt_reverse` | input | bool | 0 |  | Bit 0x02 of option byte 1 (slot+0x6d). Starts at the last frame and plays backward. |
| `opt_once` | input | bool | 0 |  | options.mode == 1. Sets bit 0x10 of slot+0x6d at attach. |
| `pingpong` | input | bool | 0 |  | Bit 0x01 of slot+0x6d. |
| `keep` | input | bool | 0 |  | Bit 0x08 of slot+0x6d. A finished slot stays attached and frozen. |
| `first` | input | int | 0 | 0.. | Animation first_frame (anim+0x150). |
| `last` | input | int | 4 | 1.. | Animation last_frame (anim+0x154). |
| `count` | input | int | 6 | 2.. | Animation frame_count (anim+0x148). |
| `loops` | internal | int | 0 | 0..255 | Loop counter byte at slot+0x6c. 0 means unlimited. |
| `hold` | internal | bool | 0 |  | Bit 0x10 of slot+0x6d: stop at the end of this pass. |
| `frame` | internal | int | 0 |  | Frame cursor at slot+0x00. |
| `next` | internal | int | 1 |  | Blend target frame at slot+0x04, from d3_StepAnimFrame. |
| `hi` | internal | int | 4 |  | Upper bound used by this update: frame_count - 1 when hold is set, else last_frame. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSceneObjectAnimCallback` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00432480` | [`d3_UpdateSceneObjectAnimCallback.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneObjectAnimCallback.c) |
| `d3_AttachAnimationToContext` | C source | RELOC | GOLDTL `0x00434970` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |
| `d3_StepAnimFrame` | C source | EXACT | GOLDTL `0x004321a0` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |
| `d3_SetAnimFrame` | C source | RELOC | GOLDTL `0x00436a00` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |
| `d3_ReleaseObjectResources` | C source | RELOC | GOLDTL `0x00439c90` | [`d3_object.c`](../../../../src/Develop/Units/d3/d3_object.c) |
| `ch_WalkOnPath58` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0040aa00` | [`ch_WalkOnPath58.c`](../../../../src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c) |

## Sub-machines

- [Animation slot blend weight fade](d3-anim-slot-weight-fade.md): Linear fade of the slot blend weight at slot+0x40 from slot+0x44 to slot+0x48 between the ticks at slot+0x34 and slot+0x38. When the end tick is reached the weight snaps to the target and both ticks are cleared. A target of exactly 0 stops the slot.
- [Animation slot node follow window](d3-anim-slot-node-follow.md): While the frame cursor is inside the window slot+0x14 (start) to slot+0x18 (end), the node at slot+0x30 is moved along animation track slot+0x1c: its new position is the position it had on entering the window plus the track point's offset since the start frame, turned by the animated object's and the node's matrices. Entering the window stores the node position in slot+0x20..0x28 and sets mask 0x40 of slot+0x74. Reaching the end frame clears the mask, the node and all three indexes.

## Notes

- The callback transitions were read from GoldTL 0x00432480 (4850 bytes, C status SIZE_MISMATCH). The slot half (0x00432517 to 0x00432cba) was checked branch by branch against the C text and agrees with it.
- Reverse play in a slot has no stop test for bit 0x10: at the lower bound it either turns around (ping-pong) or wraps to the upper bound. The path playback half of the same function does test it.
- The upper bound is chosen once per update from bit 0x10 as it was on entry. A loop counter that reaches 1 during the update sets bit 0x10 but the new bound applies from the next update.
- When the loop counter byte at slot+0x6c reaches 1 the slot gets bit 0x10, so the following pass is the last one.
- Bit 0x20 of slot+0x6d is cleared at the start of every processed update (0x004325b6) and at attach.
- Restart of a held or paused slot: ch_WalkOnPath58 (GOLDTL 0x0040aa00, C status SIZE_MISMATCH) sets bit 0x02 of slot+0x74 at 0x0040ad32 and 0x0040b227 and clears bit 0x20 of slot+0x6d at 0x0040ad56 and 0x0040b239; it stops the slot at 0x0040b0eb (bit 0x02 cleared, bit 0x08 and bit 0x20 of slot+0x6d set). A grep of src/Develop for writes to +0x74 of an animation slot found no other writer outside the callback, d3_UpdateSceneObjectAnimCallback and d3_anim_frames.c. d3_ApplyAnimDelta (0x004311a0) and d3_AccumulateAnimDelta (0x00431330) are RELOC, so their C float math is the program's. d3_EvalAnimSlotPosition (0x00431dd0, SIZE_MISMATCH) only feeds the target-reached test; its float math was not read natively.
- Gold stores the slots at context+0x1c instead of context+0x328 and has no blended mesh step in d3_AttachAnimationToContext. GOLDDETL matches GoldTL.
