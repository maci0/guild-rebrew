# Terrain textures by season

Generated from [`data/engine3d/d3-terrain-season-textures.json`](../../data/engine3d/d3-terrain-season-textures.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

The eight terrain texture slots of the floor carry a season suffix in their file names: _FRUEHLING (spring), none (summer), _HERBST (autumn), _SNOW (winter). When the season from gm_GetSeason does not match the loaded set, every used slot is reloaded with the new suffix. If no file with the suffix exists, the plain name is loaded instead.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-terrain-season-textures)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 12 | `suffix of floor->textureNames[i]` |

Reviewed: a second reader compared every transition with the code.

![Terrain textures by season](../../svg/engine3d/d3-terrain-season-textures.svg)

```mermaid
stateDiagram-v2
    state "Spring textures" as s0
    state "Summer textures" as s1
    state "Autumn textures" as s2
    state "Snow textures" as s3
    [*] --> s1
    s0 --> s3: update [has_floor && season == 3]
    s1 --> s3: update [has_floor && season == 3]
    s2 --> s3: update [has_floor && season == 3]
    s0 --> s2: update [has_floor && season == 2]
    s1 --> s2: update [has_floor && season == 2]
    s3 --> s2: update [has_floor && season == 2]
    s1 --> s0: update [has_floor && season == 0]
    s2 --> s0: update [has_floor && season == 0]
    s3 --> s0: update [has_floor && season == 0]
    s0 --> s1: update [has_floor && season == 1]
    s2 --> s1: update [has_floor && season == 1]
    s3 --> s1: update [has_floor && season == 1]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Spring textures | `_FRUEHLING` | normal | The ground shows its spring look. |  |
| Summer textures | `no suffix` | initial | The ground shows the plain base textures. |  |
| Autumn textures | `_HERBST` | normal | The ground shows its autumn look. |  |
| Snow textures | `_SNOW` | normal | The ground is covered in snow. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Spring textures | update | `has_floor && season == 3` | Snow textures | Winter began: each slot is reloaded as name_SNOW. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:72` |
| 1 | Summer textures | update | `has_floor && season == 3` | Snow textures | Winter began: each slot is reloaded as name_SNOW. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:72` |
| 2 | Autumn textures | update | `has_floor && season == 3` | Snow textures | Winter began: each slot is reloaded as name_SNOW. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:72` |
| 3 | Spring textures | update | `has_floor && season == 2` | Autumn textures | Autumn began: each slot is reloaded as name_HERBST. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:115` |
| 4 | Summer textures | update | `has_floor && season == 2` | Autumn textures | Autumn began: each slot is reloaded as name_HERBST. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:115` |
| 5 | Snow textures | update | `has_floor && season == 2` | Autumn textures | The season jumped to autumn (for example after loading): each slot is reloaded as name_HERBST. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:115` |
| 6 | Summer textures | update | `has_floor && season == 0` | Spring textures | The season jumped to spring: each slot is reloaded as name_FRUEHLING. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:158` |
| 7 | Autumn textures | update | `has_floor && season == 0` | Spring textures | The season jumped to spring: each slot is reloaded as name_FRUEHLING. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:158` |
| 8 | Snow textures | update | `has_floor && season == 0` | Spring textures | The snow melts: each slot is reloaded as name_FRUEHLING. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:158` |
| 9 | Spring textures | update | `has_floor && season == 1` | Summer textures | Summer began: the suffix is cut off and the base texture is loaded if it exists. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:201` |
| 10 | Autumn textures | update | `has_floor && season == 1` | Summer textures | The season jumped to summer: the suffix is cut off and the base texture is loaded if it exists. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:201` |
| 11 | Snow textures | update | `has_floor && season == 1` | Summer textures | The season jumped to summer: the suffix is cut off and the base texture is loaded if it exists. |  | `d3_ResolveTexturePath` `d3_ReloadFloorTextureSlot` | `d3_UpdateTerrainSeasonTextures.c:201` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateTerrainSeasonTextures() | Called by d3_UpdateSeasonTextures after the object textures were switched. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_floor` | input | bool | 1 |  | d3_CurrentFloor is set. |
| `season` | input | int | 1 | 0 = spring (_FRUEHLING), 1 = summer (no suffix), 2 = autumn (_HERBST), 3 = winter (_SNOW) | gm_GetSeason(gm_GameTime). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateTerrainSeasonTextures` | C source | RELOC | GOLDTL `0x00516040` | [`d3_UpdateTerrainSeasonTextures.c`](../../../../src/Develop/Units/d3/d3_UpdateTerrainSeasonTextures.c) |
| `d3_UpdateSeasonTextures` | C source | RELOC | GOLDTL `0x004e4ec0` | [`d3_UpdateSeasonTextures.c`](../../../../src/Develop/Units/d3/d3_UpdateSeasonTextures.c) |

## Notes

- The state is not stored in a variable. The function finds it by searching the slot names for a suffix (lines 39, 82, 125, 168), stopping at the first match.
- Season = round & 3, with 0 spring, 1 summer, 2 autumn, 3 winter (confirmed by the maintainer); the suffixes agree: FRUEHLING is German for spring, HERBST for autumn, and summer is the unsuffixed season 1.
- If a suffixed file is missing the slot gets the plain name, so the next call sees no suffix and reloads all slots again. The model shows the intended state.
- d3_UpdateSeasonTextures first walks the scene objects twice (mask 0xc0) with d3_ApplyVegetationTextureSet and d3_ApplySeasonTextureSet. Those callbacks are not covered by this machine.
- The initial state summer is a placeholder. The real one comes from the texture names in the loaded floor.
- Gold 0x00512900 and GOLDDETL 0x00500ab0 share the C text.
