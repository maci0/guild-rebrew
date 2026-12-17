# Texture mip chain build (GOLD)

Generated from [`data/engine3d/d3-gold-mip-chain-build.json`](../../data/engine3d/d3-gold-mip-chain-build.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md)

GOLD d3_BuildTextureMipMaps fills the smaller copies of a DirectDraw texture: it finds the next attached mip surface, scales the current level down into it and calls itself for the next level. Each step event is the next phase of one call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-gold-mip-chain-build)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Texture mip chain build (GOLD)](../../svg/engine3d/d3-gold-mip-chain-build.svg)

```mermaid
stateDiagram-v2
    state "Not building" as s0
    state "Base level readable" as s1
    state "Next level locked" as s2
    state "Level scaled down" as s3
    state "Smaller levels built" as s4
    state "Next level unlocked" as s5
    [*] --> s0
    s0 --> s0: build [!has_next]
    s0 --> s1: build
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not building |  | initial | No level is locked by this call. |  |
| Base level readable |  | normal | The pixels of the current level can be read, locked either by this call or by its caller. |  |
| Next level locked |  | normal | The half size level is locked for writing. |  |
| Level scaled down |  | normal | d3_ScaleSurface wrote the half size picture. |  |
| Smaller levels built |  | normal | The recursive call filled all levels below the next one. |  |
| Next level unlocked |  | normal | The next level is released to DirectDraw. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not building | build | `!has_next` | Not building | The surface pointer is null (0x004371e3) or GetAttachedSurface finds no smaller level (0x00437200): the chain is complete and the call returns. |  |  | `0x004371d0` |
| 1 | Not building | build |  | Base level readable | The outermost call locks the base level; nested calls reuse the description of the level their caller holds locked. | `own_lock = !caller_locked` |  | `0x00437258` |
| 2 | Base level readable | step |  | Next level locked | The attached smaller level is locked. |  |  | `0x004372d4` |
| 3 | Next level locked | step |  | Level scaled down | The base picture is scaled into the smaller level. |  | `d3_ScaleSurface` | `0x00437304` |
| 4 | Level scaled down | step |  | Smaller levels built | The function calls itself with the smaller level as the new base and its description. |  | `d3_BuildTextureMipMaps` | `0x00437314` |
| 5 | Smaller levels built | step |  | Next level unlocked | The smaller level is unlocked. |  |  | `0x00437324` |
| 6 | Next level unlocked | step |  | Not building | The base level is unlocked only if this call locked it. | `own_lock = 0` |  | `0x00437356` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `build` | d3_BuildTextureMipMaps(surface, desc) | A texture was filled and its smaller mip levels are requested. |
| `step` | next phase | The same call continues with its next block; no outside stimulus is involved. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_next` | input | bool | 1 |  | The surface pointer is not null and GetAttachedSurface (vtable +0x30, caps 0x401000) returned a smaller level. |
| `caller_locked` | input | bool | 0 |  | The caller passed a surface description, so the base level is already locked. |
| `own_lock` | internal | bool | 0 |  | This call locked the base level itself. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_BuildTextureMipMaps` | native disassembly | SIZE_MISMATCH | GOLD `0x004371d0` | [`d3_BuildTextureMipMaps.c`](../../../../src/Develop/Units/d3/d3_BuildTextureMipMaps.c) |

## Notes

- Read from Europa1400Gold.exe 0x004371d0 (SIZE_MISMATCH). Lock and Unlock failures are only written to the log; the sequence continues.
- The other functions in d3_BuildTextureMipMaps.c, d3d_LoadTextureResources (0x00437390, 3554 bytes), d3d_SetTexturePaletteAndColorKey (0x00438180) and d3d_CreateSquareTexture (0x004383d0), all SIZE_MISMATCH, were scanned natively for absolute stores and calls. They run fixed sequences of DirectDraw calls (CreateSurface, Lock, d3_ScaleSurface or d3_ConvertSurfaceFormat, Unlock, CreatePalette, SetPalette, SetColorKey, Blt, GetAttachedSurface), each followed by d3d_LogResultError, and the only globals they write are the last HRESULT (0x014661a4) and the last Release count (0x0146356c). No value persists between calls that steers them, so they are not modelled; their arithmetic was not compared with the C.
- In the DirectDraw headers caps 0x401000 are DDSCAPS_TEXTURE with DDSCAPS_MIPMAP.
