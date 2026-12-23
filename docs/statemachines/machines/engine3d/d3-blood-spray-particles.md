# Blood spray burst

Generated from [`data/engine3d/d3-blood-spray-particles.json`](../../data/engine3d/d3-blood-spray-particles.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md) / [Particle effect object lifecycle](d3-particle-effect-lifecycle.md)

Callback of the blood spray effect ("Blut", 200 particle slots) that d3_SpawnBlutEffect creates when a character is shot, killed or collapses in a cutscene. d3_SpawnBlutEffect sets the emitter field f_20 to burst size * 2 | 1: mask 1 is the burst request and the remaining bits are the burst size (callers pass 0x40). Drops fall under gravity and die below y -10; the requested burst seeds the free slots among the first burst-size slots; the effect ends when no burst is pending and every drop is dead.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-blood-spray-particles)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Blood spray burst](../../svg/engine3d/d3-blood-spray-particles.svg)

```mermaid
stateDiagram-v2
    state "Spraying" as s0
    state "Finished" as s1
    [*] --> s0
    s0 --> s1: update [!request && all_dead]
    s0 --> s0: update [request && many_free]
    s0 --> s0: update
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Spraying |  | initial | Drops are in the air or a burst is pending. Each drop moves along its velocity, is pulled down and disappears once it is more than 10 units below its origin. |  |
| Finished |  | final | All drops are gone and no new burst was asked for. The return value 0 makes the effect free itself. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Spraying | update | `!request && all_dead` | Finished | The last drop fell out of view and nobody asked for more: the spray is over. | `ret = 0`<br>returns `0` |  | `d3_UpdateBloodSprayParticles.c:80` |
| 1 | Spraying | update | `request && many_free` | Spraying | Enough slots are free, so every free slot among the first burst-size slots is launched as a new drop with a random direction, and the request is cleared. | `request = 0`<br>`bursts++`<br>`ret = 1`<br>returns `1` |  | `d3_UpdateBloodSprayParticles.c:84` |
| 2 | Spraying | update |  | Spraying | Drops are still flying, or a burst is requested but too few slots are free yet. The request stays pending. | `ret = 1`<br>returns `1` |  | `d3_UpdateBloodSprayParticles.c:114` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateBloodSprayParticles(emitter) | Per frame callback from d3_UpdateAndRenderEffect. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `request` | internal | bool | 1 |  | Mask 1 of f_20: a burst of drops is wanted. d3_SpawnBlutEffect sets it when it creates the effect (d3_SpawnBlutEffect.c:85) and the burst clears it. |
| `all_dead` | input | bool | 0 |  | No slot has its alive bit after this update. |
| `many_free` | input | bool | 1 |  | More free slots than the burst size f_20 >> 1 (0x40 from every caller found). |
| `bursts` | output | int | 0 |  | Bursts seeded. |
| `ret` | output | int | 1 |  | Return value; 0 frees the effect. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateBloodSprayParticles` | C source | RELOC | GOLDTL `0x00417870` | [`d3_UpdateBloodSprayParticles.c`](../../../../src/Develop/Units/d3/d3_UpdateBloodSprayParticles.c) |

## Notes

- GOLDDETL twin at 0x00415670. No GOLD address is listed for this callback, although its spawner d3_SpawnBlutEffect has one (GOLD 0x00415e90).
- A drop is killed when its next y is below -10.0 (line 62).
- No writer of the request bit other than d3_SpawnBlutEffect was found by grep, so each effect sprays one burst; a new wound creates a new effect (callers cut_ResolveDuelShot.c:71, cut_TriggerUnitCollapse.c:21, cut_unit_defeat_and_pickup.c:66).
