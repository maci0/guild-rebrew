# Shared texture surface reference count

Generated from [`data/ui/ui-d2-texture-surface-refcount.json`](../../data/ui/ui-d2-texture-surface-refcount.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Shape banks for hardware drawing pack their frames into texture surfaces that several shape nodes can share. d2_AppendShapeNode raises the +0x48 count of every surface a node uses when the node joins a bank; d2_ReleaseSurfaceGroup lowers it and releases the surface, its bytes and its slot in the global totals when no node uses it any more.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-texture-surface-refcount)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 4 | `surface->refs (+0x48)` |

Not yet reviewed by a second reader.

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

- d2_BuildShapeBank (SIZE_MISMATCH) creates the surfaces and raises d2_TextureSurfaceCount and d2_TextureMemoryBytes; it was not read for this machine.
