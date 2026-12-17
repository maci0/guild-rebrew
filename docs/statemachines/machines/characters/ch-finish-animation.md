# Finish animation helper

Generated from [`data/characters/ch-finish-animation.json`](../../data/characters/ch-finish-animation.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md) / [Sit down animation event (kind 47)](ch-animation-event.md)

ch_FinishAnimation is polled by animation handlers. On the first call of an entry without a clip it attaches the motion of the entry's kind. Later it returns -1 once the clip ended or the entry was cancelled, and the stage byte (+0x10) while the clip still runs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-finish-animation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Finish animation helper](../../svg/characters/ch-finish-animation.svg)

```mermaid
stateDiagram-v2
    state "No clip in +0x70" as s0
    state "Clip in +0x70" as s1
    [*] --> s0
    s0 --> s1: call [first_call && attach_ok]
    s0 --> s0: call [first_call]
    s0 --> s0: call
    s1 --> s0: call [ended && anim_event]
    s1 --> s0: call [ended]
    s1 --> s0: call [cancel && anim_event]
    s1 --> s0: call [cancel]
    s1 --> s1: call
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No clip in +0x70 |  | initial | The character plays no clip. |  |
| Clip in +0x70 |  | normal | The character plays the clip that the calling action waits for. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No clip in +0x70 | call | `first_call && attach_ok` | Clip in +0x70 | First call of the action: the motion that belongs to the action kind is attached and starts to play. | `ret = stage` | `ch_AttachMotion` | `ch_FinishAnimation.c:26` |
| 1 | No clip in +0x70 | call | `first_call` | No clip in +0x70 | First call of the action, but the motion could not be attached. The caller is told to keep waiting. | `ret = stage` | `ch_AttachMotion` | `ch_FinishAnimation.c:28` |
| 2 | No clip in +0x70 | call |  | No clip in +0x70 | Nothing plays any more, so the caller is told that the animation is finished. | `ret = -1` |  | `ch_FinishAnimation.c:32` |
| 3 | Clip in +0x70 | call | `ended && anim_event` | No clip in +0x70 | The clip ended during an animation event. The character keeps its end position and the clip stays for the event handler to remove. | `ret = -1` | `d3_ApplyAnimDelta` | `ch_FinishAnimation.c:41` |
| 4 | Clip in +0x70 | call | `ended` | No clip in +0x70 | The clip ended. The character keeps its end position and the clip is removed. | `ret = -1` | `d3_ApplyAnimDelta` `d3_RemoveObjectAnimation` | `ch_FinishAnimation.c:48` |
| 5 | Clip in +0x70 | call | `cancel && anim_event` | No clip in +0x70 | The action was cancelled during an animation event, so the animation counts as finished. | `ret = -1` | `d3_ApplyAnimDelta` | `ch_FinishAnimation.c:60` |
| 6 | Clip in +0x70 | call | `cancel` | No clip in +0x70 | The action was cancelled, so the clip is removed and the animation counts as finished. | `ret = -1` | `d3_ApplyAnimDelta` `d3_RemoveObjectAnimation` | `ch_FinishAnimation.c:68` |
| 7 | Clip in +0x70 | call |  | Clip in +0x70 | The clip is still playing and the caller gets the current stage. | `ret = stage` |  | `ch_FinishAnimation.c:74` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ch_FinishAnimation() | An action handler asks whether its animation is finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `first_call` | input | bool | 1 |  | Call counter (+0xc) of the entry is 0. |
| `attach_ok` | input | bool | 1 |  | ch_AttachMotion returned a clip. |
| `ended` | input | bool | 0 |  | Clip bit 0x20 at +0x6d. |
| `cancel` | input | bool | 0 |  | cancel_requested byte (+0x190). |
| `anim_event` | input | bool | 0 |  | Character flag 0x2: the clip is kept on the model and only the slot is cleared. |
| `stage` | input | int | 0 |  | Stage byte (+0x10) of the entry. |
| `ret` | output | int | 0 |  | Return value: -1 finished, otherwise the stage byte. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_FinishAnimation` | C source | RELOC | GOLDTL `0x00404f60` | [`ch_FinishAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_FinishAnimation.c) |
| `ch_AttachMotion` | C source | RELOC | GOLDTL `0x00404150` | [`ch_AttachMotion.c`](../../../../src/Develop/DieGildeAddOn/game/ch_AttachMotion.c) |

## Notes

- Also used by ch_RunStandUpAnimation (ch-stand-up-animation).
- ch_AttachMotion builds the clip name from the kind's name in ch_ActionDefinitions and the character's model name (+0x130), and loads the stream as looping when it is not loaded yet.
