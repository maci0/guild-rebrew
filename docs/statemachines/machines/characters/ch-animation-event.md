# Sit down animation event (kind 47)

Generated from [`data/characters/ch-animation-event.json`](../../data/characters/ch-animation-event.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 47. The first call attaches the named clip and marks the character as owned by an animation event (flag 0x2). When the clip is finished the character gets the sitting flag (0x10) and the entry is removed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-animation-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Sit down animation event (kind 47)](../../svg/characters/ch-animation-event.svg)

```mermaid
stateDiagram-v2
    state "New entry (call counter 0)" as s0
    state "Clip running" as s1
    state "Entry removed" as s2
    [*] --> s0
    s0 --> s1: tick [has_name && !model_anim && hold_last]
    s0 --> s1: tick [has_name && !model_anim]
    s0 --> s1: tick
    s1 --> s2: tick [finish_ret == -1]
    s1 --> s1: tick
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New entry (call counter 0) | `zustand 0` | initial | The action was queued and its clip is not attached yet. |  |
| Clip running |  | normal | The character plays the clip of the animation event. | [Finish animation helper](ch-finish-animation.md) |
| Entry removed |  | final | The clip ended and the action left the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | New entry (call counter 0) | tick | `has_name && !model_anim && hold_last` | Clip running | The clip is stored in +0x70 and in the seat slot +0x74. | `anim_event = 1` | `ch_AttachAni` `d3_SetAnimFrame` | `ch_RunAnimationEvent.c:44` |
| 1 | New entry (call counter 0) | tick | `has_name && !model_anim` | Clip running | The named clip is attached into +0x70 and the seat slot +0x74 and the character is marked as busy with an animation event. The attached clip then gets started = 1, its flag mask 3 cleared and its loop bit set. | `anim_event = 1` | `ch_AttachAni` | `ch_RunAnimationEvent.c:50` |
| 2 | New entry (call counter 0) | tick |  | Clip running | The character keeps the animation it already has, because the action names no clip or the model has an animation block of its own. An existing clip in +0x70 gets started = 1 and its loop bit. |  |  | `ch_RunAnimationEvent.c:55` |
| 3 | Clip running | tick | `finish_ret == -1` | Entry removed | The clip ended. The character now counts as sitting and the action is removed. | `sitting = 1`<br>`anim_event = 0` | `ch_FinishAnimation` `d3_SelectSceneContext` `ch_RemoveQueueEntry` | `ch_RunAnimationEvent.c:61` |
| 4 | Clip running | tick |  | Clip running | The character is still sitting down, because the clip has not ended. |  | `ch_FinishAnimation` | `ch_RunAnimationEvent.c:61` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ch_RunAnimationEvent() | The per frame run of this action while it is the head of the character's queue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_name` | input | bool | 1 |  | Clip name at +0xf0 of the entry is not empty. |
| `model_anim` | input | bool | 0 |  | The model's animation block field is not 0 (offset 0x390, GOLD 0x84). |
| `hold_last` | input | bool | 0 |  | Mask 1 at +0x18c of the entry: jump to the last frame at once. |
| `finish_ret` | input | int | 0 | 0 = running, -1 = finished | Return value of ch_FinishAnimation. |
| `anim_event` | output | bool | 0 |  | Character flag 0x2. |
| `sitting` | output | bool | 0 |  | Character flag 0x10. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_RunAnimationEvent` | C source | RELOC | GOLDTL `0x00406410` | [`ch_RunAnimationEvent.c`](../../../../src/Develop/DieGildeAddOn/game/ch_RunAnimationEvent.c) |

## Sub-machines

- [Finish animation helper](ch-finish-animation.md): ch_FinishAnimation is polled by animation handlers. On the first call of an entry without a clip it attaches the motion of the entry's kind. Later it returns -1 once the clip ended or the entry was cancelled, and the stage byte (+0x10) while the clip still runs.

## Notes

- The name sit down is inferred from the flag 0x10 written at the end and from ch_RunStandUpAnimation, which requires that flag.
