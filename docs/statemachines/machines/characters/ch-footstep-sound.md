# Footstep sound latch

Generated from [`data/characters/ch-footstep-sound.json`](../../data/characters/ch-footstep-sound.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md) / [Walk on path action (kind 45)](ch-walk-on-path.md)

ch_PlayFootstepSound plays one surface sample when the walk animation enters frame 4, 12, 18 or 24. Byte +0x100 of the walk entry latches the frame so that a frame sounds once, and ch_FootstepVoicesThisFrame limits the game to three footstep voices per ch_Update pass.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-footstep-sound)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Footstep sound latch](../../svg/characters/ch-footstep-sound.svg)

```mermaid
stateDiagram-v2
    state "Waiting for a footfall frame" as s0
    state "Footfall frame latched" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: new-pass
    s0 --> s0: walk-step [gated || frame == last]
    s1 --> s1: walk-step [gated || frame == last]
    s1 --> s0: walk-step [frame != 4 && frame != 12 && frame != 18 && fra…]
    s0 --> s0: walk-step [frame != 4 && frame != 12 && frame != 18 && fra…]
    any_state --> s1: walk-step [audible && voices ＜ 3 && !has_floor]
    any_state --> s1: walk-step [audible && voices ＜ 3]
    any_state --> s1: walk-step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a footfall frame | `+0x100 != frame` | initial | The animation is on a frame other than the one latched in +0x100, so a footfall frame can sound. |  |
| Footfall frame latched | `+0x100 == frame` | normal | A footfall frame has sounded and is remembered so that it does not sound twice. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | new-pass |  | same state | A new character update pass starts, so the limit of three footstep voices per pass is reset. The latch byte +0x100 is not touched. | `voices = 0`<br>`sample = 0` |  | `ch_Update.c:46` |
| 1 | Waiting for a footfall frame | walk-step | `gated \|\| frame == last` | Waiting for a footfall frame | The sound is suppressed, or the animation is still on the frame that already sounded. | `sample = 0` |  | `ch_PlayFootstepSound.c:31` |
| 2 | Footfall frame latched | walk-step | `gated \|\| frame == last` | Footfall frame latched | The sound is suppressed, or the animation is still on the frame that already sounded. | `sample = 0` |  | `ch_PlayFootstepSound.c:44` |
| 3 | Footfall frame latched | walk-step | `frame != 4 && frame != 12 && frame != 18 && frame != 24` | Waiting for a footfall frame | The latch keeps the old frame. | `sample = 0` |  | `ch_PlayFootstepSound.c:47` |
| 4 | Waiting for a footfall frame | walk-step | `frame != 4 && frame != 12 && frame != 18 && frame != 24` | Waiting for a footfall frame | The walk animation is between footfalls, so no sound plays. | `sample = 0` |  | `ch_PlayFootstepSound.c:47` |
| 5 | any state | walk-step | `audible && voices < 3 && !has_floor` | Footfall frame latched | A foot touches down where no floor surface is known, so the default step sample plays. | `sample = 1`<br>`voices++`<br>`last = frame` | `sb_PrepareVoice` `d3snd_PlayObjectSound` | `ch_PlayFootstepSound.c:73` |
| 6 | any state | walk-step | `audible && voices < 3` | Footfall frame latched | A foot touches down and the sample is chosen by the floor surface under the character. | `sample = (surface == 6 \|\| surface == 11 \|\| surface == 8) ? 3 : surface == 3 ? 4 : surface == 4 ? 5 : surface == 10 ? 6 : 2`<br>`voices++`<br>`last = frame` | `sb_PrepareVoice` `d3snd_PlayObjectSound` | `ch_PlayFootstepSound.c:50` |
| 7 | any state | walk-step |  | Footfall frame latched | Inaudible or the voice limit is reached. The frame is latched without a sound. | `sample = 0`<br>`last = frame` |  | `ch_PlayFootstepSound.c:80` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `walk-step` | ch_PlayFootstepSound() | A walking character's frame update asks whether a footstep sound is due. |
| `new-pass` | ch_Update starts | Resets the voice counter. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `frame` | input | int | 0 |  | Current frame of the walk animation (first dword of the animation). |
| `last` | internal | int | 0 |  | Latched frame byte (+0x100). |
| `gated` | input | bool | 0 |  | No animation, no footstep sample bank, character not in the active scene or not in the rendered scene. |
| `audible` | input | bool | 1 |  | Character field +4 has mask 1 set and its scene has a context index other than 0. |
| `has_floor` | input | bool | 1 |  | Scene has a floor object (+0xac): surface samples are used. |
| `surface` | input | int | 0 |  | Cell type from ch_AdjustHeightToGround. |
| `voices` | internal | int | 0 | 0..3 | ch_FootstepVoicesThisFrame. |
| `sample` | output | int | 0 | 0 = none, 1 = normal_s, 2 = Normal_s, 3 = Stein_s, 4 = Erde_s, 5 = Wiese_s, 6 = Pfuetze_s | Sample started in this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_PlayFootstepSound` | C source | RELOC | GOLDTL `0x004098e0` | [`ch_PlayFootstepSound.c`](../../../../src/Develop/DieGildeAddOn/game/ch_PlayFootstepSound.c) |
| `ch_Update` | C source | RELOC | GOLDTL `0x00405e20` | [`ch_Update.c`](../../../../src/Develop/DieGildeAddOn/game/ch_Update.c) |

## Notes

- The voice counter only grows when sb_PrepareVoice returned a voice (ch_PlayFootstepSound.c:75).
- The sound plays at volume 0x28 with range 500.0.
- ch_WalkOnPath58 contains an inlined copy of this logic (0x0040ae09 onward).
