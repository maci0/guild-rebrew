# Effects and battle objects

Generated from [`data/engine3d/map-engine3d-effects.json`](../../data/engine3d/map-engine3d-effects.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Effects and battle objects: the 10 machines of this part of the game and what activates them. Game code starts an effect, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-effects)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 11 | 20 |  |

![Effects and battle objects](../../svg/engine3d/map-engine3d-effects.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Cannon tower volley slots" as s1
    state "Particle effect object lifecycle" as s2
    state "Particle emitter lifecycle" as s3
    state "Particle vertex buffer write cursor" as s4
    state "Pot grenade slot fuse and explosion" as s5
    state "Rock debris particles" as s6
    state "Sensenmann event" as s7
    state "Smoke puff activity window" as s8
    state "Snow effect lifecycle" as s9
    state "Thrown bomb slot" as s10
    [*] --> s0
    s0 --> s1: to-d3-cannon-projectile-slots
    s1 --> s0: done
    s0 --> s2: to-d3-particle-effect-lifecycle
    s2 --> s0: done
    s0 --> s3: to-d3-particle-emitter-lifecycle
    s3 --> s0: done
    s0 --> s4: to-d3-render-vertex-buffer-cursor
    s4 --> s0: done
    s0 --> s5: to-d3-mine-explosion
    s5 --> s0: done
    s0 --> s6: to-d3-rock-debris-particles
    s6 --> s0: done
    s0 --> s7: to-evt-sensenmann
    s7 --> s0: done
    s0 --> s8: to-d3-smoke-particle-window
    s8 --> s0: done
    s0 --> s9: to-d3-snow-effect
    s9 --> s0: done
    s0 --> s10: to-cut-active-bombs
    s10 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Cannon tower volley slots |  | normal | gm_CannonTowers holds eight slots, one per firing cannon position, each with up to three cannonballs. d3_UpdateCannonProjectiles advances every ball of a slot whose volley mask 2 is set, shows a kugel (ball) model for it, hands impacts to the game rules and ends the volley when all three balls are at rest. | [Cannon tower volley slots](d3-cannon-projectile-slots.md) |
| Particle effect object lifecycle |  | normal | A particle effect (smoke, blood, sparks, debris) is a mesh object with an update callback at +0x310. d3_UpdateAndRenderEffect calls the callback every frame, draws the live particles batched by texture, and frees the whole effect as soon as the callback reports that it is finished. | [Particle effect object lifecycle](d3-particle-effect-lifecycle.md) |
| Particle emitter lifecycle |  | normal | Life of an emitter made by d3_CreateParticleEmitter. The first settings word picks the update callback (0 directed, 1 drift, 2 stepped). | [Particle emitter lifecycle](d3-particle-emitter-lifecycle.md) |
| Particle vertex buffer write cursor |  | normal | Ring-style write position in the shared dynamic vertex buffer tp_d3_RenderVertexBuffer that d3_UpdateAndRenderEffect fills with particle point sprites. | [Particle vertex buffer write cursor](d3-render-vertex-buffer-cursor.md) |
| Pot grenade slot fuse and explosion |  | normal | d3_UpdateMineExplosions watches the pot grenades (item 0x176, Topfgranate in A_Obj.dat) placed in a battle; the function name says mine, but the weapon it looks up is the pot grenade. Each slot holds a grenade object whose fuse is an object animation. | [Pot grenade slot fuse and explosion](d3-mine-explosion.md) |
| Rock debris particles |  | normal | One debris particle of the rock effect updated by d3_UpdateRockDebrisParticles. A burst request (bit 0x01 of emitter+0x20) launches every inactive particle. | [Rock debris particles](d3-rock-debris-particles.md) |
| Sensenmann event |  | normal | The Sensenmann (grim reaper) event sends a reaper figure through the town while the track 'Der Seuchenzug' (the plague procession) plays. | [Sensenmann (grim reaper) event](evt-sensenmann.md) |
| Smoke puff activity window |  | normal | One keyframe record of a smoke track updated by d3_UpdateSmokeParticles. A puff is active only while the tick lies inside its window (startTick to startTick + duration). | [Smoke puff activity window](d3-smoke-particle-window.md) |
| Snow effect lifecycle |  | normal | The screen space snow effect. d3_CreateSnowEffect allocates the 0x94 byte record and the flake list, seeds every flake with random coordinates in -1..1 and loads the Schneeflocke texture. d3_SetSnowEffectOptions changes count, wind and size targets. d3_UpdateSnowFlakes moves every flake by its drift, by the camera movement and rotation since the last update, wraps each coordinate back into -1..1 and projects it. | [Snow effect lifecycle](d3-snow-effect.md) |
| Thrown bomb slot |  | normal | A timed bomb (item 0x174) thrown in a fight occupies one of 32 slots (scene object and spawn tick). cut_UpdateActiveBombs lets it explode 350 ticks later, hurts every fighter within 170 units and frees the slot. | [Thrown bomb slot](cut-active-bombs.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3-cannon-projectile-slots |  | Cannon tower volley slots | Game code starts an effect. |  |  |  |
| 1 | Cannon tower volley slots | done |  | Between frames | Cannon tower volley slots has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3-particle-effect-lifecycle |  | Particle effect object lifecycle | Game code starts an effect. |  |  |  |
| 3 | Particle effect object lifecycle | done |  | Between frames | Particle effect object lifecycle has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-d3-particle-emitter-lifecycle |  | Particle emitter lifecycle | Game code starts an effect. |  |  |  |
| 5 | Particle emitter lifecycle | done |  | Between frames | Particle emitter lifecycle has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-d3-render-vertex-buffer-cursor |  | Particle vertex buffer write cursor | Game code starts an effect. |  |  |  |
| 7 | Particle vertex buffer write cursor | done |  | Between frames | Particle vertex buffer write cursor has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3-mine-explosion |  | Pot grenade slot fuse and explosion | Game code starts an effect. |  |  |  |
| 9 | Pot grenade slot fuse and explosion | done |  | Between frames | Pot grenade slot fuse and explosion has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-d3-rock-debris-particles |  | Rock debris particles | Game code starts an effect. |  |  |  |
| 11 | Rock debris particles | done |  | Between frames | Rock debris particles has finished its step and control returns to the caller. |  |  |  |
| 12 | Between frames | to-evt-sensenmann |  | Sensenmann event | Game code starts an effect. |  |  |  |
| 13 | Sensenmann event | done |  | Between frames | Sensenmann event has finished its step and control returns to the caller. |  |  |  |
| 14 | Between frames | to-d3-smoke-particle-window |  | Smoke puff activity window | Game code starts an effect. |  |  |  |
| 15 | Smoke puff activity window | done |  | Between frames | Smoke puff activity window has finished its step and control returns to the caller. |  |  |  |
| 16 | Between frames | to-d3-snow-effect |  | Snow effect lifecycle | Game code starts an effect. |  |  |  |
| 17 | Snow effect lifecycle | done |  | Between frames | Snow effect lifecycle has finished its step and control returns to the caller. |  |  |  |
| 18 | Between frames | to-cut-active-bombs |  | Thrown bomb slot | Game code starts an effect. |  |  |  |
| 19 | Thrown bomb slot | done |  | Between frames | Thrown bomb slot has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3-cannon-projectile-slots` | Cannon tower volley slots | Game code starts an effect: Cannon tower volley slots. |
| `to-d3-particle-effect-lifecycle` | Particle effect object lifecycle | Game code starts an effect: Particle effect object lifecycle. |
| `to-d3-particle-emitter-lifecycle` | Particle emitter lifecycle | Game code starts an effect: Particle emitter lifecycle. |
| `to-d3-render-vertex-buffer-cursor` | Particle vertex buffer write cursor | Game code starts an effect: Particle vertex buffer write cursor. |
| `to-d3-mine-explosion` | Pot grenade slot fuse and explosion | Game code starts an effect: Pot grenade slot fuse and explosion. |
| `to-d3-rock-debris-particles` | Rock debris particles | Game code starts an effect: Rock debris particles. |
| `to-evt-sensenmann` | Sensenmann event | Game code starts an effect: Sensenmann (grim reaper) event. |
| `to-d3-smoke-particle-window` | Smoke puff activity window | Game code starts an effect: Smoke puff activity window. |
| `to-d3-snow-effect` | Snow effect lifecycle | Game code starts an effect: Snow effect lifecycle. |
| `to-cut-active-bombs` | Thrown bomb slot | Game code starts an effect: Thrown bomb slot. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCannonProjectiles` | C source | RELOC | GOLDTL `0x004efde0` | [`d3_UpdateCannonProjectiles.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonProjectiles.c) |
| `d3_UpdateAndRenderEffect` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00452740` | [`d3_UpdateAndRenderEffect.c`](../../../../src/Develop/Units/d3/d3_UpdateAndRenderEffect.c) |
| `d3_CreateParticleEmitter` | C source | RELOC | GOLDTL `0x00454460` | [`d3_CreateParticleEmitter.c`](../../../../src/Develop/Units/m_alloc/d3_CreateParticleEmitter.c) |
| `d3_InitRenderVertexBuffer` | C source | RELOC | GOLDDETL `0x00447b30` | [`d3_InitRenderVertexBuffer.c`](../../../../src/Develop/Units/d3/d3_InitRenderVertexBuffer.c) |
| `d3_UpdateMineExplosions` | native disassembly | NEAR_MATCHING | GOLDTL `0x004cf6b0` | [`d3_UpdateMineExplosions.c`](../../../../src/Develop/Units/d3/d3_UpdateMineExplosions.c) |
| `d3_UpdateRockDebrisParticles` | C source | RELOC | GOLDTL `0x00418210` | [`d3_UpdateRockDebrisParticles.c`](../../../../src/Develop/Units/d3/d3_UpdateRockDebrisParticles.c) |
| `EvtSensenmann` | C source | RELOC | GOLDTL `0x00558e80` | [`EvtSensenmann.c`](../../../../src/Develop/Units/d3/EvtSensenmann.c) |
| `d3_UpdateSmokeParticles` | C source | RELOC | GOLDTL `0x00417f00` | [`d3_UpdateSmokeParticles.c`](../../../../src/Develop/Units/d3/d3_UpdateSmokeParticles.c) |
| `d3_CreateSnowEffect` | C source | RELOC | GOLDTL `0x00416060` | [`d3_CreateSnowEffect.c`](../../../../src/Develop/Units/m_alloc/d3_CreateSnowEffect.c) |
| `cut_UpdateActiveBombs` | C source | RELOC | GOLDTL `0x004cf180` | [`cut_UpdateActiveBombs.c`](../../../../src/Develop/Units/d3/cut_UpdateActiveBombs.c) |

## Sub-machines

- [Cannon tower volley slots](d3-cannon-projectile-slots.md): gm_CannonTowers holds eight slots, one per firing cannon position, each with up to three cannonballs. d3_UpdateCannonProjectiles advances every ball of a slot whose volley mask 2 is set, shows a kugel (ball) model for it, hands impacts to the game rules and ends the volley when all three balls are at rest. A slot whose release mask 4 is set is freed (id -1) once it has no volley.
- [Particle effect object lifecycle](d3-particle-effect-lifecycle.md): A particle effect (smoke, blood, sparks, debris) is a mesh object with an update callback at +0x310. d3_UpdateAndRenderEffect calls the callback every frame, draws the live particles batched by texture, and frees the whole effect as soon as the callback reports that it is finished.
- [Particle emitter lifecycle](d3-particle-emitter-lifecycle.md): Life of an emitter made by d3_CreateParticleEmitter. The first settings word picks the update callback (0 directed, 1 drift, 2 stepped). A finite emitter (bit 0x01 of the flag byte at +0xd5) is armed for one burst, spawns, and ends when its expired counter reaches the spawn limit: the callback then returns 0. An endless emitter keeps refilling dead particle slots on every update.
- [Particle vertex buffer write cursor](d3-render-vertex-buffer-cursor.md): Ring-style write position in the shared dynamic vertex buffer tp_d3_RenderVertexBuffer that d3_UpdateAndRenderEffect fills with particle point sprites. Each texture group of an effect is locked from the cursor and drawn as a point list; when the remaining particles do not fit, the cursor wraps to 0 and the lock discards the old contents, otherwise it appends without overwriting data the GPU may still read.
- [Pot grenade slot fuse and explosion](d3-mine-explosion.md): d3_UpdateMineExplosions watches the pot grenades (item 0x176, Topfgranate in A_Obj.dat) placed in a battle; the function name says mine, but the weapon it looks up is the pot grenade. Each slot holds a grenade object whose fuse is an object animation. When the animation reports finished, the grenade goes off: smoke, earth debris and an explosion effect appear, the floor cell is cleared and rebuilt, the sound Explosion_s plays, fighters within 100 units are hurt and the grenade object is destroyed. The timed bomb (item 0x174) is handled separately by cut_UpdateActiveBombs (cut-active-bombs).
- [Rock debris particles](d3-rock-debris-particles.md): One debris particle of the rock effect updated by d3_UpdateRockDebrisParticles. A burst request (bit 0x01 of emitter+0x20) launches every inactive particle. A flying particle falls under gravity, bounces on the floor height with damped velocity, comes to rest once its vertical speed after a bounce is below 0.2, and loses alpha every update until it is switched off.
- [Sensenmann (grim reaper) event](evt-sensenmann.md): The Sensenmann (grim reaper) event sends a reaper figure through the town while the track 'Der Seuchenzug' (the plague procession) plays. He moves to a building, is turned to face the next target building, then moves on, until his visit count is used up and he heads back to his start place. Any harm he does is not in this file.
- [Smoke puff activity window](d3-smoke-particle-window.md): One keyframe record of a smoke track updated by d3_UpdateSmokeParticles. A puff is active only while the tick lies inside its window (startTick to startTick + duration). Inside the window it moves along its direction by the progress fraction, and its level rises linearly until peakProgress and then decays.
- [Snow effect lifecycle](d3-snow-effect.md): The screen space snow effect. d3_CreateSnowEffect allocates the 0x94 byte record and the flake list, seeds every flake with random coordinates in -1..1 and loads the Schneeflocke texture. d3_SetSnowEffectOptions changes count, wind and size targets. d3_UpdateSnowFlakes moves every flake by its drift, by the camera movement and rotation since the last update, wraps each coordinate back into -1..1 and projects it.
- [Thrown bomb slot](cut-active-bombs.md): A timed bomb (item 0x174) thrown in a fight occupies one of 32 slots (scene object and spawn tick). cut_UpdateActiveBombs lets it explode 350 ticks later, hurts every fighter within 170 units and frees the slot.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
