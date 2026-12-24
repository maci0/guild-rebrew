# Octree color quantization

Generated from [`data/engine3d/d3-octree-color-quantize.json`](../../data/engine3d/d3-octree-color-quantize.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md)

Reduces a true color image to a palette when the file loader (vfs_low.c:555, 276 colors) needs an 8-bit image. The lookup tables are built once per run; each call allocates the octree, builds the color histogram, merges heap nodes into their parents until the color limit is met, assigns palette indexes, maps the pixels, frees the tree and copies the palette out. Any failed step frees the tree and returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-octree-color-quantize)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 10 | `d3_OctreeTablesInitialized (one-time latch); the steps run within one call` |

Reviewed: a second reader compared every transition with the code.

![Octree color quantization](../../svg/engine3d/d3-octree-color-quantize.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Tables checked" as s1
    state "Tree allocated" as s2
    state "Histogram built" as s3
    state "Pixels mapped" as s4
    state "Done" as s5
    [*] --> s0
    s0 --> s1: quantize [!tables_ready]
    s0 --> s1: quantize
    s5 --> s1: quantize
    s1 --> s2: [alloc_ok]
    s1 --> s5
    s2 --> s3: [histogram_ok]
    s2 --> s5
    s3 --> s4: [pixels_ok]
    s3 --> s5
    s4 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No quantization runs. |  |
| Tables checked |  | choice | The one-time table setup is done or was done before. |  |
| Tree allocated |  | choice | The octree node memory exists. |  |
| Histogram built |  | choice | Every image color is counted in the octree leaves. |  |
| Pixels mapped |  | choice | The tree is reduced, the palette assigned and the pixels converted. |  |
| Done |  | normal | The call returned; result tells success or failure. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | quantize | `!tables_ready` | Tables checked | The first call of the run builds the lookup tables and sets the latch. | `tables_ready = 1` | `d3_InitOctreeTables` | `d3_QuantizeImageOctree.c:11` |
| 1 | Idle | quantize |  | Tables checked | Later calls reuse the tables. |  |  | `d3_QuantizeImageOctree.c:11` |
| 2 | Done | quantize |  | Tables checked | Another image is quantized with the existing tables. |  |  | `d3_QuantizeImageOctree.c:11` |
| 3 | Tables checked | automatic | `alloc_ok` | Tree allocated | Node memory for the octree is allocated. |  | `d3_AllocOctreeNodes` | `d3_QuantizeImageOctree.c:15` |
| 4 | Tables checked | automatic |  | Done | Allocation failed; partial memory is freed and the image stays unconverted. | `result = 0` | `d3_FreeOctreeNodes` | `d3_QuantizeImageOctree.c:16` |
| 5 | Tree allocated | automatic | `histogram_ok` | Histogram built | Every pixel's color is counted in the tree. |  | `d3_BuildOctreeHistogram` | `d3_QuantizeImageOctree.c:19` |
| 6 | Tree allocated | automatic |  | Done | Building the histogram failed; the tree is freed. | `result = 0` | `d3_FreeOctreeNodes` | `d3_QuantizeImageOctree.c:20` |
| 7 | Histogram built | automatic | `pixels_ok` | Pixels mapped | Heap nodes are merged into their parents until at most the requested number of colors remain, palette indexes are assigned and the pixels mapped. |  | `d3_ReduceOctreeColors` `d3_AssignOctreePalette` `d3_QuantizeImagePixels` | `d3_QuantizeImageOctree.c:23` |
| 8 | Histogram built | automatic |  | Done | Mapping the pixels failed; the tree is freed. | `result = 0` | `d3_ReduceOctreeColors` `d3_AssignOctreePalette` `d3_FreeOctreeNodes` | `d3_QuantizeImageOctree.c:26` |
| 9 | Pixels mapped | automatic |  | Done | The tree is freed and the palette copied to the caller. | `result = 1` | `d3_FreeOctreeNodes` `d3_CopyOctreePalette` | `d3_QuantizeImageOctree.c:29` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `quantize` | d3_QuantizeImageOctree(dst, src, w, h, colors, pitch, palette) | The image loader asks for a palette version of a true color image. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tables_ready` | internal | bool | 0 |  | d3_OctreeTablesInitialized: the octree lookup tables were built in an earlier call. |
| `alloc_ok` | input | bool | 1 |  | d3_AllocOctreeNodes got the node memory. |
| `histogram_ok` | input | bool | 1 |  | d3_BuildOctreeHistogram inserted every pixel color. |
| `pixels_ok` | input | bool | 1 |  | d3_QuantizeImagePixels mapped every pixel to a palette index. |
| `result` | output | int | 0 | 0 = failed, 1 = image quantized | Return value of d3_QuantizeImageOctree. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_QuantizeImageOctree` | C source | RELOC | GOLDTL `0x0041bcd0` | [`d3_QuantizeImageOctree.c`](../../../../src/Develop/Units/d3/d3_QuantizeImageOctree.c) |
| `d3_ReduceOctreeColors` | C source | RELOC | GOLDTL `0x0041c290` | [`d3_ReduceOctreeColors.c`](../../../../src/Develop/Units/d3/d3_ReduceOctreeColors.c) |

## Notes

- d3_ReduceOctreeColors works on a heap of octree nodes kept in order by d3_SiftDownOctreeHeap; each step folds the top node's count and color sums into its parent one level up, clears the child's bit in the parent mask and either replaces the heap top with the parent or, when the parent already had a count, removes the top. It stops when the heap holds no more than the limit.
- The same body is at GOLD 0x004206d0 and GOLDDETL 0x00419970 (RELOC in all editions).
