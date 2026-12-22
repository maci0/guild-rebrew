# Animation slots and morph transitions

Generated from [`data/characters/ch-ani-morph.json`](../../data/characters/ch-ani-morph.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character update pass (ch_Update)](ch-update-frame.md)

A character has three animation slots: the current clip (+0x70), the morph clip that blends between two clips (+0x7c) and the pending animation stream (+0x80). ch_CheckAniMorph runs once per ch_Update pass and moves a pending stream through a morph into the current slot. ch_FinishAni starts a morph back to the standing pose.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-ani-morph)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![Animation slots and morph transitions](../../svg/characters/ch-ani-morph.svg)

```mermaid
stateDiagram-v2
    state "No clip" as s0
    state "Clip playing" as s1
    state "Clip playing, next stream pending" as s2
    state "Morph running toward the pending stream" as s3
    state "Pending stream waits for attach" as s4
    state "Morph to standing pose" as s5
    state "any state" as any_state
    [*] --> s0
    s1 --> s0: check [cur_finished && !anim_event]
    s1 --> s1: check
    s2 --> s1: check [cur_finished && !anim_event && attach_ok]
    s2 --> s0: check [cur_finished && !anim_event]
    s2 --> s3: check [morph_ok]
    s2 --> s4: check
    s3 --> s1: check [morph_finished && attach_ok]
    s3 --> s0: check [morph_finished]
    s3 --> s3: check
    s4 --> s1: check [attach_ok]
    s4 --> s0: check
    s5 --> s0: check [morph_finished]
    s5 --> s5: check
    s0 --> s0: check
    s0 --> s4: queue-anim
    s1 --> s2: queue-anim
    s5 --> s3: queue-anim
    s0 --> s1: attach [attach_ok]
    s0 --> s0: attach
    s1 --> s5: finish-ani [morph_ok]
    s1 --> s0: finish-ani
    s2 --> s3: finish-ani [morph_ok]
    s2 --> s4: finish-ani
    any_state --> s1: walk-start [attach_ok]
    any_state --> s0: walk-start
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No clip | `+0x70 = 0, +0x7c = 0, +0x80 = 0` | initial | The character plays no animation and stands in its rest pose. |  |
| Clip playing | `+0x70 set` | normal | The character plays one animation clip and nothing else is waiting. |  |
| Clip playing, next stream pending | `+0x70 and +0x80 set` | normal | The character plays a clip while the next animation is already loaded and waits its turn. |  |
| Morph running toward the pending stream | `+0x7c and +0x80 set` | normal | The character blends out of the old clip toward the waiting animation. |  |
| Pending stream waits for attach | `+0x80 set` | normal | The old clip is gone and the waiting animation is about to be attached. |  |
| Morph to standing pose | `+0x7c set` | normal | The character blends from the ended clip back to its standing pose. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Clip playing | check | `cur_finished && !anim_event` | No clip | The clip played to its end, so the character keeps the clip's final position and the clip is removed. |  | `d3_ApplyAnimDelta` `d3_RemoveObjectAnimation` | `ch_CheckAniMorph.c:57` |
| 1 | Clip playing | check |  | Clip playing | The character goes on with the movement it is making, because the clip has not ended. |  |  | `ch_CheckAniMorph.c:135` |
| 2 | Clip playing, next stream pending | check | `cur_finished && !anim_event && attach_ok` | Clip playing | The ended clip is removed and the pending stream attached in the same call, without a morph. |  | `d3_RemoveObjectAnimation` `d3_LoadAnimStream` `d3_AttachAnimationToContext` | `ch_CheckAniMorph.c:153` |
| 3 | Clip playing, next stream pending | check | `cur_finished && !anim_event` | No clip | The clip ended on its own before the waiting animation took over, so the slots are cleared. |  | `d3_RemoveObjectAnimation` | `ch_CheckAniMorph.c:171` |
| 4 | Clip playing, next stream pending | check | `morph_ok` | Morph running toward the pending stream | Morph length: half of the summed remaining time of the old clip and start time of the new one. |  | `d3_CreateMorphAnimation` `d3_AttachAnimationToContext` `d3_ApplyAnimDelta` `d3_RemoveObjectAnimation` | `ch_CheckAniMorph.c:91` |
| 5 | Clip playing, next stream pending | check |  | Pending stream waits for attach | The playing clip is cut off so that the waiting animation can start. |  | `d3_RemoveObjectAnimation` | `ch_CheckAniMorph.c:119` |
| 6 | Morph running toward the pending stream | check | `morph_finished && attach_ok` | Clip playing | The new clip starts at the stream's start frame (+0x150) when that is not -1. |  | `d3_RemoveObjectAnimation` `d3_ReleaseAnim` `d3_AttachAnimationToContext` `d3_UpdateObjectAnimPose` | `ch_CheckAniMorph.c:67` |
| 7 | Morph running toward the pending stream | check | `morph_finished` | No clip | The blend finished and the blend clip is released. |  | `d3_RemoveObjectAnimation` `d3_ReleaseAnim` | `ch_CheckAniMorph.c:171` |
| 8 | Morph running toward the pending stream | check |  | Morph running toward the pending stream | The blend toward the waiting animation is still running. |  |  | `ch_CheckAniMorph.c:76` |
| 9 | Pending stream waits for attach | check | `attach_ok` | Clip playing | The waiting animation is attached and becomes the playing clip. |  | `d3_LoadAnimStream` `d3_AttachAnimationToContext` | `ch_CheckAniMorph.c:153` |
| 10 | Pending stream waits for attach | check |  | No clip | The waiting animation could not be attached, so the character ends up without a clip. |  |  | `ch_CheckAniMorph.c:171` |
| 11 | Morph to standing pose | check | `morph_finished` | No clip | The blend to the standing pose finished and the character is at rest. |  | `d3_RemoveObjectAnimation` `d3_ReleaseAnim` | `ch_CheckAniMorph.c:67` |
| 12 | Morph to standing pose | check |  | Morph to standing pose | The blend to the standing pose is still running. |  |  | `ch_CheckAniMorph.c:76` |
| 13 | No clip | check |  | No clip | Nothing plays and nothing waits, so the check has nothing to do. |  |  | `ch_CheckAniMorph.c:135` |
| 14 | No clip | queue-anim |  | Pending stream waits for attach | An animation is queued for a character that plays nothing. |  |  | `ch_LoadCharacterMotion.c:33` |
| 15 | Clip playing | queue-anim |  | Clip playing, next stream pending | An animation is queued while another clip still plays. |  |  | `ch_LoadCharacterMotion.c:33` |
| 16 | Morph to standing pose | queue-anim |  | Morph running toward the pending stream | An animation is queued while the character blends back to standing. |  |  | `ch_LoadCharacterMotion.c:33` |
| 17 | No clip | attach | `attach_ok` | Clip playing | Game code attaches a clip directly and the character starts playing it. |  | `d3_LoadAnimStream` `d3_AttachAnimationToContext` | `ch_AttachAni.c:72` |
| 18 | No clip | attach |  | No clip | The clip could not be loaded or attached, so the character stays without animation. |  |  | `ch_AttachAni.c:58` |
| 19 | Clip playing | finish-ani | `morph_ok` | Morph to standing pose | A morph of length 4 from the current frame to the model's rest stream. |  | `d3_CreateMorphAnimation` `d3_AttachAnimationToContext` `d3_RemoveObjectAnimation` | `ch_character_motions.c:62` |
| 20 | Clip playing | finish-ani |  | No clip | The clip is ended early. The character keeps the position it reached and the clip is removed. |  | `d3_ApplyAnimDelta` `d3_RemoveObjectAnimation` | `ch_character_motions.c:82` |
| 21 | Clip playing, next stream pending | finish-ani | `morph_ok` | Morph running toward the pending stream | The clip is ended while a motion waits: the morph to the rest pose starts and the waiting motion is attached when that morph finishes. |  | `d3_CreateMorphAnimation` `d3_AttachAnimationToContext` `d3_ApplyAnimDelta` `d3_RemoveObjectAnimation` | `ch_character_motions.c:62` |
| 22 | Clip playing, next stream pending | finish-ani |  | Pending stream waits for attach | The clip is ended while a motion waits and no morph could be made, so the waiting motion is attached on the next check. |  | `d3_ApplyAnimDelta` `d3_RemoveObjectAnimation` | `ch_character_motions.c:82` |
| 23 | any state | walk-start | `attach_ok` | Clip playing | Pending stream and morph are dropped before the walk clip is attached. |  | `d3_RemoveObjectAnimation` `d3_ReleaseAnim` `d3_RemoveObjectAnim` `ch_AttachAni` | `ch_StartWalkAnimation.c:51` |
| 24 | any state | walk-start |  | No clip | The walk clip could not be attached. The slots were already cleared, the walk event loses its path buffer and is removed from the queue, and with ch_SceneDebugSwitch set the character gets flag 0x8. |  |  | `ch_StartWalkAnimation.c:69` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | ch_CheckAniMorph() | The per frame character update advances the character's animation slots. |
| `queue-anim` | ch_LoadCharacterMotion(obj, name, slot) | A handler loads the next motion into +0x80 and its layer byte into +0x84. Refused while a stream is already pending. |
| `attach` | ch_AttachAni() | A handler attached a clip directly. |
| `finish-ani` | ch_FinishAni() | Game code ends the current clip now, for example at the end of a walk. |
| `walk-start` | ch_StartWalkAnimation() | A walk action starts its walk animation and takes over the animation slots. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cur_finished` | input | bool | 0 |  | Current clip has bit 0x20 at +0x6d (ended) and not bit 0x8 at +0x74. |
| `anim_event` | input | bool | 0 |  | Flag 0x2 of the character flag word: an animation event owns the clip. |
| `morph_finished` | input | bool | 0 |  | Morph clip has bit 0x20 at +0x6d. |
| `morph_ok` | input | bool | 1 |  | The model has animation data (+0x1cc), d3_CreateMorphAnimation succeeded and the morph clip could be attached. |
| `attach_ok` | input | bool | 1 |  | d3_AttachAnimationToContext returned a clip. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_CheckAniMorph` | C source | RELOC | GOLDDETL `0x00403af0` | [`ch_CheckAniMorph.c`](../../../../src/Develop/DieGildeAddOn/game/ch_CheckAniMorph.c) |
| `ch_FinishAni` | C source | RELOC | GOLDTL `0x00404410` | [`ch_character_motions.c`](../../../../src/Develop/DieGildeAddOn/game/ch_character_motions.c) |
| `ch_LoadCharacterMotion` | C source | RELOC | GOLDTL `0x00404300` | [`ch_LoadCharacterMotion.c`](../../../../src/Develop/DieGildeAddOn/game/ch_LoadCharacterMotion.c) |
| `ch_AttachAni` | C source | RELOC | GOLDTL `0x00404dc0` | [`ch_AttachAni.c`](../../../../src/Develop/DieGildeAddOn/game/ch_AttachAni.c) |
| `ch_StartWalkAnimation` | C source | RELOC | GOLDTL `0x00409ae0` | [`ch_StartWalkAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StartWalkAnimation.c) |
| `ch_StartLoopingAnimation` | C source | RELOC | GOLDTL `0x0040c360` | [`ch_StartLoopingAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StartLoopingAnimation.c) |

## Notes

- ch_CheckAniMorph is RELOC for GOLD (1082 bytes) and GOLDDETL (1085 bytes) and SIZE_MISMATCH for GOLDTL (1085 bytes). The GOLDDETL body is the evidence.
- The morph clip is named morph_<character pointer>. ch_FinishAni does nothing when a clip of that name already exists (ch_character_motions.c:37).
- The pending stream layer depends on byte +0x84: 1 selects layer 0x18, anything else 0x08; values of 1 or more are also used as attach mode (ch_CheckAniMorph.c:141).
- ch_StartLoopingAnimation attaches a clip into the seat slot (+0x74) and clears +0x70 (ch_StartLoopingAnimation.c:11). The seat slot is not part of this machine.
- ch_AttachAni loads walking and cart pulling streams as looping; GOLD reads the attach frame from 0x5f12a0.
- ch_LoadCharacterMotion (ch_LoadCharacterMotion.c:21-42) is the writer of +0x80 and +0x84. ch_BuildWalkPath (GOLDTL 0x004094c0, ch_BuildWalkPath.c:63-73) releases the morph and clears +0x70, +0x7c and +0x80 like the walk start; it is not modelled as a separate event.
