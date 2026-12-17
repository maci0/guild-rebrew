# Water probe direction state

Generated from [`data/engine3d/d3snd-water-probe-slot.json`](../../data/engine3d/d3snd-water-probe-slot.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md) / [Ambient water sound sources](d3snd-ambient-water-sources.md)

The water search looks in d3sndw_SlotCount directions around the camera and walks outward ring by ring. Each direction has a small state that tells whether its probe is still on the map and whether it has just crossed from land into water. Only a direction that has just reached water (state 2) can become a sound source.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-water-probe-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 11 | `d3sndw_SlotStates[slot]` |

Reviewed: a second reader compared every transition with the code.

![Water probe direction state](../../svg/engine3d/d3snd-water-probe-slot.svg)

```mermaid
stateDiagram-v2
    state "Off the map" as s0
    state "On land" as s1
    state "Reached water" as s2
    state "In water" as s3
    state "any state" as any_state
    [*] --> s1
    any_state --> s3: reset-in-water
    any_state --> s1: reset-on-land
    s1 --> s2: probe-water
    s2 --> s3: probe-water
    s3 --> s3: probe-water
    s1 --> s1: probe-land
    s2 --> s1: probe-land
    s3 --> s1: probe-land
    s1 --> s0: probe-off-map
    s2 --> s0: probe-off-map
    s3 --> s0: probe-off-map
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Off the map | `0` | normal | This direction ran off the terrain. It is not probed again in this update. |  |
| On land | `1` | initial | The last probe in this direction was on dry ground. |  |
| Reached water | `2` | normal | This probe is the first one on water after land: a shore in this direction. It may produce a sound source if the ring is within the water's hearing range. |  |
| In water | `3` | normal | The probe was already on water one ring earlier, or the camera itself is in water. No new source is created. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | reset-in-water |  | In water | The camera's own water is already the first source, so no direction should report it again. | `ring = 0` |  | `0x00419bcf` |
| 1 | any state | reset-on-land |  | On land | A fresh search starts from dry ground in every direction. | `ring = 0` |  | `0x00419c62` |
| 2 | On land | probe-water |  | Reached water | Walking outward, this direction reaches water for the first time. | `ring++` |  | `0x00419d97` |
| 3 | Reached water | probe-water |  | In water | Still water one ring further out. The shore was already reported. | `ring++` |  | `0x00419da5` |
| 4 | In water | probe-water |  | In water | The search is still over water, so this is not a new shore and no new water sound. | `ring++` |  | `0x00419da0` |
| 5 | On land | probe-land |  | On land | The search is still over dry ground, so there is no water to hear yet. | `ring++` |  | `0x00419db4` |
| 6 | Reached water | probe-land |  | On land | The water was narrow. The direction is back on land and can find another shore. | `ring++` |  | `0x00419db4` |
| 7 | In water | probe-land |  | On land | The far bank is reached. A later water cell counts as a new shore. | `ring++` |  | `0x00419db4` |
| 8 | On land | probe-off-map |  | Off the map | The probe left the terrain, so this direction is finished. |  |  | `0x00419dbd` |
| 9 | Reached water | probe-off-map |  | Off the map | The probe left the terrain, so this direction is finished. |  |  | `0x00419dbd` |
| 10 | In water | probe-off-map |  | Off the map | The probe left the terrain, so this direction is finished. |  |  | `0x00419dbd` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset-in-water` | update starts, camera cell is water | The camera stands on a water cell with id 1 to 3. |
| `reset-on-land` | update starts, camera cell is land | The camera cell has no water or an id above 3. |
| `probe-water` | ring probe hits water | The probe point of this direction lies on a cell with a water id. |
| `probe-land` | ring probe hits land | The probe point lies on the map but not on water. |
| `probe-off-map` | ring probe leaves the map | d3_GetFloorHeight fails for the probe point. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ring` | internal | int | 0 | 0.. | Number of rings probed in this update. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_UpdateAmbientSources` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00419990` | [`d3snd_UpdateAmbientSources.c`](../../../../src/Develop/Units/d3/d3snd_UpdateAmbientSources.c) |

## Notes

- States live in the int array d3sndw_SlotStates, the water ids in d3sndw_SlotWaterIds.
- When a shore direction becomes a source, every other direction with the same water id has its id cleared and its sine added to the pan average (0x00419ecc).
- The ring loop ends after the ring count reaches the float at 0x677688 or after two sources were found.
