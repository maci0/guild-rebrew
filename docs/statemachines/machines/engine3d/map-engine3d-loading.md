# Model, scene and texture files

Generated from [`data/engine3d/map-engine3d-loading.json`](../../data/engine3d/map-engine3d-loading.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Model, scene and texture files: the 8 machines of this part of the game and what activates them. A file is read or written, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-loading)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 9 | 16 |  |

![Model, scene and texture files](../../svg/engine3d/map-engine3d-loading.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "Binary model chunk dispatcher" as s1
    state "Cached AGF model reference count" as s2
    state "Octree color quantization" as s3
    state "Resource visit marks for memory count and" as s4
    state "Scene tree writer record types" as s5
    state "Text model block parser" as s6
    state "Texture bank reload and shutdown" as s7
    state "Texture mip chain build" as s8
    [*] --> s0
    s0 --> s1: to-d3-binary-chunk-dispatch
    s1 --> s0: done
    s0 --> s2: to-d3-cached-model-refcount
    s2 --> s0: done
    s0 --> s3: to-d3-octree-color-quantize
    s3 --> s0: done
    s0 --> s4: to-d3-resource-visit-marks
    s4 --> s0: done
    s0 --> s5: to-d3-scene-node-tree-writer
    s5 --> s0: done
    s0 --> s6: to-d3-text-block-parser
    s6 --> s0: done
    s0 --> s7: to-d3-texture-bank-reload
    s7 --> s0: done
    s0 --> s8: to-d3-gold-mip-chain-build
    s8 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| Binary model chunk dispatcher |  | normal | d3_DispatchBinaryChunks reads tokens from a binary model stream and calls the handler registered for each token in a table of (token, handler, sub count) triples. Entries without a leaf handler open a nested block that is read by a recursive call. | [Binary model chunk dispatcher](d3-binary-chunk-dispatch.md) |
| Cached AGF model reference count |  | normal | A model loaded by d3_LoadCachedModel is linked into d3_ModelList and gets d3_ReleaseAGFMesh as its release callback at +0x1ec. | [Cached AGF model reference count](d3-cached-model-refcount.md) |
| Octree color quantization |  | normal | Reduces a true color image to a palette when the file loader (vfs_low.c:543, 256 colors) needs an 8-bit image. | [Octree color quantization](d3-octree-color-quantize.md) |
| Resource visit marks for memory count and |  | normal | Models, animations and texture slots carry a one-bit visit mark so that a walk over the scene counts or precaches each shared resource once. | [Resource visit marks for memory count and precache](d3-resource-visit-marks.md) |
| Scene tree writer record types |  | normal | Writes a scene tree to a stream, one record per node, recursing first into the first saved child and then into the next saved sibling. Only nodes with flag bit 0x80 are saved. | [Scene tree writer record types](d3-scene-node-tree-writer.md) |
| Text model block parser |  | normal | d3_ParseTextBlock reads one brace block of a text model or material file line by line. The first word of a line selects a table entry: a leaf handler, or a nested block parsed recursively. Blocks with an unknown keyword are skipped by counting braces. | [Text model block parser](d3-text-block-parser.md) |
| Texture bank reload and shutdown |  | normal | The texture bank is an array of texture slots. Scene loading and graphics option changes reload the surface of every referenced slot and report progress; d3_ShutdownTextures releases every reference and clears the bank. | [Texture bank reload and shutdown](d3-texture-bank-reload.md) |
| Texture mip chain build |  | normal | GOLD d3_BuildTextureMipMaps fills the smaller copies of a DirectDraw texture: it finds the next attached mip surface, scales the current level down into it and calls itself for the next level. Each step event is the next phase of one call. | [Texture mip chain build (GOLD)](d3-gold-mip-chain-build.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3-binary-chunk-dispatch |  | Binary model chunk dispatcher | A file is read or written. |  |  |  |
| 1 | Binary model chunk dispatcher | done |  | Between frames | Binary model chunk dispatcher has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3-cached-model-refcount |  | Cached AGF model reference count | A file is read or written. |  |  |  |
| 3 | Cached AGF model reference count | done |  | Between frames | Cached AGF model reference count has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-d3-octree-color-quantize |  | Octree color quantization | A file is read or written. |  |  |  |
| 5 | Octree color quantization | done |  | Between frames | Octree color quantization has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-d3-resource-visit-marks |  | Resource visit marks for memory count and | A file is read or written. |  |  |  |
| 7 | Resource visit marks for memory count and | done |  | Between frames | Resource visit marks for memory count and has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3-scene-node-tree-writer |  | Scene tree writer record types | A file is read or written. |  |  |  |
| 9 | Scene tree writer record types | done |  | Between frames | Scene tree writer record types has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-d3-text-block-parser |  | Text model block parser | A file is read or written. |  |  |  |
| 11 | Text model block parser | done |  | Between frames | Text model block parser has finished its step and control returns to the caller. |  |  |  |
| 12 | Between frames | to-d3-texture-bank-reload |  | Texture bank reload and shutdown | A file is read or written. |  |  |  |
| 13 | Texture bank reload and shutdown | done |  | Between frames | Texture bank reload and shutdown has finished its step and control returns to the caller. |  |  |  |
| 14 | Between frames | to-d3-gold-mip-chain-build |  | Texture mip chain build | A file is read or written. |  |  |  |
| 15 | Texture mip chain build | done |  | Between frames | Texture mip chain build has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3-binary-chunk-dispatch` | Binary model chunk dispatcher | A file is read or written: Binary model chunk dispatcher. |
| `to-d3-cached-model-refcount` | Cached AGF model reference count | A file is read or written: Cached AGF model reference count. |
| `to-d3-octree-color-quantize` | Octree color quantization | A file is read or written: Octree color quantization. |
| `to-d3-resource-visit-marks` | Resource visit marks for memory count and | A file is read or written: Resource visit marks for memory count and precache. |
| `to-d3-scene-node-tree-writer` | Scene tree writer record types | A file is read or written: Scene tree writer record types. |
| `to-d3-text-block-parser` | Text model block parser | A file is read or written: Text model block parser. |
| `to-d3-texture-bank-reload` | Texture bank reload and shutdown | A file is read or written: Texture bank reload and shutdown. |
| `to-d3-gold-mip-chain-build` | Texture mip chain build | A file is read or written: Texture mip chain build (GOLD). |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_DispatchBinaryChunks` | C source | RELOC | GOLDTL `0x0044d7e0` | [`d3_DispatchBinaryChunks.c`](../../../../src/Develop/Units/d3/d3_DispatchBinaryChunks.c) |
| `d3_AcquireModel` | C source | RELOC | GOLDTL `0x0044c310` | [`d3_AcquireModel.c`](../../../../src/Develop/Units/d3/d3_AcquireModel.c) |
| `d3_QuantizeImageOctree` | C source | RELOC | GOLDTL `0x0041bcd0` | [`d3_QuantizeImageOctree.c`](../../../../src/Develop/Units/d3/d3_QuantizeImageOctree.c) |
| `d3_ResetMemoryCountFlags` | C source | RELOC | GOLDTL `0x00459be0` | [`d3_ResetMemoryCountFlags.c`](../../../../src/Develop/Units/d3/d3_ResetMemoryCountFlags.c) |
| `d3_WriteSceneNodeTree` | C source | RELOC | GOLDTL `0x00446540` | [`d3_WriteSceneNodeTree.c`](../../../../src/Develop/Units/vfs/d3_WriteSceneNodeTree.c) |
| `d3_ParseTextBlock` | C source | RELOC | GOLDTL `0x0044cdb0` | [`d3_ParseTextBlock.c`](../../../../src/Develop/Units/d3/d3_ParseTextBlock.c) |
| `d3_ReloadSceneTextureSurfaces` | C source | RELOC | GOLDTL `0x0045cfa0` | [`d3_ReloadSceneTextureSurfaces.c`](../../../../src/Develop/Units/d3/d3_ReloadSceneTextureSurfaces.c) |
| `d3_BuildTextureMipMaps` | native disassembly | SIZE_MISMATCH | GOLD `0x004371d0` | [`d3_BuildTextureMipMaps.c`](../../../../src/Develop/Units/d3/d3_BuildTextureMipMaps.c) |

## Sub-machines

- [Binary model chunk dispatcher](d3-binary-chunk-dispatch.md): d3_DispatchBinaryChunks reads tokens from a binary model stream and calls the handler registered for each token in a table of (token, handler, sub count) triples. Entries without a leaf handler open a nested block that is read by a recursive call.
- [Cached AGF model reference count](d3-cached-model-refcount.md): A model loaded by d3_LoadCachedModel is linked into d3_ModelList and gets d3_ReleaseAGFMesh as its release callback at +0x1ec. The reference count at +0x1e0 rises when d3_AcquireModel loads it and each time d3_AttachModelPart attaches it to an object and falls on every release call; at 0 or below the model is unlinked and its textures, meshes and arrays are freed. Scene reset and engine shutdown call the callback on the list head until the list is empty.
- [Octree color quantization](d3-octree-color-quantize.md): Reduces a true color image to a palette when the file loader (vfs_low.c:543, 256 colors) needs an 8-bit image. The lookup tables are built once per run; each call allocates the octree, builds the color histogram, merges heap nodes into their parents until the color limit is met, assigns palette indexes, maps the pixels, frees the tree and copies the palette out. Any failed step frees the tree and returns 0.
- [Resource visit marks for memory count and precache](d3-resource-visit-marks.md): Models, animations and texture slots carry a one-bit visit mark so that a walk over the scene counts or precaches each shared resource once. A pass starts by clearing the marks (d3_ResetMemoryCountFlags for memory counts, a bank loop for precache); each visit then acts only on an unmarked resource and marks it. The marks are model+0x2a1 bit 0, animation byte +0x16a, and texture flag bit 0x40 at +0x54 (GOLD precache: bit 0x80 at +0x68).
- [Scene tree writer record types](d3-scene-node-tree-writer.md): Writes a scene tree to a stream, one record per node, recursing first into the first saved child and then into the next saved sibling. Only nodes with flag bit 0x80 are saved. The record body depends on the object kind: models, plain transform nodes, cameras, the root kind 0 and the light kinds 5 to 8 each have their own field list.
- [Text model block parser](d3-text-block-parser.md): d3_ParseTextBlock reads one brace block of a text model or material file line by line. The first word of a line selects a table entry: a leaf handler, or a nested block parsed recursively. Blocks with an unknown keyword are skipped by counting braces.
- [Texture bank reload and shutdown](d3-texture-bank-reload.md): The texture bank is an array of texture slots. Scene loading and graphics option changes reload the surface of every referenced slot and report progress; d3_ShutdownTextures releases every reference and clears the bank.
- [Texture mip chain build (GOLD)](d3-gold-mip-chain-build.md): GOLD d3_BuildTextureMipMaps fills the smaller copies of a DirectDraw texture: it finds the next attached mip surface, scales the current level down into it and calls itself for the next level. Each step event is the next phase of one call.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
