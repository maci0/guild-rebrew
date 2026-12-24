# Particle emitter lifecycle

Generated from [`data/engine3d/d3-particle-emitter-lifecycle.json`](../../data/engine3d/d3-particle-emitter-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

Life of an emitter made by d3_CreateParticleEmitter. The first settings word picks the update callback (0 directed, 1 drift, 2 stepped). A finite emitter (bit 0x01 of the flag byte at +0xd5) is armed for one burst, spawns, and ends when its expired counter reaches the spawn limit: the callback then returns 0. An endless emitter keeps refilling dead particle slots on every update.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-particle-emitter-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 6 | 12 | `emitter+0xd4, emitter+0xd5` |

Reviewed: a second reader compared every transition with the code.

![Particle emitter lifecycle](../../svg/engine3d/d3-particle-emitter-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No emitter" as s0
    state "Select update callback" as s1
    state "Endless emission" as s2
    state "Burst armed" as s3
    state "Burst draining" as s4
    state "Finished" as s5
    [*] --> s0
    s0 --> s1: create
    s1 --> s0: [mode ＞ 2 || !alloc_ok]
    s1 --> s3: [finite]
    s1 --> s2
    s2 --> s2: update
    s2 --> s2: particle-expired
    s3 --> s4: update
    s4 --> s4: particle-expired
    s4 --> s5: update [expired ≥ limit]
    s4 --> s4: update
    s4 --> s3: retrigger
    s2 --> s2: retrigger
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No emitter |  | initial | No particle effect exists yet. |  |
| Select update callback |  | choice | The effect description names one of three behaviours. Each has its own per-frame update routine. |  |
| Endless emission |  | normal | A lasting effect such as chimney smoke or a fire: every particle that dies is replaced. | [Emitter particle life phases](d3-emitter-particle-life.md) |
| Burst armed | `+0xd5 & 0x03 == 0x03` | normal | A one-time effect such as an explosion or a puff is ready to release its particles on the next frame. Expired counter reset to 0 and trigger bit set at creation. |  |
| Burst draining |  | normal | The burst is out. The effect lives until its particles have faded. Trigger consumed. Particles age and expire. | [Emitter particle phase oscillators](d3-emitter-particle-phase.md) |
| Finished |  | final | The one-time effect is over. The update callback returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No emitter | create |  | Select update callback | Game code asks for a new particle effect at a position. |  |  | `d3_CreateParticleEmitter:15` |
| 1 | Select update callback | automatic | `mode > 2 \|\| !alloc_ok` | No emitter | The behaviour number is unknown or memory ran out, so no effect appears. Returns 0. |  |  | `d3_CreateParticleEmitter:46` |
| 2 | Select update callback | automatic | `finite` | Burst armed | A one-time effect is created and primed for a single burst. 0xa4 bytes of settings are copied to system+0x34 first. | `expired = 0`<br>`trigger = 1`<br>`ret = 1` | `d3_CreateParticleSystem` `d3_SetEffectPosition` `d3_SetEffectDirection` | `d3_CreateParticleEmitter:89` |
| 3 | Select update callback | automatic |  | Endless emission | A lasting effect starts and will run until something else removes it. | `ret = 1` | `d3_CreateParticleSystem` `d3_SetEffectPosition` `d3_SetEffectDirection` | `d3_CreateParticleEmitter:47` |
| 4 | Endless emission | update |  | Endless emission | A frame passes: dead particles are replaced and live ones move and fade. | `prewarm = 0`<br>`trigger = 0`<br>`ret = 1` |  | `d3_UpdateDirectedEmitter:177` |
| 5 | Endless emission | particle-expired |  | Endless emission | A particle of a lasting effect ended. It only raises a counter that nothing checks in this mode. | `expired++` |  | `d3_UpdateDirectedEmitter:173` |
| 6 | Burst armed | update |  | Burst draining | The burst is released: the particles appear. Up to limit dead slots are spawned in this update. | `prewarm = 0`<br>`trigger = 0`<br>`ret = expired >= limit ? 0 : 1` |  | `d3_UpdateDirectedEmitter:180` |
| 7 | Burst draining | particle-expired |  | Burst draining | One particle of the burst has faded away. | `expired++` |  | `d3_UpdateDirectedEmitter:173` |
| 8 | Burst draining | update | `expired >= limit` | Finished | All particles of the burst are gone. The effect reports that it is finished so its owner can remove it. | `ret = 0` |  | `d3_UpdateDirectedEmitter:184` |
| 9 | Burst draining | update |  | Burst draining | A frame passes while particles of the burst are still visible. With the gate bit clear, dead slots are respawned here as well. | `ret = 1` |  | `d3_UpdateDirectedEmitter:184` |
| 10 | Burst draining | retrigger |  | Burst armed | The effect is asked for another burst. | `trigger = 1` |  | `d3_UpdateDirectedEmitter:46` |
| 11 | Endless emission | retrigger |  | Endless emission | A trigger on a lasting effect lets a gated emitter spawn on the next frame. | `trigger = 1` |  | `d3_UpdateDirectedEmitter:46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | d3_CreateParticleEmitter | Game code creates a particle effect from a settings block. |
| `update` | update callback with a new tick | The effect's per-frame update, called with the current game tick. |
| `particle-expired` | a particle passed its lifetime | See d3-emitter-particle-life. |
| `retrigger` | trigger bit set again | Bit 0x02 of +0xd5 set by the script command TriggerEmitter (GOLDTL 0x004107b0), registered in evt_RegisterSceneCommands. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 | 0 = directed (d3_UpdateDirectedEmitter), 1 = drift (d3_UpdateDriftEmitter), 2 = stepped (d3_StepParticleEmitter), 3 = unknown | emitterSettings[0]. |
| `alloc_ok` | input | bool | 1 |  | d3_CreateParticleSystem returned a system. |
| `finite` | input | bool | 1 |  | Bit 0x01 of +0xd5 in the copied settings. |
| `gated` | input | bool | 0 |  | Bit 0x80 of +0xd4: spawn only while the trigger bit is set, and limit = count (+0xd8) * capacity fraction (+0xb4, fmul at 0x00452cda and 0x004534d1); +0xb0 is the position limit on z. |
| `limit` | input | int | 4 | 1.. | Spawn limit of one update. |
| `trigger` | internal | bool | 0 |  | Bit 0x02 of +0xd5. Cleared at the end of every update. |
| `prewarm` | internal | bool | 0 |  | Bit 0x20 of +0xd4. Cleared at the end of the first update. |
| `expired` | internal | int | 0 |  | Expired particle counter at +0x20. |
| `ret` | output | int | 1 |  | Callback return value. 0 tells the caller the emitter is done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_CreateParticleEmitter` | C source | RELOC | GOLDTL `0x00454460` | [`d3_CreateParticleEmitter.c`](../../../../src/Develop/Units/d3/d3_CreateParticleEmitter.c) |
| `d3_UpdateDirectedEmitter` | C source | RELOC | GOLDTL `0x00452c60` | [`d3_particle_emitters.c`](../../../../src/Develop/Units/d3/d3_particle_emitters.c) |
| `d3_UpdateDriftEmitter` | C source | RELOC | GOLDTL `0x00453470` | [`d3_particle_emitters.c`](../../../../src/Develop/Units/d3/d3_particle_emitters.c) |

## Sub-machines

- [Emitter particle life phases](d3-emitter-particle-life.md): One particle slot (0x54 bytes) of a directed or drift emitter. A dead slot is spawned when the emitter still has spawn budget. A live particle is aged on every update: alpha fades in until fadeInEndAge, follows the opacity wave until fadeOutStartAge, fades out until lifetimeEndAge, then the slot dies and the emitter's expired counter grows.
- [Emitter particle phase oscillators](d3-emitter-particle-phase.md): Each live particle carries five phase angles: opacityPhase, sizePhase and positionPhaseX, Y, Z. Each starts at a random angle in 0..2*pi, advances by elapsed ticks times its emitter rate on every update, and is folded back with fmod 2*pi. Their sines scale the opacity, point size and position offsets.

## Notes

- Both callbacks return 1 without any work when the tick equals the stored last update tick (+0x24).
- The expired counter is only reset at creation, so a retriggered finite emitter ends as soon as the old count still meets the limit.
- d3_UpdateDriftEmitter (d3_UpdateDriftEmitter:1) has the same flag handling as the directed variant (d3_UpdateDriftEmitter:18,54,274-284). It differs only in spawn geometry.
- d3_StepParticleEmitter (mode 2) lives in another file and is not modeled here.
- Other writers of the flag byte +0xd4 after creation: the script commands SetEmitterInitFill (GOLDTL 0x004105a0, mask 0x20), SetEmitterRebirthFill (0x00410600, mask 0x40) and SetEmitterIsTrigger (0x004106b0, mask 0x80), all RELOC. So a script can re-arm the one-update prewarm or switch an emitter to gated spawning while it runs; the model treats gated and prewarm as fixed. Gold keeps these flags 8 bytes earlier (TriggerEmitter sets +0xcd in d3_TriggerEmitter).
- TriggerEmitter (GOLDTL 0x004107b0, RELOC) sets the trigger bit for scripts after checking the handle with m_is_tracked. The update callback is the +0x310 callback of the particle system, so a 0 return makes d3_UpdateAndRenderEffect free the system itself (call at 0x00452ba5, see d3-particle-effect-lifecycle).
