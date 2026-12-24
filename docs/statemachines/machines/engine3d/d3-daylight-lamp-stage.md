# Daily lamp fade stage

Generated from [`data/engine3d/d3-daylight-lamp-stage.json`](../../data/engine3d/d3-daylight-lamp-stage.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Daylight phase and scene lighting](d3-daylight-phase.md)

d3_DaylightLampStage counts two one-time actions per weather cycle. The first phase change gives every light-like scene node a random positive rate, and the first phase change at phase 3 or later gives them a random negative rate. The random spread keeps the lamps of a town from all changing in the same frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-daylight-lamp-stage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Daily lamp fade stage](../../svg/engine3d/d3-daylight-lamp-stage.svg)

```mermaid
stateDiagram-v2
    state "Nothing done yet" as s0
    state "First rate set" as s1
    state "Second rate set" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: phase-change [lit_context]
    s1 --> s2: phase-change [lit_context && phase ≥ 3]
    s1 --> s1: phase-change
    s0 --> s0: phase-change
    s2 --> s2: phase-change
    any_state --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nothing done yet | `0` | initial | Start of the cycle. No lamp rate has been handed out. |  |
| First rate set | `1` | normal | Every node with an extension block got a rate between 0.3 and 0.9 at +0x1a4. |  |
| Second rate set | `2` | normal | Every such node got a rate between -0.9 and -0.3. Nothing more happens until the reset. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nothing done yet | phase-change | `lit_context` | First rate set | First phase change of the cycle: lamps and fires get a positive random rate. Whether positive means fading out (morning) or in is not established from this code. |  | `d3_VisitSceneObjects` `d3_ToggleSceneObjFlag` | `d3_UpdateDaylightPhase.c:138` |
| 1 | First rate set | phase-change | `lit_context && phase >= 3` | Second rate set | The day has passed its midpoint: the same nodes get a negative random rate, the opposite direction of the morning change. |  | `d3_VisitSceneObjects` `d3_ToggleSceneObjFlag` | `d3_UpdateDaylightPhase.c:142` |
| 2 | First rate set | phase-change |  | First rate set | An early phase of the day, or an unlit context: the second change is not due yet. |  |  | `d3_UpdateDaylightPhase.c:140` |
| 3 | Nothing done yet | phase-change |  | Nothing done yet | Interiors without daylight do not touch the lamps. |  |  | `d3_UpdateDaylightPhase.c:135` |
| 4 | Second rate set | phase-change |  | Second rate set | Both changes of this cycle are done. |  |  | `d3_UpdateDaylightPhase.c:144` |
| 5 | any state | reset |  | Nothing done yet | The weather setup starts a new cycle, so both lamp changes can happen again. |  |  | `src/Develop/DieGildeAddOn/game/gm_UpdateWeatherAndSky.c:242` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `phase-change` | Phase index changed | d3_UpdateDaylightPhase found a phase index different from d3_LastDaylightPhaseIndex. The test runs only on full updates (no lightning freeze, no small change, no camera flight), and the last index is updated only in a daylit context, so an unlit context leaves the change pending. |
| `reset` | gm_UpdateWeatherAndSky() | The weather cycle is set up again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `phase` | input | int | 0 | 0..6 | New daylight phase index. |
| `lit_context` | input | bool | 1 |  | The current scene context uses daylight. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateDaylightPhase` | C source | RELOC | GOLDTL `0x0052a960` | [`d3_UpdateDaylightPhase.c`](../../../../src/Develop/Units/d3/d3_UpdateDaylightPhase.c) |
| `d3_ToggleSceneObjFlag` | C source | RELOC | GOLDDETL `0x00513b20` | [`d3_ToggleSceneObjFlag.c`](../../../../src/Develop/Units/d3/d3_ToggleSceneObjFlag.c) |
| `gm_UpdateWeatherAndSky` | C source | RELOC | GOLDTL `0x0052a3a0` | [`gm_UpdateWeatherAndSky.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWeatherAndSky.c) |

## Notes

- The visit uses mask 6, the same mask d3_SetHighlightMode uses for kind 5 and 6 nodes (see d3-object-highlight-mode).
- The reader of the float at +0x1a4 of the extension block is not covered by this machine. d3_SpawnObject initialises that neighbourhood (+0x1a0 = 1.0 in GOLDTL).
- d3_ToggleSceneObjFlag: GOLD 0x00525ac0, GOLDDE 0x00525a80, GOLDTL 0x0052a910 and GOLDDETL 0x00513b20.
