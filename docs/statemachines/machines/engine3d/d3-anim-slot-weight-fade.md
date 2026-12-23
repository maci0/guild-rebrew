# Animation slot blend weight fade

Generated from [`data/engine3d/d3-anim-slot-weight-fade.json`](../../data/engine3d/d3-anim-slot-weight-fade.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene update cycle (d3_UpdateScene)](d3-scene-update-cycle.md) / [Model animation slot playback](d3-anim-slot-playback.md)

Linear fade of the slot blend weight at slot+0x40 from slot+0x44 to slot+0x48 between the ticks at slot+0x34 and slot+0x38. When the end tick is reached the weight snaps to the target and both ticks are cleared. A target of exactly 0 stops the slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-anim-slot-weight-fade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `slot+0x34, slot+0x38` |

Reviewed: a second reader compared every transition with the code.

![Animation slot blend weight fade](../../svg/engine3d/d3-anim-slot-weight-fade.svg)

```mermaid
stateDiagram-v2
    state "Steady" as s0
    state "Fading" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: attach
    s0 --> s1: fade-to-zero
    s1 --> s0: update [t1 ≤ now]
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Steady |  | initial | The animation has a constant influence on the model. slot+0x34 equals slot+0x38. |  |
| Fading |  | normal | The animation is being blended in or out: its influence on the model changes a little every update. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | attach |  | Steady | A newly attached animation has full influence and no fade is running. | `t0 = 0`<br>`t1 = 0`<br>`from = 1000`<br>`to = 1000`<br>`weight = 1000`<br>`stop = 0` |  | `d3_anim_frames.c:294` |
| 1 | Steady | fade-to-zero |  | Fading | Code asks for the animation to be blended out over a short time, typically when another animation takes over. Start values are examples. Only the test t0 != t1 is native evidence. | `t0 = now`<br>`t1 = now + 100`<br>`from = weight`<br>`to = 0` |  | `0x004325d9` |
| 2 | Fading | update | `t1 <= now` | Steady | The fade time is over. The animation has its final influence, and if that is zero it is stopped. | `weight = to`<br>`t0 = 0`<br>`t1 = 0`<br>`stop = to == 0` |  | `0x004325f3` |
| 3 | Fading | update |  | Fading | The fade is under way, so the influence is moved towards the target in proportion to the time passed. | `weight = from + (to - from) * (now - t0) / (t1 - t0)` |  | `0x00432613` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `attach` | d3_AttachAnimationToContext | A new animation is bound to the slot. |
| `fade-to-zero` | fade towards 0 started | The writer of slot+0x34, +0x38, +0x44 and +0x48 is not covered by this machine. Sample values are used. |
| `update` | scene update | One scene update for the owning object. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `now` | input | int | 0 | 0.. | Update tick (callback argument without bit 31). |
| `t0` | internal | int | 0 |  | Start tick at slot+0x34. |
| `t1` | internal | int | 0 |  | End tick at slot+0x38. |
| `from` | internal | int | 1000 |  | slot+0x44 in thousandths. |
| `to` | internal | int | 1000 |  | slot+0x48 in thousandths. |
| `weight` | output | int | 1000 |  | slot+0x40 in thousandths. |
| `stop` | output | bool | 0 |  | Stop flag raised for d3-anim-slot-playback. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSceneObjectAnimCallback` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00432480` | [`d3_UpdateSceneObjectAnimCallback.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneObjectAnimCallback.c) |
| `d3_AttachAnimationToContext` | C source | RELOC | GOLDTL `0x00434970` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |

## Notes

- The weight is a float in the game. Thousandths are used here to keep integer math.
