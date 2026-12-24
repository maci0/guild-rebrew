# Shadow texture cache slot

Generated from [`data/engine3d/d3-shadow-texture-cache-slot.json`](../../data/engine3d/d3-shadow-texture-cache-slot.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene frame render pass order](d3-render-scene-frame.md) / [Shadow map slot per object and light](d3-shadow-map-slot.md)

Shadow textures are kept in a fixed pool (d3s_ShadowCacheEntries). A shadow that needs a render texture of a given size asks d3_AcquireCachedShadowTexture. The pool gives out an empty slot first, then an old slot of the same size, then any old slot, and takes the slot away from its previous owner. A slot used in the current frame is never taken.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-shadow-texture-cache-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 | `slot->key` |

Reviewed: a second reader compared every transition with the code.

![Shadow texture cache slot](../../svg/engine3d/d3-shadow-texture-cache-slot.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "Bound to a shadow" as s1
    [*] --> s0
    s0 --> s1: acquire
    s1 --> s1: acquire [no_empty && same_size && oldest && age ＞ max_age]
    s1 --> s1: acquire [no_empty && same_flag && oldest && age ＞ 1]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty | `key == 0` | initial | The slot holds no texture and has no owner. |  |
| Bound to a shadow | `key > 0` | normal | The slot holds a texture of size key and one shadow record points to it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty | acquire |  | Bound to a shadow | The first empty slot of the pool is taken. A new texture named shadow* is created in the requested size. |  | `d3_BindShadowMapTexture` `d3_CreateTexture` | `d3_AcquireCachedShadowTexture:16` |
| 1 | Bound to a shadow | acquire | `no_empty && same_size && oldest && age > max_age` | Bound to a shadow | The oldest slot of the right size has not been used for long enough. It changes owner and keeps its texture, so nothing is allocated. |  | `d3_BindShadowMapTexture` | `d3_AcquireCachedShadowTexture:20` |
| 2 | Bound to a shadow | acquire | `no_empty && same_flag && oldest && age > 1` | Bound to a shadow | No slot of the right size is free. The oldest slot of any size that was not used in the last frame is taken, its texture released and a new one created. |  | `d3_BindShadowMapTexture` `d3_ReleaseTexture` `d3_CreateTexture` | `d3_AcquireCachedShadowTexture:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `acquire` | d3_AcquireCachedShadowTexture(owner, flag, key, stamp) | A shadow asks for a texture. The event is seen from one slot of the pool. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `same_size` | input | bool | 0 |  | The request has the slot's size key and flag byte. |
| `same_flag` | input | bool | 1 |  | The request has the slot's flag byte. |
| `age` | input | int | 0 | 0.. | Request stamp minus the slot's stamp: frames since the slot was last bound. |
| `max_age` | input | int | 4 | 0.. | d3s_ShadowCacheSlotSize: the age after which a same size slot may be reused. |
| `oldest` | input | bool | 1 |  | The slot has the smallest stamp among the candidates of the scan. |
| `no_empty` | input | bool | 1 |  | No slot with key 0 exists in the pool. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_AcquireCachedShadowTexture` | C source | RELOC | GOLDTL `0x00456630` | [`d3_shadow_textures.c`](../../../../src/Develop/Units/d3/d3_shadow_textures.c) |
| `d3_BindShadowMapTexture` | C source | RELOC | GOLDTL `0x00456590` | [`d3_shadow_textures.c`](../../../../src/Develop/Units/d3/d3_shadow_textures.c) |

## Notes

- Binding (d3_BindShadowMapTexture:1) clears the previous owner's pointer (*t->owner = 0), so the shadow that lost its texture sees an empty record and has to ask again.
- If nothing can be taken the function returns 0 and the shadow gets no texture in this frame (d3_AcquireCachedShadowTexture:35).
- The owner field index differs: owner[3] in the TL builds, owner[2] in Gold.
- The texture is recreated only when size or flag differ (d3_BindShadowMapTexture:15). Gold calls d3_CreateSceneTexture and d3_ReleaseTexture.
- The parent machine d3-shadow-map-slot belongs to another part. It has no state link to this machine. The caller is d3_UpdateNodeShadowMap:93.
- max_age has a placeholder initial value. The real one is set by d3s_CreateCache.
