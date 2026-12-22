# Object LOD page selection

Generated from [`data/engine3d/d3-object-lod-select.json`](../../data/engine3d/d3-object-lod-select.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md) / [Scene object spawn and node kind](d3-object-spawn.md)

d3_SelectObjectLod picks one LOD page of a model: a forced index from two flag bits, otherwise the camera distance scaled to the LOD count. When the pick differs from the page stored on the object it raises a changed flag, and the mesh update stores the new page.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-lod-select)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Object LOD page selection](../../svg/engine3d/d3-object-lod-select.svg)

```mermaid
stateDiagram-v2
    state "No page stored" as s0
    state "Stored page is the selected one" as s1
    state "Selection differs from stored page" as s2
    [*] --> s0
    s0 --> s0: select
    s1 --> s1: select
    s2 --> s2: select
    s1 --> s2: [sel ≥ 0 && sel != cur]
    s2 --> s1: [sel == cur]
    s0 --> s1: update-mesh [sel ≥ 0]
    s2 --> s1: update-mesh [sel ≥ 0]
    s1 --> s1: update-mesh
    s0 --> s1: lod-bounds [sel ≥ 0]
    s2 --> s1: lod-bounds [sel ≥ 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No page stored |  | initial | The object has not been given a mesh detail level yet, as right after spawning. |  |
| Stored page is the selected one |  | normal | The object draws with the detail level that fits its distance from the camera. |  |
| Selection differs from stored page |  | normal | The changed flag is set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No page stored | select |  | No page stored | First selection for a fresh object: a level is picked by distance and the changed flag asks for the mesh to be set up. | `sel = lod_count == 0 ? -1 : (lod_count == 1 ? 0 : ((forced == 0 && has_camera) ? min(dist_index, lod_count - 1) : max(0, min(lod_count - 1, forced - 1))))`<br>`sel = (sel >= 0 && page_valid) ? sel : -1`<br>`changed_flag = changed_flag \|\| sel >= 0` |  | `d3_SelectObjectLod.c:133` |
| 1 | Stored page is the selected one | select |  | Stored page is the selected one | The object is re-evaluated; the pick is compared with the level in use right after. | `sel = lod_count == 0 ? -1 : (lod_count == 1 ? 0 : ((forced == 0 && has_camera) ? min(dist_index, lod_count - 1) : max(0, min(lod_count - 1, forced - 1))))`<br>`sel = (sel >= 0 && page_valid) ? sel : -1` |  | `d3_SelectObjectLod.c:129` |
| 2 | Selection differs from stored page | select |  | Selection differs from stored page | The object is re-evaluated while a level change is still waiting for the mesh update. | `sel = lod_count == 0 ? -1 : (lod_count == 1 ? 0 : ((forced == 0 && has_camera) ? min(dist_index, lod_count - 1) : max(0, min(lod_count - 1, forced - 1))))`<br>`sel = (sel >= 0 && page_valid) ? sel : -1` |  | `d3_SelectObjectLod.c:129` |
| 3 | Stored page is the selected one | automatic | `sel >= 0 && sel != cur` | Selection differs from stored page | The camera moved far enough that another detail level fits: the object is flagged so its mesh and lighting are refreshed. | `changed_flag = 1` |  | `d3_SelectObjectLod.c:133` |
| 4 | Selection differs from stored page | automatic | `sel == cur` | Stored page is the selected one | The pick returned to the stored page before a mesh update ran. The flag stays set. |  |  | `d3_SelectObjectLod.c:132` |
| 5 | No page stored | update-mesh | `sel >= 0` | Stored page is the selected one | The fresh object gets its first mesh page and its view matrix. | `cur = sel` | `d3_SelectObjectLod` `d3_BuildViewMatrix` | `d3_UpdateObjectLodMesh.c:18` |
| 6 | Selection differs from stored page | update-mesh | `sel >= 0` | Stored page is the selected one | The mesh update stores the newly selected page, so the object now shows the coarser or finer mesh. | `cur = sel` | `d3_SelectObjectLod` `d3_BuildViewMatrix` | `d3_UpdateObjectLodMesh.c:18` |
| 7 | Stored page is the selected one | update-mesh |  | Stored page is the selected one | Mesh callback +0x1f0 of the page runs and bit 2 of +0x210 is set whenever a page was returned. |  | `d3_SelectObjectLod` `d3_BuildViewMatrix` | `d3_UpdateObjectLodMesh.c:21` |
| 8 | No page stored | lod-bounds | `sel >= 0` | Stored page is the selected one | GOLDTL stores the selected page on the object at once, so it draws with the new detail level this frame. | `cur = sel` | `d3_SelectObjectLod` | `0x004384b9` |
| 9 | Selection differs from stored page | lod-bounds | `sel >= 0` | Stored page is the selected one | GOLDTL stores the selected page on the object at once, so it draws with the new detail level this frame. | `cur = sel` | `d3_SelectObjectLod` | `0x004384b9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `select` | d3_SelectObjectLod(obj) | A render or lighting step asks which detail level the object should use now. |
| `update-mesh` | GOLD d3_UpdateObjectLodMesh(obj) | Runs for every node with mask 0x40 from d3_UpdateAllObjectLods. |
| `lod-bounds` | d3_UpdateSceneObjectLodAndBounds (GOLDTL) | Per frame update of one drawn object in GOLDTL: it calls d3_SelectObjectLod and stores a returned page. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `lod_count` | input | int | 3 | 0..3 | LOD count byte of the model data (GOLDTL +0x163c, GOLD +0x96c). |
| `forced` | input | int | 0 | 0..3 | Two flag bits: 0 automatic, 1 to 3 force LOD 0 to 2 (GOLDTL mask 0xc of +0x217 at 0x00438317, GOLD mask 0x30 of +0x213). |
| `has_camera` | input | bool | 1 |  | d3_ActiveCamera is not null. |
| `dist_index` | input | int | 0 | 0..5 | Camera distance * LOD count * d3_InvViewportZFar, truncated. |
| `page_valid` | input | bool | 1 |  | The chosen page has both buffers (GOLDTL +0x310 and +0x314). |
| `sel` | internal | int | -1 |  | Index returned by the last selection, -1 for null. |
| `cur` | internal | int | -1 |  | Index of the page stored at +0x1cc, -1 for none. |
| `changed_flag` | output | bool | 0 |  | GOLDTL bit 4 of +0x214, GOLD bit 6 of +0x210. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SelectObjectLod` | C source | RELOC | GOLDTL `0x004382e0` | [`d3_SelectObjectLod.c`](../../../../src/Develop/Units/d3/d3_SelectObjectLod.c) |
| `d3_UpdateObjectLodMesh` | C source | RELOC | GOLD `0x0043d7c0` | [`d3_UpdateObjectLodMesh.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectLodMesh.c) |
| `d3_UpdateAllObjectLods` | C source | RELOC | GOLD `0x0043d840` | [`d3_UpdateAllObjectLods.c`](../../../../src/Develop/Units/d3/d3_UpdateAllObjectLods.c) |
| `d3_UpdateObjectLodAndLighting` | C source | RELOC | GOLD `0x00452ee0` | [`d3_UpdateObjectLodAndLighting.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectLodAndLighting.c) |
| `d3_UpdateSceneObjectLodAndBounds` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00438450` | [`d3_UpdateSceneObjectLodAndBounds.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneObjectLodAndBounds.c) |

## Notes

- The simulator fires select and update-mesh separately; in GOLD d3_UpdateObjectLodMesh calls d3_SelectObjectLod itself.
- GOLD (0x0043a000) has no shortcut for a single LOD and also raises the flag when d3_LightingUpdatePending is set, even for an unchanged page (line 67). GOLD LOD records are 0x198 bytes, GOLDTL 0x4a4.
- GOLD d3_UpdateObjectLodAndLighting and d3_UpdateObjectLighting store the selected page only when none is stored yet.
- GOLDTL stores the page at object +0x1cc in the two callers of d3_SelectObjectLod: d3_UpdateSceneObjectLodAndBounds (0x00438450, SIZE_MISMATCH, store at 0x004384b9 whenever a page is returned, read natively) and d3_AttachModelPart (0x00449ba0, RELOC, store at 0x00449d45 when a part is attached).
