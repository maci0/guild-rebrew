# 2D resource cache entry

Generated from [`data/ui/ui-d2-resource-cache.json`](../../data/ui/ui-d2-resource-cache.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

One 0x54 byte entry of the 2D resource table d2_FileObjTable. d2_GetResourceData loads an entry on first use through d2_Show, which first evicts the least recently stamped unreferenced entries until the entry fits under d2_ResourceCacheLimit. Shape banks are converted into surface banks on load. vfs_ShutdownResources empties every entry at the end of the game.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-resource-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 13 | `d2_FileObjTable[i].data (+0x34), d2_ResourceCacheBytes` |

Reviewed: a second reader compared every transition with the code.

![2D resource cache entry](../../svg/ui/ui-d2-resource-cache.svg)

```mermaid
stateDiagram-v2
    state "Not loaded (data 0)" as s0
    state "Loaded and counted" as s1
    state "Buffer allocated, file not read" as s2
    [*] --> s0
    s0 --> s0: show [!alloc_ok]
    s0 --> s2: show [alloc_ok && !file_ok]
    s0 --> s1: show [alloc_ok && file_ok && is_shape]
    s0 --> s1: show [alloc_ok && file_ok && !is_shape]
    s1 --> s1: show
    s2 --> s2: show
    s1 --> s0: evict [evictable && is_shape]
    s1 --> s0: evict [evictable && !is_shape]
    s2 --> s0: evict [evictable && is_shape]
    s2 --> s0: evict [evictable && !is_shape]
    s1 --> s0: shutdown [size != 0]
    s2 --> s0: shutdown [size != 0 && is_shape]
    s2 --> s0: shutdown [size != 0 && !is_shape]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not loaded (data 0) |  | initial | The entry only has its name, file offset and size; the bitmap or shape bank is not in memory. |  |
| Loaded and counted |  | normal | The resource bytes (or the converted surface bank) are in memory and their size is part of d2_ResourceCacheBytes. |  |
| Buffer allocated, file not read |  | normal | d2_Show allocated the buffer but could not open the resource file. The entry now holds an unfilled buffer that is not counted in the cache bytes, and later lookups treat it as loaded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not loaded (data 0) | show | `!alloc_ok` | Not loaded (data 0) | Room is made first, then the allocation fails; a memory message is formatted and the resource stays missing. | `ret = 0` | `vfs_EvictOldestCacheEntry` `m_alloc` | `d2_Show.c:46` |
| 1 | Not loaded (data 0) | show | `alloc_ok && !file_ok` | Buffer allocated, file not read | The resource file cannot be opened. The function returns 0 but leaves the new, unfilled buffer in the entry. | `ret = 0` | `vfs_EvictOldestCacheEntry` `m_alloc` `fopen` | `d2_Show.c:61` |
| 2 | Not loaded (data 0) | show | `alloc_ok && file_ok && is_shape` | Loaded and counted | A shape bank is read and converted into a surface bank; DXT5 textures are switched off for shapes listed in d2_ExcludedShapeNames. The raw bytes are freed and the size is counted. | `cache_bytes += size`<br>`ret = 1` | `vfs_EvictOldestCacheEntry` `m_alloc` `fopen` `fread` `d2_BuildShapeBank` `m_FreeTracked` `fclose` | `d2_Show.c:80` |
| 3 | Not loaded (data 0) | show | `alloc_ok && file_ok && !is_shape` | Loaded and counted | Any other resource is read as is and its size is counted. | `cache_bytes += size`<br>`ret = 1` | `vfs_EvictOldestCacheEntry` `m_alloc` `fopen` `fread` `fclose` | `d2_Show.c:84` |
| 4 | Loaded and counted | show |  | Loaded and counted | The data is already there. d2_Show still calls fclose on the last resource file handle before returning 1. | `ret = 1` | `fclose` | `d2_Show.c:86` |
| 5 | Buffer allocated, file not read | show |  | Buffer allocated, file not read | The entry has a buffer, so d2_Show treats it as present and returns 1 without reading it. | `ret = 1` | `fclose` | `d2_Show.c:86` |
| 6 | Loaded and counted | evict | `evictable && is_shape` | Not loaded (data 0) | The oldest unused shape bank is dropped: each of its surface groups gives back one surface reference and the bank is freed. | `cache_bytes -= size` | `d2_FreeAnimTrackList` | `vfs_ShutdownResources.c:117` |
| 7 | Loaded and counted | evict | `evictable && !is_shape` | Not loaded (data 0) | The oldest unused plain resource is freed to make room. | `cache_bytes -= size` | `m_FreeTracked` | `vfs_ShutdownResources.c:125` |
| 8 | Buffer allocated, file not read | evict | `evictable && is_shape` | Not loaded (data 0) | The unfilled buffer qualifies for eviction like a loaded entry. For a shape kind it was never converted by d2_BuildShapeBank, yet d2_FreeAnimTrackList walks the raw bytes as a surface bank. Its size is subtracted although it was never added. | `cache_bytes -= size` | `d2_FreeAnimTrackList` | `vfs_ShutdownResources.c:117` |
| 9 | Buffer allocated, file not read | evict | `evictable && !is_shape` | Not loaded (data 0) | The unfilled buffer of a plain resource qualifies for eviction like a loaded entry and is freed. Its size is subtracted although it was never added. | `cache_bytes -= size` | `m_FreeTracked` | `vfs_ShutdownResources.c:121` |
| 10 | Loaded and counted | shutdown | `size != 0` | Not loaded (data 0) | At shutdown every entry with data and a size is freed and subtracted, shape banks through d2_FreeAnimTrackList. | `cache_bytes -= size` | `d2_FreeAnimTrackList` `m_FreeTracked` | `vfs_ShutdownResources.c:248` |
| 11 | Buffer allocated, file not read | shutdown | `size != 0 && is_shape` | Not loaded (data 0) | At shutdown an unfilled shape kind buffer is passed raw to d2_FreeAnimTrackList, which walks it as a surface bank. | `cache_bytes -= size` | `d2_FreeAnimTrackList` | `vfs_ShutdownResources.c:251` |
| 12 | Buffer allocated, file not read | shutdown | `size != 0 && !is_shape` | Not loaded (data 0) | The unfilled buffer of a plain resource is freed at shutdown like any loaded entry. | `cache_bytes -= size` | `m_FreeTracked` | `vfs_ShutdownResources.c:255` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | d2_Show(idx, path) | A draw call asks for the resource through d2_GetResourceData and the entry has no data yet, or d2_Show is called directly. |
| `evict` | vfs_EvictOldestCacheEntry() | Another entry needs room under the cache limit and this entry is the oldest unreferenced one. |
| `shutdown` | vfs_ShutdownResources() | The game shuts the 2D layer down and every loaded entry is freed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `alloc_ok` | input | bool | 1 |  | m_alloc returned a buffer of the entry's size. |
| `file_ok` | input | bool | 1 |  | The resource file (the given path or d2_ResourceFilePath) could be opened. |
| `is_shape` | input | bool | 1 |  | The entry kind at +0x3c is below 0x10: a shape bank that is converted into a surface bank on load and released with d2_FreeAnimTrackList. |
| `evictable` | input | bool | 1 |  | The entry is the eviction candidate: index above 0, stamp (+0x48) lowest and older than gm_GameTicks, reference count (+0x40) at most 0, pin bit 0 of the flags at +0x44 clear, data (+0x34) loaded and size (+0x38) not 0. The count and the stamp are kept by d2_AddRefcount and d2_SubRefcount (see ui-d2-resource-refcount). |
| `size` | input | int | 4096 | 0.. | Byte size of the entry (+0x38), counted against the cache budget. |
| `cache_bytes` | internal | int | 0 |  | d2_ResourceCacheBytes: bytes of all entries counted as loaded. |
| `ret` | output | int | 0 |  | Return value of d2_Show: 1 loaded or already present, 0 failure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_Show` | C source | RELOC | GOLDTL `0x004659c0` | [`d2_Show.c`](../../../../src/Develop/Units/m_alloc/d2_Show.c) |
| `vfs_EvictOldestCacheEntry` | C source | RELOC | GOLDTL `0x00465850` | [`vfs_ShutdownResources.c`](../../../../src/Develop/Units/m_alloc/vfs_ShutdownResources.c) |
| `vfs_ShutdownResources` | C source | RELOC | GOLDTL `0x00465c60` | [`vfs_ShutdownResources.c`](../../../../src/Develop/Units/m_alloc/vfs_ShutdownResources.c) |
| `d2_GetResourceData` | C source | RELOC | GOLDTL `0x00466190` | [`d2_GetResourceData.c`](../../../../src/Develop/Units/d2.v1/d2_GetResourceData.c) |
| `d2_FreeAnimTrackList` | C source | RELOC | GOLDTL `0x0047b5d0` | [`d2_FreeAnimTrackList.c`](../../../../src/Develop/Units/m_alloc/d2_FreeAnimTrackList.c) |

## Notes

- d2_Show evicts in a loop while size + d2_ResourceCacheBytes exceeds d2_ResourceCacheLimit and stops when vfs_EvictOldestCacheEntry finds no candidate, so a load can go over the limit (d2_Show.c:39).
- d2_GetResourceData shifts the index by d2_ResourceResolutionTier for entries with flag 2 and, for kinds 5 and 8 with offset 0, loads the linked entry (+0x4c) instead (d2_GetResourceData.c:39).
- Entry 0 is never evicted: the eviction loop starts at index 1.
- GOLD vfs_EvictOldestCacheEntry (0x00468790) frees every candidate with m_FreeTracked, without the shape bank branch, and its shutdown loop does the same.
- Entry layout (VfsEntry, checked against GOLDTL vfs_EvictOldestCacheEntry 0x00465850): +0x30 file offset, +0x34 data, +0x38 size, +0x3c kind, +0x40 reference count, +0x44 flags, +0x48 stamp, +0x4c linked entry. Only d2_AddRefcount (0x00469942, 0x00469957) and d2_SubRefcount (0x004699a3) write the count, and only d2_AddRefcount writes the stamp (scan of the 158 GOLDTL functions that load d2_FileObjTable). Pin bit 0 of +0x44 is set, and bit 1 cleared, by d2_LoadResourceFile for every entry it registers (0x0047351f, 0x0047352f); d2_Open loads every pinned entry with a size at startup (0x00470516). Bit 1 of +0x44 is the resolution tier flag that d2_GetResourceData tests.
- d2_ReleaseSurfaceGroup, called by d2_FreeAnimTrackList for each surface group, lowers the reference count at +0x48 of every surface of the group and releases a surface at 0, updating d2_TextureMemoryBytes and d2_TextureSurfaceCount.
- Hazard: eviction and shutdown choose d2_FreeAnimTrackList by kind < 0x10 alone (vfs_ShutdownResources.c:117-118, 251-252), not by whether d2_Show converted the buffer. A shape kind entry left in allocated-unread (file could not be opened, d2_Show.c:61-62) holds raw unread bytes that d2_FreeAnimTrackList then walks as a surface bank.
