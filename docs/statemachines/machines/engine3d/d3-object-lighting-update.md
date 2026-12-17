# GOLD per object vertex relighting

Generated from [`data/engine3d/d3-object-lighting-update.json`](../../data/engine3d/d3-object-lighting-update.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene frame render pass order](d3-render-scene-frame.md)

GOLD d3_UpdateObjectLighting recomputes the vertex colours of one object: select the LOD page, refresh the view transform, fill ambient light, collect and accumulate the lights that reach the object, convert to vertex colours and update child lights.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-lighting-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![GOLD per object vertex relighting](../../svg/engine3d/d3-object-lighting-update.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "LOD and view" as s1
    state "Collect lights" as s2
    state "Accumulate lights" as s3
    state "Vertex colours" as s4
    [*] --> s0
    s0 --> s0: update [!has_page || no_light_flag]
    s0 --> s1: update
    s1 --> s2: step
    s2 --> s3: step [light_count ＞ 0]
    s2 --> s4: step
    s3 --> s4: step
    s4 --> s0: step [hardware]
    s4 --> s0: step [!hardware]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The object is not being relit. Its vertex colours from the last update stay in use. |  |
| LOD and view |  | normal | Render lock incremented, d3_UpdateObjectLodAndLighting: view position, bounding radius squared, d3_UpdateObjectLodMesh when mask 4 of +0x210 is set, mesh callback +0x1ec when mask 0x20 is set. Ambient colour written to every vertex. |  |
| Collect lights |  | normal | First pass counts lights with d3_CollectAffectingLights (visit mask 10). |  |
| Accumulate lights |  | normal | List allocated, second collect pass, d3_AccumulateObjectLights, list freed. |  |
| Vertex colours |  | normal | Hardware: RGB scaled so the largest channel is at most 255. Software: luminance 0.3 R + 0.59 G + 0.11 B clamped to 255. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | update | `!has_page \|\| no_light_flag` | Idle | The object has no mesh to light or is marked as unlit (for example self-lit effects), so it keeps its colours. | `ret = 0` |  | `0x0045329b` |
| 1 | Idle | update |  | LOD and view | The object needs new vertex colours, for example after it moved or the daylight changed. Scene drawing is locked meanwhile. |  | `d3_SelectObjectLod` `d3_UpdateObjectLodAndLighting` | `0x004532c5` |
| 2 | LOD and view | step |  | Collect lights | Mesh detail level and view position are current and every vertex holds the ambient colour; now find the lamps and fires near the object. |  | `d3_VisitSceneObjectsUntilStopped` `d3_CollectAffectingLights` | `0x00453339` |
| 3 | Collect lights | step | `light_count > 0` | Accumulate lights | At least one light reaches the object: add each light's contribution to the vertices. |  | `m_alloc` `d3_AccumulateObjectLights` `m_FreeTracked` | `0x0045337e` |
| 4 | Collect lights | step |  | Vertex colours | No light reaches the object: it keeps the plain ambient colour. |  |  | `0x00453347` |
| 5 | Accumulate lights | step |  | Vertex colours | All light contributions are summed; convert the sums into displayable vertex colours. |  |  | `0x00453394` |
| 6 | Vertex colours | step | `hardware` | Idle | Hardware rendering: the RGB sums are scaled down so the largest channel is at most 255. Child lights (visit mask 4): light nodes of the pair are freed and, when the light radius at +0x94 is not 0, its view position and squared range are refreshed and d3_CollectObjectPointLighting runs. The object stores gm_GameTicks at +0x44 and LightingUpdateCount in its model. Render lock decremented. | `lit = 1`<br>`ret = 1` | `d3_ApplyMaterialVertexColors` `d3_UpdateChildObjectLightCallback` | `0x0045352c` |
| 7 | Vertex colours | step | `!hardware` | Idle | Software rendering: the luminance 0.3 R + 0.59 G + 0.11 B, clamped to 255, is stored instead. Child lights (visit mask 4): light nodes of the pair are freed and, when the light radius at +0x94 is not 0, its view position and squared range are refreshed and d3_CollectObjectPointLighting runs. The object stores gm_GameTicks at +0x44 and LightingUpdateCount in its model. Render lock decremented. | `lit = 1`<br>`ret = 1` | `d3_ApplyMaterialVertexColors` `d3_UpdateChildObjectLightCallback` | `0x0045348d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateObjectLighting(o) | Visited through d3_UpdateObjectHierarchyLighting with mask 0x240. |
| `step` | Next stage | Advance to the next stage inside the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_page` | input | bool | 1 |  | A LOD page is set at +0x1cc or d3_SelectObjectLod returns one. |
| `no_light_flag` | input | bool | 0 |  | Mask 2 of the byte at +0x212: the object is excluded from relighting. |
| `light_count` | input | int | 1 | 0..16 | Lights found by d3_CollectAffectingLights. |
| `hardware` | input | bool | 1 |  | Byte 0x00633450: hardware rendering. |
| `ret` | output | int | 0 |  | Return value. |
| `lit` | output | bool | 0 |  | Mask 4 of the byte at +0x210 was set by a finished update. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateObjectLighting` | native disassembly | STUB | GOLD `0x00453270` | [`d3_UpdateObjectLighting.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectLighting.c) |
| `d3_UpdateObjectLodAndLighting` | C source | RELOC | GOLD `0x00452ee0` | [`d3_UpdateObjectLodAndLighting.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectLodAndLighting.c) |
| `d3_UpdateChildObjectLightCallback` | C source | RELOC | GOLD `0x00452d80` | [`d3_UpdateChildObjectLightCallback.c`](../../../../src/Develop/Units/d3/d3_UpdateChildObjectLightCallback.c) |
| `d3_UpdateObjectHierarchyLighting` | C source | RELOC | GOLD `0x00453570` | [`d3_UpdateObjectHierarchyLighting.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectHierarchyLighting.c) |

## Notes

- GOLD only (Europa1400Gold.exe). The C body has status STUB in functions.tsv, so the stage order and guards were read from the bytes at 0x00453270; they agree with the C text.
- The hardware colour loop (0x004533a9 to 0x0045348b) and the software loop (0x0045348d to 0x004534ef) were compared with d3_UpdateObjectLighting.c lines 96 to 136 instruction by instruction and agree: the hardware loop scales R, G and B by 255 / max when the largest channel exceeds 255 (0x005eb784) and stores them in bytes +0x46, +0x45, +0x44 of the vertex; the software loop stores min(0xff, 0.3 R + 0.59 G + 0.11 B) (0x005ebb30, 0x005eb99c, 0x005ebb34) in byte +0x46; both copy +0x44 to +0x40.
