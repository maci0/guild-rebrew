# Pool item iterator

Generated from [`data/runtime/runtime-m-pool-iterator.json`](../../data/runtime/runtime-m-pool-iterator.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Tracked allocator lifecycle](runtime-m-alloc-heap-lifecycle.md) / [Tracked heap block lifecycle](runtime-m-alloc-block-lifecycle.md) / [Fixed size pool lifecycle](runtime-m-pool-block-lifecycle.md)

m_pool_first and m_pool_next walk all used items of a pool. The three word iterator holds the current block, the next slot index and the number of used items still to return from that block. It moves to the next block after the last used item.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-m-pool-iterator)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 10 | `it[0]` |

Reviewed: a second reader compared every transition with the code.

![Pool item iterator](../../svg/runtime/runtime-m-pool-iterator.svg)

```mermaid
stateDiagram-v2
    state "Iterator not started" as s0
    state "Search next used slot" as s1
    state "Item returned" as s2
    state "End of pool" as s3
    [*] --> s0
    s0 --> s1: first
    s2 --> s1: first
    s3 --> s1: first
    s2 --> s1: next
    s3 --> s3: next
    s1 --> s3: [blocks_left == 0]
    s1 --> s1: [remaining == 0 && used_per_block == 0]
    s1 --> s1: [remaining == 0]
    s1 --> s2: [remaining == 1]
    s1 --> s2
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Iterator not started |  | initial | The caller has not started a walk over the pool yet. |  |
| Search next used slot |  | choice | The walk looks for the next record in use, moving to the next block when the current one has no more. |  |
| Item returned |  | normal | The walk stopped at a record in use and handed it to the caller. |  |
| End of pool | `it[0] == 0` | normal | Every record in use was visited. Further calls return nothing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Iterator not started | first |  | Search next used slot | The caller starts a walk at the first block of the pool. | `blocks_left = pool_blocks`<br>`index = 0`<br>`remaining = 0` |  | `m_pool_first:8` |
| 1 | Item returned | first |  | Search next used slot | The caller restarts the walk from the first block. | `blocks_left = pool_blocks`<br>`index = 0`<br>`remaining = 0` |  | `m_pool_first:8` |
| 2 | End of pool | first |  | Search next used slot | The caller restarts a finished walk from the first block. | `blocks_left = pool_blocks`<br>`index = 0`<br>`remaining = 0` |  | `m_pool_first:8` |
| 3 | Item returned | next |  | Search next used slot | The caller asks for the record after the current one. |  |  | `m_pool_next:11` |
| 4 | End of pool | next |  | End of pool | The walk is over, so the caller gets nothing. | `ret = 0` |  | `m_pool_next:11` |
| 5 | Search next used slot | automatic | `blocks_left == 0` | End of pool | No blocks are left to look at. The walk ends. | `ret = 0` |  | `m_pool_next:37` |
| 6 | Search next used slot | automatic | `remaining == 0 && used_per_block == 0` | Search next used slot | Block without used items: move to its successor. | `blocks_left--` |  | `m_pool_next:34` |
| 7 | Search next used slot | automatic | `remaining == 0` | Search next used slot | Entering a block: load its used count. | `remaining = used_per_block` |  | `m_pool_next:16` |
| 8 | Search next used slot | automatic | `remaining == 1` | Item returned | Last used item of the block: the iterator already points at the next block. | `remaining = 0`<br>`index = 0`<br>`blocks_left--`<br>`ret = 1` |  | `m_pool_next:22` |
| 9 | Search next used slot | automatic |  | Item returned | Free slots (header 0) are skipped. The returned pointer is slot + 4. | `remaining--`<br>`index++`<br>`ret = 1` |  | `m_pool_next:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `first` | m_pool_first(head, it) | Start a walk over all records of a pool, for example all open file streams at exit. |
| `next` | m_pool_next(it) | Continue the walk to the next record in use. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pool_blocks` | input | int | 2 | 0..30 | Blocks in the pool when m_pool_first is called. |
| `used_per_block` | input | int | 2 | 0.. | Used count of every block in this simulation. |
| `blocks_left` | internal | int | 0 |  | Blocks from it[0] to the end of the list. |
| `remaining` | internal | int | 0 |  | it[2]: records in use that the walk still has to return from the current block. |
| `index` | internal | int | 0 |  | it[1]: slot number in the current block where the search continues. |
| `ret` | output | int | 0 |  | 1 when an item pointer was returned, 0 for the end. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `m_pool_first` | C source | RELOC | GOLDTL `0x0041e3e0` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |
| `m_pool_next` | C source | EXACT | GOLDTL `0x0041e350` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |

## Notes

- it[1] is set from a local that was loaded once on entry and counted up per scanned slot, so it is the index after the returned slot (m_pool_next:27).
- vfs_exit uses this pair to close every stream that is still in the pool at vfs_ServerStreamPool (vfs_exit:22).
