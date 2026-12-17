# Shared texture surface reference count

Generated from [`data/ui/ui-d2-texture-surface-refcount.json`](../../data/ui/ui-d2-texture-surface-refcount.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Shape banks for hardware drawing pack their frames into texture surfaces that several shape nodes can share. d2_AppendShapeNode raises the +0x48 count of every surface a node uses when the node joins a bank; d2_ReleaseSurfaceGroup lowers it and releases the surface, its bytes and its slot in the global totals when no node uses it any more.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-texture-surface-refcount)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 5 | `surface->refs (+0x48)` |

Reviewed: a second reader compared every transition with the code.

![Shared texture surface reference count](../../svg/ui/ui-d2-texture-surface-refcount.svg)

```mermaid
stateDiagram-v2
    state "0 created" as s0
    state "＞ 0 in use" as s1
    state "released" as s2
    [*] --> s0
    s0 --> s1: append
    s1 --> s1: append
    s1 --> s1: release [refs ＞ 1]
    s1 --> s2: release [refs ≤ 1]
    s0 --> s2: release
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 created | `0` | initial | d2_BuildShapeBank has made the surface and counted its bytes, but no node of a bank holds it yet. |  |
| > 0 in use |  | normal | One or more shape nodes draw from the surface. |  |
| released |  | final | The surface was released and its bytes taken off d2_TextureMemoryBytes. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 created | append |  | > 0 in use | The first node using the surface joins a bank. | `refs++` |  | `d2_AppendShapeNode.c:28` |
| 1 | > 0 in use | append |  | > 0 in use | Another node shares the surface. | `refs++` |  | `d2_AppendShapeNode.c:28` |
| 2 | > 0 in use | release | `refs > 1` | > 0 in use | One of several nodes goes away; the surface stays. | `refs--` |  | `d2_ReleaseSurfaceGroup.c:30` |
| 3 | > 0 in use | release | `refs <= 1` | released | The last node goes away, so the texture surface is released and taken off the memory and surface totals. | `refs--`<br>`surfaces--` | `d2_ReleaseSurface` | `d2_ReleaseSurfaceGroup.c:31` |
| 4 | 0 created | release |  | released | A surface group that never joined a bank is freed: the count drops below 1 at once and the surface is released. The HUD bars (d2_DestroyAllHudPanels) and the city map preview (d2_LoadCityMapImage, d2_ClearPreviewTexture) are freed this way. | `refs--`<br>`surfaces--` | `d2_ReleaseSurface` | `d2_ReleaseSurfaceGroup.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `append` | d2_AppendShapeNode(node, bank) | A shape node that uses this surface is added to a shape bank. |
| `release` | d2_ReleaseSurfaceGroup(node) | A shape node is freed together with its surface list. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `refs` | output | int | 0 |  | Number of shape nodes that use the surface. |
| `surfaces` | output | int | 1 |  | d2_TextureSurfaceCount: texture surfaces alive. d2_BuildShapeBank counts a surface when it creates it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_AppendShapeNode` | C source | EXACT | GOLDTL `0x0047ac20` | [`d2_AppendShapeNode.c`](../../../../src/Develop/Units/d2.v1/d2_AppendShapeNode.c) |
| `d2_ReleaseSurfaceGroup` | C source | RELOC | GOLDTL `0x0047ac60` | [`d2_ReleaseSurfaceGroup.c`](../../../../src/Develop/Units/m_alloc/d2_ReleaseSurfaceGroup.c) |

## Notes

- d2_BuildShapeBank (SIZE_MISMATCH) creates the surfaces and raises d2_TextureSurfaceCount and d2_TextureMemoryBytes; it was not read in full for this machine.
- d2_BuildShapeBank is a second writer of +0x48. When DXT5 textures are on, it copies each finished sheet into a new DXT5 surface, points every node of that sheet at it and raises the new surface's count once per node (native 0x0047b53d..0x0047b55b). The old sheet surface, whose count d2_AppendShapeNode had raised, is then released directly with d2_ReleaseSurface (0x0047b562), outside this count.
