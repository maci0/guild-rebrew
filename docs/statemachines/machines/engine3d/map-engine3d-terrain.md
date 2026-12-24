# Terrain, sky and light

Generated from [`data/engine3d/map-engine3d-terrain.json`](../../data/engine3d/map-engine3d-terrain.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Terrain, sky and light: the 11 machines of this part of the game and what activates them. Time, season or the camera position changes, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-terrain)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 12 | 22 |  |

![Terrain, sky and light](../../svg/engine3d/map-engine3d-terrain.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Daylight phase and scene lighting" as s1
    state "Flickering lights" as s2
    state "Floor chunk LOD step with hysteresis" as s3
    state "Floor tile texture build" as s4
    state "Hourly weather and sky blend" as s5
    state "Scene path supermap on demand" as s6
    state "Sky dome update and draw" as s7
    state "Sun rays fade in and out" as s8
    state "Terrain mesh detail step" as s9
    state "Terrain surface type cache" as s10
    state "Terrain textures by season" as s11
    [*] --> s0
    s0 --> s1: to-d3-daylight-phase
    s1 --> s0: done
    s0 --> s2: to-d3-light-flicker
    s2 --> s0: done
    s0 --> s3: to-d3-floor-chunk-lod
    s3 --> s0: done
    s0 --> s4: to-d3-gold-floor-tile-texture-build
    s4 --> s0: done
    s0 --> s5: to-d3-weather-sky-blend
    s5 --> s0: done
    s0 --> s6: to-d3sm-scene-supermap
    s6 --> s0: done
    s0 --> s7: to-d3-sky-dome-update
    s7 --> s0: done
    s0 --> s8: to-d3-sun-rays-fade
    s8 --> s0: done
    s0 --> s9: to-d3-floor-detail-level
    s9 --> s0: done
    s0 --> s10: to-d3-terrain-surface-type-cache
    s10 --> s0: done
    s0 --> s11: to-d3-terrain-season-textures
    s11 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Daylight phase and scene lighting |  | normal | d3_UpdateDaylightPhase turns the game clock into a position on a 0 to 600 timeline with six thresholds between night, dawn, day, dusk and night. The position selects one of seven lighting presets and a blend fraction toward the next one. | [Daylight phase and scene lighting](d3-daylight-phase.md) |
| Flickering lights |  | normal | Torches and fires flicker: every light of this kind fades between two random brightness values. When the period of the light is over, the reached value becomes the start and a new random target is drawn. | [Flickering lights](d3-light-flicker.md) |
| Floor chunk LOD step with hysteresis |  | normal | Each of the 64 floor chunks draws at LOD step 1, 2 or 4. d3_SelectFloorChunkLod derives the wanted step from the chunk's view distance, but a chunk that already has a step keeps it until the new step was wanted for more than eight calls. | [Floor chunk LOD step with hysteresis](d3-floor-chunk-lod.md) |
| Floor tile texture build |  | normal | GOLD d3_BuildFloorTileTextures prepares the ground textures of the terrain tiles. A texture is drawn into its surface once (built flag at description +0x40) and handed to the texture cache once (bit 0x80 of resource +0x68). | [Floor tile texture build (GOLD)](d3-gold-floor-tile-texture-build.md) |
| Hourly weather and sky blend |  | normal | d3_UpdateWeatherAndSkyBlend applies the weather slot of the current game hour. | [Hourly weather and sky blend](d3-weather-sky-blend.md) |
| Scene path supermap on demand |  | normal | Each scene context keeps its path supermap pointer at scene+0xb0. d3sm_GetSceneSuperMap (or d3sm_GetObjectSuperMap for the scene of an object) returns it and builds it on first use from the scene's floor with resolution scene+0xb4. | [Scene path supermap on demand](d3sm-scene-supermap.md) |
| Sky dome update and draw |  | normal | Per frame sky work: rebuild the dome mesh when it was invalidated, advance the alpha fade and texture scroll of every layer, find the last fully opaque layer and draw from it to the end of the list. | [Sky dome update and draw](d3-sky-dome-update.md) |
| Sun rays fade in and out |  | normal | The sun ray effect (Sonnenstrahlen) is one transparent model that follows the camera and turns slowly toward the scene light pLicht. SonnenstrahlenAktiv holds the fade direction: 1 while the rays appear, -1 while they vanish, 0 when steady. | [Sun rays fade in and out](d3-sun-rays-fade.md) |
| Terrain mesh detail step |  | normal | Chooses how coarse the terrain mesh is drawn. Bits 2 to 4 of the floor's render flags hold one of three modes, and d3_FloorDetailStep holds the matching grid step 1, 2 or 4. | [Terrain mesh detail step](d3-floor-detail-level.md) |
| Terrain surface type cache |  | normal | The surface type of a floor cell, which the supermap build (d3sm_BuildFromTerrain, GOLD d3_ResampleTerrainSupermap) stores per supermap cell, comes from the texture layer of the cell. | [Terrain surface type cache](d3-terrain-surface-type-cache.md) |
| Terrain textures by season |  | normal | The eight terrain texture slots of the floor carry a season suffix in their file names: _FRUEHLING (spring), none (summer), _HERBST (autumn), _SNOW (winter). | [Terrain textures by season](d3-terrain-season-textures.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3-daylight-phase |  | Daylight phase and scene lighting | Time, season or the camera position changes. |  |  |  |
| 1 | Daylight phase and scene lighting | done |  | Between frames | Daylight phase and scene lighting has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3-light-flicker |  | Flickering lights | Time, season or the camera position changes. |  |  |  |
| 3 | Flickering lights | done |  | Between frames | Flickering lights has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-d3-floor-chunk-lod |  | Floor chunk LOD step with hysteresis | Time, season or the camera position changes. |  |  |  |
| 5 | Floor chunk LOD step with hysteresis | done |  | Between frames | Floor chunk LOD step with hysteresis has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-d3-gold-floor-tile-texture-build |  | Floor tile texture build | Time, season or the camera position changes. |  |  |  |
| 7 | Floor tile texture build | done |  | Between frames | Floor tile texture build has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3-weather-sky-blend |  | Hourly weather and sky blend | Time, season or the camera position changes. |  |  |  |
| 9 | Hourly weather and sky blend | done |  | Between frames | Hourly weather and sky blend has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-d3sm-scene-supermap |  | Scene path supermap on demand | Time, season or the camera position changes. |  |  |  |
| 11 | Scene path supermap on demand | done |  | Between frames | Scene path supermap on demand has finished its step and control returns to the caller. |  |  |  |
| 12 | Between frames | to-d3-sky-dome-update |  | Sky dome update and draw | Time, season or the camera position changes. |  |  |  |
| 13 | Sky dome update and draw | done |  | Between frames | Sky dome update and draw has finished its step and control returns to the caller. |  |  |  |
| 14 | Between frames | to-d3-sun-rays-fade |  | Sun rays fade in and out | Time, season or the camera position changes. |  |  |  |
| 15 | Sun rays fade in and out | done |  | Between frames | Sun rays fade in and out has finished its step and control returns to the caller. |  |  |  |
| 16 | Between frames | to-d3-floor-detail-level |  | Terrain mesh detail step | Time, season or the camera position changes. |  |  |  |
| 17 | Terrain mesh detail step | done |  | Between frames | Terrain mesh detail step has finished its step and control returns to the caller. |  |  |  |
| 18 | Between frames | to-d3-terrain-surface-type-cache |  | Terrain surface type cache | Time, season or the camera position changes. |  |  |  |
| 19 | Terrain surface type cache | done |  | Between frames | Terrain surface type cache has finished its step and control returns to the caller. |  |  |  |
| 20 | Between frames | to-d3-terrain-season-textures |  | Terrain textures by season | Time, season or the camera position changes. |  |  |  |
| 21 | Terrain textures by season | done |  | Between frames | Terrain textures by season has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3-daylight-phase` | Daylight phase and scene lighting | Time, season or the camera position changes: Daylight phase and scene lighting. |
| `to-d3-light-flicker` | Flickering lights | Time, season or the camera position changes: Flickering lights. |
| `to-d3-floor-chunk-lod` | Floor chunk LOD step with hysteresis | Time, season or the camera position changes: Floor chunk LOD step with hysteresis. |
| `to-d3-gold-floor-tile-texture-build` | Floor tile texture build | Time, season or the camera position changes: Floor tile texture build (GOLD). |
| `to-d3-weather-sky-blend` | Hourly weather and sky blend | Time, season or the camera position changes: Hourly weather and sky blend. |
| `to-d3sm-scene-supermap` | Scene path supermap on demand | Time, season or the camera position changes: Scene path supermap on demand. |
| `to-d3-sky-dome-update` | Sky dome update and draw | Time, season or the camera position changes: Sky dome update and draw. |
| `to-d3-sun-rays-fade` | Sun rays fade in and out | Time, season or the camera position changes: Sun rays fade in and out. |
| `to-d3-floor-detail-level` | Terrain mesh detail step | Time, season or the camera position changes: Terrain mesh detail step. |
| `to-d3-terrain-surface-type-cache` | Terrain surface type cache | Time, season or the camera position changes: Terrain surface type cache. |
| `to-d3-terrain-season-textures` | Terrain textures by season | Time, season or the camera position changes: Terrain textures by season. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateDaylightPhase` | C source | RELOC | GOLDTL `0x0052a960` | [`d3_UpdateDaylightPhase.c`](../../../../src/Develop/Units/d3/d3_UpdateDaylightPhase.c) |
| `d3_ApplyLightFlicker` | native disassembly | RELOC | GOLD `0x00451f00` | [`d3_ApplyLightFlicker.c`](../../../../src/Develop/Units/d3/d3_ApplyLightFlicker.c) |
| `d3_SelectFloorChunkLod` | C source | RELOC | GOLDTL `0x0043bc30` | [`d3_SelectFloorChunkLod.c`](../../../../src/Develop/Units/d3/d3_SelectFloorChunkLod.c) |
| `d3_BuildFloorTileTextures` | native disassembly | RELOC | GOLD `0x00446180` | [`d3_BuildFloorTileTextures.c`](../../../../src/Develop/Units/d3/d3_BuildFloorTileTextures.c) |
| `d3_UpdateWeatherAndSkyBlend` | C source | RELOC | GOLD `0x005301d0` | [`d3_UpdateWeatherAndSkyBlend.c`](../../../../src/Develop/Units/d3/d3_UpdateWeatherAndSkyBlend.c) |
| `d3sm_GetSceneSuperMap` | C source | RELOC | GOLDTL `0x004026f0` | [`d3sm_supermaps.c`](../../../../src/Develop/Units/d3/d3sm_supermaps.c) |
| `d3_UpdateAndRenderSky` | C source | RELOC | GOLDTL `0x00459530` | [`d3_sky.c`](../../../../src/Develop/Units/d3/d3_sky.c) |
| `d3_UpdateSunRays` | native disassembly | RELOC | GOLDTL `0x00418860` | [`d3_UpdateSunRays.c`](../../../../src/Develop/Units/d3/d3_UpdateSunRays.c) |
| `d3_UpdateSceneDetailLevel` | C source | RELOC | GOLDTL `0x00516de0` | [`d3_UpdateSceneDetailLevel.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneDetailLevel.c) |
| `d3sm_GetCellMaterial` | C source | RELOC | GOLDTL `0x0045a2e0` | [`d3sm_GetCellMaterial.c`](../../../../src/Develop/Units/d3/d3sm_GetCellMaterial.c) |
| `d3_UpdateTerrainSeasonTextures` | C source | RELOC | GOLDTL `0x00516040` | [`d3_UpdateTerrainSeasonTextures.c`](../../../../src/Develop/Units/d3/d3_UpdateTerrainSeasonTextures.c) |

## Sub-machines

- [Daylight phase and scene lighting](d3-daylight-phase.md): d3_UpdateDaylightPhase turns the game clock into a position on a 0 to 600 timeline with six thresholds between night, dawn, day, dusk and night. The position selects one of seven lighting presets and a blend fraction toward the next one. Small changes are skipped to save work, and during a lightning flash the normal lighting is frozen so the flash is not overwritten.
- [Flickering lights](d3-light-flicker.md): Torches and fires flicker: every light of this kind fades between two random brightness values. When the period of the light is over, the reached value becomes the start and a new random target is drawn.
- [Floor chunk LOD step with hysteresis](d3-floor-chunk-lod.md): Each of the 64 floor chunks draws at LOD step 1, 2 or 4. d3_SelectFloorChunkLod derives the wanted step from the chunk's view distance, but a chunk that already has a step keeps it until the new step was wanted for more than eight calls.
- [Floor tile texture build (GOLD)](d3-gold-floor-tile-texture-build.md): GOLD d3_BuildFloorTileTextures prepares the ground textures of the terrain tiles. A texture is drawn into its surface once (built flag at description +0x40) and handed to the texture cache once (bit 0x80 of resource +0x68).
- [Hourly weather and sky blend](d3-weather-sky-blend.md): d3_UpdateWeatherAndSkyBlend applies the weather slot of the current game hour. It starts count transitions for snow and rain, takes the largest slot value of the previous, current and next hour as the intensity, feeds wind to both effects, swaps the sky cloud texture by intensity class, and sets the cloud layer strength and the scroll speeds.
- [Scene path supermap on demand](d3sm-scene-supermap.md): Each scene context keeps its path supermap pointer at scene+0xb0. d3sm_GetSceneSuperMap (or d3sm_GetObjectSuperMap for the scene of an object) returns it and builds it on first use from the scene's floor with resolution scene+0xb4. A scene whose universe is not loaded is selected and initialised for the build and released again afterwards. A map built for the active scene other than the main universe is copied to the character path grid with ch_BackupGrid.
- [Sky dome update and draw](d3-sky-dome-update.md): Per frame sky work: rebuild the dome mesh when it was invalidated, advance the alpha fade and texture scroll of every layer, find the last fully opaque layer and draw from it to the end of the list.
- [Sun rays fade in and out](d3-sun-rays-fade.md): The sun ray effect (Sonnenstrahlen) is one transparent model that follows the camera and turns slowly toward the scene light pLicht. SonnenstrahlenAktiv holds the fade direction: 1 while the rays appear, -1 while they vanish, 0 when steady. A fade takes 500 game ticks. After a fade out the model is destroyed.
- [Terrain mesh detail step](d3-floor-detail-level.md): Chooses how coarse the terrain mesh is drawn. Bits 2 to 4 of the floor's render flags hold one of three modes, and d3_FloorDetailStep holds the matching grid step 1, 2 or 4. The main view follows the terrain detail option, except that small 64 cell floors and wide city maps always use the finest mesh. Secondary render contexts never use step 4.
- [Terrain surface type cache](d3-terrain-surface-type-cache.md): The surface type of a floor cell, which the supermap build (d3sm_BuildFromTerrain, GOLD d3_ResampleTerrainSupermap) stores per supermap cell, comes from the texture layer of the cell. The eight-entry table mapping layers to the 15 surface names is built from the floor's texture names and remembered together with the floor pointer in d3_CachedTerrainMap; it is rebuilt only when a different floor is queried.
- [Terrain textures by season](d3-terrain-season-textures.md): The eight terrain texture slots of the floor carry a season suffix in their file names: _FRUEHLING (spring), none (summer), _HERBST (autumn), _SNOW (winter). When the season from gm_GetSeason does not match the loaded set, every used slot is reloaded with the new suffix. If no file with the suffix exists, the plain name is loaded instead.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
