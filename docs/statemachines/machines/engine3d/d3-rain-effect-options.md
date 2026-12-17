# Rain effect option list

Generated from [`data/engine3d/d3-rain-effect-options.json`](../../data/engine3d/d3-rain-effect-options.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Hourly weather and sky blend](d3-weather-sky-blend.md)

d3_SetRainEffectOptions reads optionCount entries from its variable arguments. Opcode 0 sets the drop count at once, 1 starts a count transition, 2 starts a wind and size transition. Negative and larger opcodes are skipped without consuming operands. Opcodes 0 and 1 first grow the drop list when the requested count reaches the capacity.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-rain-effect-options)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Rain effect option list](../../svg/engine3d/d3-rain-effect-options.svg)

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
    s1 --> s0: [op ＜ 0 || op ＞ 2]
    s1 --> s0: [op == 2]
    s1 --> s2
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
| Capacity check |  | choice | A count request is compared with the room in the drop list. |  |
| Apply count |  | choice | The list is large enough. The count is now set at once or as a transition. |  |
| Aborted |  | normal | The change could not be applied because memory ran out. Allocation failed. The function returns and the remaining entries are dropped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | option |  | Opcode | The next change to the rain is read from the option list. |  |  | `d3_SetRainEffectOptions.c:64` |
| 1 | Opcode | automatic | `op < 0 \|\| op > 2` | Between entries | Unknown opcodes are ignored. |  |  | `d3_SetRainEffectOptions.c:65` |
| 2 | Opcode | automatic | `op == 2` | Between entries | The entry sets new wind targets that are reached after the given time (the only caller passes wind components). Three operands: size_start = a / 1000, size_end = b / 1000, the wind end values become the wind start values, and the tick pair +0x38, +0x3c is set to +0x2c and +0x2c + c. |  |  | `d3_SetRainEffectOptions.c:67` |
| 3 | Opcode | automatic |  | Capacity check | The entry changes the number of rain drops. |  |  | `d3_SetRainEffectOptions.c:77` |
| 4 | Capacity check | automatic | `value >= cap && !alloc_ok` | Aborted | More drops are wanted than fit and no memory is available, so the whole call gives up. |  |  | `d3_SetRainEffectOptions.c:80` |
| 5 | Capacity check | automatic | `value >= cap` | Apply count | More drops are wanted than fit, so the list is enlarged with 100 spare places and filled with new random drops. | `cap = value + 100` | `m_alloc` `m_FreeTracked` `rand` | `d3_SetRainEffectOptions.c:78` |
| 6 | Capacity check | automatic |  | Apply count | The requested number fits into the existing list. |  |  | `d3_SetRainEffectOptions.c:102` |
| 7 | Apply count | automatic | `op == 0` | Between entries | The rain switches to the new number of drops immediately. | `count = value` |  | `d3_SetRainEffectOptions.c:103` |
| 8 | Apply count | automatic |  | Between entries | The rain gets heavier or lighter gradually from the current number of drops to the requested one. Start tick +0x30 = +0x2c, end tick +0x34 = +0x2c + the second operand. | `count_from = count`<br>`count_to = value` |  | `d3_SetRainEffectOptions.c:106` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `option` | next option entry | One entry of the argument list. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `op` | input | int | 1 | 0 = set count, 1 = count transition, 2 = wind and size, 3 = other (ignored), -1 = negative (ignored) | Option code read from the argument list. It says which property of the weather effect the caller wants to change. |
| `value` | input | int | 300 | 0.. | First value after the option code, for the count options the wanted number of particles. |
| `alloc_ok` | input | bool | 1 |  | m_alloc for the grown list succeeded. |
| `count` | internal | int | 100 |  | Number of particles currently simulated and drawn (effect +0x00). |
| `cap` | internal | int | 100 |  | Allocated size of the particle list (effect +0x04). A request at or above it grows the list. |
| `count_from` | output | int | 100 |  | Particle count at the start of a running count transition (effect +0x08). |
| `count_to` | output | int | 100 |  | Particle count the transition is heading for (effect +0x0c). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetRainEffectOptions` | C source | RELOC | GOLDTL `0x00415510` | [`d3_SetRainEffectOptions.c`](../../../../src/Develop/Units/m_alloc/d3_SetRainEffectOptions.c) |
| `d3_SetRainEffectOptions` | C source | RELOC | GOLD `0x00413d30` | [`GOLD.d3_SetRainEffectOptions.c`](../../../../src/Develop/Units/m_alloc/GOLD.d3_SetRainEffectOptions.c) |

## Notes

- GOLD.d3_SetRainEffectOptions.c is the same body with an int* first parameter.
- Field names in the Rain struct of the C file are inferred. Offsets are given where the names could mislead.
- Opcode 2 has one caller, d3_UpdateWeatherAndSkyBlend.c:108, which passes the two wind components (-c[hour] * lim * 0.5 and -d[hour] * lim * 0.5) and 1000. So the fields the C file names size_start and size_end (+0x24, +0x28) receive wind values, not a drop size; how the rain update reads them was not checked. Opcodes 0 and 1 are also sent by gm_UpdateWeatherAndSky.c:184 (count transition to 0).
