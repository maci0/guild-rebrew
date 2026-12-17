# Surface creation by storage flags and pixel format

Generated from [`data/ui/ui-gfx-create-surface.json`](../../data/ui/ui-gfx-create-surface.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Allocates a 0x40 byte surface record from a template and gives it pixel storage. The flags argument routes the call: plain heap memory, an existing DirectDraw surface that the template already carries, or a new DirectDraw offscreen surface whose pixel format comes from the screen or from the requested bit depth.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-gfx-create-surface)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 14 | `flags argument, surf->external (+0x38), surf->ddSurface (+0x20), surf->bpp (+0x14)` |

Reviewed: a second reader compared every transition with the code.

![Surface creation by storage flags and pixel format](../../svg/ui/ui-gfx-create-surface.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Route by flags" as s1
    state "Describe DirectDraw surface" as s2
    state "CreateSurface result" as s3
    state "Fill derived fields" as s4
    [*] --> s0
    s0 --> s0: create [!allocOk]
    s0 --> s1: create
    s1 --> s4: [!templateDd && !external && !(flags & 2)]
    s1 --> s4: [external && templateDd]
    s1 --> s2: [(flags & 2) && !external]
    s1 --> s4
    s2 --> s3: [flags & 1]
    s2 --> s3: [bpp == 8]
    s2 --> s3: [bpp == 15]
    s2 --> s3: [bpp == 16]
    s2 --> s3
    s3 --> s0: [!ddCreated]
    s3 --> s4
    s4 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No creation call is in progress. |  |
| Route by flags |  | choice | Storage route test at 0x00478d18 on the DirectDraw pointer, the external flag and flag 0x02. |  |
| Describe DirectDraw surface |  | choice | Fill the surface description at 0x00478dcd, from the screen or from the bit depth. |  |
| CreateSurface result |  | choice | Test at 0x00478f09 whether CreateSurface returned a surface. |  |
| Fill derived fields |  | choice | Common tail at 0x00478f6b that fills the derived fields. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | create | `!allocOk` | Idle | No memory for the record: return null. | `ret = 0`<br>`storage = 0` |  | `0x00478cd9` |
| 1 | Idle | create |  | Route by flags | Copy 16 dwords from the template. Flag 0x04 sets +0x38 to 1. Flag 0x01 replaces the bit depth with the screen depth. | `storage = 0`<br>`pfFlags = 0`<br>`redMask = 0`<br>`greenMask = 0`<br>`caps = 0`<br>`external = templateExternal \|\| ((flags & 4) != 0)`<br>`bpp = (flags & 1) ? screenBpp : templateBpp` |  | `0x00478cf4` |
| 2 | Route by flags | automatic | `!templateDd && !external && !(flags & 2)` | Fill derived fields | Heap surface: pitch (+0x0c) = (bpp >> 3) * width (+0x04), pixel block of height (+0x08) * pitch bytes tagged "gfx:gfx_CreateSurface:s->data" goes to +0x1c. | `storage = 1` | `m_alloc` | `0x00478d2b` |
| 3 | Route by flags | automatic | `external && templateDd` | Fill derived fields | Adopt the DirectDraw surface from the template: GetSurfaceDesc (vtable +0x58) supplies height, width, bit depth and pitch, and the pixel pointer +0x1c is cleared. | `storage = 2` |  | `0x00478d5b` |
| 4 | Route by flags | automatic | `(flags & 2) && !external` | Describe DirectDraw surface | New DirectDraw surface: description size 0x7c, flags 0x1007 (caps, height, width, pixel format), height and width from the record. | `caps = ((flags & 8) << 8) \| 0x40` |  | `0x00478db4` |
| 5 | Route by flags | automatic |  | Fill derived fields | No storage branch applies (for example external without a DirectDraw surface). The record keeps the template's pointers. |  |  | `0x00478da5` |
| 6 | Describe DirectDraw surface | automatic | `flags & 1` | CreateSurface result | Screen format: the description is first filled by GetSurfaceDesc on the primary surface (pointer at 0x631208), so its pixel format is kept. | `pfFlags = 1` |  | `0x00478dd1` |
| 7 | Describe DirectDraw surface | automatic | `bpp == 8` | CreateSurface result | 8 bit: pixel format flags 0x60, bit count 8. | `pfFlags = 0x60` |  | `0x00478e97` |
| 8 | Describe DirectDraw surface | automatic | `bpp == 15` | CreateSurface result | 15 bit: RGB 555, masks 0x7c00, 0x3e0, 0x1f, alpha mask 0. | `pfFlags = 0x40`<br>`redMask = 0x7c00`<br>`greenMask = 0x3e0` |  | `0x00478e76` |
| 9 | Describe DirectDraw surface | automatic | `bpp == 16` | CreateSurface result | 16 bit: RGB 565, masks 0xf800, 0x7e0, 0x1f, alpha mask 0. | `pfFlags = 0x40`<br>`redMask = 0xf800`<br>`greenMask = 0x7e0` |  | `0x00478e55` |
| 10 | Describe DirectDraw surface | automatic |  | CreateSurface result | Any other depth: only the pixel format size 0x20 and the bit count are set. |  |  | `0x00478e9f` |
| 11 | CreateSurface result | automatic | `!ddCreated` | Idle | CreateSurface left the pointer null. The code still tags it, stores 0 at +0x20 and loads the vtable through the null pointer for the SetColorKey call at 0x00478f00, which faults before the null test at 0x00478f09. The free and return null branch at 0x00478f0f is therefore reached only if that call does not fault. | `ret = 0`<br>`storage = 0` | `d3d_LogResultError` `dd_SetSurfaceStringTag` `m_FreeTracked` | `0x00478f0f` |
| 12 | CreateSurface result | automatic |  | Fill derived fields | The surface is tagged "gfx_CreateSurface", stored at +0x20, SetColorKey (vtable +0x74) makes colour 0 transparent, and GetSurfaceDesc supplies the real height, width, bit depth and pitch. A nonzero HRESULT from CreateSurface is logged on this path too. | `storage = 3` | `d3d_LogResultError` `dd_SetSurfaceStringTag` | `0x00478f25` |
| 13 | Fill derived fields | automatic |  | Idle | The new surface is ready to be drawn on and is returned to the caller. The last fields are set: +0x24 = 0, +0x10 = pitch / (bpp >> 3), +0x28 = 0, +0x2c = template +0x04, +0x30 = template +0x08 (clip rectangle 0, 0, width, height). | `ret = 1` |  | `0x00478f6b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | gfx_CreateSurface(template, flags) | The game needs a new picture buffer, in normal memory or on the graphics card. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `allocOk` | input | bool | 1 |  | m_alloc(0x40, "gfx:gfx_CreateSurface:s") returned a block. |
| `flags` | input | int | 3 |  | Second argument. 0x01 take the bit depth from the screen, 0x02 create a DirectDraw surface, 0x04 mark the record as external, 0x08 request system memory for the DirectDraw surface. Callers pass 3, 0xb or a stored value. |
| `templateDd` | input | bool | 0 |  | The template's field +0x20 (DirectDraw surface pointer) is not null. |
| `templateExternal` | input | bool | 0 |  | The template's field +0x38 is nonzero. |
| `templateBpp` | input | int | 16 | 8 = 8, 15 = 15, 16 = 16, 24 = 24, 32 = 32 | The template's bit depth byte at +0x14. |
| `screenBpp` | input | int | 16 |  | Byte at 0x63121c, the bit depth of the display mode. |
| `ddCreated` | input | bool | 1 |  | IDirectDraw::CreateSurface (vtable +0x18) stored a surface pointer. |
| `bpp` | internal | int | 0 |  | surf +0x14 while the call runs. |
| `external` | internal | bool | 0 |  | The new record only borrows its pixel storage, so it must not be freed with the record (surface field +0x38). |
| `storage` | output | int | 0 | 0 = none, 1 = heap pixels, 2 = adopted DirectDraw surface, 3 = new DirectDraw surface | Where the pixels live after the call. |
| `pfFlags` | output | int | 0 | 0 = not set, 1 = copied from the primary surface, 64 = 0x40 RGB, 96 = 0x60 RGB, 8 bit palette | Pixel format flags put into the surface description (description +0x4c). 1 stands for the description copied from the primary surface. |
| `redMask` | output | int | 0 |  | Red bit mask of the requested format. |
| `greenMask` | output | int | 0 |  | Green bit mask of the requested format. |
| `caps` | output | int | 0 |  | Surface caps requested: 0x40 (offscreen plain), plus 0x800 (system memory) when flag 0x08 is set. |
| `ret` | output | bool | 0 |  | 1 when a surface record is returned, 0 for a null result. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gfx_CreateSurface` | native disassembly | STUB | GOLD `0x00478cb0` | [`gfx_CreateSurface.c`](../../../../src/Develop/Units/d2.v1/gfx_CreateSurface.c) |

## Notes

- The C body is a STUB and only GOLD has an address row. Everything here was read from the GOLD bytes at 0x00478cb0 (target Europa1400Gold.exe).
- After CreateSurface the code calls vtable slot +0x74 of the new surface with the arguments (8, pointer to a local) at 0x00478f06. Slot +0x74 is method 29 of the IDirectDrawSurface interfaces, SetColorKey; 8 is DDCKEY_SRCBLT, and the local DDCOLORKEY is zeroed at 0x00478cc3, so colour 0 (black) becomes the transparent source colour for blits. The slot +0x58 call is GetSurfaceDesc (method 22), which fits the same layout.
- The blue mask 0x1f is the same for 15 and 16 bit and is not shown as an output variable.
- The GOLDTL counterpart is not listed under this file in functions.tsv. Callers in the shared sources (d2_CreateGuiWindow, d2_CreateRenderableForm, d2_CloneSurface, d2_LoadCityMapImage) pass flags 0xb, 3 or a copied value.
- The CreateSurface HRESULT is stored in 0x14661a4 and logged (GFX.C line 0x43f) whenever it is nonzero, independent of whether a surface pointer came back (0x00478ebe..0x00478ed6).
