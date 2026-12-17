# Snow effect option list

Generated from [`data/engine3d/d3-snow-effect-options.json`](../../data/engine3d/d3-snow-effect-options.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Snow effect lifecycle](d3-snow-effect.md)

d3_SetSnowEffectOptions reads optionCount entries from its variable arguments. Each entry starts with an opcode: 0 sets the flake count at once, 1 starts a count transition over a duration, 2 starts a wind and size transition, 3 raises a limit value. Opcodes 0 and 1 first grow the flake list when the requested count reaches the capacity.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-snow-effect-options)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Snow effect option list](../../svg/engine3d/d3-snow-effect-options.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between entries" as s0
    state "Opcode" as s1
    state "Capacity check" as s2
    state "Apply count" as s3
    state "Aborted" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: option
    s1 --> s2: [op == 0 || op == 1]
    s1 --> s0: [op == 2]
    s1 --> s0: [op == 3]
    s1 --> s0
    s2 --> s4: [value ≥ cap && !alloc_ok]
    s2 --> s3: [value ≥ cap]
    s2 --> s3
    s3 --> s0: [op == 0]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between entries |  | initial | Waiting for the next entry of the option list. |  |
| Opcode |  | choice | The opcode of the entry selects what is changed. |  |
| Capacity check |  | choice | A count request is compared with the room in the flake list. |  |
| Apply count |  | choice | The list is large enough. The count is now set at once or as a transition. |  |
| Aborted |  | normal | The change could not be applied because memory ran out. Allocation failed. The function returns and the remaining entries are dropped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | option |  | Opcode | The next change to the snow is read from the option list. |  |  | `d3_SetSnowEffectOptions.c:83` |
| 1 | Opcode | automatic | `op == 0 \|\| op == 1` | Capacity check | The entry changes the number of flakes. |  |  | `d3_SetSnowEffectOptions.c:85` |
| 2 | Opcode | automatic | `op == 2` | Between entries | The entry sets new wind targets that are reached after the given time (the only caller passes wind components). Three operands: +0x4c = a / 1000, +0x50 = b / 1000, the current values +0x44 and +0x48 become the start values +0x3c and +0x40, start tick +0x68 = +0x5c, end tick +0x6c = +0x5c + c. |  |  | `d3_SetSnowEffectOptions.c:122` |
| 3 | Opcode | automatic | `op == 3` | Between entries | The entry raises a limit value. It never lowers it. What the limit bounds is unknown. | `limit = max(limit, value * 2500)` |  | `d3_SetSnowEffectOptions.c:130` |
| 4 | Opcode | automatic |  | Between entries | Unknown opcodes are ignored. Any other opcode consumes no operand. |  |  | `d3_SetSnowEffectOptions.c:135` |
| 5 | Capacity check | automatic | `value >= cap && !alloc_ok` | Aborted | More flakes are wanted than fit and no memory is available, so the whole call gives up. |  |  | `d3_SetSnowEffectOptions.c:90` |
| 6 | Capacity check | automatic | `value >= cap` | Apply count | More flakes are wanted than fit, so the list is enlarged with 100 spare places. Old flakes are copied. Slots from the active count upward get new random flakes. | `cap = value + 100` | `m_alloc` `m_FreeTracked` `rand` | `d3_SetSnowEffectOptions.c:88` |
| 7 | Capacity check | automatic |  | Apply count | The requested number fits into the existing list. |  |  | `d3_SetSnowEffectOptions.c:112` |
| 8 | Apply count | automatic | `op == 0` | Between entries | The snowfall switches to the new number of flakes immediately. | `count = value` |  | `d3_SetSnowEffectOptions.c:113` |
| 9 | Apply count | automatic |  | Between entries | The snowfall thickens or thins gradually from the current number to the requested one. Start tick +0x60 = +0x5c, end tick +0x64 = +0x5c + the second operand. | `count_from = count`<br>`count_to = value` |  | `d3_SetSnowEffectOptions.c:116` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `option` | next option entry | One entry of the argument list. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `op` | input | int | 1 | 0 = set count, 1 = count transition, 2 = wind and size, 3 = raise limit, 4 = other (ignored) | Option code read from the argument list. It says which property of the weather effect the caller wants to change. |
| `value` | input | int | 300 | 0.. | First value after the option code, for the count options the wanted number of particles. |
| `alloc_ok` | input | bool | 1 |  | m_alloc for the grown list succeeded. |
| `count` | internal | int | 100 |  | Number of particles currently simulated and drawn (effect +0x00). |
| `cap` | internal | int | 100 |  | Allocated size of the particle list (effect +0x04). A request at or above it grows the list. |
| `count_from` | output | int | 100 |  | Particle count at the start of a running count transition (effect +0x08). |
| `count_to` | output | int | 100 |  | Particle count the transition is heading for (effect +0x0c). |
| `limit` | output | int | 0 |  | +0x54 as an integer (the game stores a float). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetSnowEffectOptions` | C source | RELOC | GOLDTL `0x00416300` | [`d3_SetSnowEffectOptions.c`](../../../../src/Develop/Units/m_alloc/d3_SetSnowEffectOptions.c) |
| `d3_SetSnowEffectOptions` | C source | RELOC | GOLD `0x00414c60` | [`GOLD.d3_SetSnowEffectOptions.c`](../../../../src/Develop/Units/m_alloc/GOLD.d3_SetSnowEffectOptions.c) |

## Notes

- GOLD.d3_SetSnowEffectOptions.c is the same body with an int* first parameter.
- GOLDDETL is NEAR_MATCHING for this function. GoldTL and Gold are RELOC and were used.
- The code that steps the count and wind transitions between their start and end ticks is not covered by this machine.
- Callers: d3_UpdateWeatherAndSkyBlend.c:73 (opcode 1) and :98 (opcode 2 with the two wind components -c[hour] * lim * 2.0 and -d[hour] * lim * 2.0, then 1000), so +0x4c and +0x50, which the C file names size4c and size50, receive wind values; gm_UpdateWeatherAndSky.c:173-174 sends opcode 0 with count 0 plus opcode 3 with 0xff, and a count transition to 0.
