# Particle effect object lifecycle

Generated from [`data/engine3d/d3-particle-effect-lifecycle.json`](../../data/engine3d/d3-particle-effect-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

A particle effect (smoke, blood, sparks, debris) is a mesh object with an update callback at +0x310. d3_UpdateAndRenderEffect calls the callback every frame, draws the live particles batched by texture, and frees the whole effect as soon as the callback reports that it is finished.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-particle-effect-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Particle effect object lifecycle](../../svg/engine3d/d3-particle-effect-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No effect" as s0
    state "Running" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s1: create
    s1 --> s2: frame [!has_callback || !cb_alive]
    s1 --> s1: frame [live ＞ 0]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No effect |  | initial | The effect does not exist yet. Nothing is drawn. |  |
| Running |  | normal | The effect is in the scene. Its callback moves, fades and respawns particles each frame; the visible ones are drawn as camera facing quads. | [Emitter particle slot life](d3-emitter-particle-slot.md) |
| Freed |  | final | The callback reported the end of the effect, so the object and its particle buffers were released. The player no longer sees it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No effect | create |  | Running | An effect object is created with its texture, particle capacity and update callback. The rock debris effect is the creation path described here. |  | `d3_CreateParticleSystem` | `d3_SpawnRockDebrisEffect.c:39` |
| 1 | Running | frame | `!has_callback \|\| !cb_alive` | Freed | The update callback returned 0 (all particles burned out) or the effect never had one. The effect removes itself; no owner has to clean it up. |  | `d3_FreeMeshObject` | `0x00452ba5` |
| 2 | Running | frame | `live > 0` | Running | Live particles are grouped by texture variant and drawn with the blend mode of the effect, so the player sees the puff, spray or sparks for this frame. | `draws++` | `d3_FindTextureVariant` `d3_ComposeObserverMatrix` `d3_SetRenderMaterialState` | `0x004527b5` |
| 3 | Running | frame |  | Running | The effect is still running but no particle is visible right now, for example between two bursts. Nothing is drawn. |  |  | `0x00452761` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | d3_CreateParticleSystem() | Game code spawns an effect, for example d3_SpawnRockDebrisEffect when a mine goes off. |
| `frame` | d3_UpdateAndRenderEffect(effect) | The scene pass visits the effect once per frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_callback` | input | bool | 1 |  | The effect has an update callback at +0x310. Each effect type installs its own, for example d3_UpdateRockDebrisParticles. |
| `cb_alive` | input | bool | 1 |  | The callback returned nonzero: the effect still has something to show. |
| `live` | input | int | 4 | 0..64 | Particles with the alive bit (+0x51 bit 0) and an alpha above 0. |
| `draws` | output | int | 0 |  | Frames in which at least one particle batch was drawn. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateAndRenderEffect` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00452740` | [`d3_UpdateAndRenderEffect.c`](../../../../src/Develop/Units/d3/d3_UpdateAndRenderEffect.c) |
| `d3_SpawnRockDebrisEffect` | C source | RELOC | GOLDTL `0x004185a0` | [`d3_SpawnRockDebrisEffect.c`](../../../../src/Develop/Units/d3/d3_SpawnRockDebrisEffect.c) |

## Sub-machines

- [Blood spray burst](d3-blood-spray-particles.md): Callback of the blood spray effect ("Blut", 200 particle slots) that d3_SpawnBlutEffect creates when a character is shot, killed or collapses in a cutscene. d3_SpawnBlutEffect sets the emitter field f_20 to burst size * 2 | 1: mask 1 is the burst request and the remaining bits are the burst size (callers pass 0x40). Drops fall under gravity and die below y -10; the requested burst seeds the free slots among the first burst-size slots; the effect ends when no burst is pending and every drop is dead.
- [Bouncing particle system](d3-bounce-particle-system.md): d3_UpdateParticleSystem drives particles that fly out, bounce off a sphere around the coordinate origin and fade. It is the callback of the building smoke ("Rauch") and score points ("punkte_nm_2") effects. Every call reseeds up to +0x24 dead particles (2 for both effects), so the emission is continuous. The system word at +0x20 carries two masks: mask 1 asks for every particle, live or dead, to be reseeded at once, mask 2 reports that the call updated no live particle.
- [Continuous spark particle respawn](d3-spark-particle-respawn.md): d3_UpdateParticleEmitter keeps a continuous effect alive: each particle rises and dims while alive, is marked dead when its brightness reaches 0, and is reseeded on the next call. The callback always returns 1, so the effect lasts until its owner removes it.
- [Emitter particle slot life](d3-emitter-particle-slot.md): d3_StepParticleEmitter runs the generic emitter used for smoke, fire and dust. Every particle slot is either empty or carries a particle that fades in, holds full opacity, fades out and dies by its age in game ticks. Empty slots are refilled while the emitter has spawn budget.
- [Explosion fragment track](d3-explosion-particles.md): d3_UpdateExplosionParticles moves the fragments of an explosion outward along stored directions for a fixed duration. Progress runs from 0 to 1 over the duration; after that the callback returns 0 and the effect is freed.
- [Spark burst particles](d3-lens-flare-particles.md): d3_UpdateLensFlareParticles (reconstruction name) updates a burst of bright particles. A pending spawn request at +0x20 seeds every dead particle with a random velocity; live particles fall, bounce at the stored floor height, lose alpha and die at alpha 0.

## Notes

- C status SIZE_MISMATCH in GOLDTL and GOLDDETL (0x00447ff0), STUB in GOLD (0x00455a80, 2239 bytes). Read from GOLDTL bytes: the callback load at 0x0045274b and call at 0x00452761, the alive and alpha tests at 0x004527b5 and 0x004527bb, the material state call at 0x004528a4 and the free call at 0x00452ba5.
- GOLDTL 0x004528b0 to 0x00452b10 only writes vertex records, clears the per texture batch counts and calls a COM method at vtable +0x2c twice (0x00452917, 0x00452a29); it writes nothing in the effect object, so it does not affect this machine. GOLD 0x00455a80 has the same lifecycle: it calls the +0x310 callback with the global at 0x006333cc (0x00455aa9) and calls d3_FreeMeshObject (0x0045632c) when there is no callback or it returns 0. Instead of drawing, GOLD queues the live particles into a sort list at 0x00fc2dc8.
- Callbacks documented as child machines: d3-emitter-particle-slot, d3-blood-spray-particles, d3-bounce-particle-system, d3-lens-flare-particles, d3-explosion-particles, d3-spark-particle-respawn. d3_UpdateRockDebrisParticles is not covered by this machine (see d3-rock-debris-particles).
- d3_SpawnRockDebrisEffect creates the system named Erdbrocken_an0 (earth clods) and sets effectState[8] = 1, the burst request that its callback consumes.
- d3_UpdateRain is not a +0x310 callback and is not a source of this machine: its only caller is d3_RenderRainLines (call at 0x00415e7c) and it returns nothing. Read natively at 0x00415710: it moves the rain anchor to the camera, adds wind and camera motion to every drop and wraps each coordinate into the range -1 to 1 by steps of 2 (constants at 0x00662a50, 0x00662a48, 0x006629c8). A coordinate beyond -1000 or 1000 is formatted into a local buffer (Drop %li: X is %f, 0x00415a60) and set to 0. It keeps no state outside the rain record.
- GOLD 0x00455a80 compared with GOLDTL 0x00452740 in full. Lifecycle steps are the same: no +0x310 callback or a 0 return frees the effect (GOLD d3_FreeMeshObject 0x0045632c, GOLDTL d3_FreeMeshObject 0x00452ba5); both pass the effect and one global (GOLD 0x006333cc, GOLDTL 0x006b7fac) to the callback. The draw part differs because GOLD has the software renderer: it builds a view matrix (d3_BuildViewMatrix 0x00455b02) and, for each particle (stride 0x54, count +0xd0) with alive bit +0x51 bit 0 and a nonzero byte +0x4f, transforms it to view space, updates the global near and far depth (0x00fc5344, 0x00fc5338), tests it against the viewport bounds 0x00fc2930..0x00fc293c, writes four vertices (stride 0x50 at +0xdc, texture from d3_FindTextureFrame or +0xd4, colour scaled by alpha when texture flag +0x6e bit 0 is set) with clip outcode bits 0 to 3, and marks its two triangles (+0xe0, stride 0x28) visible with bit 7 of +0x24. It then appends the visible triangles, at most the free room of the sort list, to the depth sort list at 0x00fc2dc8 (count 0x00fc2dcc); with the byte at 0x00633450 clear it first recomputes the vertex fog byte +0x42 and uses a float depth key. GOLD writes no other field of the effect object, so the states and transitions of this machine hold for GOLD too.
