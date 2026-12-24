# Flickering lights

Generated from [`data/engine3d/d3-light-flicker.json`](../../data/engine3d/d3-light-flicker.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

Torches and fires flicker: every light of this kind fades between two random brightness values. When the period of the light is over, the reached value becomes the start and a new random target is drawn.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-light-flicker)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 8 | `light data +0x194 (start tick)` |

Reviewed: a second reader compared every transition with the code.

![Flickering lights](../../svg/engine3d/d3-light-flicker.svg)

```mermaid
stateDiagram-v2
    state "Never flickered" as s0
    state "Fading" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: frame [list_full]
    s0 --> s1: frame [now - start ≥ period]
    s0 --> s0: frame
    s1 --> s1: frame [now - start ≥ period]
    s1 --> s1: frame
    any_state --> any_state: apply [!mesh_visible]
    any_state --> any_state: apply [hardware]
    any_state --> any_state: apply
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Never flickered |  | initial | The light was just created and has no random brightness yet. |  |
| Fading |  | normal | The light moves evenly from one random brightness to the next. The player sees a flame that moves. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `list_full` | same state | GOLDTL: d3_UpdateSceneLightFlickers tests the light list count before each light and updates none. Every light keeps its brightness of the last frame. GOLD has no such test. |  |  | `d3_UpdateSceneLightFlickers:5` |
| 1 | Never flickered | frame | `now - start >= period` | Fading | The light comes alive: start and target are both rolled, so lights made together do not flicker alike. | `prev = 100 + roll_a * swing / 100`<br>`next = 100 + roll_b * swing / 100`<br>`start = now`<br>`value = prev` | `rand` | `0x00451f6c` |
| 2 | Never flickered | frame |  | Never flickered | The game clock is still shorter than one period. The light fades between the values it was created with. | `value = (prev * (period - now) + next * now) / period` |  | `0x00451fdc` |
| 3 | Fading | frame | `now - start >= period` | Fading | The target is reached. It becomes the new start and the next target is rolled. | `prev = next`<br>`next = 100 + roll_b * swing / 100`<br>`start = now`<br>`value = prev` | `rand` | `0x00451f94` |
| 4 | Fading | frame |  | Fading | The fade goes on, the brightness is mixed from start and target by the time that has passed. | `value = (prev * (period - (now - start)) + next * (now - start)) / period` |  | `0x00451fdc` |
| 5 | any state | apply | `!mesh_visible` | same state | The object is hidden or its mesh is simpler than the saved list, so it keeps its colours. |  |  | `0x00452020` |
| 6 | any state | apply | `hardware` | same state | Graphics card drawing: the light colour times the brightness is added to every corner. The sum is scaled down so no colour passes 255. White corners are skipped. |  |  | `0x0045206b` |
| 7 | any state | apply |  | same state | Software drawing: each corner gets one grey level from the light, at most 63. |  |  | `0x00452227` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | light update of one frame | The scene is about to be drawn and each flickering light gets its brightness. |
| `apply` | next object lit by this light | GOLD only: the light goes through its list of objects and changes their corner colours. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `now` | input | int | 1000 | 0..100000 | Game clock gm_GameTicks in ticks. |
| `period` | input | int | 100 | 1..10000 | Length of one fade in ticks, light data +0x1a0. |
| `swing` | input | int | 30 | 0..100 | Largest brightness change in percent. The program takes base * scale / highest value among the base and seven stored peaks. |
| `roll_a` | input | int | 50 | -100..100 | First random roll as a percentage of the swing, -100 to 100. |
| `roll_b` | input | int | -50 | -100..100 | Second random roll as a percentage of the swing, -100 to 100. |
| `hardware` | input | bool | 1 |  | GOLD byte 0x00633450: the scene is drawn by the graphics card. |
| `mesh_visible` | input | bool | 1 |  | GOLD: the lit object has a mesh with enough corners and is not excluded by bit 0x40 of its byte +0x96d. |
| `list_full` | input | bool | 0 |  | GOLDTL: d3_LightSortCount is not below d3_MaxLightListCount, the light list of the last object is full or not set up. |
| `start` | internal | int | 0 |  | Tick at which the current fade began. 0 means the light never flickered. |
| `prev` | internal | int | 100 |  | Brightness at the start of the fade in percent, light +0x68. |
| `next` | internal | int | 100 |  | Brightness at the end of the fade in percent, light +0x58. |
| `value` | output | int | 100 |  | Brightness of the light in this frame in percent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ApplyLightFlicker` | native disassembly | RELOC | GOLD `0x00451f00` | [`d3_ApplyLightFlicker.c`](../../../../src/Develop/Units/d3/d3_ApplyLightFlicker.c) |
| `d3_UpdateSceneOverlayObjects` | C source | RELOC | GOLD `0x00452e00` | [`d3_UpdateSceneOverlayObjects.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneOverlayObjects.c) |
| `d3_UpdateLightFlicker` | C source | RELOC | GOLDTL `0x004508a0` | [`d3_light_flicker.c`](../../../../src/Develop/Units/d3/d3_light_flicker.c) |
| `d3_UpdateSceneLightFlickers` | C source | RELOC | GOLDTL `0x004509c0` | [`d3_light_flicker.c`](../../../../src/Develop/Units/d3/d3_light_flicker.c) |

## Notes

- GOLDTL only stores the brightness in the light data (+0x1a4). GOLD has no such field write: it changes the corner colours of the lit objects at once, after d3_RestoreItemStates put the plain colours back.
- The roll is 2 * rand * swing - swing, added to 1.0.
- The program works with floating point values. The percentages here are rounded.
