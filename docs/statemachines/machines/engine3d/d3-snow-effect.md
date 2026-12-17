# Snow effect lifecycle

Generated from [`data/engine3d/d3-snow-effect.json`](../../data/engine3d/d3-snow-effect.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

The screen space snow effect. d3_CreateSnowEffect allocates the 0x94 byte record and the flake list, seeds every flake with random coordinates in -1..1 and loads the Schneeflocke texture. d3_SetSnowEffectOptions changes count, wind and size targets. d3_UpdateSnowFlakes moves every flake by its drift, by the camera movement and rotation since the last update, wraps each coordinate back into -1..1 and projects it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-snow-effect)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Snow effect lifecycle](../../svg/engine3d/d3-snow-effect.svg)

```mermaid
stateDiagram-v2
    state "No effect" as s0
    state "Allocate" as s1
    state "Effect alive" as s2
    [*] --> s0
    s0 --> s1: create
    s1 --> s0: [!info_ok]
    s1 --> s0: [!list_ok]
    s1 --> s2
    s2 --> s2: set-options
    s2 --> s2: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No effect |  | initial | No snowfall exists. |  |
| Allocate |  | choice | Memory for the snowfall record and its flake list is requested. |  |
| Effect alive |  | normal | Snow can fall. How many flakes are drawn depends on the active count. | [Snow effect option list](d3-snow-effect-options.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No effect | create |  | Allocate | The game creates the snowfall with an initial number of flakes. |  |  | `d3_CreateSnowEffect.c:71` |
| 1 | Allocate | automatic | `!info_ok` | No effect | No memory for the snowfall record, so no snow is created. Returns 0. |  | `m_alloc` | `d3_CreateSnowEffect.c:73` |
| 2 | Allocate | automatic | `!list_ok` | No effect | No memory for the flakes, so the half-built snowfall is discarded. The record is freed again. Returns 0. |  | `m_alloc` `m_FreeTracked` | `d3_CreateSnowEffect.c:115` |
| 3 | Allocate | automatic |  | Effect alive | The snowfall exists: flakes are scattered at random around the camera and the flake picture is loaded. All four count fields get the request, field +0x10 is 5, the camera angles and position are stored, and a count below 1 still allocates one flake. | `active = count`<br>`cap = count` | `m_alloc` `rand` `d3_LoadOrReuseTexture` `d3_LoadTextureSurfaceTl` | `d3_CreateSnowEffect.c:76` |
| 4 | Effect alive | set-options |  | Effect alive | The weather code changes how much snow falls and how the wind pushes it. |  |  | `d3_SetSnowEffectOptions.c:66` |
| 5 | Effect alive | update |  | Effect alive | Flakes fall and drift. They are kept in a box around the camera, so snow that leaves on one side comes back on the other. Loop from 0x0041683b to 0x00416a0b over the active count: x and y wrap by steps of 2.0 into -1..1 (0x0041685c, 0x004168db), z likewise (0x00416956), then the screen position and the streak end point are written to flake +0x18..+0x24. |  | `d3_BuildEulerRotationMatrix` | `0x00416585` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | d3_CreateSnowEffect(count) | World setup creates the snowfall. |
| `set-options` | d3_SetSnowEffectOptions | The weather code sends a list of changes. |
| `update` | d3_UpdateSnowFlakes(effect, dt) | One frame: flakes drift and follow the camera. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `info_ok` | input | bool | 1 |  | m_alloc of the 0x94 byte d3t_SnowInfo record succeeded. |
| `list_ok` | input | bool | 1 |  | m_alloc of the flake list succeeded. |
| `count` | input | int | 100 | 0.. | Requested flake count. |
| `active` | output | int | 0 |  | Active flake count at +0x00. |
| `cap` | output | int | 0 |  | List capacity at +0x04. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_CreateSnowEffect` | C source | RELOC | GOLDTL `0x00416060` | [`d3_CreateSnowEffect.c`](../../../../src/Develop/Units/m_alloc/d3_CreateSnowEffect.c) |
| `d3_SetSnowEffectOptions` | C source | RELOC | GOLDTL `0x00416300` | [`d3_SetSnowEffectOptions.c`](../../../../src/Develop/Units/m_alloc/d3_SetSnowEffectOptions.c) |
| `d3_UpdateSnowFlakes` | native disassembly | NEAR_MATCHING | GOLDTL `0x00416540` | [`d3_UpdateSnowFlakes.c`](../../../../src/Develop/Units/d3/d3_UpdateSnowFlakes.c) |

## Sub-machines

- [Snow effect option list](d3-snow-effect-options.md): d3_SetSnowEffectOptions reads optionCount entries from its variable arguments. Each entry starts with an opcode: 0 sets the flake count at once, 1 starts a count transition over a duration, 2 starts a wind and size transition, 3 raises a limit value. Opcodes 0 and 1 first grow the flake list when the requested count reaches the capacity.

## Notes

- d3_UpdateSnowFlakes was read from GoldTL 0x00416540 (C status SIZE_MISMATCH). Loop bounds, the three wrap loops and the single call were checked. The float factors were re-read from the GOLDTL constant pool and match the C text: 0.0025 camera move scale (0x00662a70, used at 0x0041667f to 0x00416697), 1.9 rotation scale (0x006629b8, at 0x004165ab and 0x004165fa) and 13.5 streak length (0x00662a90, at 0x004169e4).
- The effect is destroyed not covered by this machine.
- The record layout in d3_CreateSnowEffect.c (0x94 bytes) and the view in d3_SetSnowEffectOptions.c (0x70 bytes) name the same leading fields differently. Both keep the flake list pointer at +0x38.
