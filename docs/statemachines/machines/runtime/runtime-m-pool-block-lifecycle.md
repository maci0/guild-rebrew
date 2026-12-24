# Fixed size pool lifecycle

Generated from [`data/runtime/runtime-m-pool-block-lifecycle.json`](../../data/runtime/runtime-m-pool-block-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Tracked allocator lifecycle](runtime-m-alloc-heap-lifecycle.md) / [Tracked heap block lifecycle](runtime-m-alloc-block-lifecycle.md)

A pool is a linked list of blocks that each hold max_items slots of one size. m_PoolAlloc takes the first free slot of a block with room and adds a block when none has room. m_pool_free returns a slot and releases a block when its use count reaches 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-m-pool-block-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 5 | 23 |  |

Reviewed: a second reader compared every transition with the code.

![Fixed size pool lifecycle](../../svg/runtime/runtime-m-pool-block-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No block" as s0
    state "Free slot available" as s1
    state "All blocks full" as s2
    state "Check fill" as s3
    state "Check blocks" as s4
    [*] --> s0
    s0 --> s0: alloc [size == 0 || max_items ≤ 0]
    s0 --> s3: alloc
    s1 --> s1: alloc [size == 0 || max_items ≤ 0]
    s1 --> s3: alloc
    s2 --> s2: alloc [size == 0 || max_items ≤ 0]
    s2 --> s3: alloc
    s3 --> s2: [used ≥ blocks * max_items]
    s3 --> s1
    s1 --> s4: free [empties_block]
    s1 --> s1: free [used ＞ 0]
    s2 --> s4: free [empties_block]
    s2 --> s1: free
    s4 --> s0: [blocks == 0]
    s4 --> s1: [used ＜ blocks * max_items]
    s4 --> s2
    s1 --> s1: free-invalid
    s2 --> s2: free-invalid
    s1 --> s1: clear
    s2 --> s1: clear
    s0 --> s0: clear
    s1 --> s0: free-all
    s2 --> s0: free-all
    s0 --> s0: free-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No block | `*head == 0` | initial | The pool owns no memory. The first request creates the first block. |  |
| Free slot available |  | normal | At least one block has an unused slot, so the next request is served without new memory. | [Pool item iterator](runtime-m-pool-iterator.md) |
| All blocks full |  | normal | Every slot of every block is taken. The next request has to add a block. |  |
| Check fill |  | choice | After handing out an item the pool is either full or still has room. |  |
| Check blocks |  | choice | After a block was released the pool may be empty, full or have room. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No block | alloc | `size == 0 \|\| max_items <= 0` | No block | A pool request with item size 0 or no items per block is refused and the caller gets no item. The size is compared unsigned, so a negative size is accepted. | `ret = 0` |  | `m_PoolAlloc:8` |
| 1 | No block | alloc |  | Check fill | First block, tag "m:pool_get_free(tp_m_pool)". Size is slot size * max_items + 0x10 header bytes. | `blocks = 1`<br>`used = 1`<br>`ret = 1` | `m_alloc` | `m_PoolAlloc:17` |
| 2 | Free slot available | alloc | `size == 0 \|\| max_items <= 0` | Free slot available | A pool request with item size 0 or no items per block is refused and the caller gets no item. The size is compared unsigned, so a negative size is accepted. | `ret = 0` |  | `m_PoolAlloc:8` |
| 3 | Free slot available | alloc |  | Check fill | The slot header receives the owning block pointer, the item is zero filled and the block's count is raised. | `used++`<br>`ret = 1` |  | `m_PoolAlloc:63` |
| 4 | All blocks full | alloc | `size == 0 \|\| max_items <= 0` | All blocks full | A pool request with item size 0 or no items per block is refused and the caller gets no item. The size is compared unsigned, so a negative size is accepted. | `ret = 0` |  | `m_PoolAlloc:8` |
| 5 | All blocks full | alloc |  | Check fill | New block, tag "m:pool_alloc(tp_m_pool)", linked in front of the list. | `blocks++`<br>`used++`<br>`ret = 1` | `m_alloc` | `m_PoolAlloc:29` |
| 6 | Check fill | automatic | `used >= blocks * max_items` | All blocks full | The item took the last unused slot. |  |  | `m_PoolAlloc:25` |
| 7 | Check fill | automatic |  | Free slot available | Unused slots remain for later requests. |  |  | `m_PoolAlloc:25` |
| 8 | Free slot available | free | `empties_block` | Check blocks | The block is unlinked from the list and returned to the tracked allocator. | `used--`<br>`blocks--` | `m_FreeTracked` | `m_pool_free:32` |
| 9 | Free slot available | free | `used > 0` | Free slot available | Slot header set to 0, block count lowered. | `used--` |  | `m_pool_free:30` |
| 10 | All blocks full | free | `empties_block` | Check blocks | The returned item was the only one in its block, so the block's memory goes back to the allocator. | `used--`<br>`blocks--` | `m_FreeTracked` | `m_pool_free:32` |
| 11 | All blocks full | free |  | Free slot available | An item came back to a full pool, so the next request can use its place. | `used--` |  | `m_pool_free:30` |
| 12 | Check blocks | automatic | `blocks == 0` | No block | The last block was released. The pool owns no memory again. | `used = 0` |  | `m_pool_free:34` |
| 13 | Check blocks | automatic | `used < blocks * max_items` | Free slot available | Other blocks still have unused slots. |  |  | `m_pool_free:42` |
| 14 | Check blocks | automatic |  | All blocks full | The blocks that remain are all full. |  |  | `m_pool_free:42` |
| 15 | Free slot available | free-invalid |  | Free slot available | The pointer is no item of this pool, so nothing is freed. Returns without change. SERVER raises "m_pool_free: tried to free invalid pool-entry (or overwritten void*)!". |  |  | `m_pool_free:8` |
| 16 | All blocks full | free-invalid |  | All blocks full | A pointer that is not a live pool item is ignored, so a double free does no harm in the client. |  |  | `m_pool_free:19` |
| 17 | Free slot available | clear |  | Free slot available | Zeroes every slot header and block count. Blocks stay allocated. | `ret = used`<br>`used = 0` |  | `m_pool_clear:17` |
| 18 | All blocks full | clear |  | Free slot available | All items are dropped at once but the blocks are kept for reuse. | `ret = used`<br>`used = 0` |  | `m_pool_clear:17` |
| 19 | No block | clear |  | No block | The pool holds nothing, so clearing it changes nothing. | `ret = 0` |  | `m_pool_clear:15` |
| 20 | Free slot available | free-all |  | No block | The whole pool is torn down and every block returned to the allocator. | `blocks = 0`<br>`used = 0` | `m_FreeTracked` | `m_pool_free_all:14` |
| 21 | All blocks full | free-all |  | No block | The whole pool is torn down and every block returned to the allocator. | `blocks = 0`<br>`used = 0` | `m_FreeTracked` | `m_pool_free_all:14` |
| 22 | No block | free-all |  | No block | Tearing down a pool without blocks does nothing. |  |  | `m_pool_free_all:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | m_PoolAlloc(&head, size, max_items) | A subsystem needs one more fixed size record, for example the file system for an open stream. |
| `free` | m_pool_free(&head, item) | A subsystem returns one record, for example when a stream is closed. |
| `free-invalid` | m_pool_free(&head, bad item) | The dword in front of the item is 0, or the item lies outside its block. |
| `clear` | m_pool_clear(&head) | A subsystem drops all its records but will need the pool again. |
| `free-all` | m_pool_free_all(&head) | A subsystem shuts down and gives all pool memory back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `max_items` | input | int | 16 | 0.. | Slots per block, third argument of m_PoolAlloc. |
| `size` | input | int | 320 |  | Item size. The slot size is size + 4, rounded up to a multiple of 4. |
| `empties_block` | input | bool | 0 |  | The freed item is the last used slot of its block. |
| `blocks` | internal | int | 0 |  | Blocks in the list. |
| `used` | internal | int | 0 |  | Used slots over all blocks. |
| `ret` | output | int | 0 |  | 1 when m_PoolAlloc returned an item. For m_pool_clear the number of items dropped. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `m_PoolAlloc` | C source | RELOC | GOLDTL `0x0041e1d0` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |
| `m_pool_free` | C source | RELOC | GOLDTL `0x0041e2e0` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |
| `m_pool_free_all` | C source | RELOC | GOLDTL `0x0041e410` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |
| `m_pool_clear` | C source | EXACT | GOLDTL `0x0041e440` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |

## Sub-machines

- [Pool item iterator](runtime-m-pool-iterator.md): m_pool_first and m_pool_next walk all used items of a pool. The three word iterator holds the current block, the next slot index and the number of used items still to return from that block. It moves to the next block after the last used item.

## Notes

- Block header: +0 used count, +4 max items, +8 slot size, +0xc next block. A slot is free when its first dword is 0.
- m_PoolAlloc only reuses blocks whose slot size equals the requested one (m_PoolAlloc:25).
- The model counts slots over all blocks. In the code a new block is added when no block of the right size has room, which is the same condition when all blocks share one size.
- Users in this slice: vfs_StreamPool (0x140 byte streams, 0x10 per block) and vfs_ItemPool (pending directory entries, 0x80 per block).
