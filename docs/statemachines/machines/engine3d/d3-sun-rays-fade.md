# Sun rays fade in and out

Generated from [`data/engine3d/d3-sun-rays-fade.json`](../../data/engine3d/d3-sun-rays-fade.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

The sun ray effect (Sonnenstrahlen) is one transparent model that follows the camera and turns slowly toward the scene light pLicht. SonnenstrahlenAktiv holds the fade direction: 1 while the rays appear, -1 while they vanish, 0 when steady. A fade takes 500 game ticks. After a fade out the model is destroyed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-sun-rays-fade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 8 | `SonnenstrahlenAktiv` |

Reviewed: a second reader compared every transition with the code.

![Sun rays fade in and out](../../svg/engine3d/d3-sun-rays-fade.svg)

```mermaid
stateDiagram-v2
    state "No sun rays" as s0
    state "Fading in" as s1
    state "Shown" as s2
    state "Fading out" as s3
    [*] --> s0
    s0 --> s1: create
    s1 --> s3: stop
    s2 --> s3: stop
    s1 --> s2: update [ready && elapsed ≥ 500]
    s1 --> s1: update [ready]
    s3 --> s0: update [ready && elapsed ≥ 500]
    s3 --> s3: update [ready]
    s2 --> s2: update [ready]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No sun rays | `SonnenstrahlenObjekt == 0` | initial | No ray model exists. The sky shows no sun rays. |  |
| Fading in | `Aktiv == 1` | normal | The rays become visible over 500 ticks. |  |
| Shown | `Aktiv == 0` | normal | The rays are at full strength. How bright they look depends only on where the camera looks. |  |
| Fading out | `Aktiv == -1` | normal | The rays grow weaker over 500 ticks. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No sun rays | create |  | Fading in | The sun comes out: the model sonnenstrahlen is created at the camera, facing like the scene light, and starts invisible. | `aktiv = 1`<br>`elapsed = 0`<br>`alpha_pm = 0` | `d3_FindSceneObject` `d3_CreateSceneModelObject` `StartSonnenstrahlen` `d3_UpdateSunRays` | `sonnenstrahlen.c:55` |
| 1 | Fading in | stop |  | Fading out | The weather turns before the rays were fully visible. The fade out starts from full strength, so the rays can jump brighter for a moment. | `aktiv = -1`<br>`elapsed = 0` |  | `sonnenstrahlen.c:19` |
| 2 | Shown | stop |  | Fading out | The weather turns and the rays begin to vanish. | `aktiv = -1`<br>`elapsed = 0` |  | `sonnenstrahlen.c:19` |
| 3 | Fading in | update | `ready && elapsed >= 500` | Shown | The fade in is complete (elapsed * 0.002 reached 1). The fade factor of this last fading frame is not clamped, so it can be slightly above 1. | `aktiv = 0`<br>`alpha_pm = elapsed * 2` |  | `0x00418a35` |
| 4 | Fading in | update | `ready` | Fading in | The rays are a little more visible than in the last frame. | `alpha_pm = elapsed * 2` | `d3_ChangeObjectTransparency` | `d3_UpdateSunRays.c:171` |
| 5 | Fading out | update | `ready && elapsed >= 500` | No sun rays | The rays are gone. The model is destroyed and its global pointer cleared. | `aktiv = 0`<br>`alpha_pm = 0` | `d3_DestroySunRayObject` | `0x00418a7d` |
| 6 | Fading out | update | `ready` | Fading out | The rays are a little weaker than in the last frame. | `alpha_pm = 1000 - elapsed * 2` | `d3_ChangeObjectTransparency` | `d3_UpdateSunRays.c:177` |
| 7 | Shown | update | `ready` | Shown | The rays follow the camera and turn toward the light by 0.0002 rad per update. | `alpha_pm = 1000` | `d3_SetNodePosition` `d3_SetObjectRotation` `d3_ChangeObjectTransparency` | `d3_UpdateSunRays.c:186` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | CreateSonnenstrahlen() | d3_UpdateLightningAndThunder (line 58) asks for sun rays in the town scene (context 0) between 11 and 17 o'clock after minute 30, when the weather table gm_SnowProbability is nonzero for this hour and zero for the next, no ray object exists and gm_RandomMod(128) is above 96. A new ray model is created at the camera and the fade in starts. |
| `stop` | StopSonnenstrahlen() | d3_UpdateLightningAndThunder (line 65) stops the rays after minute 30 of a later hour than the one in which the start condition last held, only while a ray object exists. |
| `update` | d3_UpdateSunRays() | Per frame update of the ray object. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | int | 0 | 0.. | gm_GameTicks minus SonnenstrahlenStartZeit, the time since the last start or stop. |
| `ready` | input | bool | 1 |  | The ray object has model data and a camera is active. Without both the update returns at once. |
| `aktiv` | internal | int | 0 | 0 = steady, 1 = fading in, -1 = fading out | SonnenstrahlenAktiv. |
| `alpha_pm` | output | int | 0 | 0..1000 | Fade factor in thousandths before the view angle factors are applied. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSunRays` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00418860` | [`d3_UpdateSunRays.c`](../../../../src/Develop/Units/d3/d3_UpdateSunRays.c) |
| `CreateSonnenstrahlen` | C source | RELOC | GOLDTL `0x00418710` | [`sonnenstrahlen.c`](../../../../src/Develop/DieGildeAddOn/game/sonnenstrahlen.c) |
| `StartSonnenstrahlen` | C source | RELOC | GOLDTL `0x004186f0` | [`sonnenstrahlen.c`](../../../../src/Develop/DieGildeAddOn/game/sonnenstrahlen.c) |
| `StopSonnenstrahlen` | C source | RELOC | GOLDTL `0x004186d0` | [`sonnenstrahlen.c`](../../../../src/Develop/DieGildeAddOn/game/sonnenstrahlen.c) |
| `d3_UpdateLightningAndThunder` | C source | RELOC | GOLDTL `0x00537080` | [`d3_UpdateLightningAndThunder.c`](../../../../src/Develop/Units/d3/d3_UpdateLightningAndThunder.c) |

## Notes

- Read from GoldTL 0x00418860 (626 bytes, C status SIZE_MISMATCH). The three way test on SonnenstrahlenAktiv, both fade limits, the destroy call and the alpha product were checked and agree with the C text.
- Final alpha byte = fade * smoothstep(-1.178, 0, camera pitch) * smoothstep(1.0996, pi, angle between rays and camera heading) * 128. The rays are invisible when the camera looks along them or down.
- CreateSonnenstrahlen and StopSonnenstrahlen are called from d3_UpdateLightningAndThunder (GOLDTL 0x00537080, RELOC) lines 58 and 65. The trigger condition is in the create and stop event docs; d3_LastStormHour remembers the hour of the last start condition.
- StopSonnenstrahlen itself does not check for a ray object, but its only caller (d3_UpdateLightningAndThunder) calls it only while SonnenstrahlenObjekt is nonzero.
- SonnenstrahlenPhase is written by start (0) and stop (the argument) and has no reader in the files of this part.
- Gold d3_UpdateSunRays (0x004172e0, STUB in C) and GOLDDETL 0x00416660 were read natively and have the GOLDTL instruction sequence with relocated addresses. GOLD calls d3_FindSceneObjectGold and d3_DestroySonnenstrahlen and compares the fade out limit with a float 0.0 (0x005eb788) where GOLDTL uses a double 0.0; the fade step is 0.002 per tick in both (500 ticks).
- d3_UpdateSunRays is SIZE_MISMATCH in GoldTL and GOLDDETL and a STUB in Gold. The state part of the GoldTL code (0x00418a02 to 0x00418ac4) was read natively and agrees with the C body: SonnenstrahlenAktiv at 0x006b5cfc, object pointer at 0x006b5cf8, start tick at 0x0067754c.
- The part before 0x00418a02 was read natively too and agrees: the model follows the camera, turns toward pLicht by 0.0002 per frame while the angles differ by 0.01 or more, and two smoothstep factors are computed, from 1.0995574 to pi for the angle to the sun and from -1.1780972 to 0 for the camera pitch.
- Final alpha byte = fade * smoothstep(camera pitch) * smoothstep(angle to sun) * 128.
- Gold names the destroy function d3_DestroySonnenstrahlen; GoldTL and GOLDDETL name it d3_DestroySunRayObject. Both clear SonnenstrahlenAktiv.
- The value 0 of SonnenstrahlenAktiv is also the idle value when no object exists; the object pointer tells the two apart.
