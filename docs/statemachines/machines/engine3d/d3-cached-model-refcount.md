# Cached AGF model reference count

Generated from [`data/engine3d/d3-cached-model-refcount.json`](../../data/engine3d/d3-cached-model-refcount.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md)

A model loaded by d3_LoadCachedModel is linked into d3_ModelListSentinel and gets d3_ReleaseAGFMesh as its release callback at +0x1ec. The reference count at +0x1e0 rises when d3_AcquireModel loads it and each time d3_AttachModelPart attaches it to an object and falls on every release call; at 0 or below the model is unlinked and its textures, meshes and arrays are freed. Scene reset and engine shutdown call the callback on the list head until the list is empty.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-cached-model-refcount)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 7 | `model +0x1e0 (reference count)` |

Reviewed: a second reader compared every transition with the code.

![Cached AGF model reference count](../../svg/engine3d/d3-cached-model-refcount.svg)

```mermaid
stateDiagram-v2
    state "Not loaded" as s0
    state "Loaded and referenced" as s1
    [*] --> s0
    s0 --> s1: acquire [!cached && load_ok]
    s0 --> s0: acquire [!cached && !load_ok]
    s1 --> s1: acquire [cached]
    s1 --> s1: attach
    s0 --> s0: attach
    s1 --> s1: release [refs ＞ 1]
    s1 --> s0: release [refs ≤ 1]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not loaded |  | initial | No model with this name is in d3_ModelListSentinel. |  |
| Loaded and referenced |  | normal | The model is linked into d3_ModelListSentinel with the release, bounds and radius callbacks set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not loaded | acquire | `!cached && load_ok` | Loaded and referenced | The model is loaded, appended to the model list and counted once. The extra part (variant -1) and, when (d3_ModelDetailMode & 0x7f) == 1, LOD variants 1 and 2 are loaded and counted the same way. | `refs = refs + 1` | `d3_LoadCachedModel` `d3_LoadAGF` | `d3_AcquireModel.c:37` |
| 1 | Not loaded | acquire | `!cached && !load_ok` | Not loaded | The AGF file is missing or fails to load and 0 is returned. The extra part (variant -1) and, in LOD mode 1, LOD variants 1 and 2 are still loaded and counted (d3_AcquireModel.c:39-53). |  | `d3_LoadCachedModel` | `d3_AcquireModel.c:35` |
| 2 | Loaded and referenced | acquire | `cached` | Loaded and referenced | A cache hit returns the model without raising the count. |  |  | `d3_AcquireModel.c:28` |
| 3 | Loaded and referenced | attach |  | Loaded and referenced | An object attaches the cached model: it copies the model texture set (raising each texture reference) and the model count rises by one, so this object holds its own reference. | `refs++` | `d3_FindCachedModel` `d3_AddRefTexture` | `d3_AttachModelPart.c:372` |
| 4 | Not loaded | attach |  | Not loaded | The model is not in the cache, so nothing is attached and no count changes. |  |  | `d3_AttachModelPart.c:335` |
| 5 | Loaded and referenced | release | `refs > 1` | Loaded and referenced | Other references remain, so the model stays. | `refs = refs - 1` |  | `d3_ReleaseAGFMesh.c:28` |
| 6 | Loaded and referenced | release | `refs <= 1` | Not loaded | The last reference is gone: the model is unlinked from d3_ModelListSentinel, its textures are released, the texture and index arrays are freed, the original and optimized COM meshes are released and the block is freed. | `refs = refs - 1` | `d3_ReleaseTexture` `m_FreeTracked` | `d3_ReleaseAGFMesh.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `acquire` | d3_AcquireModel(base, alt) | A caller (for example gm_InitGameSession, cut_SetupBattleArena, the animal model queue) asks for a model by name. |
| `release` | model->release (+0x1ec) | d3_ReleaseAGFMesh is called through the callback, by d3_ReleaseObjectResources for an object's model or by the list drain in d3_ResetScene and d3_Shutdown, and directly by d3_ReleaseModelIfUsed (tail jump at GOLDTL 0x0044c456, only when the count is above 0) when the animal model queue is emptied. |
| `attach` | d3_AttachModelPart(entity, part, id) | A scene object (read by rd_object through d3_AttachCachedModelParts) takes an already cached model as its main part, extra part or LOD part. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `refs` | internal | int | 0 |  | Reference count at +0x1e0. The model block comes from m_alloc, which zero-fills, so it starts at 0. |
| `cached` | input | bool | 0 |  | d3_FindCachedModel found the model by its variant name or base name. |
| `load_ok` | input | bool | 1 |  | d3_LoadAGF returned a model for the asset path. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_AcquireModel` | C source | RELOC | GOLDTL `0x0044c310` | [`d3_AcquireModel.c`](../../../../src/Develop/Units/d3/d3_AcquireModel.c) |
| `d3_LoadCachedModel` | C source | RELOC | GOLDTL `0x0044c0e0` | [`d3_LoadCachedModel.c`](../../../../src/Develop/Units/d3/d3_LoadCachedModel.c) |
| `d3_ReleaseAGFMesh` | C source | RELOC | GOLDTL `0x0044a120` | [`d3_ReleaseAGFMesh.c`](../../../../src/Develop/Units/d3/d3_ReleaseAGFMesh.c) |
| `d3_AttachModelPart` | C source | RELOC | GOLDTL `0x00449ba0` | [`d3_AttachModelPart.c`](../../../../src/Develop/Units/d3/d3_AttachModelPart.c) |

## Notes

- d3_ResetScene.c:78 and d3_Shutdown.c:227 call the release callback of d3_ModelListHead in a loop until the list is empty, so a model with several references is released once per remaining reference.
- Because a cache hit in d3_AcquireModel does not raise the count, several holders of one model can share a single reference. The only other code that raises +0x1e0 is d3_AttachModelPart (GOLDTL 0x00449ba0, RELOC, increment at 0x00449da4), called four times from d3_AttachCachedModelParts for the main part, the extra part and LOD parts 1 and 2; a scan of all GOLDTL functions for writes to displacement 0x1e0 finds no other model writer (d2_CreateElementCore 0x00469bc0 writes +0x1e0 of a GUI control, a different record).
