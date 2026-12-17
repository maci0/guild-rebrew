# Animation weight blend start

Generated from [`data/engine3d/d3-anim-weight-blend-start.json`](../../data/engine3d/d3-anim-weight-blend-start.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md) / [Scene object spawn and node kind](d3-object-spawn.md)

d3_StartAnimWeightBlend stores a weight ramp (from, to, start tick, end tick) on an animation record and sets the current weight for the present tick: the start weight before the ramp, a linear mix inside it, the end weight after it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-anim-weight-blend-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Animation weight blend start](../../svg/engine3d/d3-anim-weight-blend-start.svg)

```mermaid
stateDiagram-v2
    state "No ramp stored" as s0
    state "Before start" as s1
    state "Inside ramp" as s2
    state "Past end" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: start [valid && when == 2]
    any_state --> s1: start [valid && when == 0]
    any_state --> s2: start [valid && when == 1]
    s0 --> s0: start
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No ramp stored |  | initial | The animation record has no weight ramp yet; its weight is whatever it was created with. |  |
| Before start |  | normal | Weight at +0x40 = a. |  |
| Inside ramp |  | normal | Weight = (b - a) * (now - t0) / (t1 - t0) + a. |  |
| Past end |  | normal | The ramp already lies in the past, so the animation plays at its end weight b at once. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | start | `valid && when == 2` | Past end | The requested end tick is already over: the animation jumps to its end weight. |  |  | `d3_StartAnimWeightBlend.c:27` |
| 1 | any state | start | `valid && when == 0` | Before start | The ramp starts in the future: the animation holds the start weight until then. |  |  | `d3_StartAnimWeightBlend.c:19` |
| 2 | any state | start | `valid && when == 1` | Inside ramp | The current tick lies inside the ramp: the weight starts at the matching point between a and b, so the blend is seamless. |  |  | `d3_StartAnimWeightBlend.c:22` |
| 3 | No ramp stored | start |  | No ramp stored | Invalid arguments: nothing is written. |  |  | `d3_StartAnimWeightBlend.c:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | d3_StartAnimWeightBlend(o, a, b, t0, t1) | Game code asks an animation to cross-fade its influence from weight a to weight b between two game ticks. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | Record is not null, its pointer at +0x68 is set and start <= end. |
| `when` | input | int | 1 | 0 = before start, 1 = inside, 2 = at or after end | gm_GameTicks relative to the ramp. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_StartAnimWeightBlend` | C source | RELOC | GOLDTL `0x00435710` | [`d3_StartAnimWeightBlend.c`](../../../../src/Develop/Units/d3/d3_StartAnimWeightBlend.c) |

## Notes

- The fields are +0x34 start tick, +0x38 end tick, +0x40 current weight, +0x44 from, +0x48 to. The code that advances the weight on later frames is not covered by this machine.
- Only a GOLDTL address is listed in functions.tsv; the file carries no ADDRESS annotation.
